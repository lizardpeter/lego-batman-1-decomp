#pragma once

#include "../nu2api/nucore/common.h"

struct DrawBeamP8;

struct DrawBeamP8;
struct DrawBeamP8;
struct DebrisEntry004aee90;
struct DrawBeamP8;
struct DrawBeamP8;
struct Unk005014a0Effect;
struct Unk4b5f50Mid {
  char pad0[8]; // 0x0
  union {
    DrawBeamP8 *inner; // 0x8
    DrawBeamP8 *entries; // 0x8
    DrawBeamP8 *eff; // 0x8
    DebrisEntry004aee90 *entries_8; // 0x8
    DrawBeamP8 *p8; // 0x8
    DrawBeamP8 *effects; // 0x8
    Unk005014a0Effect *entries_8_; // 0x8
    i32 *effects_8; // 0x8
  };
};
