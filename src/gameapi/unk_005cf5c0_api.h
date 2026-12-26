#pragma once
// What other files use of gameapi/unk_005cf5c0.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk5cfc30Obj;
struct nuvec_s;

void FUN_005cf760(char *obj, i32 type, i32 sfx);
void FUN_005cfc30(Unk5cfc30Obj *obj, nuvec_s *start, nuvec_s *end);
i32 ObjLandReady(GameObject_s *obj);
i32 FUN_005cfe60(char *obj, i32 action);
void FUN_005d0160(char *obj);
void FUN_005d0400(char *obj);
i32 FUN_005d0910(char *obj);
void JumpCode(GameObject_s *object, i32 jump_pressed, i32 jump_held,
              u32 animation_set, i32 action_pressed, i32 action_held,
              i32 hit_effect);
