#pragma once

#include "../nu2api/nucore/common.h"

struct MoveCharData {
  union {
    i32 anims[1];    // 0x0, indexed by animation
    char pad0[0x14]; // 0x0
    struct {
      u8 pad_0[0xc - 0x0];
      void *p0c; // 0xc
    };
    struct {
      u8 pad_0_[0xc - 0x0];
      char *p0c_c; // 0xc
    };
  };
  i32 i14; // 0x14
  union {
    char pad18[0xac - 0x18]; // 0x18
    struct {
      u8 pad_18[0x68 - 0x18];
      i32 f68; // 0x68
      i32 f6c; // 0x6c
      i32 f70; // 0x70
    };
  };
  i32 i0ac; // 0xac
  u8 pad_b0[0x104 - 0xb0];
  i32 i104; // 0x104
  i32 f108; // 0x108
  i32 f10c; // 0x10c
  i32 f110; // 0x110
  u8 pad_114[0x138 - 0x114];
  i32 f138; // 0x138
  u8 pad_13c[0x14c - 0x13c];
  i32 i14c; // 0x14c
  i32 i150; // 0x150
  u8 pad_154[0x164 - 0x154];
  i32 i164; // 0x164
  u8 pad_168[0x1ac - 0x168];
  i32 i1ac; // 0x1ac
  u8 pad_1b0[0x2d8 - 0x1b0];
  i32 i2d8; // 0x2d8
  u8 pad_2dc[0x2e4 - 0x2dc];
  i32 i2e4; // 0x2e4
  u8 pad_2e8[0x550 - 0x2e8];
  i32 f550; // 0x550
};
