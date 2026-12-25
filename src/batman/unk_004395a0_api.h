#pragma once
// What other files use of batman/unk_004395a0.cpp.

#include "../nu2api/nucore/common.h"

struct GIZMOBLOWUP_s;
struct GIZOBSTACLE_s;
struct GameObject_s;
struct MtlView439e00;
struct SplashObjView;
struct World004afd60;
struct nuvec_s;

void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup);
void Unk004374c0(World004afd60 *);
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag);
void MaterialCreateFromName(char *name, MtlView439e00 **out, i32 *cursor,
                            void **tex);
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle);
void FUN_00439de0(i32 unused, GameObject_s **object);
