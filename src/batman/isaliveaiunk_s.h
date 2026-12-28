#pragma once

#include "../nu2api/nucore/common.h"

struct AIGroupUnk_s;

struct IsAliveAIUnk_s {
  union {
    u8 pad0[0x144]; // 0x0
    struct {
      u8 pad_0[0xa8 - 0x0];
      void *a8; // 0xa8
      u8 pad_ac[0x120 - 0xac];
      f32 radius; // 0x120, Action_BigJump jump_near_player
      u8 pad_124[0x13a - 0x124];
      u16 route_mask; // 0x13a, bit per special route index
      u8 route; // 0x13c, 0xff = none
    };
  };
  AIGroupUnk_s *group; // 0x144
};
