#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct MiniKitSys;

struct MiniKitWorld {
  char pad0[0x104]; // 0x0
  uptr buf;         // 0x104
  u8 pad_108[0x140 - 0x108];
  void *scn140; // 0x140
  u8 pad_144[0x2b04 - 0x144];
  u8 *f_2b04; // 0x2b04
  u8 pad_2b08[0x2b0c - 0x2b08];
  struct GIZMOSYS_s *f_2b0c; // 0x2b0c
  u8 pad_2b10[0x51c8 - 0x2b10];
  MiniKitSys *minikits; // 0x51c8
};
