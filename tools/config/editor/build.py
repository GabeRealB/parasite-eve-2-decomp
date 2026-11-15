"""How the game's packages are built in the editor: the matching build, as a generator of the game's layer.

`build/ps1` is a generator node (`pe2.graph@generator`): the build described - each program the tool extensions offer, and
the arguments the original build started its original with - which `pe2.packages@generate` makes operations of, for the
configuration built. A package's node takes what `pe2.packages@gather` made of it to the operation of its kind
(`uid://<build/ps1>/package`, `/library`), whose outputs are its image (`native`, deployed), its objects and what it
publishes: a graph of `run` boxes and of the pieces pe2.packages and pe2.psx give: a unit's first pass and the values it reads (`with`, `resolve`), each C unit
preprocessed, compiled by GCC 2.8.1 and assembled through maspsx, each assembly unit assembled, the objects collected,
linked by the package's script against what it binds, cut to its image (`objcopy -j .image`) and finished
(`pe2.psx@finish`: the `.pe2pkg`, or the executable with its PS-X EXE header); and what it publishes, its own objects
laid out alone and listed (`nm`).

The editor knows nothing of this: these are the game's nodes, written with the others (`init.layer_nodes`). The splat
build compiles the same sources with the same flags (`tools/config/splat/configure.py`); the two are held to the same
checksums, and kept in step by hand.
"""
from __future__ import annotations

import hashlib

DIGITS = "0123456789abcdefghijklmnopqrstuvwxyz"

# The preprocessor's options, the first pass's and the build's: no line markers, nothing predefined, nothing searched but
# the package's folders.
CPP = ["-E", "-quiet", "-P", "-undef", "-Wall", "-Werror", "-nostdinc", "-D_LANGUAGE_C", "-DUSE_INCLUDE_ASM",
       "-DVER_{config.release}"]
INCLUDES = [["-iquote", "{tree}/{given.quote}"], "-I{tree}/{given.angle}", "-I{tree}"]
# GCC 2.8.1, as the game was compiled.
CC1 = ["-O2", "-mips1", "-mcpu=3000", "-w", "-funsigned-char", "-fpeephole", "-ffunction-cse", "-fpcc-struct-return",
       "-fcommon", "-fverbose-asm", "-msoft-float", "-mgas", "-fgnu-linker", "-quiet", "-gcoff", "-G0"]
# maspsx, assembling as ASPSX 2.77 did.
MASPSX = ["--run-assembler", "--aspsx-version=2.77", "--expand-div", "-EL", "-O2", "-march=r3000", "-mtune=r3000", "-G0",
          "-no-pad-sections"]
# Assembly written as it is: GNU as.
AS = ["-EL", "-O2", "-march=r3000", "-mtune=r3000", "-no-pad-sections", "-G0"]
LD = ["-EL", "-nostdlib", "--no-check-sections"]

ROOT = "build/ps1"


def uid_of(path: str) -> str:
    """A build operation's uid, the same for the same path."""
    n = int.from_bytes(hashlib.sha1(f"build:{path}".encode()).digest()[:8], "big") >> 1
    out = ""
    while True:
        out = DIGITS[n % 36] + out
        n //= 36
        if n == 0:
            return "uid://" + out


def step(program: str, args: list, outputs: list[str] | None = None, inputs: list[str] | None = None, **more) -> dict:
    """A step of the build: a `run` box, taking the step before it where it names nothing (`inputs`)."""
    made = {"program": program, "args": args}
    if outputs:
        made["outputs"] = outputs
    if inputs:
        made["inputs"] = inputs
    made.update(more)
    return made


# The matching build, described: what pe2.packages@generate makes the build of a package and of a library of.
DESCRIPTION = {
    "first_pass": {"program": "pe2.aro-cpp:cpp", "args": [*CPP, "-DPE2_FIRST_PASS", *INCLUDES, "-o", "{out}", "{in}"]},
    "languages": {
        "c": {"steps": [
            step("pe2.aro-cpp:cpp", [*CPP, *INCLUDES, "-o", "{out}", "{in}"], ["unit.i"], ["unit"]),
            step("pe2.gcc-psx:cc1", [*CC1, "-o", "{out}", "{in}"], ["unit.s"]),
            step("pe2.binutils-mipsel-maspsx:as", [*MASPSX, "-I{tree}/dep/core", "-o", "{out}", "{in}"],
                 inputs=["1", "unit"]),
        ]},
        "s": {"steps": [step("pe2.binutils-mipsel:as", [*AS, "-o", "{out}", "{in}"], inputs=["unit"])]},
    },
    "link": {
        "steps": [
            step("pe2.binutils-mipsel:ld",
                 [*LD, ["-T", "{files.script/}"], ["-T", "{files.published/}"], "-o", "{out}", "{files.objects/}"],
                 ["image.elf"]),
            step("pe2.binutils-mipsel:objcopy", ["-O", "binary", "-j", ".image", "{in}", "{out}"], ["image.bin"]),
        ],
        "elf": 0,
        "image": 1,
        "finish": "pe2.psx@finish",
    },
    "publish": {"steps": [
        step("pe2.binutils-mipsel:ld",
             [*LD, "--unresolved-symbols=ignore-all", "--noinhibit-exec", ["-T", "{files.script/}"], "-o", "{out}",
              "{files.own/}"],
             ["layout.elf"]),
        step("pe2.binutils-mipsel:nm", ["-g", "--defined-only", "{in}"], stdout="listing.txt"),
    ]},
}

# What the generator makes: the build of a package and of a library, and what those use.
PARTS = ["first_pass", "unit/c", "unit/s", "package", "library"]


def generator() -> dict:
    """The generator node: the description, then each part generated and made an output of its name."""
    stack: list[dict] = [{"id": "description", "op": "pe2.graph@generator",
                          "label": "The PlayStation, as the game was built", **DESCRIPTION}]
    for part in PARTS:
        stack.append({"op": "pe2.packages@generate", "part": part, "description": {"from": "description"}})
        stack.append({"op": "output", "name": part})
    return {"stack": stack}


def nodes() -> dict[str, tuple[str, dict]]:
    """The build's nodes, by their paths in the layer: each its uid and its node."""
    return {ROOT: (uid_of(ROOT), generator())}


# What follows a package's gathered tree in its node: its build, and its outputs (`init.layer_nodes` appends them).
OUTPUTS = {"retain": "cache", "pull": ["pe2.events@build", "pe2.events@files-changed"], "listen": ["pe2.events@clean"],
           "deploy": "build/{config}/"}


def package_layers() -> list[dict]:
    return [
        {"id": "built", "op": f"{uid_of(ROOT)}/package"},
        {"op": "output", "name": "resolved", "value": {"from": "built.resolved"}, "retain": "transient"},
        {"op": "output", "name": "objects", "value": {"from": "built.objects"}, "retain": "cache"},
        {"op": "output", "name": "symbols", "value": {"from": "built.symbols"}, "retain": "cache"},
        {"op": "output", "name": "native", "value": {"from": "built.image"}, **OUTPUTS},
        {"op": "output", "each": "variants", "branch": "sources", "value": {"from": "built.image"}, **OUTPUTS},
    ]


def library_layers() -> list[dict]:
    return [
        {"id": "built", "op": f"{uid_of(ROOT)}/library"},
        {"op": "output", "name": "resolved", "value": {"from": "built.resolved"}, "retain": "transient"},
        {"op": "output", "name": "objects", "value": {"from": "built.objects"}, "retain": "cache"},
    ]
