#pragma once
// What other files use of gameapi/area_unk.cpp.

#include "../nu2api/nucore/common.h"

struct AREADATA_s;
struct KpObj;
struct LEVELDATA_s;
struct PART_s;
struct Part8380;
struct TargeterView;
struct nuhspecial_s;
struct nuvec_s;
struct partdebrissys_s;

void AddPartDebris(partdebrissys_s *sys, i32 index, nuvec_s *position);
void PartStop_Flickerer(PART_s *part);
Part8380 *FUN_005f7d90(void *owner, nuvec_s *position, f32 radius, u32 flags,
                       f32 range);
void MakePartVector(nuvec_s *out, nuvec_s *normal, f32 scale);
Part8380 *FUN_005f80c0(TargeterView *object, nuvec_s *position,
                       nuvec_s *direction, f32 radius, f32 range_squared,
                       i32 directional, i32 bolt_id);
Part8380 *FindPartBySpecial(nuhspecial_s *special);
void FUN_005f83e0(KpObj *obj, i32 animation, i32 excluded, i32 mode,
                  f32 vertical_scale, i32 use_reset_velocity, u16 *angle,
                  f32 amp, u8 arg28);
AREADATA_s *Area_FindByName(char *name, iptr *indexDest);
LEVELDATA_s *Area_FindStatusLevel(AREADATA_s *area, i32 *indexDest);
LEVELDATA_s *Area_FindNextPlayLevel(i32 levelIdx);
void FUN_005fc400(uptr *cursor, variptr_u);
void PartImpact_Brick(PART_s *part);
i32 PartDraw_Flickerer(PART_s *part);
