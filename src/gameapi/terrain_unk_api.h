#pragma once
// What other files use of gameapi/terrain_unk.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;

WORLDINFO_s *WorldInfo_CurrentlyActive(void);
WORLDINFO_s *WorldInfo_CurrentlyLoading(void);
void WorldInfo_Dump(WORLDINFO_s *world);
i32 FUN_005c9620(WORLDINFO_s *world, i32 level_index);
void FUN_005c9860(i32);
