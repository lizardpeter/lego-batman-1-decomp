#pragma once
// What other files use of batman/game_deb_unk.cpp.

#include "../nu2api/nucore/common.h"

struct nuvec_s;

extern "C" i32 DebrisSingleTorusCollisionCheckScaleYFlag(iptr key_index,
                                                         nuvec_s *position,
                                                         f32 radius,
                                                         f32 y_scale, u8 flags);
extern "C" i32 DebrisSingleCollisionCheckScaleYFlag(iptr key_index,
                                                    nuvec_s *position,
                                                    f32 radius, f32 y_scale,
                                                    u8 flags);
extern "C" i32 LookupDebrisEffect(char *name);
