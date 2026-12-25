#pragma once
// What other files use of gameapi/gamestatus_lsw_unk.cpp.

#include "../nu2api/nucore/common.h"

struct StatusPacket64;

char *SetDrawGoldBrick(char *o, i32);
void NextStatusStage(StatusPacket64 *packet);
void FUN_0064e8a0(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale,
                  i32 max_pieces, StatusPacket64 *packet, f32 phase);
void FUN_0064f500(StatusPacket64 *packet, i32 selected, f32 alpha);
void DrawStatusScreen(void);
void UpdateStatusScreen(void);
void Unk_006511f0(char *);
