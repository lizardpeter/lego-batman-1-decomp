#pragma once
// What other files use of batman/unk_005be5b0.cpp.

#include "../nu2api/nucore/common.h"

struct AIPATHINFO_s;
struct GameObject_s;
struct RotationObject;
struct nuvec_s;

void RemoveGameObject(GameObject_s *object, i32 unused);
void GameObjectDimensions(GameObject_s *object);
void ScaleGameObject(GameObject_s *object);
void GetTopBot(GameObject_s *object);
GameObject_s *FindGameObject(i32 character_id, u32 required_flags,
                             i32 alive_only, i32 vehicle_only,
                             i32 non_level_only);
void GameObjectOrigin(GameObject_s *object);
void GameObjectRotation(RotationObject *object, i32 mode);
void SnapCreaturePos(GameObject_s *object, nuvec_s *position, i32 angle,
                     AIPATHINFO_s *path_info, i32 set_on_surface);
void SetFlicker(GameObject_s *object, f32 duration);
void GameObjectSetCanUse(GameObject_s *object, void *target, u8 action,
                         u8 action2, f32 parameter);
