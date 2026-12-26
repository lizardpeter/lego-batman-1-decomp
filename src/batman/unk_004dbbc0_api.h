#pragma once
// What other files use of batman/unk_004dbbc0.cpp.

#include "../nu2api/nucore/common.h"

struct nuvec_s;
struct HEARTPOS_s;
struct PanelObjView_004dfc30;

void Unk_004dbe60(void);
void DrawPlayerIconPrompts(i32 active0, i32 select0, f32 alpha0, i32 other0,
                           i32 back0, i32 alternate0, i32 selecting0,
                           i32 active1, i32 select1, f32 alpha1, i32 other1,
                           i32 back1, i32 alternate1, i32 selecting1);
void FUN_004dda50(f32 x, f32 y, i32 count, i32 total, f32 scale_x, f32 scale_y,
                  f32 alpha, u16 angle);
i32 DrawHitPoints(PanelObjView_004dfc30 *obj, f32 x, f32 y, f32 scale,
                  f32 scale_factor, i32 alignment, f32 alpha, i32 pulse_enabled,
                  HEARTPOS_s *slot_pointer);
void DrawBossHitPoints(i32 a, i32 b);
void FUN_004e07b0(i16 *ids, nuvec_s *flags, f32 *alphas, i32 count,
                  void *normal, void *special);
void InitPanel(i32 flag);
void DrawPanel(void);
