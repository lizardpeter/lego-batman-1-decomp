#pragma once

#include "../nu2api/nucore/common.h"

struct Unk5d87d0Vec {
  i32 x;
  i32 y;
  i32 z;
};

struct Unk5f4e00Seek {
  char pad0[0x1c];
  f32 f1c;
};
struct PLAYERITEMTYPE_s {
  union {
    char pad0[0x100]; // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u32 f4; // 0x4
      u8 pad_8[0x30 - 0x8];
      u64 flags; // 0x30
      f32 f38; // 0x38
      u8 pad_3c[0x40 - 0x3c];
      f32 f40; // 0x40
      u8 pad_44[0x5e - 0x44];
      u16 mask; // 0x5e
      u8 pad_60[0xc8 - 0x60];
      i16 fc8; // 0xc8
      u8 pad_ca[0xd0 - 0xca];
      u16 fd0; // 0xd0
      u8 pad_d2[0xea - 0xd2];
      i16 sfx_shoot; // 0xea
      u8 pad_ec[0xf8 - 0xec];
      i16 wf8; // 0xf8
    };
    struct {
      u8 pad_0_[0x5c - 0x0];
      Unk5f4e00Seek f5c; // 0x5c
    };
  };
  Unk5d87d0Vec v100; // 0x100
  u8 pad_10c[0x110 - 0x10c];
};
