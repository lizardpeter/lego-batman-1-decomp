#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct EpLevelEntry {
  i16 name_id;    // 0x0
  i16 text_id;    // 0x2
  i16 levels[10]; // 0x4
  u8 level_count; // 0x18
  u8 count;       // 0x19
  u8 pad_1a[0x1b - 0x1a];
  u8 flags; // 0x1b
  u8 pad_1c[0x20 - 0x1c];
};
