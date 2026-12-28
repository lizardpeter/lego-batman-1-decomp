#pragma once

#include "../nu2api/nucore/common.h"

// Episode data entries (0x20 bytes, EDataList) indexed by WORLDINFO_s::i2974;
// bit 0 of +0x1b selects hero vs villain.
struct EDATA_s {
  union {
    struct {
      union {
        i32 f_0;     // 0x0
        i16 name_id; // 0x0
        struct {
          u8 pad_0[0x2 - 0x0];
          i16 text_id; // 0x2
        };
      };
      union {
        i16 ids[10]; // 0x4, the episode's areas
        i16 area;    // 0x4, the first
        u16 id;      // 0x4
      };
    };
    u16 w[12]; // 0x0
  };
  u8 count;   // 0x18
  u8 b19;     // 0x19
  u8 episode; // 0x1a
  u8 flags1b; // 0x1b
  u8 pad_1c[0x20 - 0x1c];
};
