#pragma once
// What other files use of batman/cable_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CABLE_s;
struct GameObject_s;

CABLE_s *CreateCable(GameObject_s *source, GameObject_s *target, i32 sfx,
                     u8 flags);
