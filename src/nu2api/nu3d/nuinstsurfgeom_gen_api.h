#pragma once
// What other files use of nu2api/nu3d/nuinstsurfgeom_gen.cpp.

#include "../nucore/common.h"

struct AnimHdrView;
union DWA_CURVE_CELL;
struct NUANIM_TIME2;

extern "C" void NuPause(i32 paused);
extern "C" f32 NuAnimCurve2CalcValEx(DWA_CURVE_CELL *curve, NUANIM_TIME2 *time,
                                     u32 format);
void NuAnimDataCalcTimeV2(AnimHdrView *animation, f32 frame,
                          NUANIM_TIME2 *time);
