#pragma once
// What other files use of gameapi/unk_00629750.cpp.

#include "../nu2api/nucore/common.h"

struct SteerObj;
struct Unk62acf0World;
struct GameObject_s;

i32 SecurityDoor_FindTypeIX(char *name);
i32 FUN_0062b910(Unk62acf0World *world, GameObject_s *obj);
void FUN_0062b9a0(Unk62acf0World *world, char *o);
i32 SteerTowardsTarget(SteerObj *o);
