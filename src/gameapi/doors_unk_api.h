#pragma once
// What other files use of gameapi/doors_unk.cpp.

#include "../nu2api/nucore/common.h"

struct DOOR_s;
struct GameObject_s;
struct WORLDINFO_s;
struct nuvec_s;

u8 *FindDoorEntry_00615490(WORLDINFO_s *ctx, i32 level, i32 id, nuvec_s *pos);
void FUN_006158f0(WORLDINFO_s *world, DOOR_s *door, GameObject_s *object,
                  i32 mode);
void Door_SetCamState(nuvec_s *camera, nuvec_s *target, i32 target_guid,
                      f32 start, f32 end, f32 blend_in, f32 blend_out,
                      i32 follow_target, i32 follow_camera, i32 borders);
