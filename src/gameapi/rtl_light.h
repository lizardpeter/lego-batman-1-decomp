#pragma once

#include "../nu2api/nu2api_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

// TCS layout, from saga-pc legoapi/render/core/rtl.h
typedef struct RTL_LIGHT { // size 0x8c
  NUVEC position;          // 0x0
  NUVEC direction;         // 0xc
  union {
    NUVEC ambient; // 0x18
    f32 f18[3];    // 0x18
  };
  union {
    NUVEC colour; // 0x24
    f32 f24[3];   // 0x24
  };
  union {
    NUVEC secondary_colour; // 0x30
    f32 f30[3];             // 0x30
  };
  f32 inner_radius; // 0x3c
  f32 outer_radius; // 0x40
  union {
    f32 parameters[4]; // 0x44
    f32 f44;           // 0x44
    struct {
      u8 pad_44[0x48 - 0x44];
      f32 f48; // 0x48
      f32 f4c; // 0x4c
      f32 f50; // 0x50
    };
  };
  f32 phase_timer; // 0x54
  u8 type;         // 0x58
  union {
    u8 flags; // 0x59
    struct {
      u8 disabled : 1;       // 0x59:0
      u8 cast_shadow : 1;    // 0x59:1
      u8 has_specular : 1;   // 0x59:2
      u8 reserved_flags : 5; // 0x59:3
    };
  };
  i16 pitch;            // 0x5a
  i16 yaw;              // 0x5c
  i16 association_mask; // 0x5e
  i16 exclusion_mask;   // 0x60
  u8 pad_62[0x64 - 0x62];
  f32 blend_period; // 0x64
  u16 user_id;      // 0x68
  i16 uid;          // 0x6a
  f32 intensity;    // 0x6c
  f32 blend_rate;   // 0x70
  f32 blend;        // 0x74
  u8 group_id;      // 0x78
  union {
    i8 next_index; // 0x79
    u8 f79;        // 0x79
  };
  union {
    i8 previous_index; // 0x7a
    u8 f7a;            // 0x7a
  };
  i8 modifier;                    // 0x7b
  struct RTL_LIGHT *chain_lights; // 0x7c
  union {
    i16 led_file; // 0x80
    struct {
      u8 pad_80[0x81 - 0x80];
      char f81; // 0x81
    };
  };
  u8 unknown_82[2]; // 0x82
  f32 cone_cosine;  // 0x84
  u8 pad_88[0x8c - 0x88];
} RTL_LIGHT;
