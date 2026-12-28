#pragma once

#include "../nu2api/nucore/common.h"
#include "bolttypekw_s.h"

struct GIZMOSYS_s;
struct nugscn_s;

struct BTWorld_s {
  u8 pad0[0x138];
  i32 i138; // 0x138
  u8 pad13c[0x140 - 0x13c];
  nugscn_s *current_gscn; // 0x140
  u8 pad144[0x2b0c - 0x144];
  struct GIZMOSYS_s *gizmo_sys; // 0x2b0c
  u8 pad2b10[0x4c28 - 0x2b10];
  BoltTypeKw_s bolt_types[8]; // 0x4c28
};
