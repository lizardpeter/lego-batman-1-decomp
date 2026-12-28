#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct LevelLoad_unk {
  i16 level;        // 0x0
  i16 first_level;  // 0x2
  i16 second_level; // 0x4
  union {
    u8 flags; // 0x6
    struct {
      u8 story : 1;    // 0x6:0
      u8 freeplay : 1; // 0x6:1
    };
  };
  u8 pad_7[0x8 - 0x7];
};
