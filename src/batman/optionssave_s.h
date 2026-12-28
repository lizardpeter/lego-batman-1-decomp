#pragma once

#include "../nu2api/nucore/common.h"

struct OPTIONSSAVE_s {
  i32 field_0;      // 0x0
  u8 sfx_volume;    // 0x4
  u8 music_volume;  // 0x5
  u8 master_volume; // 0x6
  u8 music_enabled; // 0x7
  i32 field_8;      // 0x8
  union {
    i32 field_c; // 0xc
    u8 flag;     // 0xc
  };
};
