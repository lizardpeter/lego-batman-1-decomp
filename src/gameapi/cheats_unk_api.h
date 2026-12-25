#pragma once
// What other files use of gameapi/cheats_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CHEAT_s;

i32 Cheat_SetOn(CHEAT_s *cheat, i32 on, i32 unused);
i32 Cheat_IsOn(CHEAT_s *cheat);
void UnlockCheat(i32 cheat);
i32 CheatUnlocked(i32 cheat);
