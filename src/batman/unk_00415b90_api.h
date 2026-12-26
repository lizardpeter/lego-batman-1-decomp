#pragma once
// What other files use of batman/unk_00415b90.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct EXPLOSION;
struct Unk415bc0Obj;
struct nuvec_s;

i32 PlayerItems_GetSlotValue(GameObject_s *obj, i32 fallback);
EXPLOSION *Detonate(nuvec_s *position, i32 flags, f32 radius);
