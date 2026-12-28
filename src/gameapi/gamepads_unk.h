#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/nupad.h"

struct nuvec_s;

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct RUMBLE_PACKET_RESOURCE { // size 0x14

  union { // size 0x4
    u8 unknown_00[4];
    f32 intensity;
  }; // 0x00

  f32 amount; // 0x04

  union { // size 0x4
    u8 unknown_08[4];
    f32 decay_duration;
  }; // 0x08

  f32 duration; // 0x0c
  u8 active;    // 0x10
} RUMBLE_PACKET_RESOURCE;

struct nupad_s;
// TCS layout, from saga-pc legoapi/characters/motion/move.h. The tag is the Mac
// signatures' (GamePad_InputAngle).
struct GAMEPAD_s { // size 0x60
  union {
    nupad_s *bound_pad; // 0x0
    void *bound_pad_0;  // 0x0
  };
  u32 buttons_held;    // 0x4
  u32 buttons_pressed; // 0x8
  union {
    u32 left_held;   // 0xc
    i32 left_held_c; // 0xc
  };
  union {
    u32 left_pressed;    // 0x10
    i32 left_pressed_10; // 0x10
  };
  union {
    u32 left_previous;    // 0x14
    i32 left_previous_14; // 0x14
  };
  union {
    u32 right_held;    // 0x18
    i32 right_held_18; // 0x18
  };
  union {
    u32 right_pressed;    // 0x1c
    i32 right_pressed_1c; // 0x1c
  };
  union {
    u32 right_previous;    // 0x20
    i32 right_previous_20; // 0x20
  };
  u8 input_ready;                // 0x24
  u8 input_mode;                 // 0x25
  u16 input_angle;               // 0x26
  f32 input_magnitude;           // 0x28
  f32 input_direction_z;         // 0x2c
  f32 input_direction_x;         // 0x30
  f32 animation_input_magnitude; // 0x34
  f32 previous_input_magnitude;  // 0x38
  f32 waggle_magnitude;          // 0x3c
  RUMBLE_PACKET_RESOURCE rumble; // 0x40
  union {
    struct nuvec_s *operator_data; // 0x54
    void *operator_data_54;        // 0x54
  };
  u16 previous_input_angle; // 0x58
  union {
    u16 runtime_flags; // 0x5a
    struct {
      u16 allocated : 1; // 0x5a:0,  (GamePad_Allocate)
      u16 : 2;
      u16 waggle : 1; // 0x5a:3,  (GAMEPAD_WAGGLE)
    };
    u8 flags5a; // 0x5a
    struct {
      u16 low_flags : 4;
      u16 forced_flag : 1;
    } wbits; // 0x5a
    struct {
      u8 low_flags : 4;
      u8 forced_flag : 1;
    } bits; // 0x5a
    struct {
      u16 flags5a_0 : 3; // 0x5a:0
      u16 : 1;
      u16 flags5a_4 : 2;         // 0x5a:4
      u16 magnitude_changed : 1; // 0x5a:6
      u16 flags5a_7 : 9;         // 0x5a:7
    };
  };
  u16 animation_input_angle; // 0x5c
  u8 pad_5e[0x60 - 0x5e];
};

// Mac _GamePad.
// GLOBAL: LEGOBATMAN 0x00a96388
extern GAMEPAD_s GamePad[64];
