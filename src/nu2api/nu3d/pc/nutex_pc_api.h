#pragma once
// What other files use of nu2api/nu3d/pc/nutex_pc.cpp.

#include "../../nucore/common.h"

struct NuTex;
struct PCEffectTexView;
struct Unk6e47f0Tex;
struct Unk6e4dd0Tex;
struct UnkGraphicsRenderTexture;
struct UnkRenderTexFilter;
struct UnkRenderTexWrap;
struct numtx_s;

void Unk_006e4790(i32, i32);
extern "C" void NuEffectTexDestroy(Unk6e47f0Tex *t);
i32 PCGraphicsEffectTextureWidth(UnkGraphicsRenderTexture *texture);
i32 PCGraphicsEffectTextureHeight(UnkGraphicsRenderTexture *texture);
extern "C" i32 NuEffectTexGetLevels(UnkGraphicsRenderTexture *texture);
void PCGraphicsEffectTextureSetLowNibbles(UnkGraphicsRenderTexture *texture,
                                          u32 low, u32 high);
void PCGraphicsEffectTextureSetSamplerExtra(UnkGraphicsRenderTexture *texture,
                                            i32 value);
void PCGraphicsEffectTextureSetFilterFields(UnkRenderTexFilter *texture,
                                            i32 first, i32 second, i32 third);
void PCGraphicsEffectTextureSetWrapFields(UnkRenderTexWrap *texture, i32 first,
                                          i32 second);
void FUN_006e4eb0(Unk6e4dd0Tex *t, i32 w, i32 h, i32 levels, i32 usage,
                  i32 pool, i32 format);
void PCGraphicsBindEffectTexture(PCEffectTexView *texture, u32 stage);
void FUN_006e53d0(i32);
i32 Unk_006e5ec0(void *);
i32 Unk_006e5ed0(void *);
void Unk_006e5ef0(void *, i32, i32 *);
extern "C" void NuTexCreatePS(NuTex *tex);
extern "C" void NuTexDestroyPS(NuTex *tex);
i32 NuTexUnk006e6220(i32, i32);
extern "C" i32 NuTexReserve(i32);
void NuTexUnk006e6240(i32);
extern "C" void NuTexInitExPS(variptr_u *);
void NuTexUnk006e6310(void *, void *, f32, f32, f32, f32, f32);
void Unk_006e6320(void);
i32 NuTexFormatBpp(i32 format);
void FUN_006e7280(numtx_s *view, numtx_s *projection);
void Unk_006e5f60(i32, u8);
void Unk_006e5fc0(void *);
extern "C" i32 NuTexRead(char *path, variptr_u *cursor, variptr_u end);
