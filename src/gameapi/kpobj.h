#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "gameapi_types.h"

struct KpCharData;
struct KpModel;

struct KpObj {
  u32 pad0[2];
  u32 packet[(0x50 - 8) / 4]; // 0x08
  KpModel *model;             // 0x50
  KpCharData *cd;             // 0x54
  u32 pad58[(0x68 - 0x58) / 4];
  f32 vx, vy, vz; // 0x68
  u32 pad74[(0xb8 - 0x74) / 4];
  numtx_s world; // 0xb8
  u32 pad0f8[(0x530 - 0xf8) / 4];
  u32 light_data[1]; // 0x530
  u32 pad534[(0x9d8 - 0x534) / 4];
  u16 pad9d8;
  u8 pad9da;
  i8 b9db; // 0x9db
  u32 pad9dc[(0x128c - 0x9dc) / 4];
  f32 rvx, rvy, rvz; // 0x128c
  u32 pad1298[(0x1584 - 0x1298) / 4];
  u32 layers1584; // 0x1584
};
