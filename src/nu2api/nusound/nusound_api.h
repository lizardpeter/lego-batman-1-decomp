#pragma once
// PC sound entry points (batman/pc/nusound.cpp).

#include "../nucore/common.h"

#include "../../batman/pc/nusound_api.h"

struct nupad_s;

void NuSoundAddRumble(nupad_s *pad, f32 duration, i32 amount, f32 unk,
                      f32 strength);
