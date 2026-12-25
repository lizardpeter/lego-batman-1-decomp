# Roadmap

`STATUS.md` has the current numbers for each step.

1. **An exe built from source.** The functions are done, the program is not: nothing defines most of the global
   variables, and many functions are declared differently from file to file. In order:
   1. Unify the declarations of functions `src/` already defines. Needs no exe, and the byte check catches mistakes.
   2. Give every function one name everywhere, so callers link to the definition.
   3. Define the globals with their original values. Most start as zero. For the others the demo has 94% of
      the values (`docs/demo.md`); the target's exe is needed for the rest and to confirm them.
   4. Link with the original's libraries, resources and import list, then compare section by section and run it.
2. **The last stubs.** They are close and long studied (`brain/fn/`). None blocks step 1: a stub does what the
   original does as far as anyone knows, but only a match proves it.
3. **Names and types.** Functions, globals, structure fields and file names that are still addresses. The Mac build's
   symbols, the demo's debug menu and `ref/saga` are the sources.
4. **The enhanced build,** in `enhanced/`, overriding `src/` function by function, from `records/bugs.tsv` and what we
   want from it. It needs step 1, and does not have to compile with VC8.
