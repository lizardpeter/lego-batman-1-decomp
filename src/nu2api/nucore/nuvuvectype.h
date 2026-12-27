#pragma once

#include "common.h"

// Four floats without the alignment, passed to the curve and circle primitives.
struct _vuv_s {
  f32 x, y, z, w;
};
