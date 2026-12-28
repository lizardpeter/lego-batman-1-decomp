#pragma once

#include "../nu2api/nucore/common.h"

struct Unk5d87d0Vec {
  i32 x;
  i32 y;
  i32 z;
};

struct Unk5f4e00Seek {
  union {
    char pad0[0x1c]; // 0x0
    i16 id;          // 0x0
  };
  f32 f1c; // 0x1c
};
struct PLAYERITEMTYPE_s {
  union {
    char pad0[0x100]; // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u32 f4; // 0x4
      u8 pad_8[0x30 - 0x8];
      u64 flags; // 0x30
      f32 f38;   // 0x38
      u8 pad_3c[0x40 - 0x3c];
      f32 f40; // 0x40
      u8 pad_44[0x5e - 0x44];
      u16 mask; // 0x5e
      u8 pad_60[0x9c - 0x60];
      f32 holstered_scale;    // 0x9c
      u8 pad_a0[0xc8 - 0xa0]; // 0xa0
      i16 fc8;                // 0xc8
      u16 throw_anim;         // 0xca
      u16 swing_anim;         // 0xcc
      u8 pad_ce[0xd0 - 0xce];
      u16 fd0;  // 0xd0
      i16 f_d2; // 0xd2
      u8 pad_d4[0xe6 - 0xd4];
      i16 sfx; // 0xe6
      u8 pad_e8[0xea - 0xe8];
      i16 sfx_shoot;  // 0xea
      i16 blowup_sfx; // 0xec
      u8 pad_ee[0xf0 - 0xee];
      i16 f_f0;    // 0xf0
      i16 f_f2;    // 0xf2
      u16 hit_sfx; // 0xf4
      u16 f6;      // 0xf6
      i16 wf8;     // 0xf8
      u8 ffa;      // 0xfa
      u8 pad_fb[0xfd - 0xfb];
      u8 bfd;   // 0xfd
      u8 index; // 0xfe
    };
    struct {
      u8 pad_0_[0x30 - 0x0];
      __int64 f30; // 0x30
      u8 pad_38[0x5c - 0x38];
      Unk5f4e00Seek f5c; // 0x5c
      u8 pad_7c[0xca - 0x7c];
      i16 animation; // 0xca
    };
  };
  Unk5d87d0Vec v100; // 0x100
  u8 pad_10c[0x110 - 0x10c];
};
