#pragma once

// Variables of parts_unk.cpp that other files use or that are one object. Names
// of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

typedef struct Unk_009e8954_s { // size 0x20
  u8 pad_0[0x20];
} Unk_009e8954_s;
// GLOBAL: LEGOBATMAN 0x009e8954
extern Unk_009e8954_s g_unk009e8954;

// GLOBAL: LEGOBATMAN 0x009e9530
#ifdef __cplusplus
extern "C"
#endif
    extern i16 TerrImpact;

typedef struct Unk_00a0fa1c_s { // size 0x20
  u8 pad_0[0x20];
} Unk_00a0fa1c_s;
// GLOBAL: LEGOBATMAN 0x00a0fa1c
extern Unk_00a0fa1c_s g_unk00a0fa1c;

// GLOBAL: LEGOBATMAN 0x00a28cb0
extern i32 maxdebkeys;

// GLOBAL: LEGOBATMAN 0x00a29550
extern i32 g_unk00a29550;
