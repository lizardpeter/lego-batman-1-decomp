#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nulist.h"

struct GIZAIMESSAGE_s {
  NULISTLNK links; // 0x0
  char name[0x20]; // 0x8
  f32 value;       // 0x28
  union {
    i8 output_values[8]; // 0x2c
    u8 b2c;              // 0x2c
    struct {
      u8 pad_2c[0x2d - 0x2c];
      u8 b2d; // 0x2d
    };
  };
  union {
    i8 output_count; // 0x34
    u8 b34;          // 0x34
  };
  u8 field_0x35; // 0x35
  u16 flags;     // 0x36, bit 0 add as gizmo, bit 1 gizmo added
};
