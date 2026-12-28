#pragma once

#include "../nu2api/nucore/common.h"

// Episode data entries (0x20 bytes, EDataList) indexed by WORLDINFO_s::i2974;
// bit 0 of +0x1b selects hero vs villain.
struct EDATA_s {
  i32 f_0; // 0x0
  union {
    i16 ids[10]; // 0x4, the episode's areas
    i16 area; // 0x4, the first
    u16 id; // 0x4
  };
  u8 count; // 0x18
  u8 pad_19[0x1a - 0x19];
  u8 episode; // 0x1a
  u8 flags1b; // 0x1b
  u8 pad_1c[0x20 - 0x1c];
};
