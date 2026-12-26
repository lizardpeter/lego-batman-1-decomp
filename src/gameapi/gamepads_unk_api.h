#pragma once
// What other files use of gameapi/gamepads_unk.cpp.

#include "../nu2api/nucore/common.h"

struct GAMECAMERA_s;
struct GAMEPAD_s;
struct GameObject_s;
struct TECHNO_s;
struct TechnoTarget_s;
struct Unk59f6d0Obj;
struct WORLDINFO_s;
struct nupad_s;
struct nuvec_s;

void GameAudio_PlaySfxById(i32 sfx_id, nuvec_s *position, i32 flags, i32);
void GameAudio_PlaySfx(i32 sfx, nuvec_s *position, i32 flags, i32 volume);
void GameAudio_PlaySfxAndSetVolume(i32 sfx, nuvec_s *position, f32 volume);
void AddLevSfx(WORLDINFO_s *world, nuvec_s *position, char *name, i32 sfx);
void ChatterSfx(GameObject_s *g, i32 a, f32 b);
void EngineNoiseCode(Unk59f6d0Obj *obj, i32 flag, i32 amount);
void PlayJumpSfx(GameObject_s *object_, i32 type);
void PlayFootStepSfx(GameObject_s *object_);
void PlayGruntSfx(GameObject_s *object);
void PlayHurtSfx(GameObject_s *object);
void FUN_005a0200(char *obj);
void GameCam_NewShake(GAMECAMERA_s *camera, f32 amount, f32 duration,
                      f32 speed);
void NewRumble(nupad_s *pad, f32 strength, i32);
void NewBuzz(nupad_s *pad, f32 duration, i32);
void NewBuzzFrames(nupad_s *pad, i32 frames, i32);
void NewRumbleAllPlayers(f32 strength, f32 duration, i32 frames, i32);
void HitRumble(GameObject_s *object);
void ConstantRumble(GameObject_s *object, f32 strength, f32 phase);
u16 GamePad_InputAngle(GameObject_s *object, GAMEPAD_s *pad);
TECHNO_s *Technos_FindControllingTechno(GameObject_s *object);
void *Technos_FindTgt(TechnoTarget_s *techno);
void FUN_005a6750(char *t, char *o);
