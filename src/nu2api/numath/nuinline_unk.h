#pragma once
// Small header statics that every user TU gets its own out-of-line copy of:
// VC8 emits a referenced static even when every call to it was inlined, and
// the incremental link keeps the unreferenced COMDAT. Each copy is annotated
// in its own .cpp by re-declaring the prototype under the annotation (as for
// NuSinApprox in nutrig_unk.h). NuFabs/NuFdiv after saga nufloat.h; the other
// names are unproven (the Mac inlines them all). The vector helpers take raw
// float pointers so this header does not pull in the vector types.

#include "../nucore/common.h"
#include "nufloat.h"

#include "../nu3d/nu3d_pc_includes_api.h"
#include "numath_includes_api.h"

// A vertex of the 2D and 3D primitives. Name made up.
typedef struct NUPRIMVTX {
  f32 x, y, z; // 0x00
  u32 colour;  // 0x0c
  f32 u, v;    // 0x10
} NUPRIMVTX;

// GLOBAL: LEGOBATMAN 0x029dcd34
extern NUPRIMVTX **g_NuPrim_StreamBufferPtr;
// GLOBAL: LEGOBATMAN 0x00b0bab8
extern i32 NuPrimCoordSystemStack[];

static f32 NuFabs(f32 f) {
  f32 r;
  *(u32 *)&r = *(u32 *)&f & 0x7fffffff;
  return r;
}

static f32 NuFdiv(f32 a, f32 b) {
  if (a == 0.0f || b == 0.0f)
    return 0.0f;
  return a / b;
}

// 22 bytes, a in eax, b on the stack: saga's NuAngSub with a >= 0x8000 test
// (NuAngSub is a global on the Mac); emitted between NuFdiv and NuFsign. Name
// unproven.
static i32 NuAngSubInline(i32 a, i32 b) {
  i32 d = (a - b) & 0xffff;
  if (d >= 0x8000)
    d -= 0x10000;
  return d;
}

// -1, 0 or 1 (the global NuFsign has no 0 case).
static f32 NuFsignInline(f32 f) {
  if (f > 0.0f)
    return 1.0f;
  if (f < 0.0f)
    return -1.0f;
  return 0.0f;
}

// 28 bytes, v in eax.
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w) {
  v[0] = x;
  v[1] = y;
  v[2] = z;
  v[3] = w;
}

