#pragma once
// What other files use of batman/unk_0040a860.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct GIZBUILDIT_s;
struct Unk0040c410Obj;
struct Unk0040ca00Obj;
struct WORLDINFO_s;

i32 Unk_0040c410(Unk0040c410Obj *obj);
void FUN_0040ca00(WORLDINFO_s *world, GameObject_s *obj);
void Attracto_SetBuildItStepTime(GIZBUILDIT_s *buildit);
