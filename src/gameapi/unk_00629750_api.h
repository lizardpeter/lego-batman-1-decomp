#pragma once
// What other files use of gameapi/unk_00629750.cpp.

#include "../nu2api/nucore/common.h"

struct SteerObj;
struct Unk62acf0World;
struct Unk62b910Obj;

i32 SecurityDoor_FindTypeIX(char *name);
i32 FUN_0062b910(Unk62acf0World *world, Unk62b910Obj *obj);
void FUN_0062b9a0(Unk62acf0World *world, char *o);
i32 SteerTowardsTarget(SteerObj *o);
