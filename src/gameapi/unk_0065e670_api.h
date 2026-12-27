#pragma once
// What other files use of gameapi/unk_0065e670.cpp.

#include "../nu2api/nucore/common.h"

struct WORLDINFO_s;
struct Unk0065ecb0Owner;
struct nuvec_s;

struct SPLINETYPE_s {
  char *name;
  i32 *idx;
};

// GLOBAL: LEGOBATMAN 0x0096796c
extern i32 LEGO_SPLINETYPE_INVALID;
// GLOBAL: LEGOBATMAN 0x00ad1fd0
extern i32 LEGO_SPLINETYPE_FLOCK;
// GLOBAL: LEGOBATMAN 0x00ad1fd4
extern i32 LEGO_SPLINETYPE_DETONATORGUIDE;
// GLOBAL: LEGOBATMAN 0x00ad1fd8
extern i32 LEGO_SPLINETYPE_PUSHOBSTACLE;
// GLOBAL: LEGOBATMAN 0x00ad1fdc
extern i32 LEGO_SPLINETYPE_CLIMBGUIDE;

i32 edSpline_GetNumSplines(WORLDINFO_s *p);
i32 edSpline_GetSplineType(WORLDINFO_s *p, i32 i);
i32 edSpline_GetSplinePtr(WORLDINFO_s *p, i32 i);
void edSpline_RegisterSplineTypes(SPLINETYPE_s *entries);
void *edSpline_SplineFind(WORLDINFO_s *owner, char *name);
void *FUN_0065f4b0(char *ctx, nuvec_s *pos, f32 *outDist, nuvec_s *outPt,
                   i32 mode, void **outEntry);
