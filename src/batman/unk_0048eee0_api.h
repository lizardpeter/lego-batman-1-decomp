#pragma once
// What other files use of batman/unk_0048eee0.cpp.

#include "../nu2api/nucore/common.h"

struct GIZPANEL_s;
struct GameObject_s;
struct Obj00490af0;
struct SwObj;
struct SwOther;
struct WORLDINFO_s;

i32 Unk_ObjectWeirdTest(SwObj *obj, SwOther *other);
void Obj00490af0ClearFlag(GameObject_s *o);
void GizPanel_MoveCode(WORLDINFO_s *world, GameObject_s *game_object, i32 use);
void GizPanel_Reset(GIZPANEL_s *o);
