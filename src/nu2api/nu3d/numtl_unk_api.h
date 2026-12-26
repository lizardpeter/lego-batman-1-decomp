#pragma once
// What other files use of nu2api/nu3d/numtl_unk.cpp.

#include "../nucore/common.h"

struct AnimFixHdr0072c390;
struct Unk006efba0Mtl;
struct Unk006efcf0Obj;
struct Unk00731760Scene;
struct Unk007325c0Obj;
struct Unk6f0520Scene;
struct numtl_s;
struct numtlshader_s;
struct nunativetex_s;

extern "C" void NuMtlUpdatePS(numtl_s *material);
void NuMtlSetShaderDesc(numtl_s *mtl, numtlshader_s *src);
void FUN_006efba0(Unk006efba0Mtl *m);
void FUN_006efcf0(Unk006efcf0Obj *obj);
void Unk_006f01e0(numtl_s *, i32);
i32 Unk_006f04e0(i32, i32);
void FUN_00727880(i32, i32);
extern "C" void NuMtlUpdate(numtl_s *mtl);
extern "C" numtl_s *NuMtlCreate(i32 count);
extern "C" numtl_s *NuMtlCreateEx(i32 count, u32 plane);
extern "C" numtl_s *NuMtlCreate3D(i32 count);
extern "C" numtl_s *NuMtlCreateEx3D(i32 count, u32 plane);
extern "C" i32 NuMtlSetCurrentRenderPlane(i32 render_plane);
extern "C" void NuMtlDestroy(numtl_s *material);
extern "C" void NuShaderMtlDescInit(numtlshader_s *m);
extern "C" i32 NuTexCreateNative(nunativetex_s *tex);
nunativetex_s *NuTextureGetDimensions(i32 tex_id);
i32 NuTexRegisterDimensions(nunativetex_s *tex);
extern "C" void NuTexDestroy(i32 tex_id);
int FUN_00728340(Unk00731760Scene *scene, int id);
AnimFixHdr0072c390 *FUN_0072c390(AnimFixHdr0072c390 *data, u32 delta,
                                 i32 external_delta, u32 flags);
extern "C" void NuGScnRemove(Unk007325c0Obj *obj);
i32 FUN_007284b0(i32 a, i32 b);
i32 FUN_006f0520(variptr_u *cursor, variptr_u end, i32 file, void *a4,
                 Unk6f0520Scene *scene);
void FUN_006f04f0(struct NUGSCN_s *scene);
