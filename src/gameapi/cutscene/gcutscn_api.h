#pragma once
// What other files use of gameapi/cutscene/gcutscn.cpp.

#include "../../nu2api/nucore/common.h"

struct EndCharInstance;
struct GCutscene;
struct InstCutView;
struct instnugcutscene_s;
struct cut_load_character_s;
struct cut_load_locator_instance_s;
struct cut_load_locator_s;
struct cut_load_locator_system_s;
struct cut_load_rigid_s;
struct cut_scene_load_s;
struct instnugcutscene_s;
struct nugscn_s;
struct numtx_s;

void CutSceneLocatorFixUp(cut_scene_load_s *scene, i32 page);
void NuGCutRigidCalcMtx(cut_load_rigid_s *rigid, f32 frame, numtx_s *matrix);
void CutSceneEndCharactersPC(EndCharInstance *owner, f32 frame);
extern "C" void NuGCutCharAnimProcess(cut_load_character_s *character,
                                      f32 frame, numtx_s *matrix, i32 *visible,
                                      u32 *animation_index, f32 *animation_rate,
                                      f32 *blend_time, f32 *start_frame,
                                      i32 *layer_mask);
void GCutsceneSetCallback_ad7590(void (*fn)(i32, GCutscene *, f32, void *));
void GCutsceneSetCallback_ad7598(void (*fn)(void *));
void GCutsceneSetCallback_ad759c(void (*fn)(void *));
void GCutsceneSetCallback_ad75a4(void (*fn)(void *));
void GCutsceneSetCallback_ad75a8(void (*fn)(void *));
void GCutsceneSetCallback_ad75b4(void (*fn)(void *));
void SetUnk029f400c(u8 a, u8 b);
void *FUN_006ce9a0(char *path, variptr_u *buffer, variptr_u *end,
                   i32 no_stream_buffers);
void NuGCutSceneDestroy(GCutscene *cs);
extern "C" void NuGCutSceneFixUpExtra(void *asset, nugscn_s *gscene);
instnugcutscene_s *FUN_006ceef0(void *asset, i32 a, i32 b, char *name,
                                variptr_u *buffer, i32 c, i32 d);
extern "C" void instNuGCutSceneStop(InstCutView *owner);
void Unk_006cf0c0(instnugcutscene_s *p);
extern "C" void instNuGCutSceneStart(instnugcutscene_s *instance);
void FUN_006d0ba0(instnugcutscene_s *owner, cut_load_locator_system_s *system,
                  cut_load_locator_instance_s *instance,
                  cut_load_locator_s *locator, f32 frame, numtx_s *parent,
                  i32 paused);

struct CutDtorInst_s;
struct CutEndInst_s;

void FUN_006d1200(CutEndInst_s *inst);
extern "C" void instNuGCutSceneDestroy(CutDtorInst_s *inst);
struct CsInstance;
void ListMoveAllToFront(void);
CsInstance *instNuGCutSceneFindActive(char *name);
/* A locator function by name (CutFindLocatorFunction): reset when its scene
 * restarts, update every frame. */
typedef struct cut_locator_function_entry_s { // size 0x14
  char *name;                                 // 0x00
  u32 unknown_04;                             // 0x04
  void (*reset)(instnugcutscene_s *, cut_load_locator_system_s *,
                cut_load_locator_instance_s *,
                cut_load_locator_s *); // 0x08
  u32 unknown_0c;                      // 0x0c
  void (*update)(instnugcutscene_s *, cut_load_locator_system_s *,
                 cut_load_locator_instance_s *, cut_load_locator_s *, f32,
                 numtx_s *,
                 i32); // 0x10
} CUT_LOCATOR_FUNCTION_ENTRY;
void Unk_006c9050(CUT_LOCATOR_FUNCTION_ENTRY *functions);
