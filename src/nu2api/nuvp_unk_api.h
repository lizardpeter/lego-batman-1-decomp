#pragma once
// What other files use of nu2api/nuvp_unk.cpp.

#include "nucore/common.h"

struct CURSORMTL_s;
struct CurveV4;
struct FADEMTL_s;
struct NURND_VERTEX3D;
struct RndrVtx3d_s;
struct numtl_s;
struct numtx_s;
struct nuvec_s;
struct nuvpcurrent_s;

void FUN_0071a710(nuvpcurrent_s *out);
extern "C" char *NuVpGetCurrentViewport(void);
extern "C" void NuRndrRect(f32 x, f32 y, f32 z, f32 width, f32 height, f32 u0,
                           f32 v0, f32 u1, f32 v1, u32 colour,
                           numtl_s *material);
extern "C" void NuRndrRect2di(i32 x, i32 y, i32 w, i32 h, u32 colour,
                              numtl_s *material);
extern "C" void NuRndrRectUV2dNoScale(f32 x, f32 y, f32 z, f32 width,
                                      f32 height, f32 u0, f32 v0, f32 u1,
                                      f32 v1, u32 colour,
                                      CURSORMTL_s *material);
extern "C" void NuRndrRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0,
                                f32 u1, f32 v1, u32 colour, numtl_s *material);
extern "C" void NuRndrGradRect2di(i32 x, i32 y, i32 w, i32 h, u32 *colours,
                                  FADEMTL_s *material);
extern "C" i32 NuRndrLine3d(RndrVtx3d_s *vertices, numtl_s *material,
                            void *matrix);
extern "C" i32 NuRndrTriStrip3dClip(NURND_VERTEX3D *vertices, i32 count,
                                    numtx_s *matrix, void *material);
extern "C" void NuRndrSphere(nuvec_s *centre, f32 radius, i32 colour,
                             f32 vertical_scale);
extern "C" void NuRndrCurve(CurveV4 *pts, i32 count, i32 sub, f32 width, f32 h,
                            void *material, u32 colour, f32 maxd);
extern "C" void NuRndrGradRectUV2di(i32 x, i32 y, i32 w, i32 h, f32 u0, f32 v0,
                                    f32 u1, f32 v1, u32 *colours,
                                    void *material);
