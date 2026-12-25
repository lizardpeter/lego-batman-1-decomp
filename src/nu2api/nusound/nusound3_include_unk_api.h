#pragma once
// What other files use of nu2api/nusound/nusound3_include_unk.cpp.

#include "../nucore/common.h"

struct CamResetView;
struct GAMECAMERA_s;
struct SndBank;
struct nuvec_s;

void GameCam_Judder(GAMECAMERA_s *camera, f32 amount, i32 axis,
                    nuvec_s *source);
void FUN_005a2500(nuvec_s *center, nuvec_s *player_a, nuvec_s *player_b,
                  nuvec_s *reference);
i32 FUN_005a2640(u8 *obj, SndBank *system, i32 level_index);
void GameCam_Reset(CamResetView *cam);
void GameCam_Blend(GAMECAMERA_s *camera, f32 duration, f32 curve, i32 mode);
