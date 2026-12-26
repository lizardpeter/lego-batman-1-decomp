#pragma once
// What other files use of gameapi/playeritems_unk.cpp.

#include "../nu2api/nucore/common.h"

struct COINPACKET_s;
struct CharPlatformSys;
struct CreditsObj_s;
struct GameObject_s;
struct Obj0063a110;
struct PLAYERITEMTYPE_s;
struct Pk635180Area;
struct Pk635180Ent;
struct PlayerItemOwnerView;
struct Unk005f1f50Obj;
struct Unk005f1fa0Obj;
struct Unk005f25e0Msg;
struct Unk00636060Msg;
struct Unk0063a2f0Obj;
struct Unk0063a360Obj;
struct Unk5e7600Ent;
struct Unk5f10f0View;
struct Unk5f1330Mid;
struct Unk5f1330Obj;
struct Unk5f13d0Obj;
struct Unk5f1480Obj;
struct Unk5f4550Obj;
struct Unk5f5350TgtA;
struct Unk5f5350TgtB;
struct Unk636d00Obj;
struct Unk63a750Obj;
struct Unk63acd0Obj;
struct Unk_WorldInfo5220Entry;
struct nuhspecial_s;
struct nuvec_s;

void FUN_005edce0(CreditsObj_s *);
u8 *PlayerItemType_FindFromSpecial(nuhspecial_s *special);
i16 PlayerItemType_FindIXFromName(char *name);
PLAYERITEMTYPE_s *PlayerItemType_FindFromIx(i32 ix);
void PlayerItem_ReleaseBlowup(u32 *id, u32 flag);
i64 GetUnk5f10f0(Unk5f10f0View *p);
u64 PlayerItems_GetAllCarriedItemFlags(GameObject_s *object);
i32 PlayerItems_DontPickUpItemType(GameObject_s *obj, PLAYERITEMTYPE_s *type);
Unk5f1330Mid *PlayerItems_CurrentItem(Unk5f1330Obj *p);
void FUN_005f13d0(Unk5f13d0Obj *o);
i32 FUN_005f1480(GameObject_s *o);
void Unk005f1f50(GameObject_s *obj);
i32 Unk005f1fa0(Unk005f1fa0Obj *obj);
i32 FUN_005f1ff0(char *o);
i32 FUN_005f23e0(char *obj);
i32 FUN_005f2420(char *obj);
i32 PlayerItems_DropCurrentItem(GameObject_s *obj, i32 a, nuvec_s *v);
void PlayerItems_Consume(PlayerItemOwnerView *obj, u8 amount);
i32 FUN_005f4550(Unk5f4550Obj *a, u8 *b, i32 c);
void FUN_005f4e00(GameObject_s *obj);
i32 FUN_005f5350(GameObject_s *obj, Unk5f5350TgtA *a, Unk5f5350TgtB *b);
i32 GizmoPickup_BeenTurnedOn(Unk_WorldInfo5220Entry *pickup);
Pk635180Ent *GizmoPickup_InBox(Pk635180Area *area, i32 player, f32 *centre,
                               f32 *half);
void ResetCoinPacket(COINPACKET_s *packet);
void CoinTotal_Draw(i32 total, f32 y, f32 scale, i32 remember_positions,
                    f32 icon_phase, i32 red, i32 green, i32 blue);
i32 CanDrawCoins(u32 arg);
void AddMiscPickups(nuvec_s *pos, i32 d, i32 type, i32 b, i32 e);
void GizmoPickups_Update(Unk636d00Obj *o, void *, f32);
GameObject_s *CharPlatform_FindObjFromPlatID(CharPlatformSys *sys, i32 plat_id);
i32 FaceOpponent(GameObject_s *object, nuvec_s *position);
void SetWeaponOut(GameObject_s *object);
void FastWeaponOut(GameObject_s *object, i32 force_sound);
void WeaponInCode(GameObject_s *object);
void FUN_0063a020(GameObject_s *object);
void FUN_0063a110(Obj0063a110 *o);
i32 FUN_0063a2f0(Unk0063a2f0Obj *obj);
i32 StepBackFromTarget(Unk0063a360Obj *object);
void FUN_0063a620(char *obj);
void FUN_0063a690(GameObject_s *obj);
nuvec_s *FUN_0063a750(Unk63a750Obj *attacker, Unk63a750Obj *target, f32 unused,
                      f32 gap);
i32 FUN_0063acd0(Unk63acd0Obj *obj, i32 idx, Unk5e7600Ent *ents, i32 n,
                 i16 *out, i32 max);
void FUN_005f25e0(Unk005f25e0Msg *message, nuvec_s *position, f32 scale);
void GameMsg_DrawAdjustNewPos_CoinToTotal(Unk00636060Msg *msg);
void PlayerItems_RemoveItems(GameObject_s *obj, i32 a, i32 b, i32 drop,
                             u64 mask);
