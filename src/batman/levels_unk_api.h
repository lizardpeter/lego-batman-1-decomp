#pragma once
// What other files use of batman/levels_unk.cpp.

#include "../nu2api/nucore/common.h"

struct PART_s;
struct DETONATOR_s;
struct GameObject_s;
struct LEVELDATA_s;
struct MENU_s;
struct Unk0050a950Obj;
struct Unk0050bc50Obj;
struct Unk504740Part;
struct WORLDINFO_s;

void PartImpact_Seed(Unk504740Part *part);
void PartImpact_BlackSeed(Unk504740Part *part);
void BotanicGardens_D_FireSeed(GameObject_s *obj, i32 type);
void FUN_0050a950(DETONATOR_s *obj, f32 *out);
void FUN_0050b410(PART_s *obj);
void FUN_0050b530(void);
void Unk_0050b6a0(void);
void GameDrawMenuEntry(MENU_s *menu, char *text);
LEVELDATA_s *Level_FindByName(char *name, iptr *idx_out);
void GoToNewLevel(i32 level_index);
void CompleteLevel(WORLDINFO_s *world);
void Unk_0060f8d0(char *);
void FUN_0050bc50(Unk0050bc50Obj *p);
void FUN_0060f100(LEVELDATA_s *cur, i32 b, i32 c, i32);
