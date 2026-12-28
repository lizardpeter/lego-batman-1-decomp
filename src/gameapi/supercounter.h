#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

typedef struct SUPERCOUNTER_PICKUP {
  u8 pad0[0x14];
  char name[8];   // 0x14
  char gizmo[16]; // 0x1c
  i16 level;      // 0x2c
  i16 character;  // 0x2e
  u8 at_object;   // 0x30
  i8 area;        // 0x31
  u8 pad32[2];
} SUPERCOUNTER_PICKUP;

typedef struct SUPERCOUNTER {
  SUPERCOUNTER_PICKUP pickups[25]; // 0x0
  u16 count;                       // 0x514
  u16 collected;                   // 0x516
  u8 field_518;                    // 0x518
  u8 field_519;                    // 0x519
  u8 field_51a;                    // 0x51a
  union {
    u8 pad51b;          // 0x51b
    u8 processed_flags; // 0x51b
  };
} SUPERCOUNTER;
