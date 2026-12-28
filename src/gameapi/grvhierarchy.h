#pragma once

#include "../nu2api/nucore/common.h"

struct GRVHierarchy {
  union {
    char pad0[0x19c]; // 0x0
    struct {
      u8 pad_0[0x190 - 0x0];
      i32 render_count; // 0x190
    };
  };
  i32 shadow_groups;         // 0x19c
  u8 suppress_shadow_points; // 0x1a0
  u8 pad_1a1[0x1a4 - 0x1a1];
};
