#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "gameapi_types.h"

struct GameObject_s;

struct Unk5fd7a0Ent {
  union {
    char pad0[0x24 * 4]; // 0x0
    numtx_s lower_mtx;   // 0x0
    struct {
      u8 pad_0[0x40 - 0x0];
      numtx_s upper_mtx; // 0x40
      char name[0x10];   // 0x80
    };
  };
  union {
    f32 pos[9];             // 0x90
    nuvec_s pos_90[2];      // 0x90
    nuvec_s lower_position; // 0x90
    struct {
      u8 pad_90[0x9c - 0x90];
      nuvec_s hook_origin;    // 0x9c
      nuvec_s upper_position; // 0xa8
    };
  };
  u16 hook_x_rotation;           // 0xb4
  u16 hook_y_rotation;           // 0xb6
  nuvec_s hook_position;         // 0xb8
  nuvec_s rider_start_offset;    // 0xc4
  nuvec_s rider_target_position; // 0xd0
  GameObject_s *occupant;        // 0xdc
  u16 pitch_adjustment;          // 0xe0
  u16 direction;                 // 0xe2
  u16 facing_angle;              // 0xe4
  u8 pad_e6[0xe8 - 0xe6];
  union {
    u16 flags; // 0xe8
    struct {
      u16 config0 : 1;   // 0xe8:0
      u16 config1 : 1;   // 0xe8:1
      u16 config2 : 1;   // 0xe8:2
      u16 has_upper : 1; // 0xe8:3
      u16 config4 : 1;   // 0xe8:4
      u16 config5 : 1;   // 0xe8:5
      u16 active : 1;    // 0xe8:6
      u16 visible : 1;   // 0xe8:7
      u16 in_use : 1;    // 0xe8:8
      u16 b9 : 1;        // 0xe8:9
      u16 b10 : 1;       // 0xe8:10
    };
    struct {
      u16 unknown_bits : 6; // 0xe8:0
    };
  };
  u8 pad_ea[0xec - 0xea];
  union {
    f32 lim[2];              // 0xec
    f32 lower_ground_height; // 0xec
    struct {
      u8 pad_ec[0xf0 - 0xec];
      f32 upper_ground_height; // 0xf0
    };
  };
  union {
    u16 rotx[2];          // 0xf4
    u16 lower_x_rotation; // 0xf4
    struct {
      u8 pad_f4[0xf6 - 0xf4];
      u16 upper_x_rotation; // 0xf6
    };
  };
  union {
    u16 rotz[2];          // 0xf8
    u16 lower_z_rotation; // 0xf8
    struct {
      u8 pad_f8[0xfa - 0xf8];
      u16 upper_z_rotation; // 0xfa
    };
  };
  i16 lower_sfx; // 0xfc
  i16 upper_sfx; // 0xfe
  u8 lower_b100; // 0x100
  u8 upper_b101; // 0x101
  u8 pad_102[0x104 - 0x102];
};
