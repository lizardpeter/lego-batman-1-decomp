#pragma once

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct NURND_VERTEX3D {
  NUVEC position;
  NUVEC normal;
  u32 colour;
  f32 u, v;
};
