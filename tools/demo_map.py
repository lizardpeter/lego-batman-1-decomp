#!/usr/bin/env python3
"""Find our functions and the target's variables in the 2008 demo. Needs orig/LEGOBatmanDemo.exe and build/.

    python3 tools/manifest.py verify -s     compiles src/ into build/
    python3 tools/demo_map.py               writes analysis/LEGOBatmanDemo/{functions,variables}.tsv

A function is found where the demo has the same bytes, the operands the linker fills in aside. One found in a single
place shows where the demo keeps everything it refers to; that then decides between the places of functions that are
in several. A variable's demo address is what its users agree on: `votes` of them, against `against` that say
otherwise. The demo is another build of the game: an address says where the variable is, not that its value is the
target's.
"""
import struct, sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match  # noqa: E402,F401  (puts the shared tools on the path)
from vc8 import coff  # noqa: E402
from fetch_originals import digest  # noqa: E402

EXE = ROOT / "orig/LEGOBatmanDemo.exe"
OUT = ROOT / "analysis/LEGOBatmanDemo"
SHA1 = {"sha1": "0a277aaa27e8769487d70b513a44354b5396fc09"}
BASE = 0x400000
MIN_RUN = 5     # shortest run of fixed bytes worth searching for
MAX_PLACES = 200
MARGIN = 3      # an address needs this many times the votes of the next one


def u32(data, at):
    return struct.unpack_from("<I", data, at)[0]


class Exe:
    def __init__(self, data):
        pe = u32(data, 60)
        count, = struct.unpack_from("<H", data, pe + 6)
        head = pe + 24 + struct.unpack_from("<H", data, pe + 20)[0]
        self.sections = {}
        for at in range(head, head + 40 * count, 40):
            size, va, raw, ptr = struct.unpack_from("<IIII", data, at + 8)
            self.sections[data[at:at + 8].rstrip(b"\0").decode()] = (BASE + va, max(size, raw), raw)
            if data[at:at + 5] == b".text":
                self.text, self.text_base = data[ptr:ptr + raw], BASE + va

    def section(self, address):
        """(name, whether the file holds bytes for it: the rest starts as zero)"""
        for name, (start, size, raw) in self.sections.items():
            if start <= address < start + size:
                return name, address - start < raw
        return "", False


def compiled():
    """[(symbol, code, relocations, object)] of every function in build/."""
    out = []
    for path in sorted((ROOT / "build").glob("*.obj")):
        obj = coff.parse(path)
        for index, section in enumerate(obj.sections, 1):
            if section.name.startswith(".text") and section.content:
                names = [s.name for s in obj.symbols if s.section_idx == index and s.type == 0x20]
                if names:
                    out.append((names[0], bytes(section.content), section.relocations, path.name))
    return out


def places(text, code, relocations):
    """Offsets in `text` where `code` is, or None if it has too few fixed bytes to say."""
    runs, at = [], 0
    for hole in [*sorted(r.address for r in relocations), len(code)]:
        if hole > at:
            runs.append((at, code[at:hole]))
        at = max(at, hole + 4)
    start, longest = max(runs, key=lambda r: len(r[1]), default=(0, b""))
    if len(longest) < MIN_RUN:
        return None
    found, i = [], text.find(longest)
    while i >= 0:
        base = i - start
        if base >= 0 and base % 16 == 0 and all(text[base + a:base + a + len(run)] == run for a, run in runs):
            found.append(base)
            if len(found) > MAX_PLACES:
                return None
        i = text.find(longest, i + 1)
    return found


def winner(votes):
    (best, n), *rest = votes.most_common(2)
    return best if not rest or n >= MARGIN * rest[0][1] else None


