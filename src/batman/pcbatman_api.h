#pragma once
// What other files use of batman/pcbatman.cpp.

#include "../nu2api/nucore/common.h"

struct nupad_s;

i32 PcControlUpdate(nupad_s *first, nupad_s *second, f32 elapsed);
void PcControlInit(i32 a, i32 b, i32 c, u8 d);
