# The exe built from source

```sh
make vc8                            # once
python3 tools/fetch_originals.py    # the resources come from the original exe
python3 tools/link.py               # build/LEGOBatman.exe; with LB1_GOG=1 build/gog/LEGOBatman.exe
```

`tools/link.py` compiles `src/` and links it with VC8's linker, the original's libraries and an import library made
from `tools/binkw32.def`. Nothing is forced: an undefined symbol or one defined twice fails the link. One thing in the
exe isn't from `src/`: the resources (icons, version, manifest, the Games Explorer's data), which are copied out of the
original.

The exe needs the game's data and `binkw32.dll` next to it. `-Windowed` runs it in a window.

It isn't byte-identical as a whole: the original was linked incrementally (every call to another file goes through a
jump at `0x00401xxx`), and the order of variables is the linker's.

## Files that share statics are one file

TT's units include many source files each. Two files here are one unit when a function of one calls a file static of
the other. The joined files keep the unit's name where a Mac symbol or saga-pc gives it (`nu3d_includes.cpp`,
`nu3d_pc_includes.cpp`, `numath_includes.cpp`, `gameliball.cpp`, `gamemenuall.cpp`, `edlevelall.cpp`).

A static or inline function of a header is emitted in every unit that names it, even when each use is inlined. So a
copy that the original has and ours lacks means that some function of that unit uses it, and that `src/` has it
written out by hand there.

## What matching bytes don't show

The bytes of the code match with these mistakes in the data, and the game then crashes or misbehaves. Each was found
by running it:

- **A table without its end entry**, or shorter than the loop that reads it. Compare the table's size with the distance
  to the next variable in the original.
- **A variable that is too small**: written through a pointer to a bigger struct, or by an index past its end.
- **Neighbours that the code takes for one object** (`&a` read as `a` and `b`). They have to be one struct: the linker
  puts separate variables where it likes.
- **An address of the original written as a number**, in code or in a table.
- **One variable under two names or two linkages** (`_X` and `?X@@3HA` in the map): the linker makes two of it.
- **A missing constructor call or starting value.** `tools/variables.py` compares the values.

To compare a running build with the original, dump both processes' `.data` at the same point of the game and compare
variable by variable, by the map.

`NewLData` set to an entry of `LDataList` makes the running game go to that level, in both builds. With `g_unk00ab39d0.f_c`
not -1 (a level is being loaded in the background), `g_unk00ab39e0` has to be 1 too.

## What has been tested, and what is left

Tested with the exe built from `src/` against GOG's data: the start, the menus, a new game, cutscenes, fights and
breakable objects in the first level, all rooms of the Batcave, and going into every level that is played (set by
`NewLData`, so not the way a player gets there). Two crashes turned up, both from getting there that way: B0001, which
the original has too, and B0002.

Left:

- finish a level the normal way, with its results screen
- save, quit and load
- two players, the shop, the customiser, the arcade
- sound (the machine used for the tests has none)
- the four functions in `records/unmatched.tsv`: they do the same as the original with other instructions
