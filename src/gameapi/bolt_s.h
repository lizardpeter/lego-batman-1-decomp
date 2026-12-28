#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct BoltTypeKw_s;
struct GameObject_s;

struct GizForceBoltOwner;
struct BOLT_s {
  BoltTypeKw_s *type; // 0x0
  union {
    GameObject_s *owner; // 0x4
    GizForceBoltOwner *owner_4; // 0x4
  };
  u8 pad8[0x88 - 8]; // 0x8
  nuvec_s position; // 0x88
  u8 pad_94[0xa0 - 0x94];
  nuvec_s velocity; // 0xa0
  nuvec_s direction; // 0xac
  u8 pad_b8[0x100 - 0xb8];
  u16 platform_id; // 0x100
  u8 pad_102[0x103 - 0x102];
  u8 type_id; // 0x103
  u8 pad_104[0x106 - 0x104];
  i8 b106; // 0x106
  u8 pad_107[0x120 - 0x107];
  nuvec_s normal; // 0x120
};
