#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

struct ClimbInfo_s;

struct ClimbObj_s {
  u8 pad0[0x9d0];
  i16 s9d0;
  u8 pad9d2[0x112c - 0x9d2];
  ClimbInfo_s *info; // 0x112c
};
