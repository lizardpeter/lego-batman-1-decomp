#!/usr/bin/env python3
"""Where the starting value of each variable src/ defines comes from. Needs orig/LEGOBatmanDemo.exe, not the target's.

    python3 tools/variables.py           writes analysis/LEGOBatman/values.tsv
    python3 tools/variables.py --check   exits 1 if a value is wrong or the table is out of date

tools/symbols/recorded.tsv, which only a run with the target's exe can extend, has the values of the variables that src/
defined at the last one. For a value defined since, the demo says what it is (docs/demo.md), and this table keeps its
hash, so that tools/manifest.py verify can compare src/ with it where there is no demo. Evidence:

    steam   every byte is in a range recorded as zero, or in a constant recorded by its hash
    partly  some bytes are, the others are the demo's
    demo    the demo's alone: unconfirmed until it is compared with the target's exe

A value that a recorded range or hash contradicts is refused, whatever the demo has.
"""
import struct, sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import manifest  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
from demo_map import EXE, SHA1, Exe  # noqa: E402
from fetch_originals import digest as file_digest  # noqa: E402

OUT = manifest.VALUES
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


class Judged(manifest.Recorded):
    """Recorded, asking the demo for what the target's records don't have."""

    def __init__(self, man, version, demo):
        super().__init__(man, version)
        self.demo, self.found, self.untold = demo, {}, set()
        for key in self.later:  # what this run is here to write
            self.vars.pop(key)

    def original(self, va, size, ours, slots):
        got = super().original(va, size, ours, slots)
        if got is not None or (va, size) in self.vars:
            return got
        value = self.demo.read(va, size)
        if value is None:
            self.untold.add(va)
            return None
        pointers = {}
        for off in slots:  # the target's address of what the demo's points at
            to, = struct.unpack_from("<I", value, off)
            if to and (to := self.demo.target.get(to)) is None:
                self.untold.add(va)
                return None
            struct.pack_into("<I", value, off, to)
            pointers[off] = to
        known, wrong = judge(self, va, value)
        if wrong:
            return None
        self.found[va, size] = (value, pointers, "steam" if known == size else "partly" if known else "demo")
        return value


def main():
    man = manifest.load("steam")
    orig = Judged(man, "steam", Demo())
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
    text = "addr\tsize\thash\tpointers\tevidence\tname\n"
    for (va, size), (value, pointers, evidence) in sorted(orig.found.items()):
        points = ",".join(f"{o:x}:{t:x}" for o, t in sorted(pointers.items()))
        name = reloccheck.data_key(names.get((va, size), ""), "")
        text += f"{va:08x}\t{size:x}\t{manifest.digest(bytes(value))}\t{points}\t{evidence}\t{name}\n"
    count = Counter(e for *_, e in orig.found.values())
    for va in sorted(orig.untold):
        print(f"{va:08x}: neither the target's records nor the demo tell its value")
    print(f"{len(orig.found):,} values the target's records don't have: "
          + ", ".join(f"{count[k]:,} {k}" for k in ("steam", "partly", "demo")) + f"; {len(bad)} wrong")
    if "--check" in sys.argv:
        sys.exit(bool(bad) or (not OUT.exists() or OUT.read_text() != text) and f"{OUT.relative_to(ROOT)} is out of date")
    OUT.write_text(text)
    return bool(bad)


if __name__ == "__main__":
    sys.exit(main())
