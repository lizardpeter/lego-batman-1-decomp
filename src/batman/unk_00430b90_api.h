#pragma once
// What other files use of batman/unk_00430b90.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Sys004316f0;
struct Src00430f60;

i32 FreezePlayer(GameObject_s *obj, f32 amount, GameObject_s *attacker);
i32 List00430f60Add(Sys004316f0 *l, Src00430f60 *src);
void FUN_004317e0(GameObject_s *obj, f32 dt);
