#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct AiAlertPacket;

struct AiAlertObj {
  AiAlertObj *owner;   // 0x0, the object itself
  AiAlertPacket *ai;   // 0x4
  char pad8[0x54 - 8]; // 0x8
  struct {
    char pad0[4];
    u32 : 19;
    u32 untargetable : 1; // 0x4 bit 19
    u32 : 12;
    char pad8[0x24 - 8];
    struct {
      char pad0[0x13c];
      u32 flags;
    } *p;
  } *p54; // 0x54
  u8 pad_58[0x5a - 0x58];
  u16 facing;                 // 0x5a
  nuvec_s position;           // 0x5c
  char pad68[0x80 - 0x68];    // 0x68
  nuvec_s collision_position; // 0x80
  u8 pad_8c[0x194 - 0x8c];
  f32 upper_y; // 0x194
  u8 pad_198[0x1a0 - 0x198];
  f32 lower_y; // 0x1a0
  u8 pad_1a4[0x1dc - 0x1a4];
  f32 radius; // 0x1dc
  u8 pad_1e0[0x1f8 - 0x1e0];
  u32 flags1f8; // 0x1f8
  union {
    u32 flags1fc; // 0x1fc
    struct {
      u32 : 7;
      u32 is_player : 1; // 0x1fc:7, bit 7
      u32 : 4;
      u32 is_character : 1; // 0x1fc:12, bit 12
    };
  };
  u8 pad_200[0x230 - 0x200];
  f32 view_distance;           // 0x230
  f32 hear_distance;           // 0x234
  f32 max_view_height;         // 0x238
  f32 min_view_height;         // 0x23c
  f32 ai_visibility_extension; // 0x240
  char pad244[0x259 - 0x244];  // 0x244
  u8 object_id;                // 0x259
  u8 pad_25a[0x270 - 0x25a];
  u64 awareness; // 0x270
  u8 pad_278[0x9db - 0x278];
  union {
    u8 character_context; // 0x9db
    char context;         // 0x9db
  };
  u8 pad_9dc[0x13c8 - 0x9dc];
  u64 seen_opponents;       // 0x13c8
  u64 excluded_opponents;   // 0x13d0
  AiAlertObj *alert_target; // 0x13d8
  f32 alert_timer;          // 0x13dc
  u8 pad_13e0[0x140c - 0x13e0];
  u32 : 15;
  u32 made_noise : 1; // 0x140c:15, bit 15
  u32 : 12;
  u32 players_only : 1; // 0x140c:28, bit 28
  u32 : 2;
  u32 sees_hidden : 1; // 0x140c:31, bit 31
  u32 : 2;
  u32 prefers_players : 1; // 0x1410:2, bit 2
  u32 : 2;
  u32 cannot_be_seen : 1; // 0x1410:5, bit 5
  u8 pad_1414[0x1418 - 0x1414];
  u32 : 7;
  u32 shares_opponents : 1; // 0x1418:7, bit 7
  u8 pad_141c[0x15b0 - 0x141c];
  i16 id; // 0x15b0
  u8 pad_15b2[0x15b6 - 0x15b2];
  i16 portal_room; // 0x15b6
  u8 pad_15b8[0x15e8 - 0x15b8];
  AiAlertObj *forced_opponent; // 0x15e8
  u8 pad_15ec[0x15f0 - 0x15ec];
};
