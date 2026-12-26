# Roadmap

`STATUS.md` has the current numbers for each step.

1. **An exe built from source.** The functions are done, the program is not: nothing defines most of the global
   variables, and many types and declarations are still copied from file to file. In order:
   1. One declaration per function, in the defining file's `_api.h` (`AGENTS.md`, Declarations). Two functions
      (`GizForce_PlayForwards` and `GizForce_PlayBackwards`) have two declarations, until `gizactions_unk.cpp` is split. Left: about 3,300 local ones that repeat what the header says or should say, methods called
      through a partial copy of their class, file statics with callers in another file (they need the joined units of
      step 2), and functions that get inlined until their file is split.
   2. One definition per struct, in a shared header, in place of the partial copies.
      Then join the files that the original compiled as one. TT's units include many files each (saga-pc has the
      names: `nu3d_includes.cpp`, `nu3d_pc_includes.cpp`, `gameliball.cpp`, ...), which is why each library has one copy
      of the empty log functions, and why some file statics have callers in another of our files.
      Joining also removes `VSA_IN_UNIT` (`virtualstackallocator.h`) and the second `StringBuffer::SetLength`
      (`unk_0069c7f0.cpp`): those files saw a definition that is now in another file.
      `VuVec` is still open. It has 14 partial copies, and no one spelling of `+` and `-` matches both
      `players_unk.cpp` (the inline helpers) and `worldmap_unk.cpp` (member by member).
   3. Define the globals with their original values, as `docs/demo.md` says. About 3,000 are defined; about 2,950 are left:
      runs no file is known to own (long tables of ids that many files share), arrays whose entries some files name one
      by one, pointers and structs (their values are names of other things), and constants. GOG's exe has the values.
      Text ids (`tCHEAT_...`) have their original names once a table that pairs them with a string is defined.
   4. Link with the original's libraries, resources and import list, then compare section by section and run it.
      `docs/exe-inventory.md` is upstream's list of what that takes, by section, and `make steam-crt` gets the C runtime
      that Steam's exe has. Until then `make hybrid` runs the game on our code inside a copy of the original exe, which
      tests `src/` but is not the build this step is about.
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
