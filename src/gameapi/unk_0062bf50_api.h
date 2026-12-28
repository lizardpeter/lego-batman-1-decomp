#pragma once
// What other files use of gameapi/unk_0062bf50.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct MISSIONDATA_s;
struct MISSIONSYS_s;
struct Unk0062bf50;
struct Unk0062bf60Obj;
struct Unk0062bf60Target;
struct Unk0062bf60Obj;
struct Unk0062bff0Target;
struct Unk0062c240Obj;
struct Unk0062c240Target;
struct Unk0062c340;
struct Unk0062c340Target;
struct Unk0062c4c0Obj;
struct Unk0062c4c0Target;

Unk0062bf60Target *FUN_0062bf60(Unk0062bf60Obj *o);
Unk0062bff0Target *FUN_0062bff0(Unk0062bf60Obj *o);
Unk0062c240Target *FUN_0062c240(Unk0062c240Obj *o);
Unk0062c340Target *Unk0062c340_Func(Unk0062c340 *p);
Unk0062c4c0Target *FUN_0062c4c0(Unk0062c4c0Obj *o);
void FUN_0062c880(char *obj, i32 a, i32 b);
void FUN_0062c8e0(char *arg);
void Unk_0062d7b0(char *);
void Mission_Clear(MISSIONSYS_s *ms);
i32 Mission_CurrentState(MISSIONSYS_s *ms);
i32 Missions_PartyAvailable(MISSIONSYS_s *ms);
GameObject_s *Mission_FindTarget(MISSIONSYS_s *ms, u64 *mask);
i32 IsUnk0062bf50Clear(Unk0062bf50 *p, i32);
MISSIONDATA_s *Mission_Active(MISSIONSYS_s *ms);
