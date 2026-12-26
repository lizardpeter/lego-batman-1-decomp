#pragma once
// What other files use of nu2api/nu3d/nurndrstat_android_unk.cpp.

#include "../nucore/common.h"

struct SCREENGRAB_TILE_PARAMS;
struct SceNumtx;
struct debris_info_s;
struct nuhspecial_s;
struct numtx_s;
struct nuvec4_s;
struct nuvec_s;

extern "C" void NuRndrSwapStreamBuffers(void);
extern "C" void NuRndrStreamInit(i32 size, variptr_u *buffer);
i32 Unk_ReturnOne_006ecb20(SceNumtx *);
void NuRndrStateInit006ecbd0(void);
extern "C" void NuRndrFx(i32 paused, nuvec_s *);
extern "C" void *NuRndrGobj(void *, numtx_s *);
extern "C" void NuLightSpotFadeSet(u32);
void Unk_006ed650(SCREENGRAB_TILE_PARAMS *, i32, f32, f32, f32);
void Unk_006ed660(SCREENGRAB_TILE_PARAMS *);
void Unk_006ed680(i32 *);
extern "C" void NuVpUpdate(void);
extern "C" i32 NuSpecialDrawAtAlpha(nuhspecial_s *handle, numtx_s *matrix,
                                    f32 alpha);
extern "C" i32 NuRndrSetSpecularLightPS(const nuvec_s *direction,
                                        const nuvec4_s *intensity);
void NuRndrReleaseTextures(void);
void Unk_SetGlobal_006ee540(i32 value);
void FUN_006eea60(debris_info_s *effect);
void FUN_006ed4e0(void *random);
