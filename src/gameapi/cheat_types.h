#pragma once

#include "../nu2api/nucore/common.h"

typedef struct CHEAT_s {
  char *name;             // 0x00
  i16 *text;              // 0x04, the id of its name on screen
  unsigned __int64 flags; // 0x08
} CHEAT_s;

typedef struct CHEATENTRY_s {
  CHEAT_s *cheat; // 0x0
  union {
    i32 cost;  // 0x4
    u32 price; // 0x4
  };
  char code[7];      // 0x8
  i8 b0f;            // 0xf
  char *pickup_name; // 0x10
  i16 *f_14;         // 0x14
  u8 enabled;        // 0x18
  i8 b19;            // 0x19
  u8 pad_1a[0x1c - 0x1a];
} CHEATENTRY_s;
