#!/usr/bin/env python3
"""Link the game from src/: build/LEGOBatman.exe, or build/gog/LEGOBatman.exe for GOG's build.

    python3 tools/link.py            compiles what changed, then links with VC8's own linker

One thing in it is not from src/: the resources (icons, version, manifest and the Games Explorer's data) are TT Games',
so they are copied out of the original exe in orig/, which each person has to have.
"""
import struct
import subprocess
import sys
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import link_gap  # noqa: E402
import match  # noqa: E402

TOOLCHAIN = match.VC8.parent


def resource_file(pe, path):
    """The original's resources as a .res file."""
    def name(entry):
        if entry.name is not None:
            return str(entry.name).encode("utf-16-le") + b"\0\0"
        return struct.pack("<HH", 0xffff, entry.id)

    out = bytearray(struct.pack("<IIHHHHIHHII", 0, 32, 0xffff, 0, 0xffff, 0, 0, 0, 0, 0, 0))
    for kind in pe.DIRECTORY_ENTRY_RESOURCE.entries:
        for entry in kind.directory.entries:
            for lang in entry.directory.entries:
                at = lang.data.struct
                data = pe.get_data(at.OffsetToData, at.Size)
                names = name(kind) + name(entry)
                names += bytes(-len(names) % 4)
                out += struct.pack("<II", len(data), 8 + len(names) + 16) + names
                out += struct.pack("<IHHII", 0, 0x30, lang.id, 0, 0) + data + bytes(-len(data) % 4)
    path.write_bytes(out)


def main():
    if not match.EXE.is_file():
        sys.exit("link: the resources come from the original exe: put it in orig/ (orig/README.md)")
    pe = pefile.PE(str(match.EXE))
    head = pe.OPTIONAL_HEADER
    srcs = [p for p in sorted(match.SRC.rglob("*")) if p.suffix in (".c", ".cpp")]
    match.compile_all(srcs)
    objects = [obj for src in srcs if (obj := match.obj_path(src)).exists()]
    out = match.BUILD / "link"
    out.mkdir(parents=True, exist_ok=True)
    resource_file(pe, out / "original.res")
    libs = link_gap.libraries(out)
    exe = match.BUILD / "LEGOBatman.exe"
    options = ["/NOLOGO", f"/OUT:Z:{exe}", f"/MAP:Z:{exe.with_suffix('.map')}", "/SUBSYSTEM:WINDOWS", "/MACHINE:X86",
               "/INCREMENTAL:NO", "/OPT:REF", "/OPT:NOICF", "/MANIFEST:NO", "/FIXED", f"/STACK:{head.SizeOfStackReserve}",
               "/NODEFAULTLIB:libc.lib"]
    if head.DllCharacteristics & 0x8000:
        options.append("/TSAWARE")
    if pe.FILE_HEADER.Characteristics & 0x20:
        options.append("/LARGEADDRESSAWARE")
    rsp = out / "link.rsp"
    rsp.write_text("\r\n".join([*options, *(f'"Z:{o}"' for o in objects), f'"Z:{out}/original.obj"',
                                *(f'"Z:{lib}"' for lib in libs)]))
    tools = match.VC8 / "bin"
    run = [link_gap.tool("wibo")]
    subprocess.run([link_gap.tool("llvm-cvtres"), "/machine:x86", f"/out:{out}/original.obj", str(out / "original.res")],
                   check=True)
    done = subprocess.run([*run, str(tools / "link.exe"), f"@Z:{rsp}"], capture_output=True, text=True, errors="replace")
    print(done.stdout.strip())
    if done.returncode:
        sys.exit(done.returncode)
    print(f"{exe.relative_to(ROOT)}: {exe.stat().st_size:,} bytes")


if __name__ == "__main__":
    main()
