#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

struct GameObject_s;

typedef struct SHARD_s {
  char name[0x10];         // 0x00
  nuvec_s position;        // 0x10
  nuvec_s draw_position;   // 0x1c
  nuvec_s screen_position; // 0x28
  i16 special;             // 0x34, index into ShardSys->list
  u16 rot36;               // 0x36
  u16 rot38;               // 0x38
  u16 rot3a;               // 0x3a
  u8 active : 1;           // 0x3c
  u8 visible : 1;          // 0x3c bit 1
  u8 spinning : 1;         // 0x3c bit 2
  u8 collected : 1;        // 0x3c bit 3
  u8 drawn : 1;            // 0x3c bit 4
  u8 touched : 1;          // 0x3c bit 5
  u8 tilt_x : 1; // 0x3c bit 6, the spin goes into rot36 instead of rot38
  u8 pad3d[0x40 - 0x3d];
  f32 f40;                 // 0x40
  GameObject_s *collector; // 0x44
  nuvec_s velocity;        // 0x48
} SHARD;
