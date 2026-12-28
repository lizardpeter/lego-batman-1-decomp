#pragma once

#include "../nu2api/nucore/common.h"

struct AIGroupUnk_s;

struct Unk4bee60Held;
struct IsAliveAIUnk_s {
  union {
    u8 pad0[0x144]; // 0x0
    struct {
      u8 pad_0[0xa8 - 0x0];
      void *a8; // 0xa8
      u8 pad_ac[0xe4 - 0xac];
      u32 e4; // 0xe4
      u8 pad_e8[0x120 - 0xe8];
      f32 radius; // 0x120, Action_BigJump jump_near_player
      u8 pad_124[0x13a - 0x124];
      u16 route_mask; // 0x13a, bit per special route index
      u8 route;       // 0x13c, 0xff = none
    };
    struct {
      u8 pad_0_[0xe4 - 0x0];
      Unk4bee60Held *held; // 0xe4
    };
  };
  AIGroupUnk_s *group; // 0x144
};
