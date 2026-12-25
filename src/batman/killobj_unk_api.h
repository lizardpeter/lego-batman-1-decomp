#pragma once
// What other files use of batman/killobj_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct nuvec_s;

i32 KillPlayer(GameObject_s *obj, i32 a, i32 force, nuvec_s *pos);
