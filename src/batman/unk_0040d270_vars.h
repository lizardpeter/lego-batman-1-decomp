#pragma once

// Variables of unk_0040d270.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nucore/common.h"

struct Slot40d5f0 {
  i32 id;
  char pad4[0x14 - 4];
};
struct Slot40d670 {
  void *object;
  u8 type;
  u8 lost;
  u8 pad6[0x14 - 6];
};
typedef struct Unk_009be678_s { // size 0x14c0
  union {
    char f_0[13][0x190]; // 0x0
    struct {
      Slot40d5f0 slots[19]; // 0x0
      u8 pad_17c[0x188 - 0x17c];
      u8 count; // 0x188
      u8 pad_189[0xc80 - 0x189];
      char f_c80[1][0x840]; // 0xc80
    };
    Slot40d670 slots_0[18]; // 0x0
    struct {
      u8 pad_0[0x170 - 0x0];
      f32 f170; // 0x170
    };
  };
} Unk_009be678_s;
// GLOBAL: LEGOBATMAN 0x009be678
extern Unk_009be678_s g_unk009be678;
