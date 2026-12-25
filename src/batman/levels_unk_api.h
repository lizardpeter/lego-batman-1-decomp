#pragma once
// What other files use of batman/levels_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct LEVELDATA_s;
struct MENU_s;
struct Unk0050a950Obj;
struct Unk0050bc50Obj;
struct Unk00512cf0Mtl;
struct Unk504740Part;
struct WORLDINFO_s;

void PartImpact_Seed(Unk504740Part *part);
void PartImpact_BlackSeed(Unk504740Part *part);
void BotanicGardens_D_FireSeed(GameObject_s *obj, i32 type);
void FUN_0050a950(Unk0050a950Obj *obj, f32 *out);
void FUN_0050b410(u8 *obj);
void FUN_0050b530(void);
void Unk_0050b6a0(void);
u32 Unk_00512cf0(u8 r, u8 g, u8 b, u8 a, Unk00512cf0Mtl *mtl, i32 flag);
void GameDrawMenuEntry(MENU_s *menu, char *text);
LEVELDATA_s *Level_FindByName(char *name, i32 *idx_out);
void Level_SetCurrent(i32 level_index);
void CompleteLevel(WORLDINFO_s *world);
void Unk_0060f8d0(char *);
void FUN_0050bc50(Unk0050bc50Obj *p);
void FUN_0060f100(LEVELDATA_s *cur, i32 b, i32 c, i32);
