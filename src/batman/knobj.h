#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"
#include "batman_types.h"

struct KnCharData;
struct KnModel;

struct KnObj {
  u32 pad0[2];
  u32 packet[(0x50 - 8) / 4]; // 0x08
  KnModel *model;             // 0x50
  KnCharData *cd;             // 0x54
  u32 pad58[(0x68 - 0x58) / 4];
  f32 vx, vy, vz; // 0x68
  u32 pad74[(0x80 - 0x74) / 4];
  nuvec_s pos80; // 0x80
  u32 pad8c[(0xb8 - 0x8c) / 4];
  numtx_s world; // 0xb8
  u32 pad0f8[(0x22c - 0xf8) / 4];
  f32 speed; // 0x22c
  u32 pad230[(0x530 - 0x230) / 4];
  u32 light_data[1]; // 0x530
  u32 pad534[(0x9d8 - 0x534) / 4];
  u16 pad9d8;
  u8 pad9da;
  i8 b9db; // 0x9db
  u32 pad9dc[(0x128c - 0x9dc) / 4];
  f32 rvx, rvy, rvz; // 0x128c
  u32 pad1298[(0x140c - 0x1298) / 4];
  u32 f140c; // 0x140c
  u32 pad1410[(0x1418 - 0x1410) / 4];
  u32 f1418; // 0x1418
  u32 pad141c[(0x1574 - 0x141c) / 4];
  u32 f1574; // 0x1574
  u32 pad1578[(0x1584 - 0x1578) / 4];
  u32 layers1584; // 0x1584
  u32 pad1588[(0x1590 - 0x1588) / 4];
  u8 b1590; // 0x1590
  u8 pad1591[3];
  u32 pad1594[(0x15b0 - 0x1594) / 4];
  i16 s15b0; // 0x15b0
};
