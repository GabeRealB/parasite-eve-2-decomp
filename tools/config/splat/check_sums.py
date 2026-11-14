#!/usr/bin/env python3
"""Hold the images the splat build made to their checksums, on every platform alike.

    check_sums.py CHECKSUMS --stamp OUT

CHECKSUMS is a list of `<sha256>  <path>` lines (`configs/<release>/checksum.sha`, or a scoped build's subset of it).
Every image it lists has to exist and have its SHA-256; each is said `<path>: OK` or `<path>: FAILED`, as sha256sum says
it. OUT is written once all match, so that ninja runs the check again only when an image or the list changes.
"""
from __future__ import annotations

import argparse
import hashlib
import sys
from pathlib import Path


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("checksums", type=Path)
    ap.add_argument("--stamp", type=Path, required=True)
    args = ap.parse_args()
    args.stamp.unlink(missing_ok=True)
    listed = [line.split(maxsplit=1) for line in args.checksums.read_text(encoding="utf-8").splitlines() if line.strip()]
    if not listed:
        print(f"{args.checksums}: lists no image", file=sys.stderr)
        return 1
    failed = 0
    for digest, image in listed:
        path = Path(image.strip())
        if not path.is_file():
            print(f"{path.as_posix()}: missing")
            failed += 1
        elif hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            print(f"{path.as_posix()}: FAILED")
            failed += 1
        else:
            print(f"{path.as_posix()}: OK")
    if failed:
        print(f"{failed} of the {len(listed)} images {args.checksums.as_posix()} lists do not match")
        return 1
    args.stamp.parent.mkdir(parents=True, exist_ok=True)
    args.stamp.write_text(f"{len(listed)} images match {args.checksums.as_posix()}\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    sys.exit(main())
