#pragma once

// Variables of move_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct AREADATA_s;
struct Unk4cd9a0Area;
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern AREADATA_s *g_unk009ca8d8;



typedef struct Unk_00942ed0_s { // size 0x10
  u8 pad_0[0x10];
} Unk_00942ed0_s;
// GLOBAL: LEGOBATMAN 0x00942ed0
extern Unk_00942ed0_s g_unk00942ed0;

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00967804
extern i32 (*g_unk00967804)(GameObject_s *);

// The batarangs' and blades' colours and effects.
struct BLADETYPE_s { // size 0x10
  i16 model;         // 0x0
  i16 glow;          // 0x2
  i16 hit_effect;    // 0x4
  i16 effect_6;      // 0x6
  i16 effect_8;      // 0x8
  u8 colour[3];      // 0xa
  u8 pad_d[3];       // 0xd
};
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00941770
extern BLADETYPE_s BladeTypes[5];
