#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

// TCS layout, from saga-pc legoapi/pulses.cpp
typedef struct PULSE {  // size 0x34
  nuhspecial_s special; // 0x00
  f32 on_time;          // 0x0c
  f32 off_time;         // 0x10
  f32 timer;            // 0x14
  f32 start_wait;       // 0x18
  u16 active;           // 0x1c
  u16 disabled;         // 0x1e
  char gizmo_name[16];  // 0x20
  void *gizmo;          // 0x30
} PULSE;

// TCS layout, from saga-pc legoapi/pulses.cpp
struct level_sfx_pulse_prefix_s {  // size 0x20
  PULSE *pulses;                   // 0x00
  u16 pulse_count;                 // 0x04
  i16 sfx_turn_on;                 // 0x06
  i16 sfx_turn_off;                // 0x08
  i16 sfx_on_loop;                 // 0x0a
  i16 sfx_off_loop;                // 0x0c
  i16 sfx_hit_player;              // 0x0e
  f32 collide_radius;              // 0x10
  f32 hit_direction_line;          // 0x14
  f32 hit_direction_radius_origin; // 0x18
  i16 debris_hit_player;           // 0x1c
  u8 radial_hit_direction;         // 0x1e
  u8 unknown_1f;                   // 0x1f
};
