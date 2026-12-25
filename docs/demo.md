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
