#pragma once

#include "../nu2api/nucore/common.h"
#include "gameapi_types.h"

// The part of BACKDROP_s from +0x4b0: the live node list and the scroll state.
struct BDSCROLL_s {
  u8 list[8];
  f32 velx, vely, velz;
  f32 posx, posy, posz;
};
