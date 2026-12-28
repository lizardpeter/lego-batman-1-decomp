#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct Unk41a080Sock { // SOCKPOSITION, size 0x38
  u8 b0;
  i8 sock_index;      // 0x01
  i16 segment;        // 0x02
  f32 ratio;          // 0x04
  f32 f8[8];          // 0x08
  i16 next_segment;   // 0x28
  i8 candidate_count; // 0x2a
  u8 flags;           // 0x2b
  i32 i2c[3];         // 0x2c
};

// Saga's GAMECAMERA (saga-pc legoapi_types.h) in Batman's order.
struct GAMECAMERA_s {
  Unk41a080Sock sock_position; // 0x0
  numtx_s mtx;                 // 0x38
  numtx_s target_mtx;          // 0x78
  union {
    numtx_s render_mtx; // 0xb8
    struct {
      u8 pad_b8[0xe8 - 0xb8];
      NUVEC fe8; // 0xe8
    };
  };
  NUVEC shaken_right; // 0xf8
  NUVEC shaken_up;    // 0x104
  NUVEC dir;          // 0x110
  union {
    NUVEC position; // 0x11c
    u32 v[3];       // 0x11c
  };
  NUVEC target;                // 0x128
  NUVEC blend_start_position;  // 0x134
  NUVEC desired_position;      // 0x140
  NUVEC blend_end_position;    // 0x14c
  NUVEC blend_destination_pos; // 0x158
  NUVEC blend_start_target;    // 0x164
  u8 pad_170[0x17c - 0x170];
  NUVEC blend_end_target;         // 0x17c
  NUVEC blend_destination_target; // 0x188
  u8 pad_194[0x1bc - 0x194];
  f32 blend_time;      // 0x1bc
  f32 blend_duration;  // 0x1c0
  f32 blend_curve;     // 0x1c4
  f32 judder_time;     // 0x1c8
  f32 judder_duration; // 0x1cc
  u8 pad_1d0[0x1e0 - 0x1d0];
  f32 position_seek;   // 0x1e0
  f32 angle_seek;      // 0x1e4
  f32 pullback_target; // 0x1e8
  f32 pullback;        // 0x1ec
  f32 lateral_target;  // 0x1f0
  f32 lateral;         // 0x1f4
  union {
    i32 pitch; // 0x1f8
    u16 f1f8;  // 0x1f8
  };
  union {
    i32 yaw;  // 0x1fc
    u16 f1fc; // 0x1fc
  };
  i32 roll;              // 0x200
  u16 blend_start_pitch; // 0x204
  u16 desired_pitch;     // 0x206
  u16 blend_start_yaw;   // 0x208
  u16 desired_yaw;       // 0x20a
  u16 blend_start_roll;  // 0x20c
  u16 desired_roll;      // 0x20e
  u8 judder_reverse;     // 0x210
  u8 judder_axis;        // 0x211
  u8 reset_blend;        // 0x212
  u8 blend_mode;         // 0x213
  union {
    i8 mode; // 0x214
    char id; // 0x214
    u8 b214; // 0x214
  };
  i8 previous_mode;        // 0x215
  i8 previous_camera_mode; // 0x216
  u8 pad_217[0x218 - 0x217];
  f32 f218;                  // 0x218
  f32 f21c;                  // 0x21c
  f32 f220;                  // 0x220
  f32 f224;                  // 0x224
  f32 f228;                  // 0x228
  f32 f22c;                  // 0x22c
  f32 f230;                  // 0x230
  f32 f234;                  // 0x234
  f32 adjusted_pitch_offset; // 0x238
  f32 adjusted_yaw_offset;   // 0x23c
};
