#pragma once

// Variables of move_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct AREADATA_s;
struct Unk4cd9a0Area;
// GLOBAL: LEGOBATMAN 0x009ca8d8
extern AREADATA_s *g_unk009ca8d8;

typedef struct Unk_00941770_s { // size 0x2
  u8 pad_0[0x2];
} Unk_00941770_s;
// GLOBAL: LEGOBATMAN 0x00941770
extern Unk_00941770_s g_unk00941770;

typedef struct Unk_00941772_s { // size 0x2
  u8 pad_0[0x2];
} Unk_00941772_s;
// GLOBAL: LEGOBATMAN 0x00941772
extern Unk_00941772_s g_unk00941772;

typedef struct Unk_00942ed0_s { // size 0x10
  u8 pad_0[0x10];
} Unk_00942ed0_s;
// GLOBAL: LEGOBATMAN 0x00942ed0
extern Unk_00942ed0_s g_unk00942ed0;

struct GameObject_s;
// GLOBAL: LEGOBATMAN 0x00967804
extern i32 (*g_unk00967804)(GameObject_s *);
