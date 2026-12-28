#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "gameobjects_unk_vars.h"

struct AIAREA_s;

struct AIAreaOwner_s {
  u8 pad0[0x244];
  AIAREA_s *areas; // 0x244
};

struct MoveUnk4cc9f0Obj {
  void Update();
};

typedef struct STATUSCOLLECT_s {
  union {
    u16 completion_points;  // 0x0
    u8 completion_points_0; // 0x0
  };
  u8 gold_bricks; // 0x2
  u8 flags;       // 0x3, 1: 100%, 2: all gold bricks
} STATUSCOLLECT_s;

struct Unk00acad34 {
  u8 pad0[0x84];
  i16 id_weirdo1; // 0x84
  i16 id_weirdo2; // 0x86
};

typedef float f32;

extern char g_unk00851578[];
extern char g_unk009cabdc[];
extern char g_unk009d1340[];
extern f32 g_unk00851120;
extern f32 g_unk00a96078;
extern i32 Text_Language;
extern iptr g_unk0094d3a4;
extern iptr g_unk0094d3a8;
extern iptr g_unk0094d3ac;
extern i32 g_unk00960578;
// GLOBAL: LEGOBATMAN 0x009c5a04
extern i32 g_9c5a04;
extern i32 saveload_autosave;
extern int g_unk009d5900;
extern void *g_unk009d58fc;
