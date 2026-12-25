#pragma once
// What other files use of gameapi/unk_005caa40.cpp.

#include "../nu2api/nucore/common.h"

struct GIZBUILDIT_s;
struct GameObject_s;
struct Unk005cab70Obj;
struct WORLDINFO_s;
struct nuvec_s;

char *FUN_005cab70(Unk005cab70Obj *obj, const char *name);
GIZBUILDIT_s *FUN_005cac90(WORLDINFO_s *world, GameObject_s *player, i32 mode);
void GizGetBuildItPlayerPos(GameObject_s *player, nuvec_s *position,
                            nuvec_s *target);
void GizBuildItPushAwayFromStart(GameObject_s *player, GIZBUILDIT_s *buildit);
f32 GizBuildItMul(GameObject_s *player);
void ReleaseBuildIt(GameObject_s *player, i32 blend);
void GizBuildIt_KillParts(GIZBUILDIT_s *buildit);
void FUN_005cd0b0(GIZBUILDIT_s *buildit);
