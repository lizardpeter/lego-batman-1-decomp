#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CustomPiece00610360 {
  union {
    char *name;         // 0x0
    const char *name_0; // 0x0
  };
  union {
    struct {
      i16 character_id;      // 0x4
      i16 icon_character_id; // 0x6
    };
    i32 availability_flags; // 0x4
  };
  i16 weapon_model;  // 0x8
  i16 part_slots[3]; // 0xa
  i8 bonus_group;    // 0x10
  i8 variant;        // 0x11
  union {
    u16 flags; // 0x12
    u8 f12;    // 0x12
    struct {
      u8 bits0 : 6; // 0x12:0
      u8 none : 1;  // 0x12:6
      u8 bit7 : 1;  // 0x12:7
    };
  };
  u32 name_flags_a; // 0x14
  u32 name_flags_b; // 0x18
  u8 pad_1c[0x28 - 0x1c];
  i32 all_minikits; // 0x28
};
