#pragma once

#include "../batman/batman_types.h"
#include "../nu2api/nucore/common.h"

struct PushCharacter {
  char pad0[0xac]; // 0x0
  f32 walk_speed;  // 0xac
  f32 run_speed;   // 0xb0
  u8 pad_b4[0xb8 - 0xb4];
  f32 fb8;          // 0xb8
  f32 hover_height; // 0xbc
  u8 pad_c0[0xe4 - 0xc0];
  f32 head_yaw_limit;   // 0xe4
  f32 head_pitch_limit; // 0xe8
  f32 head_turn_rate;   // 0xec
  f32 lean_max;         // 0xf0
  f32 lean_min;         // 0xf4
  u8 pad_f8[0x120 - 0xf8];
  f32 shadow_radius; // 0x120
  u8 pad_124[0x13c - 0x124];
  union {
    u32 flags13c; // 0x13c
    struct {
      u32 : 12;
      u32 b13c_12 : 1; // 0x13c:12
      u32 : 18;
      u32 b13c_31 : 1; // 0x13c:31
    };
    u8 f13c; // 0x13c
  };
  u8 pad_140[0x144 - 0x140];
  u32 flags_144; // 0x144
  u32 flags_148; // 0x148
  union {
    u32 flags14c; // 0x14c
    struct {
      u32 : 21;
      u32 b14c_21 : 1; // 0x14c:21
    };
  };
  union {
    u32 f150; // 0x150
    u8 flags; // 0x150
  };
  i32 f154; // 0x154
  union {
    i32 f158;       // 0x158
    u32 draw_flags; // 0x158
  };
  i32 f15c; // 0x15c
  i32 f160; // 0x160
  i32 f164; // 0x164
  u8 pad_168[0x174 - 0x168];
  union {
    u32 mask;            // 0x174
    i32 shadow_locators; // 0x174
  };
  u8 pad_178[0x1b8 - 0x178];
  i16 sfx; // 0x1b8
  u8 pad_1ba[0x1c4 - 0x1ba];
  u16 value; // 0x1c4
  u8 pad_1c6[0x1ca - 0x1c6];
  i16 f1ca; // 0x1ca
  i16 f1cc; // 0x1cc
  u8 pad_1ce[0x1da - 0x1ce];
  u8 blob_shadow_alpha; // 0x1da
  u8 pad_1db[0x1ec - 0x1db];
  signed char idxC; // 0x1ec
  u8 pad_1ed[0x1f0 - 0x1ed];
  i8 aim_locator; // 0x1f0
  u8 pad_1f1[0x208 - 0x1f1];
  signed char idxA; // 0x208
  signed char idxB; // 0x209
  i8 idx20a;        // 0x20a
  u8 pad_20b[0x212 - 0x20b];
  i8 rocket_locator; // 0x212
  u8 pad_213[0x214 - 0x213];
  i8 slot214; // 0x214
  u8 pad_215[0x21d - 0x215];
  i8 head_joint;    // 0x21d
  i8 cloak_joint;   // 0x21e
  i8 cloak_joint_2; // 0x21f
  u8 pad_220[0x229 - 0x220];
  i8 hide_layer; // 0x229
  u8 pad_22a[0x22b - 0x22a];
  u8 f22b; // 0x22b
  u8 pad_22c[0x232 - 0x22c];
  u8 mask_232; // 0x232
  u8 pad_233[0x235 - 0x233];
  i8 f235; // 0x235
  u8 pad_236[0x238 - 0x236];
};
