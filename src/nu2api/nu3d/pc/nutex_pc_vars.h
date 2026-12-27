#pragma once

// Variables of nutex_pc.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../../nucore/common.h"

typedef struct Unk_00b08080_s { // size 0x40
  u8 pad_0[0x40];
} Unk_00b08080_s;
// GLOBAL: LEGOBATMAN 0x00b08080
extern Unk_00b08080_s g_unk00b08080;

typedef struct Unk_00ad3b80_s { // size 0x10
  u32 f_0;                      // 0x0
  u32 f_4;                      // 0x4
  u32 f_8;                      // 0x8
  u32 f_c;                      // 0xc
} Unk_00ad3b80_s;
// GLOBAL: LEGOBATMAN 0x00ad3b80
extern Unk_00ad3b80_s g_unk00ad3b80;

typedef struct Unk_00b109c0_s { // size 0x10
  union {
    u8 f_0[16];   // 0x0
    u32 f_0_2[4]; // 0x0
    struct {
      u32 f_0_3; // 0x0
      u32 f_4;   // 0x4
      u32 f_8;   // 0x8
      u32 f_c;   // 0xc
    };
  };
} Unk_00b109c0_s;
// GLOBAL: LEGOBATMAN 0x00b109c0
extern Unk_00b109c0_s g_unk00b109c0;

typedef struct PcGeometryDistanceOrigin_vars { // size 0x10
  u32 f_0;                                     // 0x0
  u32 f_4;                                     // 0x4
  u32 f_8;                                     // 0x8
  u32 f_c;                                     // 0xc
} PcGeometryDistanceOrigin_vars;
// GLOBAL: LEGOBATMAN 0x0299659c
#ifdef __cplusplus
extern "C"
#endif
    extern PcGeometryDistanceOrigin_vars PcGeometryDistanceOrigin;

typedef struct Unk_00b10a18_s { // size 0x70
  union {
    char f_0[112]; // 0x0
    struct {
      i32 f_0_2;     // 0x0
      i32 f_4;       // 0x4
      i32 f_8;       // 0x8
      i32 f_c;       // 0xc
      char f_10[96]; // 0x10
    };
    struct {
      u8 pad2_0[0x14];
      i32 f_14;      // 0x14
      i32 f_18;      // 0x18
      i32 f_1c;      // 0x1c
      char f_20[80]; // 0x20
    };
    struct {
      u8 pad3_0[0x24];
      i32 f_24;      // 0x24
      i32 f_28;      // 0x28
      i32 f_2c;      // 0x2c
      char f_30[64]; // 0x30
    };
    struct {
      u8 pad4_0[0x34];
      i32 f_34;      // 0x34
      i32 f_38;      // 0x38
      i32 f_3c;      // 0x3c
      char f_40[48]; // 0x40
    };
    struct {
      u8 pad5_0[0x44];
      i32 f_44;      // 0x44
      i32 f_48;      // 0x48
      i32 f_4c;      // 0x4c
      char f_50[32]; // 0x50
    };
    struct {
      u8 pad6_0[0x54];
      i32 f_54;    // 0x54
      i32 f_58;    // 0x58
      i32 f_5c;    // 0x5c
      u8 f_60[16]; // 0x60
    };
    struct {
      u8 pad7_0[0x64];
      i32 f_64; // 0x64
      i32 f_68; // 0x68
      i32 f_6c; // 0x6c
    };
  };
} Unk_00b10a18_s;
// GLOBAL: LEGOBATMAN 0x00b10a18
extern Unk_00b10a18_s g_unk00b10a18;

typedef struct Unk_009a18cc_s { // size 0x1c
  u8 pad_0[0x18];
  f32 f_18; // 0x18
} Unk_009a18cc_s;
// GLOBAL: LEGOBATMAN 0x009a18cc
extern Unk_009a18cc_s g_unk009a18cc;
