#pragma once
// What other files use of nu2api/nu3d/unk_00734e80.cpp.

#include "../nucore/common.h"

struct ANI3_HEADER;
struct CutDrawHier;
struct Hdr00737650;
struct NUGSCN_s;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
struct PortalScene;
struct QFntFile_s;
struct Unk0072eb50Anim;
struct Unk0072eb50Obj;
struct Unk00731760Scene;
struct Unk00731950List;
struct Unk00732530Obj;
struct Unk73a5e0Light;
struct Unk73ab20Hier;
struct nugscn_s;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;
struct vufnt_s;
struct vufntrndr_s;

extern "C" QFntFile_s *NuQFntDuplicate(QFntFile_s *font, i32 flags, i32 plane,
                                       variptr_u *buffer, variptr_u *end);
extern "C" void *NuQFntLoadPtr(char *name, char *texture_path, i32 flags,
                               i32 plane, variptr_u *buffer, variptr_u *end);
extern "C" void NuQFntMove2d(QFntFile_s *font, f32 x, f32 y, f32 z);
extern "C" void NuHGobjEvalAnim2Root(
    Unk0072eb50Obj *object, Unk0072eb50Anim *animation, f32 time,
    i32 override_count, NUHGOBJ_JOINT_OVERRIDE *overrides, numtx_s *matrices,
    void (*root_fn)(numtx_s *, void *, nuvec_s *, void *, nuvec_s *, f32),
    void *root_data);
extern "C" i32 NuPortalVisibility(PortalScene *scene);
i32 FUN_00731760(Unk00731760Scene *scene, i32 id);
i32 FUN_00731950(Unk00731950List *list, i32 tid);
void NuTexDestroyId(i32 texture_id);
void NuHGobjDestroy(void *obj);
void FUN_007328a0(f32 *p, f32 r, i32 a, i32 b, i32 c, i32 d);
void *FUN_00737650(u16 tag, Hdr00737650 **pp);
extern "C" void NuAnimData2CalcMatrix(i32 a, i32 b, f32 c, numtx_s *d);
void NuQFntPrintVU(vufnt_s *font, const char *fmt, char *args);
extern "C" void NuHGobjEvalAnim2(NUHGOBJ_EVAL *object, ANI3_HEADER *animation,
                                 f32 time, i32 override_count,
                                 NUHGOBJ_JOINT_OVERRIDE *overrides,
                                 numtx_s *matrices);
void FUN_00737d60(CutDrawHier *a, u32 *b, f32 c, i32 d, f32 e, f32 f, i32 g,
                  i32 h, numtx_s *i);
void FUN_00737e10(i32);
extern "C" void NuGScnUpdate(NUGSCN_s *scene, f32 delta);
void *FUN_007398c0(Hdr00737650 *block, i32 tag);
extern "C" f32 NuQFntPrintJustifiedW(vufntrndr_s *font, u16 *text, f32 x, f32 y,
                                     f32 z, f32 sx, f32 sy, f32 width,
                                     f32 line_spacing, u32 colour,
                                     numtx_s *matrix);
extern "C" i32 NuDisplayListRndrSpecial(nuhspecial_s *sp, numtx_s *matrix,
                                        i32 skinned, i32 skin, i32 weights);
void FUN_0073a5e0(Unk73a5e0Light *light, char **cursor, i32 arg, void **arr,
                  i32 *out);
extern "C" i32 NuSpecialDrawAt(nuhspecial_s *sp, numtx_s *mtx);
extern "C" i32 NuHGobjRndrMtxDwa(Unk73ab20Hier *hier, numtx_s *world,
                                 i32 render_count, i16 *render_indices,
                                 numtx_s *joints, void **weights, i32 flags);
void *FUN_00737880(i32 a, i32 b, i32 c);
void NuQFntPrintEx(vufnt_s *font, i32 x, i32 y, i32 alignment,
                   const char *format, ...);
extern "C" nugscn_s *NuGScnRead(variptr_u *buf, variptr_u end, char *path);
extern "C" Unk00732530Obj *NuGHGRead(char *path, variptr_u *buf, variptr_u end);
extern "C" void NuGScnRndr(struct NUGSCN_s *scene);
