#!/usr/bin/env python3
"""Put a build's exe where the tools look for it, from R2, and verify its hash (target.toml).

    python3 tools/fetch_originals.py [build-id]     default: LEGOBatman
"""
import hashlib, os, sys, tomllib, urllib.error, urllib.parse, urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def digest(path, spec):
    algorithm = "sha256" if "sha256" in spec else "sha1"
    with open(path, "rb") as f:
        return hashlib.file_digest(f, algorithm).hexdigest() == spec[algorithm]


def main():
    cfg = tomllib.loads((ROOT / "target.toml").read_text())
    name = sys.argv[1] if len(sys.argv) > 1 else "LEGOBatman"
    build = next((b for b in cfg["build"] if b["id"] == name), None)
    if not build:
        sys.exit(f"no build {name} in target.toml")
    spec = build["exe"]
    out = ROOT / spec["path"]
    if out.exists():
        sys.exit(0 if digest(out, spec) else f"{out} is not the build target.toml names: move it away")
    if "key" not in spec:
        sys.exit(f"{name} is not in R2; put it at {spec['path']} yourself")
    out.parent.mkdir(parents=True, exist_ok=True)
    part = out.with_name(out.name + ".part")
    # the bucket refuses urllib's own user agent
    request = urllib.request.Request(cfg["r2_public"] + urllib.parse.quote(spec["key"]), headers={"User-Agent": "curl/8"})
    try:
        with urllib.request.urlopen(request) as r, open(part, "wb") as f:
            while chunk := r.read(1 << 20):
                f.write(chunk)
    except urllib.error.HTTPError as e:
        sys.exit(f"{spec['key']}: HTTP {e.code} (not uploaded?)")
    if not digest(part, spec):
        part.unlink()
        sys.exit(f"hash mismatch for {spec['key']}")
    os.replace(part, out)
    print(f"{out} ok")


if __name__ == "__main__":
    main()
