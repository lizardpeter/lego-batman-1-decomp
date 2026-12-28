#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct CHARACTERMODEL_s;
// Mac: GAMECHARACTERDATA_s, 0x240 bytes. CanPullLevers gates on flags13c
// bit 4; AvailableToPlayer tests flags13c bit 31 and the weapon byte.
typedef struct GAMECHARACTERDATA_s {
  union {
    u8 pad0[0x13c]; // 0x0
    struct {
      i32 make_layer_list; // 0x0
      u8 pad_4[0xc - 0x4];
      char *names;    // 0xc
      i32 name_count; // 0x10
      u8 pad_14[0xbc - 0x14];
      f32 hover_height; // 0xbc
      u8 pad_c0[0x120 - 0xc0];
      f32 shadow_radius; // 0x120
    };
    i32 (*make_layer_list_0)(CHARACTERMODEL_s *model, i16 *indices,
                             u32 layer_mask); // 0x0
  };
  u32 flags13c; // 0x13c
  union {
    u32 out;  // 0x140
    i32 f140; // 0x140
  };
  u32 flags;    // 0x144
  u32 flags148; // 0x148
  u32 flags14c; // 0x14c
  u8 f150;      // 0x150
  u8 pad_151[0x154 - 0x151];
  i32 layer_mask_special; // 0x154
  union {
    i32 layer_mask; // 0x158
    u32 f158;       // 0x158
  };
  u8 pad_15c[0x174 - 0x15c];
  u32 shadow_locators; // 0x174
  u8 pad_178[0x1b6 - 0x178];
  u16 sfx; // 0x1b6
  u8 pad_1b8[0x1c4 - 0x1b8];
  i16 bolt_type;        // 0x1c4, resolved id
  i16 bolt_type_config; // 0x1c6
  i16 s1c8;             // 0x1c8
  u8 pad_1ca[0x1da - 0x1ca];
  u8 blob_shadow_alpha; // 0x1da
  u8 pad_1db[0x1f4 - 0x1db];
  i8 blade_colour[4]; // 0x1f4
  u8 pad_1f8[0x214 - 0x1f8];
  i8 head_locator; // 0x214
  u8 pad_215[0x216 - 0x215];
  i8 thingy_locator; // 0x216
  u8 pad_217[0x22b - 0x217];
  union {
    i8 weapon22b; // 0x22b
    u8 b22b;      // 0x22b
  };
  u8 pad_22c[0x235 - 0x22c];
  i8 f235; // 0x235
  u8 pad_236[0x237 - 0x236];
  i8 f237; // 0x237
  u8 pad_238[0x240 - 0x238];
} GCDATA;
