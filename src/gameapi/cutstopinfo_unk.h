#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CutStopInfo_unk {
  union {
    unsigned char pad0[0xf4]; // 0x0
    struct {
      u8 pad_0[0x50 - 0x0];
      u32 b0 : 17;      // 0x50:0
      u32 giz_flow : 1; // 0x50:17
      u32 b18 : 14;     // 0x50:18
      f32 f54;          // 0x54
    };
    struct {
      u8 pad_0_[0x50 - 0x0];
      u32 flags; // 0x50
    };
  };
  i16 skip_level; // 0xf4
  u8 pad_f6[0xf8 - 0xf6];
};
