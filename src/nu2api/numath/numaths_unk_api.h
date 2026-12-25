#pragma once
// What other files use of nu2api/numath/numaths_unk.cpp.

#include "../nucore/common.h"

struct nuvec_s;

extern "C" f32 NuVecXZDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" f32 NuPow(f32 x, f32 y);
