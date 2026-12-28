#pragma once

// Types of gamestatus_lsw_unk.cpp that other files use too.

#include "../nu2api/nucore/common.h"

struct Unk47d2a0Packet;
struct nuhspecial_s;

// One page of the results after a level.
struct STATUS_STAGE_s {
  void (*draw)(STATUS_STAGE_s *stage, Unk47d2a0Packet *packet, i32 current);
  void (*update)(STATUS_STAGE_s *stage, Unk47d2a0Packet *packet,
                 f32 dt);                                       // 0x04
  void (*init)(STATUS_STAGE_s *stage, Unk47d2a0Packet *packet); // 0x08
  i32 type;              // 0x0c, -1 ends the table
  i32 f_10;              // 0x10
  char *name;            // 0x14
  nuhspecial_s *special; // 0x18
  u8 shown;              // 0x1c
  u8 pad1d[0x20 - 0x1d];
  i32 state;    // 0x20
  f32 timer;    // 0x24
  f32 duration; // 0x28
};
