#pragma once
// What other files use of batman/unk_004395a0.cpp.

#include "../gameapi/cheat_types.h"
#include "../nu2api/nucore/common.h"

struct GIZMOBLOWUP_s;
struct GIZOBSTACLE_s;
struct GameObject_s;
struct SplashObjView;
struct World004afd60;
struct numtl_s;
struct nuvec_s;

void GizmoBlowupCreateStuff(GIZMOBLOWUP_s *blowup);
void Unk004374c0(World004afd60 *);
void FUN_00439bf0(SplashObjView *obj, nuvec_s *pos, i32 flag);
void InitRippleMtl(char *name, numtl_s **out, i32 *cursor, void **tex);
void GizObstacle_SetDefaultSFXFn_BATMAN(void *world, GIZOBSTACLE_s *obstacle);
void FUN_00439de0(i32 unused, GameObject_s **object);

// Every cheat in the game, each at the index written next to it.
// GLOBAL: LEGOBATMAN 0x00936f10
extern CHEAT_s Cheat[72];
