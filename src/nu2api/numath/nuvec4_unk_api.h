#pragma once
// What other files use of nu2api/numath/nuvec4_unk.cpp.

#include "../nucore/common.h"

struct ShaderPair;
struct numtx_s;
struct nuvec4_s;
struct nuvec_s;

#ifdef __cplusplus
extern "C" {
#endif
void NuVec4MtxTransformVU0x3(struct nuvec4_s *out, struct nuvec4_s *in,
                             struct numtx_s *m);
f32 NuVecMagVU0(struct nuvec_s *v);
struct numtx_s *NuMtxMulH(struct numtx_s *dst, const struct numtx_s *a,
                          const struct numtx_s *b);
void NuShaderManagerBindShader(struct ShaderPair *s);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
void NuVecInvMtxRotateTranslate_00692400(struct nuvec_s *out, struct nuvec_s *v,
                                         struct numtx_s *m);
void FUN_00692d10(i32 id, void *data);
void FUN_00692d70(i32 a, i32 b, i32 c, iptr d);
char *FUN_006930a0(void);
#endif
