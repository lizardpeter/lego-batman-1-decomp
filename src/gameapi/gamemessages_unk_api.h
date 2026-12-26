#pragma once
// What other files use of gameapi/gamemessages_unk.cpp.

#include "../nu2api/nucore/common.h"

struct ADDGAMEMSG_s;
struct DETONATOR_s;
struct DETWORLD_s;
struct FancyView_005d4480;
struct GAMEMESSAGE_s;
struct GameObject_s;
struct Unk5d6d10Obj;
struct nuvec_s;

void ResetGameMessages(void);
struct GAMEMESSAGE_s *AddGameMsg(ADDGAMEMSG_s *message);
void *AddGameMessage(char *text, nuvec_s *position, f32 scale,
                     nuvec_s *target_position, f32 target_scale, u8 red,
                     u8 green, u8 blue, u32 flags, f32 duration);
i32 FindGameMsgs(i32 type, i32 unused, i32 clear, i32 player,
                 GAMEMESSAGE_s *exclude, GAMEMESSAGE_s **out);
void AddFancyMessageRGB(char *text, f32 x, f32 y, f32 scale, f32 duration,
                        i32 message_id, u8 red, u8 green, u8 blue);
DETONATOR_s *Detonator_FindOldest(GameObject_s *owner, f32 range);
void Detonator_Explode(DETWORLD_s *world, DETONATOR_s *det, i32 clear_char);
void FUN_005d6d10(DETWORLD_s *world, Unk5d6d10Obj *o);
void FUN_005d4220(FancyView_005d4480 *v, nuvec_s *pos, f32 scale);
i32 Unk_005d7750(GameObject_s *owner);
