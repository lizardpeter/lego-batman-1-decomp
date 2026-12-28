#pragma once

#include "../nucore/common.h"
#include "../numath/nuvec.h"
#include "sock_unk.h"

typedef struct SOCKPOSITION_s { // size 0x38
  u8 unknown_00;                // 0x0
  i8 sock_index;                // 0x1
  i16 segment;                  // 0x2
  f32 ratio;                    // 0x4
  NUVEC midpoint;               // 0x8
  NUVEC camera_position;        // 0x14
  union {
    SOCKROT camera_rotation; // 0x20
    u32 camera_rotation_20;  // 0x20
  };
  SOCKROT midpoint_rotation; // 0x24
  union {
    struct {
      i16 next_segment;   // 0x28
      i8 candidate_count; // 0x2a
      u8 flags;           // 0x2b
    };
    u32 f_28; // 0x28
  };
  union {
    f32 distance; // 0x2c
    u32 f_2c;     // 0x2c
  };
  union {
    f32 normalized_distance; // 0x30
    u32 f_30;                // 0x30
  };
  u32 candidate_mask; // 0x34
} SOCKPOSITION;
