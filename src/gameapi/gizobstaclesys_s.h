#pragma once

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/common.h"
#include "gizmo_unk.h"
#include "gizobstacle_unk.h"

struct GIZMO_s;
struct GIZOBSTACLE_s;

struct GIZOBSTACLE_s;
typedef struct GIZOBSTACLESYS_s {
  union {
    GIZOBSTACLE *obstacles; // 0x0
    GIZOBSTACLE_s *slots; // 0x0
  };
  GIZMO **p4; // 0x4, active gizmos
  u16 count; // 0x8
  u16 max; // 0xa
  u16 active_count; // 0xc
  u8 pad_e[0x10 - 0xe];
  void *pool; // 0x10
} GIZOBSTACLESYS;
