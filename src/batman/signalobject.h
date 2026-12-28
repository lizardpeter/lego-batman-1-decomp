#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct CHARACTERMODEL_s;
struct SignalPad;
struct SignalSuit;
struct numtx_s;

struct SignalObject {
  u8 pad0[0x50];
  CHARACTERMODEL_s *model; // 0x50
  u8 pad54[0x80 - 0x54];
  nuvec_s position; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  u8 pad200[0x246 - 0x200];
  u16 h246; // 0x246
  u8 pad248[0x24d - 0x248];
  u8 f24d; // 0x24d
  u8 pad24e[0x48c - 0x24e];
  u32 capabilities; // 0x48c
  u8 pad490[0x98c - 0x490];
  f32 context_timer; // 0x98c
  u8 pad990[0x998 - 0x990];
  f32 context_duration; // 0x998
  u8 pad99c[0x9bc - 0x99c];
  numtx_s *signal; // 0x9bc
  u8 pad9c0[0x9c4 - 0x9c0];
  numtx_s *f9c4; // 0x9c4
  u8 pad9c8[0x9ca - 0x9c8];
  u16 h9ca; // 0x9ca
  u8 pad9cc[0x9d0 - 0x9cc];
  i16 context_animation; // 0x9d0
  u8 pad9d2[0x9db - 0x9d2];
  signed char context; // 0x9db
  u8 pad9dc[0x9e4 - 0x9dc];
  u32 context_flags; // 0x9e4
  u8 pad9e8[0x112c - 0x9e8];
  SignalPad *pad; // 0x112c
  u8 pad1130[0x1144 - 0x1130];
  SignalSuit *suit; // 0x1144
  u8 pad1148[0x15b0 - 0x1148];
  i16 character_id; // 0x15b0
  u8 pad15b2[0x15b8 - 0x15b2];
  i16 platform_id; // 0x15b8
};
