#pragma once

#include "../../nu2api/nucore/common.h"
#include "../gameapi_types.h"

struct CutEndScene_s;

struct EndCharInstSys;
struct EndCharScene;
struct CutDestroyScene_s;
struct CutDtorNode_s;
struct CutDtorSub_s;
struct CutDtorNode_s {
  CutDtorNode_s *next; // 0x0
  CutDtorNode_s *prev; // 0x4
};
struct CutEndInst_s {
  union {
    char pad0[0x58];    // 0x0
    CutDtorNode_s link; // 0x0
  };
  union {
    CutEndScene_s *scene;         // 0x58
    EndCharScene *scene_58;       // 0x58
    CutDtorSub_s *sub58;          // 0x58
    CutDestroyScene_s *scene_58_; // 0x58
  };
  CutDtorSub_s *sub5c; // 0x5c
  u8 pad_60[0x88 - 0x60];
  u32 flags_88; // 0x88
  u32 flags_8c; // 0x8c
  f32 f90;      // 0x90
  f32 f94;      // 0x94
  u8 pad_98[0x9c - 0x98];
  union {
    u8 *p9c;      // 0x9c
    iptr *p9c_9c; // 0x9c
  };
  union {
    char pada0[4]; // 0xa0
    i32 **pa0;     // 0xa0
  };
  union {
    i32 ia4;                            // 0xa4
    EndCharInstSys *character_instance; // 0xa4
    i32 **pa4;                          // 0xa4
    char **character_instance_a4;       // 0xa4
  };
  union {
    void *ia8; // 0xa8
    i32 **pa8; // 0xa8
  };
  iptr *pac; // 0xac
};
