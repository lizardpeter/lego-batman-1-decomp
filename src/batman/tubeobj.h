#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct TubeCharModel;
struct nuvec_s;

struct TubeObj {
  u8 pad0[0x54];
  TubeCharModel *model; // 0x54
  u8 pad58[0x80 - 0x58];
  nuvec_s pos; // 0x80
  u8 pad8c[0x1fc - 0x8c];
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  u8 pad204[4];
  f32 move_z; // 0x208
  u8 pad20c[0x257 - 0x20c];
  u8 dead; // 0x257
  u8 pad258;
  u8 object_id; // 0x259
  u8 pad25a[0x8b4 - 0x25a];
  nuvec_s contact_normal; // 0x8b4
  u8 pad8c0[0x13c4 - 0x8c0];
  nuvec_s *context_target; // 0x13c4
  u8 pad13c8[0x15b0 - 0x13c8];
  i16 id; // 0x15b0
  u8 pad15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  u8 pad15c1[0x1648 - 0x15c1];
};
