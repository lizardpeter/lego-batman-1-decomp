#pragma once
// What other files use of gameapi/ripples_unk.cpp.

#include "../nu2api/nucore/common.h"

union RGBA;
struct WORLDINFO_s;
struct numtl_s;
struct numtx_s;
struct nuvec_s;
typedef struct ripple_set_s RIPPLE_SET;

// GLOBAL: LEGOBATMAN 0x009c5b24
extern RIPPLE_SET *g_unk009c5b24;

void RippleEffects_Configure(WORLDINFO_s *world, char *config);
void ResetRippleSet(RIPPLE_SET *set);
void InitRipples(RIPPLE_SET **result, VARIPTR *buffer, VARIPTR *unused_end,
                 i32 count);
void AddRipple(RIPPLE_SET *set, numtx_s *matrix, f32 size, f32 growth,
               f32 lifetime, f32 delay, RGBA start_color, RGBA end_color,
               i32 flags, numtl_s *material, nuvec_s *velocity);
void UpdateRippleSet(RIPPLE_SET *set);
void DrawRippleSet(RIPPLE_SET *set);
void DestroyRippleMtls(WORLDINFO_s *world);
