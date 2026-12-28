#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct nuvec_s;

struct HatAddPart {
  void *matrix;
  u32 pad4;
  nuvec_s *velocity;
  u32 padc_0;
  u32 padc_1;
  f32 f14;
  f32 f18;
  f32 gravity;
  u32 pad20;
  char *special;
  u32 pad28;
  u32 flags;
  u32 pad30_0;
  u32 pad30_1;
  u32 pad30_2;
  void (*f3c)(void *);
  void (*f40)(void *);
  u32 pad44;
  void (*f48)(void *);
  u32 pad4c;
  void (*f50)(void *);
  u32 pad54;
  void (*f58)(void *);
  u32 pad5c_0;
  u32 pad5c_1;
  u32 pad5c_2;
  u32 pad5c_3;
  u32 pad5c_4;
  u32 pad5c_5;
  u32 pad5c_6;
  u32 pad5c_7;
  u32 pad5c_8;
  u32 pad5c_9;
  u32 pad5c_10;
  u32 pad5c_11;
  u32 pad5c_12;
  u32 pad5c_13;
  u32 pad5c_14;
  u32 pad5c_15;
  f32 time_step;
  u32 owner_byte;
  u32 pada4_0;
  u32 pada4_1;
  u32 pada4_2;
  u32 pada4_3;
  u32 pada4_4;
  u32 pada4_5;
  u32 pada4_6;
  u32 pada4_7;
  u32 pada4_8;
  u32 pada4_9;
  u32 pada4_10;
  u32 pada4_11;
  u8 fd4;
  u8 padd5a;
  u8 padd5b;
  u8 padd5c;
};
