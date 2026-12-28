#pragma once
// What other files use of gameapi/unk_0066c280.cpp.

#include "../nu2api/nucore/common.h"

struct ClearFlagObj;
struct GameObject_s;
struct TELEPORT_s;
struct GameObject_s;
struct WORLDINFO_s;

void Teleports_Draw(WORLDINFO_s *world, void *, f32);
TELEPORT_s *FUN_0066cc20(GameObject_s *object, f32 range, TELEPORT_s *only);
void Unk_0066d180(GameObject_s *);
void FUN_0066d190(GameObject_s *o, i32 arg2);
void ClearInnerFlag4(ClearFlagObj *o);
