#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"

struct CHARACTERMODEL_s;

typedef struct GCDATA_s {
  i32 (*make_layer_list)(struct CHARACTERMODEL_s *model, i16 *layers, u32 mask);
  char pad_4[28];
  f32 f_20;
  f32 f_24;
  f32 f_28;
  f32 f_2c;
  i32 f_30;
  char pad_34[24];
  f32 f_4c;
  f32 f_50;
  f32 f_54;
  f32 f_58;
  char pad_5c[16];
  u32 f_6c;
  char pad_70[8];
  f32 f_78;
  f32 f_7c;
  f32 f_80;
  f32 f_84;
  char pad_88[16];
  u32 f_98;
  char pad_9c[4];
  f32 f_a0;
  char pad_a4[4];
  f32 f_a8;
  f32 f_ac;
  f32 f_b0;
  f32 f_b4;
  f32 f_b8;
  char pad_bc[4];
  f32 f_c0;
  f32 f_c4;
  f32 f_c8;
  f32 f_cc;
  f32 f_d0;
  f32 f_d4;
  f32 f_d8;
  char pad_dc[4];
  f32 f_e0;
  f32 f_e4;
  f32 f_e8;
  f32 f_ec;
  f32 f_f0;
  char pad_f4[4];
  f32 f_f8;
  f32 f_fc;
  f32 f_100;
  f32 f_104;
  f32 f_108;
  f32 f_10c;
  f32 f_110;
  f32 f_114;
  f32 f_118;
  char pad_11c[4];
  f32 f_120;
  f32 f_124;
  f32 f_128;
  char pad_12c[12];
  f32 f_138;
  char pad_13c[16];
  u32 flags_lo : 13; // 0x14c
  u32 floating : 1;
  u32 flying : 1;
  u32 flags_hi : 17;
  char pad_150[4];
  i32 f_154;
  i32 f_158;
  i32 f_15c;
  i32 f_160;
  i32 f_164;
  char pad_168[4];
  f32 f_16c;
  f32 f_170;
  char pad_174[12];
  f32 f_180;
  f32 f_184;
  char pad_188[8];
  i16 f_190[(0x22a - 0x190) / 2];
  i8 f_22a;
  i8 weapon; // 0x22b
  i8 f_22c[0x240 - 0x22c];
} GCDATA;
