#pragma once
// What other files use of nu2api/nu3d/nuanim_gen.cpp.

#include "../nucore/common.h"

struct nuinstanim_s;
struct nugscn_s;
struct ANI3_BUFFER;
struct ANI3_JOINT;
struct GScnEndFrameView;
struct InstAnimEndFrameView;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
struct SetMtxM;
struct SetMtxSpecial;
struct SetPosSpecial;
struct SpecialEndView;
struct Unk0072d640Anim;
struct Unk0072fd90Cam;
struct ani3_playheader_s;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;
struct vufnt_s;

void FUN_0070b740(u32 *a, u32 param, u32);
extern "C" f32 NuAnimEndFrameOld(void *animation_data);
f32 NuGScnInstanceAnimEndFrame(nugscn_s *scene,
                               nuinstanim_s *animation_instance);
i32 FUN_0070c860(ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 i32 joint_count, i32 first_joint, void *object);
i32 FUN_0070d900(ani3_playheader_s *anim, f32 frame, ANI3_BUFFER *buffer,
                 f32 blend, i32 joint_count, i32 first_joint, f32 *root,
                 void *object);
extern "C" f32 NuSpecialGetAnimEndFrame(SpecialEndView *special);
void FUN_0072d000(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object, numtx_s *matrices,
                  void (*root_fn)(numtx_s *, void *, nuvec_s *, nuvec_s *,
                                  nuvec_s *, f32),
                  nuvec_s *root_translation, void *root_data);
void FUN_0072d530(ANI3_BUFFER *buffer, ani3_playheader_s *anim, f32 frame,
                  i32 blend_anim, f32 blend, i32 first_joint, void *object,
                  ANI3_JOINT *out);
void FUN_0072d640(Unk0072d640Anim *anim, i32 node, f32 frame, numtx_s *matrix);
extern "C" void NuSpecialSetDrawMtx(SetMtxSpecial *special, SetMtxM *matrix);
extern "C" void NuSpecialSetDrawPos(SetPosSpecial *special, nuvec_s *position);
extern "C" void NuSpecialUpdate(nuhspecial_s *special);
extern "C" void NuQFntSetPointSize(vufnt_s *fontp, f32 width, f32 height);
void FUN_0072ffc0(Unk0072fd90Cam *camera, i32 fast);
void FUN_00730730(f32 *m, nuvec_s *dir);
extern "C" void
NuAnimBuffProceduralAnimation(ANI3_BUFFER *buffer, NUHGOBJ_EVAL *object,
                              i32 override_count,
                              NUHGOBJ_JOINT_OVERRIDE *overrides);
extern "C" void NuTimeBarInitEx(variptr_u *buffer, variptr_u end);
