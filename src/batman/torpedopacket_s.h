#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct TORPEDOPACKET_s {
  u8 count;  // 0x0
  u8 flags1; // 0x1
  u8 pad_2[0x3 - 0x2];
  u8 field_03; // 0x3
  u8 field_04; // 0x4
  u8 pad_5[0x8 - 0x5];
  f32 field_08; // 0x8
  union {
    struct {
      union {
        u8 padc[0x3c - 0xc]; // 0xc
        struct {
          u8 pad_c[0x14 - 0xc];
          i32 data[5];  // 0x14
          i32 flags[5]; // 0x28
        };
      };
      union {
        nuvec_s pickup_positions[6]; // 0x3c
        nuvec_s positions[5];        // 0x3c
      };
    };
    struct {
      u8 pad_c_[0x28 - 0xc];
      i32 b[16]; // 0x28
    };
  };
  union {
    i32 field_84; // 0x84
    char *p84;    // 0x84
  };
};
