#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "gizturret_s.h"

struct GIZTURRET_s;

struct Unk004fcca0Anim;
typedef struct GIZTURRETSYS_s {
  union {
    GIZTURRET_s *turrets; // 0x0
    Unk004fcca0Anim *items; // 0x0
  };
  void *pool; // 0x4
  u16 count; // 0x8
  u16 max; // 0xa
  i8 opponent_cursor; // 0xc
  u8 pad_d[0x10 - 0xd];
} GIZTURRETSYS_s;
