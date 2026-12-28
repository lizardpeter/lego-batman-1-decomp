#pragma once
// What other files use of gameapi/gamestatus_lsw_unk.cpp.

#include "../nu2api/nucore/common.h"

struct Unk47d2a0Packet;

char *SetDrawGoldBrick(char *o, i32);
void NextStatusStage(Unk47d2a0Packet *packet);
void FUN_0064e8a0(f32 x, f32 y, f32 z, f32 scale, f32 collected_scale,
                  i32 max_pieces, Unk47d2a0Packet *packet, f32 phase);
void FUN_0064f500(Unk47d2a0Packet *packet, i32 selected, f32 alpha);
void DrawStatusScreen(void);
void UpdateStatusScreen(void);
void Unk_006511f0(char *);
