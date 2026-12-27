# Roadmap

`STATUS.md` has the current numbers for each step.

1. **An exe built from source** (`docs/linking.md`). It links from `src/` alone and runs. What is left of this step:
   1. One declaration per function, in the defining file's `_api.h` (`AGENTS.md`, Declarations), in place of the local
      ones that repeat it.
   2. One definition per struct, in a shared header, in place of the partial copies.
      `VuVec` is still open. It has 14 partial copies, and no one spelling of `+` and `-` matches both
      `players_unk.cpp` (the inline helpers) and `worldmap_unk.cpp` (member by member).
   3. Play the whole game with it, next to the original.
2. **Names and types.** Functions, globals, structure fields and file names that are still addresses. The Mac build's
   symbols, the demo's debug menu and `ref/saga` are the sources.
3. **The enhanced build,** in `enhanced/`: C++, overriding `src/` function by function. It is kept basic: 64-bit, a
   current compiler, and the original's bugs fixed (`records/bugs.tsv`). It keeps Direct3D 9, which exists in 64-bit
   too, so that the new renderer is written once, in step 4. It needs step 1, and does not have to compile with VC8.
   `src/` never becomes 64-bit: the faithful build stays what the original is, 32-bit x86 and Direct3D 9. What
   `src/` can do for this step without a changed byte is names and types: a structure in place of fields read by raw
   offset, and a pointer type in place of `i32` and `u32`. Data files that are loaded as structs with pointers in them
   need a loader of their own in `enhanced/`.
4. **The enhanced Rust version,** in `enhanced-rust/`: ported system by system from the working `enhanced/`, which it
   is compared with. The real work goes here: the native renderer (no translation layer), high frame rates, new
   features. `enhanced/` is only ever the C++ one.
