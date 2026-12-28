#pragma once
// A blow-up gizmo (gameapi/gizmoblowups_unk.cpp).

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numath/numtx.h"

struct GIZMOBLOWUPTYPE_s;

struct Unk_004e29d0_Type;
struct Unk5f4730Anim;
struct Unk5f4730Inner;
struct Unk5f5350Inner;
struct GRVBlowupType;
struct GrabberBlowupType;
struct GIZMOBLOWUP_s {
  union {
    struct {
      u8 pad0[0x30]; // 0x0
      nuvec_s position; // 0x30
    };
    numtx_s mtx; // 0x0
    struct {
      u8 pad_0[0x8 - 0x0];
      Unk5f4730Anim *anim; // 0x8
      u8 pad_c[0x27 - 0xc];
      u8 b27; // 0x27
    };
  };
  nuvec_s initial_position; // 0x40
  union {
    struct {
      nuvec_s screen_pos; // 0x4c
      nuvec_s mid_position; // 0x58
    };
    struct {
      u8 pad_4c[0x54 - 0x4c];
      nuvec_s pos; // 0x54
    };
  };
  nuvec_s bounds_min; // 0x64
  nuvec_s bounds_max; // 0x70
  nuvec_s decal_offset; // 0x7c
  nuvec_s f88; // 0x88
  nuvec_s shadow_offset; // 0x94
  union {
    struct {
      u32 blown_up : 1; // 0xa0:0, 0, 0, 0, 0, 0, 0, 0
      u32 punched : 1; // 0xa0:1, 1, 1, 1, 1, 1, 1, 1, bit 1
      u32 bits2 : 12; // 0xa0:2, 2, 2, 2, 2, 2, 2, 2, bits 2-13
      u32 visible : 1; // 0xa0:14, 14, 14, 14, 14, 14, 14, 14, bit 14
      u32 b15 : 1; // 0xa0:15, 15, 15, 15, 15, 15, 15, 15, bit 15
      u32 b16 : 1; // 0xa0:16, 16, 16, 16, 16, 16, 16, 16, bit 16
      u32 b17 : 1; // 0xa0:17, 17, 17, 17, 17, 17, 17, 17, bit 17
      u32 b18 : 1; // 0xa0:18, 18, 18, 18, 18, 18, 18, 18, bit 18
      u32 b19 : 1; // 0xa0:19, 19, 19, 19, 19, 19, 19, 19, bit 19
      u32 anim_playing : 1; // 0xa0:20, 20, 20, 20, 20, 20, 20, 20, bit 20
      u32 b21 : 1; // 0xa0:21, 21, 21, 21, 21, 21, 21, 21, bit 21
      u32 b22 : 1; // 0xa0:22, 22, 22, 22, 22, 22, 22, 22, bit 22
      u32 activated : 1; // 0xa0:23, 23, 23, 23, 23, 23, 23, 23, bit 23
      u32 b24 : 1; // 0xa0:24, 24, 24, 24, 24, 24, 24, 24, bit 24
      u32 bits25 : 3; // 0xa0:25, 25, 25, 25, 25, 25, 25, 25, bits 25-27
      u32 secondary : 1; // 0xa0:28, 28, 28, 28, 28, 28, 28, 28, bit 28
      u32 b29 : 1; // 0xa0:29, 29, 29, 29, 29, 29, 29, 29, bit 29
      u32 bits30 : 2; // 0xa0:30, 30, 30, 30, 30, 30, 30, 30, bits 30-31
    };
    u32 flags; // 0xa0
    u8 output_flags; // 0xa0, bit 0: already blown up
  };
  union {
    u32 draw_flags; // 0xa4
    u8 ba4; // 0xa4
  };
  union {
    u16 sa8; // 0xa8
    i16 f0a8; // 0xa8
  };
  u16 saa; // 0xaa
  i32 score; // 0xac
  union {
    struct GIZMOBLOWUPTYPE_s *type; // 0xb0
    Unk_004e29d0_Type *type_b0; // 0xb0
    char *pb0; // 0xb0
    Unk5f4730Inner *fb0; // 0xb0
    Unk5f5350Inner *kind; // 0xb0
    GRVBlowupType *type_b0_; // 0xb0
    GrabberBlowupType *type_b0__; // 0xb0
  };
  f32 fb4; // 0xb4
  f32 fb8; // 0xb8
  f32 fbc; // 0xbc
  f32 fc0; // 0xc0
  f32 fc4; // 0xc4
  f32 fc8; // 0xc8
  f32 decal_scale; // 0xcc
  f32 fd0; // 0xd0
  f32 fd4; // 0xd4
  f32 respawn_timer; // 0xd8
  f32 fdc; // 0xdc
  f32 reflect_y; // 0xe0
  void *antinode; // 0xe4
  u16 decal_rot_x; // 0xe8
  u16 decal_rot_y; // 0xea
  u16 decal_rot_z; // 0xec
  u16 shadow_rot_x; // 0xee
  u16 shadow_rot_y; // 0xf0
  u16 shadow_rot_z; // 0xf2
  u16 rot_x; // 0xf4
  u16 rot_y; // 0xf6
  u16 rot_z; // 0xf8
  u16 pickup_x_rotation; // 0xfa
  u16 pickup_y_rotation; // 0xfc
  char name[0x10]; // 0xfe
  i16 platform_id; // 0x10e
  i16 platform_id2; // 0x110
  u8 pad_112[0x118 - 0x112];
  u8 b118; // 0x118
  i8 score_mult; // 0x119
  u8 b11a; // 0x11a
  u8 b11b; // 0x11b
  i8 b11c; // 0x11c
  u8 b11d; // 0x11d
  u8 b11e; // 0x11e
  u8 b11f; // 0x11f
  u8 b120; // 0x120
  i8 b121; // 0x121
  union {
    struct {
      u16 b122_0 : 1; // 0x122:0, 0, 0, 0, 0, 0, 0, 0
      u16 transform_type : 2; // 0x122:1, 1, 1, 1, 1, 1, 1, 1, bits 1-2
      u16 b122_3 : 1; // 0x122:3, 3, 3, 3, 3, 3, 3, 3, bit 3
      u16 b122_4 : 1; // 0x122:4, 4, 4, 4, 4, 4, 4, 4, bit 4
      u16 b122_5 : 1; // 0x122:5, 5, 5, 5, 5, 5, 5, 5, bit 5
      u16 b122_6 : 1; // 0x122:6, 6, 6, 6, 6, 6, 6, 6, bit 6
      u16 b122_7 : 1; // 0x122:7, 7, 7, 7, 7, 7, 7, 7, bit 7
      u16 b122_8 : 1; // 0x122:8, 8, 8, 8, 8, 8, 8, 8, bit 8
      u16 b122_9 : 1; // 0x122:9, 9, 9, 9, 9, 9, 9, 9, bit 9
      u16 b122_10 : 1; // 0x122:10, 10, 10, 10, 10, 10, 10, 10, bit 10
    };
    u16 b122; // 0x122
  };
  u8 b124; // 0x124
  u8 pad_125[0x126 - 0x125];
  u16 torpedo_type : 3; // 0x126:0, 0, 0, 0, 0, 0, 0, 0
  f32 scale; // 0x128
};
