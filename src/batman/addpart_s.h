#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "batman_types.h"

struct GameObject_s;
struct PART_s;
struct Unk0045ef10Part;
struct nuhspecial_s;
struct numtx_s;
struct nuvec_s;

struct ADDPART_s {
  numtx_s *matrix; // 0x00
  u32 pad4;
  nuvec_s *velocity; // 0x08
  u32 padc;
  GameObject_s *recipient; // 0x10
  f32 f14;                 // 0x14, start radius
  f32 f18;                 // 0x18, end radius
  f32 gravity;             // 0x1c
  u32 pad20;
  nuhspecial_s *special; // 0x24
  i32 part_id;           // 0x28
  u32 flags;             // 0x2c
  u32 pad30;
  void (*move)(Unk0045ef10Part *part, f32 time); // 0x34
  void (*deflect)(Unk0045ef10Part *part);        // 0x38
  u32 pad3c;
  void (*collide)(PART_s *part);                // 0x40
  void (*kill)(Unk0045ef10Part *part, i32 why); // 0x44
  u32 pad48[(0x9c - 0x48) / 4];
  f32 time_step; // 0x9c
  u32 pada0[(0xd0 - 0xa0) / 4];
  f32 model_scale; // 0xd0
  u32 padd4;
};
