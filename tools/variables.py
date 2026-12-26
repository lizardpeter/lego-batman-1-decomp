#!/usr/bin/env python3
"""Where the starting value of each variable src/ defines comes from. Needs orig/LEGOBatmanGOG.exe and
orig/LEGOBatmanDemo.exe, not the target's.

    python3 tools/variables.py           writes analysis/LEGOBatman/{values,strings,slots}.tsv
    python3 tools/variables.py --check   exits 1 if a value is wrong or the table is out of date

tools/symbols/recorded.tsv, which only a run with the target's exe can extend, has the values of the variables that src/
defined at the last one. For a value defined since, GOG's exe says what it is (docs/demo.md), and this table keeps its
hash, so that tools/manifest.py verify can compare src/ with it where there is no exe. Evidence:

    steam   every byte is in a range recorded as zero, or in a constant recorded by its hash
    partly  some bytes are, the others are GOG's or the demo's
    gog     GOG's build has it, which is the 2008 release
    demo    GOG's has another value, and src/ has the demo's: it is a month newer, and has changes of the target's that
            GOG's lacks
    path    GOG's shader, compiled from the source at the target's path (tools/shader_debug.py)

Where src/ gives Steam's build another value than GOG's has, the last column is the hash of GOG's, for the check of that
build, after its size if that is another. A string that one of these values points at has its hash in strings.tsv, if the target's records don't, and a vtable slot
that src/ declares and they lack is in slots.tsv. Both are GOG's.

A value that a recorded range or hash contradicts is refused, whatever the others have.
"""
import struct, sys
from collections import Counter
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import builds  # noqa: E402
import gog  # noqa: E402
import later  # noqa: E402
import manifest  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
import shader_debug  # noqa: E402
from demo_map import EXE, SHA1, Exe  # noqa: E402
from fetch_originals import digest as file_digest  # noqa: E402

OUT, STRINGS, SLOTS = later.VALUES, later.STRINGS, later.SLOTS
DEMO = ROOT / "analysis/LEGOBatmanDemo"


class Demo:
    """The demo's bytes at the target's addresses."""

    def __init__(self):
        if not EXE.exists() or not file_digest(EXE, SHA1):
            sys.exit(f"variables: {EXE.relative_to(ROOT)} is missing or not the demo (docs/demo.md)")
        data = EXE.read_bytes()
        self.data, self.exe = data, Exe(data)
        pe = struct.unpack_from("<I", data, 60)[0]
        count, = struct.unpack_from("<H", data, pe + 6)
        head = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
        self.raw = [struct.unpack_from("<IIII", data, at + 8) for at in range(head, head + 40 * count, 40)]
        self.at = {}     # target address -> demo address, where no user disagrees
        self.target = {}  # demo address -> target address
        for row in rows(DEMO / "variables.tsv"):
            if row["demo_addr"] != "-" and row["against"] == "0":
                self.at[int(row["addr"], 16)] = int(row["demo_addr"], 16)
        self.target = {d: a for a, d in self.at.items()}

    def read(self, va, size):
        """The demo's bytes for the target's [va, va + size), or None."""
        at = self.at.get(va)
        for length, start, raw, offset in self.raw if at else ():
            start += 0x400000
            if start <= at and at + size <= start + max(length, raw):
                there = self.data[offset + at - start:offset + min(at - start + size, raw)] if at - start < raw else b""
                return bytearray(there.ljust(size, b"\0"))
        return None


class Gog:
    """GOG's bytes at the target's addresses."""

    def __init__(self):
        path = ROOT / "orig" / builds.EXES["gog"]
        if not path.exists() or builds.build_of(path) != "gog":
            sys.exit(f"variables: {path.relative_to(ROOT)} is missing or not GOG's (docs/setup.md)")
        self.view = gog.View(pefile.PE(str(path), fast_load=True))
        self.image = reloccheck.Image(self.view)

    def read(self, va, size, slots):
        """GOG's bytes for the target's [va, va + size), with the target's addresses in the slots; None if it has no
        such place."""
        got = self.image.read(va, size)
        if len(got) != size:
            return None
        value = bytearray(got)
        for off in slots:
            struct.pack_into("<I", value, off, self.image.pointer(got, off))
        return value

    def shader(self, va):
        """The compiled shader GOG's exe has there, or None."""
        there = self.image.read(va, 8192)
        size = shader_debug.length(there)
        return size and bytes(there[:size])

    def has(self, va, want):
        return self.image.read(va, len(want)) == want


def rows(path):
    lines = [l.split("\t") for l in path.read_text().splitlines() if not l.startswith("#")]
    return [dict(zip(lines[0], l)) for l in lines[1:]]


def judge(orig, va, value):
    """(how many bytes the target's records confirm, whether they contradict any)"""
    known, wrong = bytearray(len(value)), False
    for lo, hi in orig.zeros:
        for a in range(max(lo, va), min(hi, va + len(value))):
            known[a - va] = 1
            wrong |= value[a - va] != 0
    for i in range(len(value)):
        for n, tag in (8, "8"), (4, "4"):
            h = orig.consts.get((va + i, tag))
            if h and i + n <= len(value):
                same = h == reloccheck.digest8(bytes(value[i:i + n]))
                wrong |= not same
                if same:
                    known[i:i + n] = b"\1" * n
    return sum(known), wrong


def told_strings():
    """The (address, kind) of what strings.tsv has: this run is here to write it."""
    return {(int(r["addr"], 16), r["kind"]) for r in rows(STRINGS)} if STRINGS.exists() else set()


