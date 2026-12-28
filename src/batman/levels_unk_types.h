#pragma once

// Types of levels_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct nugscn_s;
struct LEVELSPLINE {
  struct nugscn_s **scene;
  const char *name;
  u16 min_points;
  u16 max_points;
  i16 level;
  i16 area;
};

typedef struct LEVELOBJECT {
  union {
    u8 kind;   // 0x0
    i8 kind_0; // 0x0
  };
  u8 use_alpha;   // 0x1
  u16 reflection; // 0x2
  char *name;     // 0x4
} LEVELOBJECT;
