#pragma once

#include "../nu2api/nucore/common.h"

// Only the fields the conditions read are evidenced.
struct GAMESAVE_s {
  u8 pad0[0xb];     // 0x0
  u8 music_enabled; // 0xb
  u8 pad_c[0x10 - 0xc];
  u8 b10; // 0x10
  u8 pad_11[0x77d0 - 0x11];
  struct {
    u8 pad0[0xb];
    u8 area_complete; // 0x0b
  } area_save[1];     // 0x77d0, 12 bytes each
};
