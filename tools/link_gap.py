#!/usr/bin/env python3
"""What a link of src/ into an exe still lacks. Needs the toolchain and lld-link, not the game exe.

    python3 tools/manifest.py verify -s     compiles src/ into build/
    python3 tools/link_gap.py               links those objects, writes analysis/LEGOBatman/link-gap.tsv
    python3 tools/link_gap.py --check       exits 1 if the committed file is out of date

One row per symbol our objects refer to and nothing defines:

    import    a DLL function whose import library the toolchain lacks, or that is declared with other types than the
              library's (window handles as void *, say)
    declared  a function src/ defines, declared differently where it is used (parameter types, C or C++ linkage):
              fix the declaration
    function  a function nothing in src/ defines under that name
    data      a variable without a definition
"""
import os, re, shutil, subprocess, sys, tempfile
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "analysis/LEGOBatman/link-gap.tsv"
TOOLCHAIN = Path(os.environ.get("LB1_TOOLCHAIN", ROOT / "toolchain"))
LIBS = ("libcmt libcpmt oldnames kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 winmm version wininet uuid "
        "d3d9 d3dx9 dsound dinput8 dxguid xinput dxerr9").split()


def base(symbol):
    """The name a person would use: ?Foo@Bar@@YAXH@Z -> Bar::Foo, _Foo@4 -> Foo."""
    if symbol.startswith("?") and not symbol.startswith("??"):
        return "::".join(reversed(symbol[1:].split("@@")[0].split("@")))
    if symbol.startswith("?"):
        return symbol
    return re.sub(r"@\d+$", "", symbol.lstrip("_@"))


def tool(name):
    found = shutil.which(name) or next(iter(sorted(map(str, Path("/usr/bin").glob(name + "-*")), reverse=True)), None)
    return found or sys.exit(f"link_gap: {name} not found")


def libraries(out):
    """Every library of the link, under a lower-case name in the folder `out`. Bink's import library is made there."""
    for folder in ("msvc8/lib", "msvc8/PlatformSDK/Lib", "dxsdk/Lib/x86"):  # the SDKs' names differ in case
        for lib in sorted((TOOLCHAIN / folder).iterdir()):
            if lib.suffix.lower() == ".lib":
                for name in {lib.name.lower(), lib.stem.upper() + ".lib"}:
                    (out / name).exists() or (out / name).symlink_to(lib.resolve())
    subprocess.run([tool("llvm-lib"), "/nologo", f"/def:{ROOT}/tools/binkw32.def", "/machine:x86",
                    f"/out:{out}/binkw32.lib"], check=True)
    return [out / f"{lib}.lib" for lib in [*LIBS, "binkw32"]]


def main():
    # only objects whose source exists: build/ keeps those of deleted files
    objects = []
    for src in sorted((ROOT / "src").rglob("*.c*")):
        obj = ROOT / "build" / ("__".join(src.relative_to(ROOT / "src").parts) + ".obj")
        if obj.exists():
            objects.append(obj)
        elif re.search(rb"^// (FUNCTION|STUB): ", src.read_bytes(), re.M):  # the check compiles only these
            sys.exit(f"link_gap: {obj.name} is missing: run tools/manifest.py verify -s first")
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        libs = libraries(tmp)
        rsp = tmp / "objects.rsp"
        rsp.write_text("\n".join(f'"{o}"' for o in objects))
        log = subprocess.run(
            [tool("lld-link"), "/nologo", f"/out:{tmp}/try.exe", "/subsystem:windows", "/entry:WinMainCRTStartup",
             "/machine:x86", "/force",
             "/safeseh:no", "/errorlimit:0", "/demangle:no", "/opt:noref", f"/libpath:{tmp}",
             *map(str, libs), f"@{rsp}"], capture_output=True, text=True).stderr
        broken = [l for l in log.splitlines() if "error:" in l and "undefined symbol" not in l]
        if broken:
            sys.exit("link_gap: the link did not run:\n" + "\n".join(broken[:10]))
        defined = subprocess.run([tool("llvm-nm"), "--defined-only", "--extern-only", "--format=just-symbols",
                                  *map(str, objects)], capture_output=True, text=True, check=True).stdout.split("\n")
    known = {base(s) for s in defined if s and not s.endswith(":")}
    rows = []
    # what only a library misses isn't src/'s: lld takes the CRT's console start too, which wants a _main
    wanted = [symbol for symbol, users in re.findall(r"undefined symbol: (\S+)((?:\n>>>.*)*)", log)
              if ".cpp.obj" in users or ".c.obj" in users or ".lib(" not in users]
    for symbol in sorted(set(wanted)):
        if symbol.startswith("__imp_"):
            kind = "import"
        # the first @@ ends the name; a later one can precede a digit in a function's parameter types
        elif re.match(r"\?(?!\?)(?:(?!@@).)+@@[0-9]", symbol):
            kind = "data"
        elif base(symbol) in known:
            kind = "declared"
        elif symbol.startswith(("?", "@")):
            kind = "function"
        else:  # a C symbol says nothing about what it is; our objects' relocations do
            kind = None
        rows.append([symbol, kind])
    if any(k is None for _, k in rows):
        code = called(objects)
        for row in rows:
            row[1] = row[1] or ("function" if row[0] in code else "data")
    count = Counter(k for _, k in rows)
    text = "symbol\tkind\n" + "".join(f"{s}\t{k}\n" for s, k in rows)
    print(", ".join(f"{count[k]:,} {k}" for k in ("data", "declared", "function", "import")), f"({len(rows):,} in all)")
    if "--check" in sys.argv:
        if not OUT.exists() or OUT.read_text() != text:
            sys.exit(f"{OUT.relative_to(ROOT)} is out of date: run tools/link_gap.py and commit it")
        return
    OUT.parent.mkdir(parents=True, exist_ok=True)
    OUT.write_text(text)


def called(objects):
    """C symbols the objects call: the target of a relative relocation is code."""
    text = subprocess.run([tool("llvm-objdump"), "-r", *map(str, objects)],
                          capture_output=True, text=True, check=True).stdout
    return set(re.findall(r"IMAGE_REL_I386_REL32\s+(\S+)", text))


if __name__ == "__main__":
    main()
