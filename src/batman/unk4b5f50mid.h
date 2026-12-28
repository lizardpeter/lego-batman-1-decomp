#pragma once

#include "../nu2api/nucore/common.h"

struct Unk4b5f50Inner;

struct Unk4d1100Debris;
struct Eff00431190;
struct DebrisEntry004aee90;
struct DrawBeamP8;
struct TdEffects;
struct Unk005014a0Effect;
struct Unk4b5f50Mid {
  char pad0[8]; // 0x0
  union {
    Unk4b5f50Inner *inner; // 0x8
    Unk4d1100Debris *entries; // 0x8
    Eff00431190 *eff; // 0x8
    DebrisEntry004aee90 *entries_8; // 0x8
    DrawBeamP8 *p8; // 0x8
    TdEffects *effects; // 0x8
    Unk005014a0Effect *entries_8_; // 0x8
    i32 *effects_8; // 0x8
  };
};
