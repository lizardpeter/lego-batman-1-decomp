#pragma once

#include "../nu2api/nucore/common.h"

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
  union {
    u8 pad0[0x1b]; // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u16 id; // 0x4
      u8 pad_6[0x1a - 0x6];
      u8 episode; // 0x1a
    };
  };
  u8 flags1b; // 0x1b
  u8 pad_1c[0x20 - 0x1c];
};
