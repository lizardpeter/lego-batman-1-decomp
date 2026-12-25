#pragma once
// The numtx functions; see nuvec_api.h.

#include "numtx.h"
#include "nuvec_api.h"

#include "nuvec_unk_api.h"

void NuVecInvMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxGetPerspectiveD3D(numtx_s *mtx, f32 *fovy, f32 *aspect, f32 *zNear,
                            f32 *zFar);
void NuMtxMulArrayVU0(numtx_s *out, numtx_s *left, numtx_s *right, i32 count);
void NuMtxMulVU0(numtx_s *result, numtx_s *left, numtx_s *right);
f32 NuVecMtxTransformH(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuVecInvMtxRotate(nuvec_s *out, nuvec_s *v, numtx_s *m);
void NuMtxSetRotationX(numtx_s *m, i32 a);
void NuMtxSetRotationZ(numtx_s *m, i32 a);
void NuMtxPreTranslate(numtx_s *m, nuvec_s *t);
void NuMtxScaleU(numtx_s *m, f32 s);
void NuMtxPreScaleU(numtx_s *m, f32 s);
nuvec_s NuMtxGetScale(numtx_s *m);
void NuMtxPreScale(numtx_s *m, nuvec_s *s);
void NuMtxMulR(numtx_s *m, numtx_s *m0, numtx_s *m1);
void NuMtxLookAtZ(numtx_s *m, nuvec_s *pnt);
void NuMtxAlignY(numtx_s *m, nuvec_s *v);
void NuMtxAlignZ(numtx_s *m, nuvec_s *v);
void NuMtxSetOrthoBlend(numtx_s *mtx, f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);
void NuMtxGetFrustumD3D(numtx_s *matrix, f32 *left, f32 *right, f32 *bottom,
                        f32 *top, f32 *z_near_out, f32 *z_far_out);
void NuVecMtxTransform(nuvec_s *out, nuvec_s *v, numtx_s *m);
