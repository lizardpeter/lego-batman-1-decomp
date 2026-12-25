#pragma once
// What other files use of gameapi/scoremultiplier_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;

void ScoreMultiplier_IncrementMultiplier(GameObject_s *object, i32 amount,
                                         i32 max, f32 time);
void ScoreMultiplier_DrawGameMessage(GameObject_s *object, GameObject_s *other);
