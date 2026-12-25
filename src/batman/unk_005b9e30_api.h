#pragma once
// What other files use of batman/unk_005b9e30.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct WORLDINFO_s;

void Lever_Release(GameObject_s *obj);
void Lever_MoveCode(WORLDINFO_s *world, GameObject_s *object);
