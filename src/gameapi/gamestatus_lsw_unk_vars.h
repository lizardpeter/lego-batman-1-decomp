#pragma once

// Variables of gamestatus_lsw_unk.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct Unk0064f380Entry;
typedef struct Unk_00ad0bd8_s { // size 0x18
  union {
    i32 f_0[6]; // 0x0
    struct {
      Unk0064f380Entry *f_0_2; // 0x0
      u8 pad1_4[0x2];
      u16 f_6; // 0x6
    };
  };
} Unk_00ad0bd8_s;
// GLOBAL: LEGOBATMAN 0x00ad0bd8
extern Unk_00ad0bd8_s g_unk00ad0bd8;

struct Mission004aee90;
struct StatusArea64;
typedef struct Unk_00ad18a8_s { // size 0x160
  u8 pad_0[0x4];
  u32 f_4;            // 0x4
  u32 f_8;            // 0x8
  u32 f_c;            // 0xc
  u32 f_10;           // 0x10
  u32 f_14;           // 0x14
  u32 f_18;           // 0x18
  u32 f_1c;           // 0x1c
  StatusArea64 *f_20; // 0x20
  u8 pad_24[0x50];
  f32 f_74; // 0x74
  u8 pad_78[0x34];
  i16 f_ac; // 0xac
  i16 f_ae; // 0xae
  union {
    u8 f_b0[176]; // 0xb0
    struct {
      u8 pad1_b0[0x2];
      u8 f_b2; // 0xb2
      u8 f_b3; // 0xb3
      u8 pad1_b4[0x8];
      u32 f_bc; // 0xbc
      u8 f_c0;  // 0xc0
      u8 pad1_c1[0x8];
      u8 f_c9; // 0xc9
      u8 pad1_ca[0x5e];
      u16 f_128; // 0x128
      i16 f_12a; // 0x12a
      u8 f_12c;  // 0x12c
      u8 pad1_12d[0xb];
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
