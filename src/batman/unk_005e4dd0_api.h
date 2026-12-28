#pragma once
// What other files use of batman/unk_005e4dd0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct GameObject_s;
struct Unk005e54c0A;
struct Unk005e54c0B;
struct Unk5e5850Obj;
struct Unk5e5a20Obj;
struct Unk5e7600Ent;
struct Unk5e7600Obj;
struct Unk5e76b0Obj;
struct Unk5e7900Obj;
struct WORLDINFO_s;
struct nuvec_s;

i32 FUN_005e54c0(Unk005e54c0A *a, Unk005e54c0B *b, f32 *out, i32 force);
void FUN_005e5850(GameObject_s *obj, WORLDINFO_s *world);
i32 FUN_005e5a20(Unk5e5a20Obj *o);
void AddFootSteps(GameObject_s *object);
void SetHeadTarget(GameObject_s *o, nuvec_s *target, i8 prio, f32 a4, f32 a5,
                   f32 a6);
void HeadMovement(GameObject_s *object);
void CloakMovement(GameObject_s *object);
void HairMovement(GameObject_s *object);
i32 CollectMatching(Unk5e7600Obj *obj, Unk5e7600Ent *ents, i32 n, u32 mask,
                    i16 *out, i32 max);
i32 FUN_005e76b0(Unk5e76b0Obj *o);
i32 FUN_005e7810(Unk5e76b0Obj *o);
i32 Unk_AnimState(Unk5e7900Obj *c, f32 *out);
