#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct CHARACTERANIM_s {
  union {
    char *name; // 0x0
    i32 id;     // 0x0
  };
  u32 flags;        // 0x4
  i16 animation_id; // 0x8
  u8 pad_a[0xb - 0xa];
  u8 stop_frame; // 0xb
  u8 pad_c[0x1c - 0xc];
  f32 speed_x;        // 0x1c
  f32 action_speed;   // 0x20
  u8 event_frames[4]; // 0x24
};
