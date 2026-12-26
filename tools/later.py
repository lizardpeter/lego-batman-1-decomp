"""What the original has at the variables src/ defined since the last run with Steam's exe.

tools/symbols/recorded.tsv, which only such a run (`make refresh`) can extend, doesn't have them. tools/variables.py takes
them from GOG's exe and the demo instead (docs/demo.md) and writes the three tables read here; tools/manifest.py and
tools/match.py compare src/ with those too.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/decomp-tools")]
import match  # noqa: E402,F401  (puts the shared tools on the path)
from annotated import hashes, verifying  # noqa: E402

VALUES = ROOT / "analysis/LEGOBatman/values.tsv"
STRINGS = VALUES.with_name("strings.tsv")  # the strings they point at that consts.tsv doesn't have
SLOTS = VALUES.with_name("slots.tsv")      # vtable slots src/ declares and recorded.tsv lacks


def lines(path):
    return [line.split("\t") for line in path.read_text().splitlines()[1:]] if path.exists() else []


class Recorded(hashes.Recorded):
    unread = "don't match what is recorded (a new or resized variable needs tools/variables.py, or `make refresh`)"

    def __init__(self, man, version):
        super().__init__(man, version)
        self.partial = False
        self.later = set()
        for a, size, h, pointers, *_, theirs in lines(VALUES):
            if version == "gog" and ":" in theirs:
                size, theirs = theirs.split(":")
            key = int(a, 16), int(size, 16)
            if key not in self.vars:
                self.later.add(key)
                self.vars[key] = version == "gog" and theirs or h, hashes.parse_pairs(pointers)
        for a, tag, h in lines(STRINGS):
            self.consts.setdefault((int(a, 16), tag), h)
        for a, to in lines(SLOTS):
            self.slots.setdefault(int(a, 16), int(to, 16))


verifying.Recorded = Recorded
