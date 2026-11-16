#!/usr/bin/env python3
"""The project lock, as the editor takes it (editor/crates/project/src/lock.rs): one process at a time works on a
project - the editor, an extraction, a build. Each holds an exclusive OS lock on the project's lock file for as long as
it runs (`flock` on Unix, `LockFile` on Windows), so it is released however the process ends; the owner file beside it
names the holder for whoever finds the project locked. A tool that finds it held waits, saying who holds it. Where the
project keeps them - the lock, its owner file, the host's socket or pipe - is the editor's to say
(`pe2-cli project paths`), never built here.

    python3 tools/config/editor/project_lock.py DIR WHO -- COMMAND [ARG ...]    run a command holding DIR's lock

A process holding the lock passes it to the processes it starts (`PE2_PROJECT_LOCKED` names the project): they are
part of its work, and do not wait for their own parent.

A project the host serving it holds (`pe2-cli project host`, editor/crates/project/src/host.rs) is borrowed from it, as
the editor's tools borrow it: asked on its socket, the host lets go of the lock, and takes it back once the connection
borrowing it closes - with the lock, here.
"""
from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path

HELD = "PE2_PROJECT_LOCKED"


def _try(handle) -> bool:
    if os.name == "nt":
        import msvcrt
        handle.seek(0)                  # it locks from the position: the first byte, which every holder's range holds
        try:
            msvcrt.locking(handle.fileno(), msvcrt.LK_NBLCK, 1)
            return True
        except OSError:
            return False
    import fcntl
    try:
        fcntl.flock(handle, fcntl.LOCK_EX | fcntl.LOCK_NB)
        return True
    except BlockingIOError:
        return False


def places(project: Path, cli: Path) -> dict:
    """Where the project keeps what other programs reach of it, as the editor says (`pe2-cli project paths`): its
    folder of this machine's state (`local`), the lock and its owner file, where its host listens (`host`: a `unix`
    socket or a `pipe`), and each layer's folder and plan."""
    told = subprocess.run([str(cli), "project", "paths", "--project", str(project)],
                          check=True, capture_output=True, text=True).stdout
    return json.loads(told)


def _host_address(found: dict) -> tuple[str, str]:
    """Where the host serving a project listens, as the editor names it: a Unix socket, or a pipe."""
    ((kind, address),) = found["host"].items()
    return kind, address


def _head(major: int, n: int) -> bytes:
    """A CBOR item's head: its major type and its length or value."""
    if n < 24:
        return bytes([major << 5 | n])
    for extra, size in ((24, 1), (25, 2), (26, 4), (27, 8)):
        if n < 1 << (8 * size):
            return bytes([major << 5 | extra]) + n.to_bytes(size, "big")
    raise ValueError(n)


def _frame(message: dict[str, str]) -> bytes:
    """A message to the host as it reads one (`project::wire`): its CBOR - a map of text - after its length."""
    text = lambda s: _head(3, len(s.encode())) + s.encode()  # noqa: E731
    body = _head(5, len(message)) + b"".join(text(k) + text(v) for k, v in message.items())
    return len(body).to_bytes(4, "little") + body


def _item(data: bytes, at: int):
    """The CBOR item at `at` - what the host's answers hold: numbers, text, bytes, arrays, maps, simple values - and
    where the next begins."""
    major, info = data[at] >> 5, data[at] & 31
    at += 1
    if info < 24:
        n = info
    else:
        size = 1 << (info - 24)
        n = int.from_bytes(data[at:at + size], "big")
        at += size
    if major == 0:
        return n, at
    if major == 1:
        return -1 - n, at
    if major in (2, 3):
        raw = data[at:at + n]
        return (raw if major == 2 else raw.decode()), at + n
    if major == 4:
        items = []
        for _ in range(n):
            value, at = _item(data, at)
            items.append(value)
        return items, at
    if major == 5:
        found = {}
        for _ in range(n):
            key, at = _item(data, at)
            found[key], at = _item(data, at)
        return found, at
    return {20: False, 21: True}.get(info), at


def _borrow(found: dict, who: str):
    """Borrow the project from the host holding it: the connection, held for as long as it is borrowed; None where no
    host holds it. Said and answered as CBOR frames (`project::wire`)."""
    import socket
    kind, address = _host_address(found)
    said = _frame({"say": "lend", "who": who})
    try:
        if kind == "pipe":
            pipe = open(address, "r+b", buffering=0)
            pipe.write(said)
            read = pipe.read
            connection = pipe
        else:
            connection = socket.socket(socket.AF_UNIX)
            connection.settimeout(30)
            connection.connect(address)
            connection.sendall(said)
            read = connection.makefile("rb").read
        length = int.from_bytes(read(4) or b"\0\0\0\0", "little")
        answer, _ = _item(read(length), 0) if length else ({}, 0)
    except (OSError, IndexError, UnicodeDecodeError):
        return None
    if isinstance(answer, dict) and answer.get("say") == "lent":
        return connection
    connection.close()
    return None


def _wait(handle, found: dict, who: str):
    """Wait for the lock, asking for it again and again - borrowing it from the host, where it holds it, each time -
    rather than waiting on the lock, which a host never lets go of unasked. The borrowed connection, or None."""
    while True:
        lease = _borrow(found, who)
        if _try(handle):
            return lease
        if lease is not None:
            lease.close()
        time.sleep(0.1)


class Held:
    """The project held: its lock, and the host's lease where it was borrowed - let go of after the lock."""

    def __init__(self, handle, lease) -> None:
        self.handle, self.lease = handle, lease

    def close(self) -> None:
        self.handle.close()
        if self.lease is not None:
            self.lease.close()


def hold(project: Path, who: str, cli: Path):
    """Lock the project for this process - borrowed from the host serving it, where it holds it - waiting while another
    holds it, where the editor's `cli` says the project keeps its lock. Returns what holds it, until it is closed or the
    process ends; None when a parent process already holds it for this one."""
    project = project.resolve()
    if os.environ.get(HELD) == str(project):
        return None
    found = places(project, cli)
    lock, owner = Path(found["lock"]), Path(found["owner"])
    local = Path(found["local"])
    local.mkdir(parents=True, exist_ok=True)
    ignore = local / ".gitignore"       # this machine's state ignores itself, whoever makes it first (cache.rs, `make`)
    if not ignore.exists():
        ignore.write_text("*\n", encoding="utf-8")
    handle = open(lock, "a+b")
    lease = None
    if not _try(handle):
        lease = _borrow(found, who)
        if not _try(handle):
            if lease is not None:
                lease.close()
            holder = owner.read_text(encoding="utf-8").strip() if owner.exists() else "another process"
            print(f"waiting: the project is in use by {holder}", file=sys.stderr)
            lease = _wait(handle, found, who)
    owner.write_text(f"{who} (process {os.getpid()})", encoding="utf-8")
    os.environ[HELD] = str(project)
    return Held(handle, lease)


def main() -> int:
    args = sys.argv[1:]
    if len(args) < 4 or args[2] != "--":
        print(__doc__.strip().split("\n\n")[1], file=sys.stderr)
        return 2
    from cli import dist_cli  # noqa: E402
    cli = dist_cli()
    if cli is None:
        print("the editor's `pe2-cli` says where a project keeps its lock: lay it out (cargo xtask dist)", file=sys.stderr)
        return 2
    _handle = hold(Path(args[0]), args[1], cli)
    return subprocess.call(args[3:])


if __name__ == "__main__":
    sys.exit(main())
