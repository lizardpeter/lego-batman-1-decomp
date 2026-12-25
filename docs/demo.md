# The demo as a source of values

The public October 2008 demo is the same code from a nearby branch, built with the same compiler (`docs/recon.md`), and
anyone may have it. `tools/demo_map.py` finds our functions in it and, through them, the target's variables.

| | found | of |
|---|---:|---:|
| compiled functions whose bytes are in the demo | 16,110 | 17,399 |
| variables a link lacks that start with a value (`.data`, `.rdata`) | 2,460 | 2,617 |
| variables a link lacks that start as zero (`.bss`) | 3,155 | 3,360 |

The functions are counted per object, so one that several files compile counts each time. `functions.tsv` and
`variables.tsv` in `analysis/LEGOBatmanDemo/` have each one.

What it can't tell: that a value is the same in the target. Tables of levels, characters and menus are where a demo
would differ. A value taken from here stays unconfirmed until it is compared with the target's exe.

## Getting it

Download `LEGOBatmanDemoSetup.exe` (the link and hash are in `target.toml`) and install it, or unpack it, and put
`LEGOBatmanDemo.exe` in `orig/`. The setup is an InstallShield 12 one: an encoded MSI after the last section, which
`msiextract` opens once decoded. The demo's data is `GAME.DAT`, `HERO2.DAT` and `VILLAIN3.DAT`.
