#pragma once

// The generic filters' constructors, for the files that inline them
// (nupostfilter.h).

#include "nupostfilter_inl.h"

inline NuMotionAccumFilterGen::NuMotionAccumFilterGen() {
  f10 = 0;
  blend = 1.0f;
  f18 = 0.0f;
  frames = 1;
  mode = 0;
  current_frame = 0;
  b28 = false;
  b29 = false;
}
inline NuSpeedBlurFilterGen::NuSpeedBlurFilterGen() {}
inline NuDeferredFilterGen::NuDeferredFilterGen() {
  enabled = false;
  i38 = 0;
  f3c = 0.0f;
}
inline NuEdgeAAFilterGen::NuEdgeAAFilterGen() {}
