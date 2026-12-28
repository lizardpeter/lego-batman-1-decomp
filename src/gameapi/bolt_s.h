#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct BoltTypeKw_s;
struct GameObject_s;

struct BOLT_s {
  BoltTypeKw_s *type;
  GameObject_s *owner; // 0x04
  u8 pad8[0x88 - 8];
  nuvec_s position; // 0x88
  u8 pad94[0xa0 - 0x94];
  nuvec_s velocity; // 0xa0
  u8 padac[0x100 - 0xac];
  u16 platform_id; // 0x100
  u8 pad102[0x106 - 0x102];
  i8 b106; // 0x106
  u8 pad107[0x120 - 0x107];
  nuvec_s normal; // 0x120
};
