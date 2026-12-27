#pragma once
#include "../nu2api/nucore/common.h"

// What a terrain surface or layer does to who stands on it.
struct TERRSURFACE_s { // size 0x1c
  char name[16];       // 0x00
  f32 movement_scale;  // 0x10
  u32 flags;           // 0x14
  i16 unk18;           // 0x18
};
// GLOBAL: LEGOBATMAN 0x009623b8
extern TERRSURFACE_s TerSurface[32];
// GLOBAL: LEGOBATMAN 0x00962738
extern TERRSURFACE_s TerLayer[17];