class Judged(later.Recorded):
    """Recorded, asking GOG's exe and the demo for what the target's records don't have."""

    def __init__(self, man, version, theirs, demo):
        super().__init__(man, version)
        self.gog, self.demo, self.found, self.untold = theirs, demo, {}, set()
        self.strings, self.slots_found = {}, {}
        for a, _ in later.lines(SLOTS):
            self.slots.pop(int(a, 16), None)
        known = manifest.read_consts(version)
        self.consts = {key: h for key, h in self.consts.items() if key in known or key not in told_strings()}
        for key in self.later:  # what this run is here to write
            self.vars.pop(key)

    def original(self, va, size, ours, slots):
        got = super().original(va, size, ours, slots)
        if got is not None or (va, size) in self.vars:
            return got
        theirs = self.gog.read(va, size, slots)
        mine = self.mine(ours, va, slots)
        value, told = theirs, "gog"
        if theirs is None or mine(theirs) is False:
            newer, shader = self.from_demo(va, size, slots), self.gog.shader(va)
            if newer is not None and mine(newer):
                value, told = newer, "demo"
            elif shader and (there := shader_debug.moved(shader)) and len(there) == size:
                value, theirs, told = there, shader, "path"
        if value is None:
            self.untold.add(va)
            return None
        known, wrong = judge(self, va, value)
        if wrong:
            return None
        pointers = {off: struct.unpack_from("<I", value, off)[0] for off in slots}
        told = "steam" if known == size else "partly" if known and told != "path" else told
        self.found[va, size] = (value, pointers, told, theirs if theirs is not None and theirs != value else None)
        return bytearray(value)

    def holds(self, va, want, tag):
        why = super().holds(va, want, tag)
        if why and tag in "sw" and (va, tag) not in self.consts and self.gog.has(va, want):
            self.strings[va, tag] = reloccheck.digest8(want)
            return None
        return why

    def pointer_at(self, va):
        got = super().pointer_at(va)
        if got is None and (there := self.gog.read(va, 4, (0,))):
            to, = struct.unpack("<I", there)
            if self.in_code(to):
                got = self.slots_found[va] = to
        return got

    @staticmethod
    def mine(ours, va, slots):
        """Tells whether a value is src/'s, its addresses aside: Checker compares those."""
        def plain(value):
            value = bytearray(value)
            for off in slots:
                value[off:off + 4] = bytes(4)
            return value
        return lambda value: plain(value) == plain(ours)

    def from_demo(self, va, size, slots):
        value = self.demo.read(va, size)
        for off in slots if value is not None else ():  # the target's address of what the demo's points at
            to, = struct.unpack_from("<I", value, off)
            if to and (to := self.demo.target.get(to)) is None:
                return None
            struct.pack_into("<I", value, off, to)
        return value


def main():
    match.set_version("steam")  # else it goes by the exe there is
    man = manifest.load("steam")
    orig = Judged(man, "steam", Gog(), Demo())
    srcs = [p for p in sorted(match.SRC.rglob("*")) if p.suffix in (".c", ".cpp")]
    match.compile_all(srcs)
    tus = [reloccheck.TU(src, match.compile_tu(src)) for src in srcs]
    reloccheck.demangle_all(tus)
    checker = reloccheck.Checker(tus, orig)
    # every reference in a function: for what no annotation in the defining file says the address of
    for tu in tus:
        for addr, name in match.annotations(tu.src):
            checker.check(tu, addr, name, False)
    names, bad = {}, []
    for tu in tus:
        for sym in tu.obj.symbols:
            if (sym.section_idx <= 0 or sym.type == 32 or sym.name.startswith(reloccheck.COMPILER)
                    or tu.secs[sym.section_idx - 1].name not in (".data", ".rdata", ".bss")):
                continue
            where = checker.candidates(tu, sym) or set(checker.sites.get((None, sym.name), ()))
            if len(where) != 1 or sym not in tu.types:
                continue
            va, = where
            if va < orig.rdata[0]:
                continue
            wrong = checker.value(tu, sym, va)[0]
            if va not in orig.untold:
                bad += wrong
            names[va, tu.types[sym][0]] = tu.dem.get(sym.name, sym.name)
    for why in bad:
        print(why)
    text = "addr\tsize\thash\tpointers\tevidence\tname\tgog\n"
    for (va, size), (value, pointers, evidence, theirs) in sorted(orig.found.items()):
        points = ",".join(f"{o:x}:{t:x}" for o, t in sorted(pointers.items()))
        name = reloccheck.data_key(names.get((va, size), ""), "")
        other = manifest.digest(theirs) if theirs else ""
        if theirs and len(theirs) != size:
            other = f"{len(theirs):x}:{other}"
        text += f"{va:08x}\t{size:x}\t{manifest.digest(bytes(value))}\t{points}\t{evidence}\t{name}\t{other}\n"
    count = Counter(e for _, _, e, _ in orig.found.values())
    for va in sorted(orig.untold):
        print(f"{va:08x}: neither the target's records nor GOG's exe nor the demo tell its value")
    print(f"{len(orig.found):,} values the target's records don't have: "
          + ", ".join(f"{count[k]:,} {k}" for k in ("steam", "partly", "gog", "demo", "path")) + f"; {len(bad)} wrong")
    strings = "addr\tkind\thash\n" + "".join(f"{va:08x}\t{tag}\t{h}\n" for (va, tag), h in sorted(orig.strings.items()))
    for *_, why in checker.vtables():  # asks for the slots
        bad.append(why)
        print(why)
    slots = "addr\tpoints at\n" + "".join(f"{va:08x}\t{to:08x}\n" for va, to in sorted(orig.slots_found.items()))
    for path, new in (OUT, text), (STRINGS, strings), (SLOTS, slots):
        if "--check" not in sys.argv:
            path.write_text(new)
        elif not path.exists() or path.read_text() != new:
            sys.exit(f"{path.relative_to(ROOT)} is out of date")
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
