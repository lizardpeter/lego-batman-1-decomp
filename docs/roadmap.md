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
   need a loader of their own in `enhanced/`. It is C++26 with the current Clang (link-time optimisation in release builds).
4. **The enhanced Rust version,** in `enhanced-rust/`: ported system by system from the working `enhanced/`, which it
   is compared with. The real work goes here: native Vulkan and Direct3D 12 renderers (each written against its own API,
   no translation layer, one source for the shaders; Vulkan first), high frame rates, new features. The current stable
   Rust, pinned in the repo. `enhanced/` is only ever the C++ one.

## What the Rust version is to have

The same as `lizardpeter/black-ops-2-decomp`'s enhanced build, whose documents say how each is done there
(`docs/vulkan-renderer.md`, `d3d12-renderer.md`, `low-latency.md`, `late-latch.md`, `hdr.md`, `enhanced-build.md`).

- **Rendering:** Vulkan and Direct3D 12, native. HDR output. Exclusive full screen (`VK_EXT_full_screen_exclusive`; the
  flip model with tearing on Direct3D 12), at the highest refresh rate the monitor lists unless another is chosen. V-sync
  off by default, tearing allowed.
- **Frame rate:** unlocked, any refresh rate. The game's logic runs apart from drawing, with the drawn state
  interpolated: the original's movement, physics and animation are written for its own frame times.
- **Latency:** at most one frame waiting (a waitable swap chain), input read as late as possible, the camera latched late.
  A low latency mode in the settings: NVIDIA Reflex, AMD Anti-Lag 2, Intel XeLL (Direct3D 12 only: it has no Vulkan
  interface) or a built-in one for every GPU; automatic by default.
- **Input:** raw mouse and keyboard input on a thread of its own, every event used, for high DPI and high polling rates.
- **Audio:** WASAPI, shared with `IAudioClient3`'s smallest period, exclusive as an option.
- **Online co-op:** two players on two computers, each with a full screen and a camera of their own, in the whole game.
  The original has co-op on one computer only, with both players in one picture. It still has the hooks of a network
  game (`netclient`, `NetPaused`, `MovePlayer_NETWORK`, `HubCopyNetworkFreePlayList`) but no code that sends or receives
  anything; `ref/saga-pc` has more of TT's network layer. It needs the game's logic apart from drawing, as the unlocked
  frame rate does. To settle: which side decides what (the host, with the other player's own movement predicted), and
  what the camera's level scripts and the pull back into one picture become when each player has a camera.
