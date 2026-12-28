#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CutLevelProgress {
  u8 pad0[0x2800]; // 0x0
  u8 flags;        // 0x2800
  u8 pad_2801[0x2808 - 0x2801];
  u64 disabled_ai_objects; // 0x2808
  u8 pad_2810[0x2824 - 0x2810];
  u32 progress_state; // 0x2824
};
