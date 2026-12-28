#pragma once

#include "../../nu2api/nu3d/nu3d_types.h"
#include "../../nu2api/nucore/common.h"

struct ANI3_SCALEMIN;

typedef struct ANI3_HEADER { // size 0x3c
  i32 magic;                 // 0x0
  u16 node_count;            // 0x4
  u16 key_count;             // 0x6
  u16 key_stride;            // 0x8
  u16 frame_count;           // 0xa
  u16 curve_count;           // 0xc
  u16 first_frame;           // 0xe
  u8 end_frame;              // 0x10
  u8 constant_index;         // 0x11
  u8 fixed_up;               // 0x12
  u8 format_flags;           // 0x13
  u16 next_block;            // 0x14
  u16 declared_end_frame;    // 0x16
  u8 pad_18[0x1c - 0x18];
  f32 minimum;              // 0x1c
  f32 scale;                // 0x20
  ANI3_SCALEMIN *scale_min; // 0x24
  i16 *constants;           // 0x28
  union {
    u16 *curve_types;    // 0x2c
    i16 *curve_types_2c; // 0x2c
  };
  u8 *keys;         // 0x30
  u8 *node_flags;   // 0x34
  void *extra_data; // 0x38
} ANI3_HEADER;
