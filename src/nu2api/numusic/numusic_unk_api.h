#pragma once
// What other files use of nu2api/numusic/numusic_unk.cpp.

#include "../nucore/common.h"

void Unk_00539210(...);
int NuSoundInitV(union variptr_u *cursor, union variptr_u end,
                 int device_parameter, int token, ...);
extern "C" i32 NuSoundPlayStereoV(i32 token, ...);
