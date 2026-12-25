#pragma once
// What other files use of gameapi/carrying_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GIZMOBLOWUPTYPE_s;
struct GIZMOBLOWUP_s;
struct GameObject_s;
struct MINIKIT;
struct Unk00647b60Obj;
struct Unk00647dd0Msg;
struct Unk645490Obj;
struct Unk645660Obj;
struct WORLDINFO_s;

i32 SuperCarry_Carrying(GameObject_s *object);
void SuperCarry_Release(Unk645490Obj *o);
GIZMOBLOWUP_s *SuperCarry_CarryingType(GameObject_s *object,
                                       GIZMOBLOWUPTYPE_s *type);
void FUN_00645660(Unk645660Obj *obj, i32);
void FUN_00645f20(WORLDINFO_s *world, GameObject_s *object);
i32 AllMiniKitsDone(char *p, u32 mask);
void MiniKit_Tick(Unk00647b60Obj *o);
void MiniKit_End(Unk00647dd0Msg *message);
void FUN_00647eb0(void);
void MiniKit_Load(MINIKIT *minikit, i32 id, variptr_u *buf, variptr_u *buf_end,
                  void *);
