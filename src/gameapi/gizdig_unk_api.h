#pragma once
// What other files use of gameapi/gizdig_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct DigObjView;
struct DigUserView_s;
struct FUN_0063b840_hdr;
struct Unk63ca10Obj;

void GizDigs_Reset(void *unused, FUN_0063b840_hdr *hdr, u32 *bits);
i32 GizDig_ObjAnimComplete(DigUserView_s *obj);
f32 GizDig_GetSpeed(DigObjView *obj);
void FUN_0063ca10(GameObject_s *o);
