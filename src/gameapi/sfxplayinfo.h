#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numusic/numusic_types.h"

struct SfxPlayInfo {
  char *name; // 0x00
  union {
    u32 sample_flags;
    struct {
      i32 index : 15;
      u32 loop : 1;
      u32 seq : 1;
      u32 global : 1;
      u32 disabled : 1;
      u32 comment : 1;
      u32 dirty : 1;
      u32 revertable : 1;
      u32 nofade : 1;
    };
  }; // 0x04
  i32 pitch;   // 0x08
  i8 priority; // 0x0c
  u8 pad0d[5];
  i16 volume; // 0x12
  i16 group;  // 0x14
  u16 pad16;
  f32 pan;             // 0x18
  f32 pitch_rnd;       // 0x1c
  f32 volume_rnd;      // 0x20
  f32 falloff_near;    // 0x24
  f32 falloff_far;     // 0x28
  f32 buzz_timer;      // 0x2c
  i32 rumble_strength; // 0x30
  f32 rumble_sustain;  // 0x34
  f32 rumble_release;  // 0x38
  u8 pad3c[4];
};
