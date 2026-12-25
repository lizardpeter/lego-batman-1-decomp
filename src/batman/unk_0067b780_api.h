#pragma once
// What other files use of batman/unk_0067b780.cpp.

#include "../nu2api/nucore/common.h"

struct FadeGrpFull;
struct FadeSource;
struct numtx_s;
struct nuvec_s;

extern "C" FadeGrpFull *NuFadeObjCreateMtx(FadeSource *source,
                                           numtx_s *matrices, i16 count,
                                           f32 near_distance, f32 far_distance,
                                           i32 flags);
extern "C" void NuFadeObjUpdateArray(nuvec_s **positions);
