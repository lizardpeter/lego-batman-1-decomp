#pragma once

#include "../nu2api/nucore/common.h"

struct DebCollEntry {
  i32 key_index; // 0x0
  union {
    i32 flags; // 0x4
    u32 flags_4; // 0x4
  };
};