def main():
    if not EXE.exists() or not digest(EXE, SHA1):
        sys.exit(f"demo_map: {EXE.relative_to(ROOT)} is missing or another build (docs/recon.md, the demo build)")
    exe, functions = Exe(EXE.read_bytes()), compiled()
    if not functions:
        sys.exit("demo_map: build/ is empty: run tools/manifest.py verify -s first")
    target = {}  # symbol -> (address in the target, section)
    for line in (ROOT / "tools/symbols/data.tsv").read_text().splitlines():
        if not line.startswith("#"):
            address, _, name, section, _ = line.split("\t")
            target[name] = (int(address, 16), section)

    def refers(i, base):
        """(what, demo address) of everything function i refers to if it is at `base`."""
        _, code, relocations, obj = functions[i]
        for r in relocations:
            there = u32(exe.text, base + r.address)
            if r.type == coff.DIR32:
                there -= u32(code, r.address)
            elif r.type == coff.REL32:
                there += exe.text_base + base + r.address + 4
            else:
                continue
            what = r.symbol.name
            if what in target:
                what = target[what][0]
            elif not what.startswith(("?", "_")):  # a label or string: means something in this object only
                what = (obj, what, i)
            yield what, there & 0xffffffff

    votes, where = defaultdict(Counter), {}

    def place(i, base):
        where[i] = base
        votes[functions[i][0]][exe.text_base + base] += MARGIN
        for what, address in refers(i, base):
            votes[what][address] += 1

    found = [places(exe.text, code, relocations) for _, code, relocations, _ in functions]
    for i, at in enumerate(found):
        if at and len(at) == 1:
            place(i, at[0])
    while True:  # a place is right when it agrees with what is known, and no other does
        known = {what: a for what, v in votes.items() if (a := winner(v)) is not None}
        new = []
        for i, at in enumerate(found):
            if i in where or not at:
                continue
            fits = []
            for base in at:
                facts = [(functions[i][0], exe.text_base + base), *refers(i, base)]
                agree = [known[what] == address for what, address in facts if what in known]
                if all(agree):
                    fits.append((base, bool(agree)))
            if len(fits) == 1 and fits[0][1]:
                new.append((i, fits[0][0]))
        if not new:
            break
        for i, base in new:
            place(i, base)

    OUT.mkdir(parents=True, exist_ok=True)
    rows = []
    for i, (name, code, _, obj) in enumerate(functions):
        kind = "placed" if i in where else "short" if found[i] is None else "several" if found[i] else "differs"
        rows.append((name, obj.removesuffix(".obj").replace("__", "/"), len(code), kind,
                     f"{exe.text_base + where[i]:08x}" if i in where else "-"))
    (OUT / "functions.tsv").write_text(
        "# placed: found at demo_addr; several: found, in more places than could be told apart; short: too few fixed\n"
        "# bytes to look for; differs: the demo's version is not the same code\n"
        "symbol\tfile\tsize\tresult\tdemo_addr\n" + "".join("\t".join(map(str, r)) + "\n" for r in sorted(rows)))
    names = {}
    for name, (address, section) in target.items():
        names.setdefault(address, (section, []))[1].append(name)
    lines, count = [], Counter()
    for address, (section, all_names) in sorted(names.items()):
        demo = winner(votes[address]) if votes.get(address) else None
        if demo is None:
            lines.append(f"{address:08x}\t{section}\t-\t-\t-\t0\t0\t{min(all_names)}\n")
            continue
        n = votes[address][demo]
        there, filled = exe.section(demo)
        lines.append(f"{address:08x}\t{section}\t{demo:08x}\t{there}\t{'value' if filled else 'zero'}\t{n}\t"
                     f"{votes[address].total() - n}\t{min(all_names)}\n")
        count[section] += 1
    (OUT / "variables.tsv").write_text(
        "addr\tsection\tdemo_addr\tdemo_section\tstarts_as\tvotes\tagainst\tsymbol\n" + "".join(lines))
    print("functions:", ", ".join(f"{n:,} {k}" for k, n in Counter(r[3] for r in rows).most_common()))
    print(f"variables: {sum(count.values()):,} of {len(names):,} found:",
          ", ".join(f"{n:,} {s}" for s, n in count.most_common()))


if __name__ == "__main__":
    main()
