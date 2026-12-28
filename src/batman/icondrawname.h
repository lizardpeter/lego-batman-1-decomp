#pragma once

#include "../nu2api/nucore/common.h"

struct Unk47ea60Name;

struct IconDrawName {
  union {
    char pad0[0x10]; // 0x0
    struct {
      u8 pad_0[0x8 - 0x0];
      char *name_8; // 0x8
    };
  };
  Unk47ea60Name *name; // 0x10
  union {
    u8 f14;   // 0x14
    u32 mask; // 0x14
  };
  u8 type; // 0x18
  u8 pad_19[0x1a - 0x19];
  i16 model_id; // 0x1a
  u32 v1c;      // 0x1c
  u32 v20;      // 0x20
  u32 v24;      // 0x24
  u32 v28;      // 0x28
  u32 v2c;      // 0x2c
  u8 pad_30[0x48 - 0x30];
  i16 w48; // 0x48
  i16 w4a; // 0x4a
  u8 b4c;  // 0x4c
  u8 pad_4d[0x50 - 0x4d];
};
