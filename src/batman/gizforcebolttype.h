#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"

struct GizForceBoltType {
  u8 pad0[0x58];
  unsigned __int64 flags; // 0x58
  u8 pad60[4];
  f32 near_dist2; // 0x64
  f32 mid_dist2;  // 0x68
  u16 near_angle; // 0x6c
  u16 mid_angle;  // 0x6e
  u16 far_angle;  // 0x70
};
