#pragma once
// What other files use of batman/gameobjects_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Obj_004a3fc0;
struct nuvec_s;

i32 TagCode(GameObject_s *source_in, GameObject_s *destination_in, i32 takeover,
            i32 blend_camera, i32 unused);
i32 TagCharacter(char *a, char *b, i32 c);
void Obj_GetSlotPos_004a3fc0(Obj_004a3fc0 *o, nuvec_s *out);
void ReleaseTakeOver(GameObject_s *obj, i32 a);
i32 TakeOverStart_004a4750(char *obj, char *other, i32 blend, i32);
void TakeOverGameObject2(char *a, char *b, i32 c);
void TakeOver2GetIn(char *a, char *b);
void Unk_004a6260(i32, i32);
