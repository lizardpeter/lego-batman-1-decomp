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

## Taking values from it

`src/` defines a variable once four things are settled:

1. **Its owner.** The linker lays out each unit's variables together, in the order of the units' code. A variable belongs
   to the file whose variables lie on both sides of it, or, between the variables of two files that follow each other, to
   the one that uses it. That a file is the only user, or the only user between two units,
   is not enough: the ids at `009618a4` look like `unk_005e23d0.cpp`'s by that rule, and defining one there changes
   `ClimbObj_SelectAnim`.
2. **One type.** Every user declares it the same way. The type with the most behind it wins: a struct that has its
   original name over a partial view, a view over `void *` or `int`. The other files cast where they use it, and those
   casts go when their partial copies of the struct do. A form that reaches over a neighbour (`Player[8]`, whose entries
   some files name one by one) isn't settled this way: the neighbours are parts of it.
3. **Its size.** It doesn't reach into the next variable. A struct or array that ends 16 bytes or more before the next one
   may be a partial view, and waits.
4. **Its value.** Everything from `009a9950` to the end of `.data` starts as zero, as `tools/symbols/recorded.tsv` shows of
   the target itself. For the others the demo has the value, unless something in that file contradicts it.
   `LedgeTypes` (`00961398`) and the table at `0099af10` are two the demo has more in than the target.

`tools/variables.py` compares each value with the target's records and the demo, and writes
`analysis/LEGOBatman/values.tsv` with the evidence for it. `tools/manifest.py verify` holds `src/` to that table, so CI
needs no demo. Run it after giving a variable a value. The records cover little of `.data`: nearly all of these values
are the demo's alone. A run with the target's exe (`make refresh`) settles them.

## Getting it

Download `LEGOBatmanDemoSetup.exe` (the link and hash are in `target.toml`) and install it, or unpack it, and put
`LEGOBatmanDemo.exe` in `orig/`. The setup is an InstallShield 12 one: an encoded MSI after the last section, which
`msiextract` opens once decoded. The demo's data is `GAME.DAT`, `HERO2.DAT` and `VILLAIN3.DAT`.

## Running it without Windows

The demo runs under Wine 9.0 on a virtual display with no GPU, through the title menu and into its villain level. That
is also how a build of ours can be tested. What it takes:

- a 32-bit prefix and Mesa's 32-bit drivers (`wine32:i386`, `libgl1-mesa-dri:i386`);
- Microsoft's `d3dx9_36.dll` in the prefix's `system32`, with `WINEDLLOVERRIDES=d3dx9_36=n`: Wine's own can't compile
  the game's shaders, and the scene comes out black with pieces missing. It is in the June 2010 DirectX redistributable
  (`Nov2007_d3dx9_36_x86.cab`). The Steam target uses `d3dx9_35.dll` (`Aug2007_d3dx9_35_x86.cab`);
- a Wine virtual desktop, as Xvfb has no mode to switch to and creating the device fails with `0x8876086c`:
  `wine explorer /desktop=lb,1024x768 LEGOBatmanDemo.exe`;
- a small environment (`env -i` with `HOME`, `PATH`, `DISPLAY` and Wine's own variables), if Wine stops with
  `free(): invalid pointer` or a segmentation fault on any program.
