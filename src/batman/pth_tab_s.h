#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct PTH_Tab_s {
  char pad0[4]; // 0x0
  union {
    u32 f4; // 0x4
    u8 flags; // 0x4, 2 = cycles
  };
};
