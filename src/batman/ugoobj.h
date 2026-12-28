#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/gamelib/sockposition_s.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct COINPACKET_s;
struct SOCKPOSITION_s;
struct UgoCharData;
struct UgoGroup;

struct UgoLocator {
  u8 pad0[0x30 - 0x0];
  nuvec_s pos; // 0x30
  u8 pad1[0x40 - 0x3c];
};

struct UgoObj {
  u8 pad0[0x50 - 0x0];
  char *p50;       // 0x50
  UgoCharData *cd; // 0x54
  u8 pad1[0x5c - 0x58];
  nuvec_s position; // 0x5c
  nuvec_s velocity; // 0x68
  u8 pad2[0x80 - 0x74];
  nuvec_s v80; // 0x80
  nuvec_s v8c; // 0x8c
  u8 pad3[0xa8 - 0x98];
  f32 scale; // 0xa8
  u8 pad4[0x190 - 0xac];
  nuvec_s upper_position; // 0x190
  u8 pad5[0x1dc - 0x19c];
  f32 radius; // 0x1dc
  f32 height; // 0x1e0
  u8 pad6[0x1f8 - 0x1e4];
  u32 : 10;
  u32 b1f8_10 : 1; // 0x1f8
  u32 : 7;
  u32 b1f8_18 : 1;
  u32 : 0;
  u32 b1fc_0 : 1; // 0x1fc
  u32 : 1;
  u32 b1fc_2 : 1;
  u32 : 4;
  u32 b1fc_7 : 1;
  u32 : 4;
  u32 b1fc_12 : 1;
  u32 : 1;
  u32 jumping : 1;
  u32 : 0;
  u8 pad7[0x24a - 0x200];
  i16 platform;    // 0x24a
  i8 player_index; // 0x24c
  i8 b24d;         // 0x24d
  u8 pad8[0x254 - 0x24e];
  u8 drawn; // 0x254
  u8 pad9[0x257 - 0x255];
  u8 dead; // 0x257
  u8 pad10[0x259 - 0x258];
  u8 index; // 0x259
  u8 pad11[0x3d4 - 0x25a];
  UgoGroup *group; // 0x3d4
  u8 pad12[0x870 - 0x3d8];
  SOCKPOSITION_s sock; // 0x870
  u8 pad13[0x9d9 - 0x8a8];
  u8 b9d9; // 0x9d9
  u8 pad14[0x9db - 0x9da];
  i8 context; // 0x9db
  u8 pad15[0x9e8 - 0x9dc];
  f32 f9e8; // 0x9e8
  u8 pad16[0x9ed - 0x9ec];
  u8 b9ed; // 0x9ed
  u8 pad17[0x9f4 - 0x9ee];
  u8 sock_angles[4]; // 0x9f4
  u8 pad18[0xb88 - 0x9f8];
  struct COINPACKET_s *coin_packet; // 0xb88
  u8 pad19[0xb98 - 0xb8c];
  UgoLocator locator[21]; // 0xb98
  u8 pad20[0x10f0 - 0x10d8];
  nuvec_s screen_position; // 0x10f0
  u8 pad21[0x112c - 0x10fc];
  char *pad112c;                 // 0x112c
  SOCKPOSITION_s *previous_sock; // 0x1130
  u8 pad22[0x1158 - 0x1134];
  void *p1158; // 0x1158
  u8 pad23[0x11d0 - 0x115c];
  f32 f11d0; // 0x11d0
  u8 pad24[0x11f4 - 0x11d4];
  f32 f11f4; // 0x11f4
  f32 f11f8; // 0x11f8
  f32 f11fc; // 0x11fc
  f32 f1200; // 0x1200
  u8 pad25[0x120c - 0x1204];
  f32 f120c; // 0x120c
  u8 pad26[0x1260 - 0x1210];
  f32 arrow_blend; // 0x1260
  u8 pad27[0x1278 - 0x1264];
  f32 f1278; // 0x1278
  u8 pad28[0x1284 - 0x127c];
  f32 f1284;              // 0x1284
  f32 f1288;              // 0x1288
  nuvec_s reset_velocity; // 0x128c
  u8 pad29[0x130a - 0x1298];
  u16 looping_sfx; // 0x130a
  union {
    u32 flags130c;
    struct {
      u32 : 5;
      u32 b130c_5 : 1;
    };
  }; // 0x130c
  u32 : 1;
  u32 b1310_1 : 1; // 0x1310
  u32 : 0;
  u8 pad30[0x133c - 0x1314];
  f32 f133c; // 0x133c
  u8 pad31[0x137c - 0x1340];
  void *movement_spline; // 0x137c
  u8 pad32[0x13c4 - 0x1380];
  void *p13c4; // 0x13c4
  u8 pad33[0x13e4 - 0x13c8];
  f32 f13e4; // 0x13e4
  u8 pad34[0x140c - 0x13e8];
  u32 b140c_0 : 5; // 0x140c
  u32 : 13;
  u32 b140c_18 : 1;
  u32 : 7;
  u32 b140c_26 : 1;
  u32 b140c_27 : 1;
  u32 : 3;
  u32 b140c_31 : 1;
  u8 pad35[0x1414 - 0x1410];
  union {
    u32 flags1414;
    struct {
      u32 : 5;
      u32 b1414_5 : 1;
      u32 b1414_6 : 1;
      u32 b1414_7 : 1;
      u32 b1414_8 : 1;
      u32 : 2;
      u32 b1414_11 : 1;
      u32 : 18;
      u32 b1414_30 : 1;
    };
  }; // 0x1414
  u32 : 16;
  u32 b1418_16 : 1; // 0x1418
  u8 pad36[0x152c - 0x141c];
  f32 collision_scale; // 0x152c
  u8 pad37[0x1534 - 0x1530];
  f32 f1534; // 0x1534
  u8 pad38[0x153c - 0x1538];
  f32 death_timer; // 0x153c
  f32 death_delay; // 0x1540
  u8 pad39[0x154c - 0x1544];
  f32 flicker_time; // 0x154c
  u8 pad40[0x1560 - 0x1550];
  f32 scale_override; // 0x1560
  u8 pad41[0x15b0 - 0x1564];
  i16 type15b0; // 0x15b0
  u8 pad42[0x15b6 - 0x15b2];
  i16 room; // 0x15b6
  u8 pad43[0x15c1 - 0x15b8];
  u8 b15c1; // 0x15c1
  u8 pad44[0x15f4 - 0x15c2];
  void (*move_fn)(UgoObj *object); // 0x15f4
  u8 pad45[0x1604 - 0x15f8];
  f32 ai_elapsed;         // 0x1604
  nuvec_s saved_position; // 0x1608
  f32 ai_vvel;            // 0x1614
  u8 pad46[0x1628 - 0x1618];
  u8 *trigger_set; // 0x1628
  u8 pad47[0x1648 - 0x162c];
};
