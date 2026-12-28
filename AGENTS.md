# Working in lego-batman-1-decomp

Decompilation of LEGO Batman: The Videogame (PC). The target is the **Steam `LEGOBatman.exe`** (x86, VC8 SP1; `retail`
in `target.toml`). The code in `src/` comes from [wasdhjklxyz/lb1](https://github.com/wasdhjklxyz/lb1), merged here
with its history. It is a **byte-matching** decompilation: `src/` compiles to the original's exact bytes. The layout
follows `lizardpeter/black-ops-2-decomp` where the two methods agree; the differences are listed below.

`STATUS.md` has what is done and what is left. `docs/roadmap.md` has the order of work.

## The one rule: generated vs authored

| Kind | Where | Who writes it |
|---|---|---|
| **Generated** | `analysis/`, `STATUS.md`, `tools/symbols/*.tsv`, `*.csv`, `docs/linkmap.md` | Only the scripts in `tools/`. Never hand-edit. |
| **Authored** | `src/`, `enhanced/` (C++) and `enhanced-rust/` (Rust), once they exist, `docs/`, `brain/`, `records/`, `tools/` | People and agents. |
| **Reference** | `ref/saga`, `ref/saga-pc` | Submodules: decompilations of the same engine (LEGO Star Wars: The Complete Saga). |

| Path | Responsibility |
|---|---|
| `target.toml` | Every original build: kind, R2 key, hash |
| `src/` | The original source, faithful to the byte. `nu2api/` is TT's engine, `gameapi/` the shared game layer, `batman/` the game, `lib/` libogg and libvorbis |
| `analysis/LEGOBatman/` | `functions.tsv` (address, size, status, name, file), `link-gap.tsv` (what a link still lacks), `values.tsv` (evidence for variables' starting values) and `strings.tsv` (the strings they point at) |
| `analysis/LEGOBatmanDemo/` | Where the 2008 demo keeps our functions and the target's variables (`docs/demo.md`) |
| `records/unmatched.tsv` | The functions that don't match yet, and what differs (`brain/fn/` has what was tried) |
| `records/bugs.tsv` | Anything in the original worth fixing or improving: the enhanced build's queue |
| `brain/` | What has been learned about the compiler (`brain/vc8/`), and notes on the hard functions (`brain/fn/`) |
| `docs/linking.md` | The exe built from `src/`, and the mistakes in data that matching bytes don't show |
| `docs/matching-agents.md` | Upstream's guide to matching a function: read it before working on one |
| `tools/` | Upstream's matching tools (most are in the submodule `tools/decomp-tools`), plus `later.py`, `status.py`, `link_gap.py`, `variables.py`, `demo_map.py` and `fetch_originals.py` |

`CONTRIBUTING.md`, `docs/upstream-readme.md`, `site/` and `tools/alfred.py` are upstream's and kept so that merges stay
clean. Claims, Alfred and lb1.dev belong to upstream's repository: none of that applies here.

## Differences from the BO2 repo

- **Status lives in `src/`.** `// FUNCTION: LEGOBATMAN 0x...` is `matches`, `// STUB:` is `compiles`. There is no
  `records/functions.tsv`: `tools/status.py` derives the table from the annotations.
- **`matches` means the same bytes**, not only the same behaviour, so there is no differential harness. `src/` has to
  keep compiling with VC8 to the same bytes: a tidier spelling that changes them is wrong.
- **Addresses** are lower-case hexadecimal, eight digits: `0x004208f0` in annotations, `004208f0` in tables.

## Checking

```sh
git submodule update --init tools/decomp-tools  # once: the tools that the TT Games decompilations share
make vc8                             # once: the compilers and the DirectX SDK, hash-checked
python3 tools/manifest.py verify -s  # every function against the hashes of the original; no exe needed
python3 tools/variables.py           # before it, after giving a variable a value: needs GOG's exe and the demo (docs/demo.md)
python3 tools/link_gap.py            # after it: what a link still lacks (nothing)
python3 tools/link.py                # the exe itself (docs/linking.md); needs the original for its resources
python3 tools/status.py              # functions.tsv and STATUS.md
python3 tools/progress.py --complete # fails if a function is missing, or a stub that records/unmatched.tsv doesn't list
```

The first checks the Steam build and the GOG build (`LB1_GOG`), each against its own hashes. It also checks what each call and data reference points at, and the order of the functions in each file. One file
is built with VC8 RTM in place of SP1 (`RTM_SRCS` in `tools/match.py`, `docs/toolchain.md`).

`verify` refuses compiled code or data that nothing compares, unless `tools/unchecked.tsv` lists it (`docs/manifest.md`).
After reviewing what is new, `python3 tools/manifest.py allow` rewrites that list.

Run them all and commit what they write with any change to `src/`; CI does the same and fails on a difference. Set
`TZ=UTC`: with some other time zones wibo aborts on `SystemTimeToTzSpecificLocalTime`.

`make match`, `make refresh`, the Ghidra project and anything that shows the original's instructions need the exe:
`python3 tools/fetch_originals.py` puts it in `orig/`.

## Declarations

A function that another file uses is declared once, in `<file>_api.h` next to the file that defines it. The defining
file includes that header first, so the compiler checks that the two agree; users include it after their other headers.
Never declare another file's function locally.

What the declaration says, by what decides it:

1. **The bytes.** An argument's or result's width shows in the callers. Where one caller alone narrows a value, the
   caller has a cast.
2. **The Mac symbols** (`tools/symbols/mac-1.0.1.nm`): whether a function is C or C++, and a C++ one's parameter types.
   C linkage matters to the bytes too: VC8 takes an `extern "C"` function to never throw.
3. The definition.

A cast between two struct pointers at a call means the caller still has its own partial copy of the struct.

A class has one name everywhere and at most one definition per file, with every method that file calls. Files may still
have copies of different completeness, until each class is in a shared header (`docs/roadmap.md`, step 2). When a view
has fields that the class already has, merge by offset; where two types are read at one offset, use an anonymous union.

Two things here change code that doesn't look related, so check the whole tree after touching a header: the order of
includes, and a callee that becomes visible in its caller's file and gets inlined. The second means the original had
them in different files.

## Rules for every change

1. **Never lose a match.** Renaming, retyping and splitting files are welcome while the check still says 0 differ.
2. **No asm in `src/`.** Every function matches in C++, and has to stay so.
3. **Never fix a bug in `src/`.** Record it in `records/bugs.tsv`; it gets fixed in `enhanced/`.
4. **Say when a name is made up.** Names from the Mac symbols beat guesses (`tools/symbols/pc-names.csv`).
5. **Originals are never committed:** no exe, no game data, no toolchain.
6. **Keep merging upstream** (`docs/upstream.md`): it is still active.

The license is GPL-3.0 (`LICENSE`), upstream's. It covers everything built from this code, the enhanced build included.
