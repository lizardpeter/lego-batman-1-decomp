#pragma once
// What other files use of batman/creaturecrate_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;

i32 KillGameObject(GameObject_s *obj, i32 reason, i32 unused);
i32 StunGameObject(GameObject_s *obj, GameObject_s *att, f32 duration,
                   i32 flags);
