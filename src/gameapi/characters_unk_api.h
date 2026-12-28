#pragma once
// What other files use of gameapi/characters_unk.cpp.

#include "../nu2api/nucore/common.h"

struct APICHARACTERMODELLIST_s;
struct CHARACTERMODEL_s;
struct CHARVARIANT_s;
struct CSWORLD_s;
struct EXTRAMODEL_s;
struct GCDATA_s;
struct ICONLISTENT_s;
struct IconDrawName;
struct nugscn_s;
struct nuhspecial_s;
struct numtx_s;

void Unk_0061f120(i32 idx);
i32 Unk_0061f150(i32 idx);
iptr CharIDFromName(char *name);
void CharScenes_LevelLoad(CSWORLD_s *world);
nuhspecial_s *CharScene_FindHSpecial(CSWORLD_s *world, i32 id);
void CharScene_Draw(CSWORLD_s *world, i32 id, numtx_s *mtx,
                    numtx_s *reflection_mtx);
void CharScenes_AreaDump(void);
nugscn_s *IconScene_FindById(i32 id);
void IconScenes_Load(ICONLISTENT_s *list, i32 unused, variptr_u *buf_a,
                     variptr_u *buf_end);
void IconScenes_Dump(void);
void FUN_0061f8f0(i32 id, IconDrawName *name, f32 x, f32 y, f32 z, f32 scale,
                  i32 special_index, f32 alpha_a, f32 alpha_b, i32 draw_icon,
                  nuhspecial_s *special);
i32 LayerFromName(GCDATA_s *character, char *name);
void CharVariants_Init(CHARVARIANT_s *variants, i32 count);
i32 CharVariant_Find(char *name);
void ExtraModels_MakeList(APICHARACTERMODELLIST_s *models, i32 count,
                          EXTRAMODEL_s *extra, i16 *out, i32 max);
i32 MakeLayerList_Name(CHARACTERMODEL_s *model, i16 *output, u32 mask);
