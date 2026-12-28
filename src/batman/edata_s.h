#pragma once

#include "../nu2api/nucore/common.h"

// Episode data entries indexed by WORLDINFO_s::i2974; bit 0 of +0x1b
// selects hero vs villain.
struct EDATA_s {
  union {
    u8 pad0[0x1b]; // 0x0
    struct {
      i32 f_0; // 0x0
      u16 id; // 0x4
      u8 pad_6[0x18 - 0x6];
      u8 count; // 0x18
      u8 pad_19[0x1a - 0x19];
      u8 episode; // 0x1a
    };
    struct {
      u8 pad_0[0x4 - 0x0];
      i16 ids[10]; // 0x4
    };
    struct {
      u8 pad_0_[0x4 - 0x0];
      i16 area; // 0x4
    };
  };
  u8 flags1b; // 0x1c
  u8 pad_1d[0x24 - 0x1d];
  i16 area_24; // 0x24
  u8 pad_26[0x66 - 0x26];
  i16 area_66; // 0x66
  u8 pad_68[0xa4 - 0x68];
  i16 area_a4; // 0xa4
  u8 pad_a6[0xa8 - 0xa6];
};
