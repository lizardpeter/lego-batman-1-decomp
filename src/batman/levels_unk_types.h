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
  u8 kind;
  u8 pad_01;
  u16 reflection;
  char *name;
} LEVELOBJECT;
