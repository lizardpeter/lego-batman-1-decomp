#pragma once
// What other files use of nu2api/nu3d/unk_007040c0.cpp.

#include "../nucore/common.h"

struct Cam00705500;
struct PCEffectTexView;
struct Unk006fe540Shaders;
struct Unk706d40Light;
struct Unk7150Ctl;

void FUN_00706c90(char *p, Unk006fe540Shaders *);
void FUN_00706d40(Unk706d40Light *light, PCEffectTexView *tex6,
                  PCEffectTexView *tex2, PCEffectTexView *tex0);
void FUN_00707150(Unk7150Ctl *p, i32 level);
extern "C" void NuOcclusionManagerBeginFrame(void);
Cam00705500 *NuDynamicLightAlloc(void);
