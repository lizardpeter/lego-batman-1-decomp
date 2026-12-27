#pragma once

// Variables of nutexanm_gen.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nucore/common.h"

typedef struct Unk_029f3eec_s { // size 0xc
  u8 pad_0[0x4];
  void **f_4; // 0x4
  i32 *f_8;   // 0x8
} Unk_029f3eec_s;
// GLOBAL: LEGOBATMAN 0x029f3eec
extern Unk_029f3eec_s g_unk029f3eec;

typedef struct Unk_029f2b30_s { // size 0x25c
  i32 f_0;                      // 0x0
  union {
    i32 NuRndrFxClearFlags; // 0x4
    i32 f_4;                // 0x4
  };
  i32 f_8;  // 0x8
  i32 f_c;  // 0xc
  f32 f_10; // 0x10
  f32 f_14; // 0x14
  f32 f_18; // 0x18
  f32 f_1c; // 0x1c
  f32 f_20; // 0x20
  i32 f_24; // 0x24
  i32 f_28; // 0x28
  u8 pad_2c[0xc];
  union {
    i32 ShadowDirty; // 0x38
    i32 f_38;        // 0x38
  };
  int f_3c; // 0x3c
  f32 f_40; // 0x40
  u8 pad_44[0x8];
  i32 f_4c; // 0x4c
  i32 f_50; // 0x50
  i32 f_54; // 0x54
  u8 pad_58[0x6c];
  i32 f_c4; // 0xc4
  u8 pad_c8[0x18];
  i32 f_e0; // 0xe0
  i32 f_e4; // 0xe4
  u8 pad_e8[0x8c];
  i32 f_174; // 0x174
  i32 f_178; // 0x178
  u8 pad_17c[0xbc];
  i32 f_238; // 0x238
  u8 pad_23c[0x18];
  i32 f_254; // 0x254
  i32 f_258; // 0x258
} Unk_029f2b30_s;
// GLOBAL: LEGOBATMAN 0x029f2b30
extern Unk_029f2b30_s g_unk029f2b30;
