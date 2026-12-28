#pragma once

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct CUTSCENEPLAYEROBJ_s {
  nuhspecial_s special; // 0x00
  u8 flags;             // 0x0c: 1 show, 2 hide, 4 anim end
  u8 padd[3];
};
