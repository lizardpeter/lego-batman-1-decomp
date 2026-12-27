#pragma once
// What other files use of nu2api/nuportal_unk.cpp.

#include "nucore/common.h"

struct NUGSCN_s;
struct NUHGOBJ_EVAL;
struct PortalRefOut;
struct RiaScene;
struct Unk7183e0Result;
struct Unk719950Table;
struct numtx_s;
struct nuplane_s;
struct nuvec_s;
struct state_anim_s;

extern "C" void NuTimeBarSlotReset(i32 set, i32 slot);
void NuTimeBarSlotBegin(i32 bar, i32 slot, i32 value);
i32 NuTimeBarSlotEnd(i32 bar, i32 slot);
extern "C" void NuTimeBarSlotSetEx(i32 bar, i32 slot, i32 a, i32 value);
extern "C" void NuTimeBarSetRender(i32);
extern "C" void NuVisiInstTree(Unk7183e0Result *result, void *scene);
extern "C" void NuPortalSetActive(NUGSCN_s *scene, i32 portal_id, i32 active);
extern "C" void NuPortalMaxDepth(NUGSCN_s *scene, i32 depth);
extern "C" i16 NuPortalWhichRoom(NUGSCN_s *scene, nuvec_s *position);
extern "C" i32 clipTestBox(nuvec_s *minimum, nuvec_s *maximum,
                           nuplane_s *planes, i32 plane_count);
extern "C" i32 StateAnimEvaluate2(state_anim_s *state, u8 *index, u8 *value,
                                  f32 frame);
extern "C" i32 StateAnimEvaluate(Unk719950Table *tbl, u8 *idx, u8 *out, f32 t);
extern "C" state_anim_s *StateAnimFixPtrs(state_anim_s *state, i32 delta);
extern "C" i32 NuGScnNumSpecials(RiaScene *scene);
extern "C" void NuGScnGetSpecial(PortalRefOut *out, RiaScene *scene, i32 idx);
extern "C" i32 NuHGobjGetLayerIndex(const char *name, NUHGOBJ_EVAL *object);
i32 FUN_00719db0(NUHGOBJ_EVAL *object, numtx_s *mtx, numtx_s *mtxs);
extern "C" i32 NuPortalVisibility(struct NUGSCN_s *scene);
