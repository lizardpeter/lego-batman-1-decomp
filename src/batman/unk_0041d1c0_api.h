#pragma once
// What other files use of batman/unk_0041d1c0.cpp.

#include "../nu2api/nucore/common.h"

struct ANIMPACKET_s;
struct AREADATA_s;
struct CHARACTERDATA_s;
struct CHARACTERMODEL_s;
struct CHARFIXUP_s;
struct COLLECTION_s;
struct GameObject_s;
struct GameObject_s;
struct Unk426f80Obj;
struct Unk42a990Obj;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;

COLLECTION_s *VehicleArea_GetCollection(AREADATA_s *area);
void FixUpCharacters(CHARFIXUP_s *fixup);
void FUN_0041db30(GameObject_s *obj, void *);
void ResetPlayerAI(GameObject_s *obj);
void DeactivateGameObject(GameObject_s *obj);
void DeactivateCharacter(char *name);
void FUN_0041e0c0(char *obj);
void FUN_0041e3e0(void);
void FUN_0041e4f0(char *obj);
void ResetCharacterIdle(char *obj, i32 mode, i32 anim);
void FUN_0041e930(GameObject_s *obj);
void TerrainPlayer(GameObject_s *obj);
void FUN_00423780(char *obj, i32 flag);
void FUN_00425ed0(i32 slot, CHARACTERMODEL_s *model, ANIMPACKET_s *packet,
                  i32 anim, u16 angle, nuvec_s *pos, u32 layers,
                  GameObject_s *obj, nuhspecial_s *special, f32 extra_scale);
u32 FUN_004269a0(u32 bits, GameObject_s *obj);
i32 FUN_00426f80(Unk426f80Obj *obj);
void ResetPlayerMoves(GameObject_s *object);
void ResetPlayer(char *object, i32 reset_moves, nuvec_s *position,
                 i32 snap_to_surface);
i32 NewPlayerCharacter(char *object, i32 id, i32 old_id, i32 unused);
i32 InitCreature(GameObject_s *object, i32 id, iptr parameter);
i32 GameDrawCharacterModel(CHARACTERMODEL_s *model, ANIMPACKET_s *animation,
                           numtx_s *matrix, numtx_s *secondary,
                           numtx_s *reflection, numtx_s *auxiliary,
                           GameObject_s *object, u32 flags,
                           CHARACTERDATA_s *character_data);
void FUN_0042aaf0(Unk42a990Obj *obj, i32 a2, i32 locator, numtx_s *a4, i32 a5,
                  numtx_s *mtx, i32 a7, iptr a8);
void InitPlayerAI(GameObject_s *object);
