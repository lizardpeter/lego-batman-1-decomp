#pragma once

// Variables of shop_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct ShopSrc;
typedef struct Unk_009c58ec_s { // size 0x18
  ShopSrc *f_0;                 // 0x0
  u8 pad_4[0x2];
  u16 f_6; // 0x6
  u8 pad_8[0x10];
} Unk_009c58ec_s;
// GLOBAL: LEGOBATMAN 0x009c58ec
extern Unk_009c58ec_s g_unk009c58ec;

// GLOBAL: LEGOBATMAN 0x00943dd0
extern u32 g_unk00943dd0[3];
