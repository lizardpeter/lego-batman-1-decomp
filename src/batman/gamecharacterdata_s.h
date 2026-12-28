#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
  union {
    u8 pad0[0x13c]; // 0x0
    struct {
      u8 pad_0[0xc - 0x0];
      char *names; // 0xc
      i32 name_count; // 0x10
    };
  };
  u32 flags13c; // 0x13c
  u8 pad_140[0x148 - 0x140];
  u32 flags148; // 0x148
  u32 flags14c; // 0x14c
  u8 pad_150[0x1b6 - 0x150];
  u16 sfx; // 0x1b6
  u8 pad_1b8[0x1c8 - 0x1b8];
  i16 s1c8; // 0x1c8
  u8 pad_1ca[0x22b - 0x1ca];
  union {
    i8 weapon22b; // 0x22b
    u8 b22b; // 0x22b
  };
  u8 pad_22c[0x240 - 0x22c];
} GCDATA;
