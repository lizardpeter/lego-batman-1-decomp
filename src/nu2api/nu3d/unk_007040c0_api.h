#pragma once
// What other files use of nu2api/nu3d/unk_007040c0.cpp.

#include "../nucore/common.h"

struct Cam00705500;
struct PCEffectTexView;
struct Unk006fe540Shaders;
struct Unk706d40Light;
struct Unk7150Ctl;
struct nucamera_s;
struct nuvec4_s;

void FUN_00706c90(char *p, Unk006fe540Shaders *);
void FUN_00706d40(Unk706d40Light *light, PCEffectTexView *tex6,
                  PCEffectTexView *tex2, PCEffectTexView *tex0);
void FUN_00707150(Unk7150Ctl *p, i32 level);
extern "C" void NuOcclusionManagerBeginFrame(void);
Cam00705500 *NuDynamicLightAlloc(void);
void PostShadowComputeFrustumCube(const nucamera_s *camera, nuvec4_s *corners,
                                  nuvec4_s *plane);
i32 PostShadowComputePlanes(const nuvec4_s *direction, const nuvec4_s *corners,
                            nuvec4_s *planes);
void PostShadowComputeCapsule(const nuvec4_s *direction,
                              const nuvec4_s *corners, nuvec4_s *center,
                              nuvec4_s *endpoint, f32 *radius);
