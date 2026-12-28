#pragma once

#include "../nu2api/nucore/common.h"
#include "cheat_types.h"
#include "gameapi_types.h"

struct CHEATENTRY_s;

struct CHEATENTRY_s;
typedef struct CHEATSYSTEM_s {
  union {
    CHEATENTRY_s *cheats; // 0x0
    char **entries; // 0x0
    CHEATENTRY_s *cheats_0; // 0x0
  };
  i32 cheats_count; // 0x4
  i32 i08; // 0x8
  u8 pad_c[0x10 - 0xc];
  unsigned __int64 flags; // 0x10
} CHEATSYSTEM_s;
