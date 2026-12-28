#pragma once
// What other files use of gameapi/unk_00663840.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct RIDEOBJECT_s;
struct GameObject_s;
struct GameObject_s;

RIDEOBJECT_s *RideObject_FindByObj(GameObject_s *key);
RIDEOBJECT_s *RideObject_FindAvailable(GameObject_s *obj, i32 flag);
void FUN_00663fb0(void *unused, GameObject_s *obj);
