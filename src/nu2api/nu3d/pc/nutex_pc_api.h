#pragma once
// What other files use of nu2api/nu3d/pc/nutex_pc.cpp.

#include "../../nucore/common.h"

struct nueffecttex_s;
struct numtx_s;
struct nunativetex_s;

void Unk_006e4790(i32, i32);
extern "C" void NuEffectTexDestroy(nueffecttex_s *t);
extern "C" void PCGraphicsEffectTextureDimensions(nueffecttex_s *info,
                                                  u16 shift, i32 *width,
                                                  i32 *height);
i32 PCGraphicsEffectTextureWidth(nueffecttex_s *texture);
i32 PCGraphicsEffectTextureHeight(nueffecttex_s *texture);
extern "C" i32 NuEffectTexGetLevels(nueffecttex_s *texture);
void PCGraphicsEffectTextureSetLowNibbles(nueffecttex_s *texture, u32 low,
                                          u32 high);
void PCGraphicsEffectTextureSetSamplerExtra(nueffecttex_s *texture, i32 value);
void PCGraphicsEffectTextureSetFilterFields(nueffecttex_s *texture, i32 first,
                                            i32 second, i32 third);
void PCGraphicsEffectTextureSetWrapFields(nueffecttex_s *texture, i32 first,
                                          i32 second);
void FUN_006e4dd0(nueffecttex_s *t);
void FUN_006e5060(nueffecttex_s *out, i32 tex_id);
u32 *PCGraphicsEffectTextureSampler(nueffecttex_s *texture);
void PCGraphicsResizeEffectTexture(nueffecttex_s *texture, i32 width,
                                   i32 height, i32 levels);
void SetUnk6e5270Value(nueffecttex_s *p);
void SetUnk6e5290Value(nueffecttex_s *p);
void PCGraphicsSetSamplerTuple(u32 stage, const u32 *tuple);
void FUN_006e4eb0(nueffecttex_s *t, i32 w, i32 h, i32 levels, i32 usage,
                  i32 pool, i32 format);
void PCGraphicsBindEffectTexture(nueffecttex_s *texture, u32 stage);
void FUN_006e53d0(i32);
i32 Unk_006e5ec0(void *);
i32 Unk_006e5ed0(void *);
void Unk_006e5ef0(void *, i32, i32 *);
extern "C" void NuTexCreatePS(nunativetex_s *tex);
extern "C" void NuTexDestroyPS(nunativetex_s *tex);
i32 NuTexUnk006e6220(i32, i32);
extern "C" i32 NuTexUnk006e6230(i32);
void NuTexUnk006e6240(i32);
extern "C" void NuTexInitExPS(variptr_u *);
void NuTexUnk006e6310(void *, void *, f32, f32, f32, f32, f32);
void Unk_006e6320(void);
int NuTexGetUnresolvedTextureTIDPS();
u32 NuTexUnk006e6880(u32 *offset, i32 unused, i32 tex_id, i32 w, i32 h,
                     i32 mode);
i32 NuTexFormatBpp(i32 format);
void FUN_006e7280(numtx_s *view, numtx_s *projection);
void Unk_006e5f60(i32, u8);
void Unk_006e5fc0(void *);
extern "C" i32 NuTexRead(char *path, variptr_u *cursor, variptr_u end);
