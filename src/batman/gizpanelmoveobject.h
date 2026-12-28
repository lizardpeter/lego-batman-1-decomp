#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct GizPanelMoveFlags;
struct GizPanelMoveModel;
struct GizPanelMovePad;

typedef struct GIZPANEL_s {
  u8 pad_0[0x40 - 0x0];
  char name[0x10];  // 0x40
  nuvec_s position; // 0x50
  u16 y_rotation;   // 0x5c
  u8 pad_5e[0x61 - 0x5e];
  u8 model_variant; // 0x61
  union {
    struct {
      u8 b62_0 : 1;       // 0x62:0
      u8 output : 1;      // 0x62:1, bit 1
      u8 b62_2 : 1;       // 0x62:2, bit 2
      u8 b62_3 : 1;       // 0x62:3, bit 3
      u8 b62_4 : 1;       // 0x62:4, bit 4
      u8 hide_base : 1;   // 0x62:5, bit 5
      u8 hide_target : 1; // 0x62:6, bit 6
      u8 baddie : 1;      // 0x62:7, bit 7
    };
    u8 flags; // 0x62
  };
  u8 alt_model : 1;       // 0x63:0
  u8 no_shadow_reset : 1; // 0x63:1, bit 1
  u8 legacy : 1;          // 0x63:2, bit 2
  f32 f_64;               // 0x64
  f32 f68;                // 0x68
  f32 f_6c;               // 0x6c
  nuvec_s target_offset;  // 0x70
  u16 arm_pitch;          // 0x7c
  u16 arm_roll;           // 0x7e
  u16 arm_x_rotation;     // 0x80
  u16 target_pitch;       // 0x82
  u16 target_roll;        // 0x84
  i16 platform_id;        // 0x86
  f32 activation_time;    // 0x88
  f32 target_scale;       // 0x8c
  f32 anim_time;          // 0x90
} GIZPANEL;

struct GizPanelMoveObject {
  u8 pad0[0x50];            // 0x0
  GizPanelMoveModel *model; // 0x50
  GizPanelMoveFlags *f54;   // 0x54
  u8 pad_58[0x5a - 0x58];
  u16 h5a;               // 0x5a
  nuvec_s position;      // 0x5c
  u8 pad68[0x80 - 0x68]; // 0x68
  nuvec_s coll_pos;      // 0x80
  u8 pad_8c[0x1dc - 0x8c];
  f32 radius; // 0x1dc
  u8 pad_1e0[0x1fc - 0x1e0];
  u32 flags1fc; // 0x1fc
  u8 pad_200[0x24c - 0x200];
  u8 player_index; // 0x24c
  u8 pad_24d[0x988 - 0x24d];
  f32 use_time;  // 0x988
  f32 anim_time; // 0x98c
  u8 pad_990[0x9bc - 0x990];
  GIZPANEL *panel; // 0x9bc
  i32 f9c0;        // 0x9c0
  i32 f9c4;        // 0x9c4
  u8 pad_9c8[0x9d0 - 0x9c8];
  i16 context_animation; // 0x9d0
  u8 pad_9d2[0x9d9 - 0x9d2];
  u8 f9d9; // 0x9d9
  u8 pad_9da[0x9db - 0x9da];
  union {
    signed char context; // 0x9db
    char v9db;           // 0x9db
  };
  u8 pad_9dc[0x112c - 0x9dc];
  GizPanelMovePad *pad; // 0x112c
  u8 pad_1130[0x11e4 - 0x1130];
  f32 f11e4; // 0x11e4
  u8 pad_11e8[0x1240 - 0x11e8];
  f32 panel_delay; // 0x1240
  u8 pad_1244[0x130c - 0x1244];
  u32 flags130c; // 0x130c
  u32 flags1310; // 0x1310
  u8 pad_1314[0x15b0 - 0x1314];
  i16 character_id; // 0x15b0
  u8 pad_15b2[0x15b4 - 0x15b2];
};
