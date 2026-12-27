#pragma once
// What other files use of nu2api/nu3d/unk_006f3b70.cpp.

#include "../nucore/common.h"

struct DLMtx;
struct NUGSCN_s;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_POI;
struct Pair8B;
struct PrimMtl;
struct Unk006f0bb0Obj;
struct Unk006f0cd0Obj;
struct Unk006f0da0Scene;
struct Unk6f9060Obj;
struct Unk006f16d0Cursor;
struct Unk006f16d0Item;
struct Unk006f1c80Obj;
struct Unk006f4920Arg;
struct nueffecttex_s;
struct Unk6f0f50Arg;
struct nucamera_s;
struct numtl_s;
struct numtx_s;
struct nuvec4_s;
struct nuvec_s;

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
void FUN_006fa4a0(struct Pair8B *first, struct Pair8B *last,
                  const struct Pair8B *value);
nueffecttex_s *FUN_006f3890(i32 tex_id);
i32 FUN_006fa630(struct nueffecttex_s *src);
void Unk_006f11e0(f32, f32, i32);
void NuSetInnerClamped(struct Unk006f1c80Obj *obj, i32, f32 v);
#endif

#ifdef __cplusplus
// The STL's uninitialised copy and fill over eight-byte pairs. They get the
// allocator and the two tags too, as _Uninit_move passes them, and read none.
// The empty iterator-category tag of the STL's _Ptr_cat: passed uninitialised.
struct Unk006fbCat {};
struct Unk006fbTag {
  char c;
};
u32 *CopyPairs(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat cat,
               Unk006fbTag t);
u32 *CopyPairs2(u32 *first, u32 *last, u32 *dest, void *al, Unk006fbCat cat,
                Unk006fbTag t);
void FillPairs(u32 *dest, u32 count, u32 *src, void *al, Unk006fbCat cat,
               Unk006fbTag t);
void FillPairs2(u32 *dest, u32 count, u32 *src, void *al, Unk006fbCat cat,
                Unk006fbTag t);
void FUN_006f4d60(PartList_s *list, void *state);
void FUN_006f9060(Unk6f9060Obj *obj);
#endif
