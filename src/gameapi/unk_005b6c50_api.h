#pragma once
// What other files use of gameapi/unk_005b6c50.cpp.

#include "../nu2api/nucore/common.h"

struct GIZOBSTACLESYS_s;
struct GIZOBSTACLE_s;
struct GameObject_s;
struct Unk5b9aaObj;
struct nuvec_s;

void GizObstacle_PlayForwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_PlayBackwards(GIZOBSTACLE_s *obstacle);
void GizObstacle_SetPushControlled(GIZOBSTACLE_s *obstacle,
                                   GameObject_s *pusher, f32 control);
GIZOBSTACLE_s *GizObstacle_FindNearest(GIZOBSTACLESYS_s *sys, nuvec_s *position,
                                       GameObject_s *use_average,
                                       f32 *distance_out, i32 type);
GIZOBSTACLE_s *GizObstacle_FindByName(GIZOBSTACLESYS_s *sys, char *name);
i32 GizObstacles_Hit(void *world, GIZOBSTACLE_s *obstacle, nuvec_s *position,
                     iptr player, i32 unk);
i32 FUN_005b9aa0(Unk5b9aaObj *obj);