// 23 bytes, dst in ecx, src in eax.
static void NuVec4Copy(f32 *dst, f32 *src) {
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

// 29 bytes, dst in ecx, src in eax.
static void NuVecScaleInline(f32 *dst, f32 *src, f32 s) {
  dst[0] = src[0] * s;
  dst[1] = src[1] * s;
  dst[2] = src[2] * s;
}

// NuFsqrt is declared in nufloat.h.

// 46 bytes, v in eax; name unproven.
static f32 NuVecMagInline(f32 *v) {
  return NuFsqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

// 11 bytes, v in eax; name unproven.
static void NuVecZeroInline(f32 *v) { v[0] = v[1] = v[2] = 0.0f; }

// 29 bytes, out on the stack, a in ecx, b in eax; name unproven.
static void NuVecAddInline(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] + b[0];
  out[1] = a[1] + b[1];
  out[2] = a[2] + b[2];
}

// 29 bytes, a in ecx, b in eax; name unproven.
static f32 NuVecDotInline(f32 *a, f32 *b) {
  return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

// 33 bytes, v in eax; name unproven.
static f32 NuVecMagSqrInline(f32 *v) {
  return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

// 29 bytes, out on the stack, a in ecx, b in eax; name unproven.
static void NuVecSubInline(f32 *out, f32 *a, f32 *b) {
  out[0] = a[0] - b[0];
  out[1] = a[1] - b[1];
  out[2] = a[2] - b[2];
}

// 16 bytes, v in eax: xyz = 0, w = 1; name unproven.
static void NuVec4ZeroW1Inline(f32 *v) {
  v[0] = 0.0f;
  v[1] = 0.0f;
  v[2] = 0.0f;
  v[3] = 1.0f;
}

// 29 bytes, m in eax, v in ecx: row 3 = v, then w = 1. The copy has to be the
// inlined NuVec4Copy: written out, the dead v[3] store is dropped. Name
// unproven.
static void NuMtxSetTransInline(f32 *m, f32 *v) {
  NuVec4Copy(m + 12, v);
  m[15] = 1.0f;
}

// 105 bytes, colour in eax: store an ABGR colour into the current 2D prim
// vertex (*g_NuPrim_StreamBufferPtr)->colour, as ARGB when
// g_NuPrim_NeedsOverbrightening is set, else with each channel halved (0x80 =
// full). Mac: local `_NuPrim2DAddCLR` in 9 TUs, same body; 9 copies here too.
// GLOBAL: LEGOBATMAN 0x029dcc13
extern u8 g_NuPrim_NeedsOverbrightening;
// GLOBAL: LEGOBATMAN 0x029dcd38
extern i32 g_NuPrim_VertexCount; // 2D prim vertex count
// GLOBAL: LEGOBATMAN 0x029dcd40
extern i32 NuPrimCSPos;

static void NuPrim2DAddCLR(u32 c) {
  if (g_NuPrim_NeedsOverbrightening)
    (*g_NuPrim_StreamBufferPtr)->colour = ((c >> 16) & 0xff) +
                                          ((c & 0xff) << 16) +
                                          (c & 0xff000000) + (c & 0xff00);
  else
    (*g_NuPrim_StreamBufferPtr)->colour = ((c >> 1) & 0x7f00) +
                                          ((c & 0xfe) << 15) +
                                          ((c >> 17) & 0x7f) + (c & 0xff000000);
}

// 22 bytes: the current 2D prim vertex's uv. Name unproven.
static void NuPrim2DAddUVInline(f32 u, f32 v) {
  NUPRIMVTX *vtx = *g_NuPrim_StreamBufferPtr;
  vtx->u = u;
  vtx->v = v;
}

// 51 bytes: the current 2D prim vertex's position, then the next vertex
// (Mac NuPrim2DAddXYZ is global; these are per-TU copies). Name unproven.
static void NuPrim2DAddXYZInline(f32 x, f32 y, f32 z) {
  (*g_NuPrim_StreamBufferPtr)->x = x;
  (*g_NuPrim_StreamBufferPtr)->y = y;
  (*g_NuPrim_StreamBufferPtr)->z = z;
  (*g_NuPrim_StreamBufferPtr)++;
  g_NuPrim_VertexCount++;
}

// 15 bytes, cs in eax: push a coordinate system. Name unproven.
static void NuPrimPushCoordSystemInline(i32 cs) {
  NuPrimCSPos++;
  FUN_006ef3d0(cs);
}

// 28 bytes: pop back to the previous coordinate system. Name unproven.
static void NuPrimPopCoordSystemInline(void) {
  NuPrimCSPos--;
  FUN_006ef3d0(NuPrimCoordSystemStack[NuPrimCSPos]);
}

// 18 bytes, out in esi, v in eax: normalise xyz, w = 1; name unproven.
static void NuVec4NormInline(f32 *out, f32 *v) {
  NuVecNorm((struct nuvec_s *)out, (struct nuvec_s *)v);
  out[3] = 1.0f;
}

// 16-byte wrappers, out on the stack, a in ecx, b in eax; names unproven.
static void NuVecCrossInline(f32 *out, f32 *a, f32 *b) {
  NuVecCross((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

static void NuVecMinInline(f32 *out, f32 *a, f32 *b) {
  NuVecMin((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

static void NuVecMaxInline(f32 *out, f32 *a, f32 *b) {
  NuVecMax((struct nuvec_s *)out, (struct nuvec_s *)a, (struct nuvec_s *)b);
}

static void NuVecMtxTransformInline(f32 *out, f32 *v, f32 *m) {
  NuVecMtxTransform((struct nuvec_s *)out, (struct nuvec_s *)v,
                    (struct numtx_s *)m);
}

#define POW2(x) ((x) * (x))
#define POW3(x) ((x) * POW2(x))
#define POW4(x) (POW2(x) * POW2(x))
#define POW5(x) (POW2(x) * POW3(x))

// 319 bytes. Mac `_NuASin` is a local 't' in many TUs; saga nutrig.h body,
// with Batman's clamps compiled as NuFsign. The parenthesised products keep
// faddp with negative constants.
static i16 NuASin(f32 sin) {
  f32 abs = NuFabs(sin);
  f32 sqrt = NuFsqrt(1.0f - sin * sin);
  f32 a = sqrt < abs ? sqrt : abs;
  f32 b = NuFsignInline(abs - 0.70710677f);
  f32 c = NuFsignInline(sin);
  f32 d = b * c + c;
  return (i16)((d * 0.785398f + (-1.0f * (b * c * a)) +
                (-0.166667f * (b * c * a) * POW2(b * c * a)) +
                (-0.075f * POW2(b * c * a) * POW3(b * c * a)) +
                (-0.0446429f * POW3(b * c * a) * POW4(b * c * a)) +
                (-0.0303819f * POW4(b * c * a) * POW5(b * c * a))) *
               10430.4f);
}

#undef POW2
#undef POW3
#undef POW4
#undef POW5
