#pragma once
// What other files use of batman/gizforce_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GIZFORCESYS_s;
struct GIZFORCE_s;
struct GameObject_s;
struct Giz004875b0;
struct PART_s;
struct Unk486120View;
struct Unk487630View;
struct UnkIdObj;
struct UnkIdSrc;
struct nuvec_s;

void FUN_00486120(GameObject_s *p);
i32 Unk_HasMatchingListId(UnkIdObj *obj, GameObject_s *src);
u16 GizForces_AngleToForce(nuvec_s *position, GIZFORCE_s *force);
i32 GizForce_AnimComplete(char *o);
i32 GizForce_Complete(GIZFORCE_s *g);
i32 GizForce_GameObjUsingForce(Unk487630View *o, GIZFORCE_s *p);
PART_s *GizForce_Throw(GameObject_s *object, GIZFORCE_s *force, f32 speed,
                       f32 gravity, i32);
u32 GizForce_TotalScore(void *world);
i32 FUN_00489c60(GIZFORCESYS_s *system, GameObject_s *game_object);
void GizForce_PlayForwards(GIZFORCE_s *force);
void GizForce_PlayBackwards(GIZFORCE_s *force);
