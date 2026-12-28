#pragma once

#include "../batman/batman_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

struct PIPlug {
  char pad0[0x10];
  nuvec_s pos; // 0x10
  char pad1c[0x22 - 0x1c];
  u16 plug_flags; // 0x22
  char pad24[0x2c - 0x24];
  i16 plugged; // 0x2c
  char pad2e[0x40 - 0x2e];
  f32 radius; // 0x40
  char pad44[0x8b - 0x44];
  u8 b8b; // 0x8b
};
