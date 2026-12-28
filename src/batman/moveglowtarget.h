#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct MoveGlowTarget {
  char pad0[0x30];
  nuvec_s position; // 0x30 (y at 0x34)
  char pad3c[0x60 - 0x3c];
  f32 position_y; // 0x60
  char pad64[0x80 - 0x64];
  f32 collision_x; // 0x80
  char pad84[0x88 - 0x84];
  f32 collision_z; // 0x88
  char pad8c[0xa8 - 0x8c];
  f32 origin_scale; // 0xa8
  char padac[0x1dc - 0xac];
  f32 bounds_radius;      // 0x1dc
  f32 bounds_half_height; // 0x1e0
  char pad1e4[0x1524 - 0x1e4];
  f32 character_bottom; // 0x1524
  f32 character_top;    // 0x1528
};
