#pragma once
// What other files use of batman/move_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct JumpLinkA;
struct JumpLinkB;
struct JumpLinkView;
struct GameObject_s;
struct Unk4bc530Obj;
struct GameObject_s;
struct GameObject_s;
struct Unk4c0dc0View;
struct GameObject_s;
struct Unk4c51b0;
struct Unk4c51e0;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct GameObject_s;
struct numtx_s;
struct nuvec_s;

f32 FUN_004b8690(GameObject_s *o);
f32 FUN_004b87f0(char *p);
f32 FUN_004b8940(GameObject_s *o, f32 *out);
void FUN_004b8c10(GameObject_s *go, i32 reset);
void FUN_004b8eb0(GameObject_s *go);
f32 FUN_004ba060(GameObject_s *go, f32 x);
void CurrentStart(Unk4bc530Obj *o, i32 a, i32 b);
void FUN_004bc680(GameObject_s *go);
void FUN_004bd190(JumpLinkA *a, JumpLinkB *b, u16 i, i16 j);
void Uncouple_Objects(JumpLinkView *a, JumpLinkView *b);
void FUN_004be180(GameObject_s *object, numtx_s *m);
void ReleaseEat(GameObject_s *o);
void GrabVictim(GameObject_s *o, iptr v);
void EatVictim(GameObject_s *o);
GameObject_s *ObjOpponent(GameObject_s *object, f32 range, f32 extra_radius,
                          i32 allow_untargeted, i32 mode, i32 player_filter);
GameObject_s *FUN_004c0630(GameObject_s *object, f32 range, i32 arc);
void SetBallooningHeight(GameObject_s *p, f32 v);
void LetGoOfBalloon(GameObject_s *o);
i32 FUN_004c1a90(GameObject_s *o);
u32 ObjBlocking(GameObject_s *o);
void MakeThrowVector(f32 *out, f32 *p, f32 *q, f32 *r, f32 spd, f32 grav);
void Unk4c51b0_Clear(Unk4c51b0 *p);
void FUN_004c51e0(Unk4c51e0 *p);
void FUN_004c52d0(GameObject_s *p);
void Unk_ResetJumpCamera(GameObject_s *obj, i32);
void ForceLightning_Origin(GameObject_s *obj, nuvec_s *out, nuvec_s *p);
void FUN_004c6fa0(GameObject_s *obj, i32 arg);
void ResetForceBack(void);
void DrawForceGlowSprite(nuvec_s *position, f32 radius, i32 model, f32 alpha,
                         void *);
void FUN_004cc1e0(GameObject_s *object, i32 flag, f32);
void ApplyGravity(void *obj, f32 *gravity, f32 hover_height, f32 seek_rate,
                  f32 *ground_height);
void FUN_004d1100(GameObject_s *object);
void Move_DEFAULT(GameObject_s *object);
i32 FUN_004b8610(GameObject_s *object);
void Animate_CHARACTER(GameObject_s *obj);
void Animate_VEHICLE(GameObject_s *object);
void Animate_BEAST(GameObject_s *obj);
void Animate_JEDI(GameObject_s *object);
void Animate_CRITTER(GameObject_s *obj);
void Move_BEAST(GameObject_s *go);
void Move_CANNON(GameObject_s *go);
void Move_JEDI(GameObject_s *object);
void Move_CRITTER(GameObject_s *go);
void Move_CHARACTER(GameObject_s *object);
void FUN_004d9290(GameObject_s *o);
