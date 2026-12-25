#pragma once
// What other files use of batman/powerup_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GameObject_s;
struct Unk0048dd90Obj;
struct Unk0048df00Obj;
struct Unk48bf70Msg;
struct WORLDINFO_s;
struct nuvec_s;

void GizmoPickup_CollectCoin(WORLDINFO_s *world, nuvec_s *position,
                             i32 type_index, i32 model_variant,
                             GameObject_s *object, i32 ignored);
void FUN_0048d2c0(void *a, void *b, f32 c, f32 d, i32);
void FUN_0048d480(void *a, void *b, void *c, f32 d, f32 e, i32);
void FUN_0048d870(void *a, void *b, f32 c, f32 d, i32);
i32 ReleaseHearts(void);
void FUN_0048dd90(i32 id, Unk0048dd90Obj *o);
u32 FUN_0048df00(Unk0048df00Obj *obj, i32 type);
void FUN_0048e780(i32 type_id, void *position, nuvec_s *velocity, f32 lifetime,
                  f32 scale, i32);
void FUN_0048e9e0(i32 coins, nuvec_s *position, i32 player, f32 unused,
                  void *owner, i32 random_types, i32);
void FUN_0048ba20(char *object, nuvec_s *position, u16 rotation, i32 flags);
void EndScoreMessage(Unk48bf70Msg *message);
void FUN_0048de90(i32 coins, u8 *counts);
void FUN_0048ee10(u8 *counts, i32 a2, i32 a3, f32 f4, f32 f5, f32 f6);
