#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

typedef struct TUBE_s {
  char name[0x10];  // 0x0
  u32 special[3];   // 0x10, nuhspecial_s
  nuvec_s position; // 0x1c
  f32 f28;          // 0x28
  f32 height;       // 0x2c
  f32 radius;       // 0x30
  f32 f34;          // 0x34
  f32 top;          // 0x38
  f32 radius_sq;    // 0x3c
  f32 f40;          // 0x40
  union {
    struct {
      u8 active : 1;   // 0x44:0
      u8 visible : 1;  // 0x44:1, bit 1
      u8 b2 : 1;       // 0x44:2
      u8 reversed : 1; // 0x44:3, bit 3
      u8 b4 : 1;       // 0x44:4, bit 4
      u8 b5 : 1;       // 0x44:5, bit 5
    };
    u8 flags; // 0x44
  };
  u8 pad_45[0x48 - 0x45];
  union {
    u32 occupied_object_masks[2]; // 0x48
    u32 bits[1];                  // 0x48
  };
} TUBE;
