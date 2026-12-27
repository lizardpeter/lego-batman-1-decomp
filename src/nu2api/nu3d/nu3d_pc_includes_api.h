#pragma once
// What other files use of nu2api/nu3d/nu3d_pc_includes.cpp.

#include "../nucore/common.h"

#ifdef __cplusplus
extern "C" {
#endif
struct nueffecttex_s *NuEffectTexCreate2D(i32 width, i32 height, i32 levels,
                                          i32 format, i32 usage);
void FUN_006f04f0(struct NUGSCN_s *scene);
void NuMtlCreatePS(struct numtl_s *mtl, i32 is_3d);
void NuDisplayListAddMaterialState(void *state, u32 value);
void NuCameraSet(struct nucamera_s *a);
i32 NuCameraClipTestExtents(struct nuvec_s *min, struct nuvec_s *max,
                            struct numtx_s *world, f32 far_clip,
                            i32 clip_screen);
i32 NuHGobjRndr(struct NUHGOBJ_EVAL *object, struct numtx_s *matrix, i32 count,
                i16 *layers);
struct NUHGOBJ_POI *NuHGobjGetPOI(struct NUHGOBJ_EVAL *object, u8 index);
i32 NuRndrSetAmbientLightSpecular(const struct nuvec4_s *colour);
struct Unk006f16d0Cursor *NuDisplayListLinkItems(struct Unk006f16d0Item *item,
                                                 i32 count);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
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

struct MovieGrabSrc;
struct PC_GEOMETRY_OUTPUT;
struct PC_GEOMETRY_SORT_ITEM;
struct RndrGlobal;
struct Unk006e9c90Arg;
struct Unk6eaf10;
struct nuvec_s;

struct numoviegrabinfo_s;

i32 NuMovieGrabAttachFrameBuffer(numoviegrabinfo_s *info);
void NuMovieGrabDetachFrameBuffer(numoviegrabinfo_s *info);
i32 NuMovieGrabGetFrame(numoviegrabinfo_s *info);
void NuMovieGrabClear(u32 flags, u32 color, f32 z);
i32 FUN_006e9250(char *p, i32 arg);
i32 FUN_006e9280(char *p);
u8 FUN_006e9c90(i32 a, Unk006e9c90Arg *b, i32 *c);
i32 PcUpdateGeometryDistances(PC_GEOMETRY_OUTPUT *output,
                              PC_GEOMETRY_SORT_ITEM *items, i32 count);
i32 NuMovieGrabCopyEntries(MovieGrabSrc *src, PC_GEOMETRY_OUTPUT *dest,
                           i32 count);
void FUN_006ea4b0(nueffecttex_s *obj);
void MovieGrab_CreateQuadVB(void);
void NuDisplayListResetStateCache(Unk6eaf10 *o);
extern "C" void NuRndrSetDirectionalLightsPS(nuvec_s *a0, nuvec_s *a1,
                                             nuvec_s *a2, nuvec_s *a3,
                                             nuvec_s *a4, nuvec_s *a5);
void *FUN_006eb5c0(RndrGlobal *o);
void *FUN_006eb650(RndrGlobal *o);
void *FUN_006eb680(RndrGlobal *o);
extern "C" void RndrStateSetConstAlphaTint(i32 a, i32 b, f32 c, f32 *v);
extern "C" i32 NuRndrSetAmbientLightPS(nuvec_s *colour);
// One thread's part of the work.
struct Unk006e94b0Arg {
  i32 index;
  u32 start;
  u32 end;
  u32 done;
};
i32 NuMovieGrabRunThreads(i32 start, i32 end, i32 minsz,
                          i32(__stdcall *fn)(void *));
i32 __stdcall FUN_006e92e0(Unk006e94b0Arg *a);
i32 __stdcall FUN_006e94b0(Unk006e94b0Arg *a);

struct SCREENGRAB_TILE_PARAMS;
struct SceNumtx;
struct debris_info_s;
struct nuhspecial_s;
struct nuvec4_s;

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

struct DLMtx;
struct NUGSCN_s;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_POI;
struct PrimMtl;
struct Unk006f0bb0Obj;
struct Unk006f0cd0Obj;
struct Unk006f0da0Scene;
struct Unk6f9060Obj;
struct Unk006f16d0Cursor;
struct Unk006f16d0Item;
struct Unk006f1c80Obj;
struct Unk006f4920Arg;
struct Unk6f0f50Arg;
struct nucamera_s;
struct numtl_s;

struct nueffecttex_s *Unk006f38d0(u32 div, i32 levels);
struct nueffecttex_s *Unk006f3990(u32 div, i32 levels, i32 usage);
struct DebrisPartHeader;
struct DebrisChunk;
struct DebrisMaterial;
struct PartList_s;
struct PartPacket_s;
void AddParticleGroupToDisplayList(PartPacket_s *group);
void BuildDebrisVerts(DebrisPartHeader *header, DebrisChunk *chunk,
                      DebrisMaterial *material, f32 time, numtx_s *matrix,
                      i32 particle_type, f32 unused_a, f32 unused_b,
                      f32 unused_c, f32 near_clip);
i32 FUN_006f3f00(void);
void NuPrimFlushCount(void);
void NuPrimFlushCount2(void);
void NuRndrRoundDownTo24(u32 *, i32);
void FUN_006ef3d0(i32 mode);
i32 NuInitItemLinks(struct Unk006f0bb0Obj *obj, u32 *, u32, char *);
void FUN_006f0c00(struct Unk006f0cd0Obj *scene);
void Unk_006f0cd0(struct Unk006f0cd0Obj *scene);
void FUN_006f0da0(struct Unk006f0da0Scene *scene);
void FUN_006f0f50(struct Unk6f0f50Arg *arg);
void PCRebaseNativeScene(struct NUGSCN_s *scene, u32 delta, u32 *, u32);
void NuDisplayListAddCmd87(void *state, i32);
void NuDisplayListAddCmd87b(void *state, i32);
void NuDisplayListAddCmd87c(void *state, void *);
void NuDisplayListAddCmd87d(void *state, void *);
i32 Unk_006f18b0(i32 a, i32 b, i32);
void Unk_006f1b00(void *);
i32 Unk_006f1b10(i32 a, i32 b, i32);
void Unk_006f1b50(void *);
bool FUN_006f4920(struct Unk006f4920Arg *arg, void *b, void *c, bool d);
void FUN_006f4a80(struct nueffecttex_s *color, struct nueffecttex_s *depth,
                  u32 level);
void FUN_006f5b20(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material);
void FUN_006f5cc0(u32 primitive_type, u32 vertex_format,
                  struct PrimMtl *material, struct DLMtx *world_matrix);
nueffecttex_s *FUN_006f3890(i32 tex_id);
i32 FUN_006fa630(struct nueffecttex_s *src);
void Unk_006f11e0(f32, f32, i32);
void NuSetInnerClamped(struct Unk006f1c80Obj *obj, i32, f32 v);

void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006f9060(Unk6f9060Obj *obj);

extern "C" i32 NuRndrSwapScreen(i32 mode);

void InitPostFilterPrograms(u32 *, i32, u32, u32);
#endif
