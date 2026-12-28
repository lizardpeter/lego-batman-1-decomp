#pragma once

#include "../nu2api/nucore/common.h"

struct Unk47ea60Name;

struct IconDrawName {
  char pad0[0x10]; // 0x0
  Unk47ea60Name *name; // 0x10
  union {
    u8 f14; // 0x14
    u32 mask; // 0x14
  };
  u8 type; // 0x18
  u8 pad_19[0x4c - 0x19];
  u8 b4c; // 0x4c
  u8 pad_4d[0x50 - 0x4d];
};
