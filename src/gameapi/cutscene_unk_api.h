#pragma once
// What other files use of gameapi/cutscene_unk.cpp.

#include "../nu2api/nucore/common.h"

struct CS_WORLDINFO_s;
struct DcoCutScene;
struct CUTINFO_s;
struct CutResetInstance;
struct cutsys_s;
struct nugscn_s;

cutsys_s *CutScenes_Load(char *config, nugscn_s *gscn1, nugscn_s *gscn2,
                         i32 param1, variptr_u *buf, variptr_u *buf_end,
                         i32 param2, i32 param3, CS_WORLDINFO_s *world);
void CutScenes_InitSystem(DcoCutScene *system);
CUTINFO_s *CutScene_Find(cutsys_s *system, char *name);
void *CutScenePlayer_Active(void);
i32 FUN_0061d770(i32 index);
void CutScene_ResetCharacters(CutResetInstance *instance);
void CutScene_CreateCharacterInstance(
    struct cut_load_character_s *character,
    struct CutEvalCharacterInstance *instance);
void *NewCutScene(void *info, cutsys_s *system, char *name, i32);
