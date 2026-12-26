#pragma once
// What other files use of nu2api/nu3d/nutexanm_gen.cpp.

#include "../nucore/common.h"

struct Blk8;
struct DwaAnim;
struct NUHGOBJ_EVAL;
struct NUHGOBJ_JOINT_OVERRIDE;
struct NuTexAnmProg;
struct Unk714980Block;
struct Unk714a70Block;
struct numtx_s;

extern "C" NuTexAnmProg *NuTexAnimProgReadScript(char *path, variptr_u *buffer,
                                                 variptr_u end, i32 fps);
extern "C" void NuHGobjEval(NUHGOBJ_EVAL *object, i32 override_count,
                            NUHGOBJ_JOINT_OVERRIDE *override_data,
                            numtx_s *matrices);
void **NuHGobjEvalDwaBlend(i32 count, i16 *indices, DwaAnim *animation,
                           f32 frame);
extern "C" void **NuHGobjEvalDwaBlend2(i32 count, i16 *indices,
                                       DwaAnim *animation_a, f32 frame_a,
                                       DwaAnim *animation_b, f32 frame_b,
                                       f32 blend);
i32 SetRndrBlock(Blk8 *src, i32 value);
void Unk_SetPostBlock(void *unused, Unk714980Block *src);
void Unk_007149e0(Unk714a70Block *src);
void SetUnk029f2d88(i32 v);
extern "C" i32 NuRndrBeginScene(i32 flags);
i32 FUN_00713aa0(i32, i32, i32);
