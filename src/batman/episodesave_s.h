#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

// TCS layout, from saga-pc legogame/game.h
struct EPISODESAVE_s {       // size 0xc
  f32 superstory_time_limit; // 0x0
  union {
    i32 superstory_score_target; // 0x4
    u32 score;                   // 0x4
  };
  union {
    u32 flags; // 0x8
    struct {
      u8 superstory_complete; // 0x8
    };
  };
};
