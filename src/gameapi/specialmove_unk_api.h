#pragma once
// What other files use of gameapi/specialmove_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct SMObjView2_s;

u32 FUN_0062eed0(SMObjView2_s *obj);
u32 FUN_0062f2b0(char *obj);
i32 SpecialMove_VictimIgnoreAttacks(GameObject_s *obj);
i32 SpecialMove_Check(char *player, char *target, u32 flags, i32 type);
void SpecialMove_Start(char *a, char *b, i32 idx, i32 flag);
i32 FUN_0062fc50(char *obj);
void FUN_0062fd70(char *obj);
void FUN_0062ffc0(char *obj);
void FUN_00630320(char *obj);
void FUN_00630910(char *obj, u32 mask, i32 a3, i32 a4, f32 dt);
i32 SpecialMove_HasNextPhase(GameObject_s *object);
