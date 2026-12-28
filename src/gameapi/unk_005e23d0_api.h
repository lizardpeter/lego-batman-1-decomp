#pragma once
// What other files use of gameapi/unk_005e23d0.cpp.

#include "../nu2api/nucore/common.h"

struct AIPATHCNX_s;
struct ClimbInfo005e4c60;
struct RotSeekView;
struct Unk005e2c60Obj;
struct Unk5e30f0World;
struct GameObject_s;
struct Unk5e4080Obj;
struct Unk5e4500Obj;
struct Unk5e4790Obj;
struct World005e4c60;

i32 FUN_005e2c60(Unk005e2c60Obj *o);
void SeekRotToFacing(RotSeekView *o);
void FUN_005e30f0(Unk5e30f0World *w, u32 *mem, void **);
void SeekRotToBack(RotSeekView *o);
void FUN_005e3850(GameObject_s *o);
i32 FUN_005e4080(Unk5e4080Obj *o, u16 input);
void FUN_005e4500(Unk5e4500Obj *o);
i32 Unk_ClimbVelocity_005e4790(Unk5e4790Obj *o);
void ClimbObject_FindNormal(char *p);
void AddClimbHelper(World005e4c60 *world, AIPATHCNX_s *connection,
                    ClimbInfo005e4c60 *info);
