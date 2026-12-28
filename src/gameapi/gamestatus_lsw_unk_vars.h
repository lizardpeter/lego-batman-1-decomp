#pragma once

// Variables of gamestatus_lsw_unk.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct Unk0064f380Entry;
struct CollectId00434630;
typedef struct Unk_00ad0bd8_s { // size 0x18
  union {
    i32 f_0[6]; // 0x0
    struct {
      Unk0064f380Entry *f_0_2; // 0x0
      u8 pad_4[0x6 - 0x4];
      u16 f_6; // 0x6
    };
    CollectId00434630 *list; // 0x0
  };
} Unk_00ad0bd8_s;
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern Unk_00ad0bd8_s g_unk00ad0bd8;

struct Mission004aee90;
struct StatusAreaData64d2c0;
typedef struct Unk_00ad18a8_s { // size 0x160
  u8 pad_0[0x4 - 0x0];
  u32 f_4; // 0x4
  u32 f_8; // 0x8
  u32 f_c; // 0xc
  u32 f_10; // 0x10
  u32 f_14; // 0x14
  u32 f_18; // 0x18
  u32 f_1c; // 0x1c
  StatusAreaData64d2c0 *f_20; // 0x20
  u8 pad_24[0x74 - 0x24];
  f32 f_74; // 0x74
  u8 pad_78[0xac - 0x78];
  union {
    struct {
      i16 f_ac; // 0xac
      i16 f_ae; // 0xae
    };
    i16 player_models[2]; // 0xac
  };
  union {
    u8 f_b0[176]; // 0xb0
    struct {
      u8 player_active[2]; // 0xb0
      u8 f_b2; // 0xb2
      u8 f_b3; // 0xb3
      u8 pad_b4[0xbc - 0xb4];
      u32 f_bc; // 0xbc
      u8 f_c0; // 0xc0
      u8 pad_c1[0xc9 - 0xc1];
      u8 f_c9; // 0xc9
      u8 pad_ca[0x128 - 0xca];
      u16 f_128; // 0x128
      i16 f_12a; // 0x12a
      u8 f_12c; // 0x12c
      u8 pad_12d[0x138 - 0x12d];
      Mission004aee90 *f_138; // 0x138
    };
  };
} Unk_00ad18a8_s;
// GLOBAL: LEGOBATMAN 0x00ad18a8
extern Unk_00ad18a8_s g_unk00ad18a8;

// GLOBAL: LEGOBATMAN 0x00966b48
extern f32 g_unk00966b48;

// GLOBAL: LEGOBATMAN 0x00966b4c
extern f32 g_unk00966b4c;
