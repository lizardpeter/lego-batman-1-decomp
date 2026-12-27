#!/usr/bin/env python3
"""The start-up code of the variables: what runs before WinMain. Needs orig/LEGOBatmanGOG.exe, not the target's.

    python3 tools/initialisers.py           writes analysis/LEGOBatman/initialisers.tsv
    python3 tools/initialisers.py --check   exits 1 if the table is out of date

A variable whose starting value is not a constant, or whose class has a constructor, gets a function that the C runtime
calls through a table, in the order of the units in the link. No annotation names these functions, so the match of
src/ doesn't cover them. This lists the table's entries, in GOG's exe at the target's addresses, with the variable whose
initialiser in src/ has that code and refers to the same places. What it leaves for the end of the program (the
destructor) has to be the same too.

    same     src/ has it
    differs  src/ has an initialiser for that variable, with other code
    missing  src/ has none

and after them, as "extra", what src/ would run that the original doesn't.
"""
import pefile, struct, sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import manifest  # noqa: E402
import later  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
from variables import Gog  # noqa: E402
from vc8 import coff  # noqa: E402

OUT = later.VALUES.with_name("initialisers.tsv")
FIRST, LAST = 0x850104, 0x850278  # the table, without the C runtime's own entries


class Places:
    """Where src/'s symbols are in the target."""

    def __init__(self, tus, orig):
        self.checker = reloccheck.Checker(tus, orig)
        self.functions = defaultdict(set)
        for tu in tus:
            found = match.functions_in_obj(tu.obj)
            by_name = {tu.dem.get(s.name, s.name): s.name for s in tu.obj.symbols if s.section_idx > 0 and s.type == 32}
            for addr, name in match.annotations(tu.src):
                self.checker.check(tu, addr, name, False)
                try:
                    _, symbol = match.find(found, name, match.SIG.get((tu.src, addr)))
                except Exception:
                    continue
                if symbol in by_name:
                    self.functions[by_name[symbol]].add(addr)

    def of(self, tu, symbol):
        return (self.checker.candidates(tu, symbol) or self.functions.get(symbol.name)
                or set(self.checker.sites.get((None, symbol.name), ())))


def code_of(tu, symbol):
    """(bytes, relocations) of a function that has a section of its own, as /Gy gives it, or shares one."""
    section = tu.secs[symbol.section_idx - 1]
    after = [s.value for s in tu.obj.symbols if s.section_idx == symbol.section_idx and s.type == 32
             and s.value > symbol.value]
    end = min(after, default=len(section.content))
    data = bytes(section.content[symbol.value:end]).rstrip(b"\xcc")
    return data, [r for r in section.relocations if symbol.value <= r.address < symbol.value + len(data)]


def compare(tu, symbol, places, theirs, at, orig):
    """How src/'s code differs from the original's at `at`, or None."""
    data, relocations = code_of(tu, symbol)
    code = bytearray(theirs(at, len(data)))
    mine = bytearray(data)
    why = None
    for r in relocations:
        o = r.address - symbol.value
        want = struct.unpack_from("<I", code, o)[0]
        addend = struct.unpack_from("<I", mine, o)[0]
        relative = r.type != coff.DIR32
        got = orig.target(at + o, want, relative)
        have = places.of(tu, r.symbol)
        name = r.symbol.name
        if name.startswith("??__F"):  # what it registers with atexit
            why = why or compare(tu, r.symbol, places, theirs, orig.thunk(got), orig)
        elif have and orig.thunk(got) not in {(a + (0 if relative else addend)) & 0xffffffff for a in have}:
            why = why or f"{name} at +{o:#x} is {got:08x} there"
        mine[o:o + 4] = code[o:o + 4] = bytes(4)
    return "the code" if mine != code else why


class Original:
    """GOG's code at the target's addresses."""

    def __init__(self, gog, recorded):
        self.view, self.thunk = gog.view, recorded.thunk

    def read(self, at, size):
        """Zeros where nothing is: a constant can look like an address."""
        placed = self.view.placed(at)
        if placed is None:
            return bytes(size)
        try:
            return self.view.real.get_data(placed - self.view.base, size).ljust(size, b"\0")
        except pefile.PEFormatError:
            return bytes(size)

    def target(self, at, value, relative):
        if relative:
            value = (self.view.placed(at) + 4 + value) & 0xffffffff
        return self.view.annotated(value)


def main():
    match.set_version("steam")
    man = manifest.load("steam")
    recorded = later.Recorded(man, "steam")
    srcs = [p for p in sorted(match.SRC.rglob("*")) if p.suffix in (".c", ".cpp")]
    match.compile_all(srcs)
    tus = [reloccheck.TU(src, match.compile_tu(src)) for src in srcs]
    reloccheck.demangle_all(tus)
    places = Places(tus, recorded)
    orig = Original(Gog(), recorded)
    table = [orig.target(0, struct.unpack("<I", orig.read(a, 4))[0], False) for a in range(FIRST, LAST, 4)
             if orig.read(a, 4) != bytes(4)]
    ours = [(tu, s) for tu in tus for s in tu.obj.symbols if s.section_idx > 0 and s.name.startswith("??__E")]
    left = list(ours)
    rows = []
    for at in table:
        hit = next((x for x in left if compare(*x, places, orig.read, at, orig) is None), None)
        if hit:
            left.remove(hit)
            rows.append((f"{at:08x}", "same", hit[1].name[5:].split("@")[0], hit[0].src.relative_to(match.SRC)))
        else:
            rows.append((f"{at:08x}", "missing", "", ""))
    for tu, s in left:
        rows.append(("-", "extra", s.name[5:].split("@")[0], tu.src.relative_to(match.SRC)))
    text = "addr\tstatus\tvariable\tfile\n" + "".join("\t".join(map(str, r)) + "\n" for r in rows)
    print(", ".join(f"{n} {k}" for k, n in Counter(r[1] for r in rows).items()), f"of {len(table)} initialisers")
    if "--check" in sys.argv:
        if not OUT.exists() or OUT.read_text() != text:
            sys.exit(f"{OUT.relative_to(ROOT)} is out of date")
        return
    OUT.write_text(text)


if __name__ == "__main__":
    sys.exit(main())
