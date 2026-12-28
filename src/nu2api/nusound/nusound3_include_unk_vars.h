#pragma once

// Variables of nusound3_include_unk.cpp that other files use or that are one
// object. Names of the form f_<offset> are made up.

#include "../nucore/common.h"

struct GameObject_s;
typedef struct Unk_00a95908_s { // size 0x19c
  union {
    i32 (*override_footstep_fn)(GameObject_s *, i32); // 0x0
    iptr a;                                           // 0x0
  };
  union {
    i32 (*check_reverb_fn)(void); // 0x4
    iptr b;                       // 0x4
  };
  i16 sfx_ids[201]; // 0x8
  u8 pad_19a[0x19c - 0x19a];
} Unk_00a95908_s;
// GLOBAL: LEGOBATMAN 0x00a95908
extern Unk_00a95908_s g_unk00a95908;
