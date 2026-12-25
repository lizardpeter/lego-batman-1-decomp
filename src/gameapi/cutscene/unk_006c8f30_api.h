#pragma once
// What other files use of gameapi/cutscene/unk_006c8f30.cpp.

#include "../../nu2api/nucore/common.h"

struct ActInst;
struct SwInstance;
struct Unk006c9390CutScene;
struct Unk006c93b0CutScene;
struct Unk006c9a80Obj;
struct cut_scene_load_s;

void ListMoveAllToFront(void);
extern "C" void instNuGCutScenePause(Unk006c9390CutScene *cutscene, i32 pause);
void instNuGCutSceneEndButNotSystems(Unk006c93b0CutScene *cs);
ActInst *instNuGCutSceneFindActive(char *name);
void CutSceneSwapStreamAsset(SwInstance *instance);
void copyAnims(cut_scene_load_s *target, cut_scene_load_s *source);
i32 instNuGCutSceneSwapBuffers(Unk006c9a80Obj *o, i32 arg);
