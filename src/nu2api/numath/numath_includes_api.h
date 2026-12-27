#pragma once
// What other files use of nu2api/numath/numath_includes.cpp.

#include "../nucore/common.h"

struct NuAngVecUnk;
struct numtx_s;
struct nuquat_s;
struct nurand_s;
struct nuvec4_s;
struct nuvec_s;

#ifdef __cplusplus
extern "C" {
#endif
void NuVecMtxRotate(struct nuvec_s *out, struct nuvec_s *v, struct numtx_s *m);
void NuVecRotateX(struct nuvec_s *v, struct nuvec_s *v0, i32 a);
void NuVecRotateZ(struct nuvec_s *out, struct nuvec_s *v, i32 angle);
void NuVecScale(struct nuvec_s *out, struct nuvec_s *v, f32 s);
void NuVecCross(struct nuvec_s *out, const struct nuvec_s *left,
                const struct nuvec_s *right);
f32 NuVecNorm(struct nuvec_s *out, struct nuvec_s *v);
void NuVecMax(struct nuvec_s *v, struct nuvec_s *v0, struct nuvec_s *v1);
void NuVecMin(struct nuvec_s *v, struct nuvec_s *v0, struct nuvec_s *v1);
f32 NuVecMagSqr(struct nuvec_s *v);
void NuVec4MtxTransform(struct nuvec4_s *out, const struct nuvec_s *v,
                        const struct numtx_s *m);
void NuMtxSetIdentity(struct numtx_s *m);
void NuMtxSetTranslation(struct numtx_s *m, struct nuvec_s *v);
void NuMtxSetScale(struct numtx_s *m, struct nuvec_s *s);
void NuMtxSetRotationY(struct numtx_s *m, i32 a);
void NuMtxTranslate(struct numtx_s *m, struct nuvec_s *v);
void NuMtxScale(struct numtx_s *m, struct nuvec_s *s);
void NuMtxRotateX(struct numtx_s *m, i32 a);
void NuMtxPreRotateX(struct numtx_s *m, i32 a);
void NuMtxRotateY(struct numtx_s *m, i32 a);
void NuMtxPreRotateY(struct numtx_s *m, i32 a);
void NuMtxRotateZ(struct numtx_s *m, i32 a);
void NuMtxPreRotateZ(struct numtx_s *m, i32 a);
void NuMtxMul(struct numtx_s *m, struct numtx_s *m0, struct numtx_s *m1);
void NuMtxTranspose(struct numtx_s *m, struct numtx_s *m0);
void NuMtxInv(struct numtx_s *m, struct numtx_s *m0);
void NuMtxInvR(struct numtx_s *m, struct numtx_s *m0);
void NuMtxInvRSS(struct numtx_s *inverse, struct numtx_s *matrix);
void NuMtxInvH(struct numtx_s *mi, const struct numtx_s *m0);
void NuMtxInvLookAtY(struct numtx_s *m, struct nuvec_s *pnt);
void NuMtxGetXAxis(struct numtx_s *m, struct nuvec_s *x);
void NuMtxGetYAxis(struct numtx_s *m, struct nuvec_s *y);
void NuMtxGetZAxis(struct numtx_s *m, struct nuvec_s *z);
void NuMtxGetTranslation(struct numtx_s *m, struct nuvec_s *t);
void NuMtxLookAtD3D(struct numtx_s *mtx, struct nuvec_s *eye,
                    struct nuvec_s *center, struct nuvec_s *up);
void NuMtxSetOrthoD3D(struct numtx_s *mtx, f32 l, f32 r, f32 b, f32 t, f32 n,
                      f32 f);
void NuMtxToQuat(struct numtx_s *m, struct nuquat_s *out);
void NuQuatToMtx(struct nuquat_s *quat, struct numtx_s *out);
void NuQuatSlerp(struct nuquat_s *out, struct nuquat_s *from,
                 struct nuquat_s *to, f32 t);
void VuQuatSlerpFast(struct nuquat_s *out, struct nuquat_s *from,
                     struct nuquat_s *to, f32 t);
f32 NuPlnDist(struct nuvec4_s *p, struct nuvec4_s *v);
i32 NuRand(struct nurand_s *rand);
f32 NuFloatRand(struct nurand_s *rand);
f32 NuRandFloatSeeded(u32 *seed);
u32 NuRandIntSeeded(u32 *seed);
i32 NuWindRand(void);
void NuVecMtxTransform(struct nuvec_s *out, struct nuvec_s *v,
                       struct numtx_s *m);
void NuVecRotateY(struct nuvec_s *v, struct nuvec_s *v0, i32 a);
void NuVecAdd(struct nuvec_s *out, struct nuvec_s *a, struct nuvec_s *b);
void NuVecSub(struct nuvec_s *out, struct nuvec_s *a, struct nuvec_s *b);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
void NuVec4MtxTransformH(struct nuvec4_s *out, const struct nuvec4_s *v,
                         const struct numtx_s *m);
void NuMtxSetRotateXYZUnk(struct numtx_s *m, struct NuAngVecUnk *a);
f32 NuFloorF(f32 x);
void nugraph_catmullrom(i32 segment_count, struct nuvec_s *control_points,
                        struct nuvec_s *out, i32 n);
void nugraph_linear(i32 segment_count, struct nuvec_s *control_points,
                    struct nuvec_s *out, i32 n);
#endif

#ifdef __cplusplus
u16 NuAngAtanQuadrant(f32 dx, f32 dy);
u16 fxyda(f32 dx, f32 dy);
extern "C" i32 NuAngSub(i32 a, i32 b);
f32 NuPowCached(f32 base, f32 exponent);
extern "C" i32 NuAtan2D(f32 dx, f32 dy);
extern "C" f32 NuVecXZDist(nuvec_s *v0, nuvec_s *v1, nuvec_s *d);
extern "C" f32 NuPow(f32 x, f32 y);
#endif
