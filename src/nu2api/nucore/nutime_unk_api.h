#pragma once
// What other files use of nu2api/nucore/nutime_unk.cpp.

#include "common.h"

struct nutime_s;

extern "C" void NuTimeGet(nutime_s *t);
extern "C" void NuTimeSub(nutime_s *t, nutime_s *a, nutime_s *b);
extern "C" f32 NuTimeSeconds(nutime_s *t);
