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
3. **The enhanced build,** in `enhanced/`: C++, overriding `src/` function by function, from `records/bugs.tsv` and
   what we want from it. It needs step 1, and does not have to compile with VC8. The faithful build stays what the
   original is: 32-bit x86 and Direct3D 9. The enhanced one is to be 64-bit with a current native renderer, no
   translation layer. What stands in the way of 64-bit, and is best fixed in `src/` while the bytes can still check it:
   pointers kept in `i32` and `u32`, fields read by raw offset instead of through a struct, and data files that are
   loaded as structs with pointers in them.
4. **The enhanced Rust version,** in `enhanced-rust/`: a version of its own, written from the C++. `enhanced/` is only
   ever the C++ one.
