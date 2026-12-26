#pragma once
// What other files use of gameapi/unk_0065e670.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct IndexEntryView;
struct Unk0065ecb0Owner;
struct nuvec_s;

i32 edSpline_GetNumSplines(WORLDINFO_s *p);
i32 edSpline_GetSplineType(WORLDINFO_s *p, i32 i);
i32 edSpline_GetSplinePtr(WORLDINFO_s *p, i32 i);
void edSpline_RegisterSplineTypes(IndexEntryView *entries);
void *edSpline_SplineFind(WORLDINFO_s *owner, char *name);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);
