#pragma once
// What other files use of gameapi/unk_00603a30.cpp.

#include "../nu2api/nucore/common.h"

struct GAMEANIMOBJPOOL_s;
struct GAMEANIMOBJ_s;
struct GAMEANIMSET_s;
struct GAMEANIMSYS_s;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;

GAMEANIMSET_s *GameAnimSet_Create(variptr_u *buf, variptr_u *buf_end,
                                  GAMEANIMOBJPOOL_s *object_pool,
                                  GAMEANIMSYS_s *system);
void GameAnimSet_EvaluateState(GAMEANIMSET_s *set);
GAMEANIMOBJPOOL_s *GameAnimSet_CreateObjectPool(variptr_u *buf, variptr_u *end,
                                                i32 object_data_size,
                                                i32 capacity);
GAMEANIMOBJ_s *GameAnimSet_AddObject(GAMEANIMSET_s *set, nuhspecial_s *sp,
                                     f32 start, f32 end, i32 append,
                                     i32 update_range);
i32 GameAnimSet_GetAveragePos(GAMEANIMSET_s *set, nuvec_s *position,
                              i32 frame_selection, i32 include_animated,
                              i32 include_static);
i32 GameAnimSet_GetCentreAndRadius(GAMEANIMSET_s *set, nuvec_s *centre,
                                   f32 *radius, f32 *radius_xz,
                                   i32 frame_selection, i32 include_animated,
                                   i32 include_static);
i32 GameAnimSet_IsAnimationReset(GAMEANIMSET_s *set);
i32 GameAnimSet_Play(GAMEANIMSET_s *set, f32 speed, i32 evaluate_state);
i32 GameAnimSet_PlayToFrame(GAMEANIMSET_s *set, f32 target, f32 a, f32 b);
i32 GameAnimSet_Stop(GAMEANIMSET_s *set);
i32 GameAnimSet_SetRepeating(GAMEANIMSET_s *set, i32 repeating);
i32 GameAnimSet_JumpToEnd(GAMEANIMSET_s *set);
i32 GameAnimSet_JumpToStart(GAMEANIMSET_s *set);
void GameAnimSet_JumpToAnimPos(GAMEANIMSET_s *set, f32 position);
f32 GameAnimSet_GetCurrentFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetStartFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetEndFrame(GAMEANIMSET_s *set);
f32 GameAnimSet_GetAnimPos(GAMEANIMOBJ_s *object);
f32 GameAnimSet_GetCompletionRatio(GAMEANIMSET_s *set);
void GameAnimSet_SetVisibility(GAMEANIMSET_s *set, i32 visibility);
void GameAnimSet_DrawReflection(GAMEANIMSET_s *set, i32 axis, f32 offset,
                                numtx_s *matrix);
void GameAnimSys_Update(GAMEANIMSYS_s *system);
