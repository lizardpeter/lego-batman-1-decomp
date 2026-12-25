#pragma once
// What other files use of nu2api/numath/nutrig_gen.cpp.

#include "../nucore/common.h"

u16 NuAngAtanQuadrant(f32 dx, f32 dy);
u16 NuAngAtanQuadrantInterp(f32 dx, f32 dy);
extern "C" i32 NuAngSub(i32 a, i32 b);
f32 NuPowCached(f32 base, f32 exponent);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
