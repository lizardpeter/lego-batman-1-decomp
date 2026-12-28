// nu2api/nu3d/nuhspecial.h: the 12-byte special handle alone, for headers
// that embed one without needing the scene layouts (nuspecial.h has those).
// After ref/saga/src/nu2api/nu3d/nuhspecial.h.

#pragma once

#include "../nucore/common.h"

struct nugscn_s;
struct nuspecial_s;
struct NUDISPLAYSPECIAL;

struct nuspecial_s;
struct nugscn_s;
struct nugscn_s;
struct Unk720f40Disp;
struct Unk720f40Inst;
struct Unk720f40Scene;
struct nuhspecial_s {
  union {
    struct {
      nugscn_s *scene; // 0x0
      nuspecial_s *special; // 0x4
      NUDISPLAYSPECIAL *display_special; // 0x8
    };
    u32 v[3]; // 0x0
    void *scene_0; // 0x0
    struct {
      i32 a; // 0x0
      void *b; // 0x4
      void *special_8; // 0x8
    };
    i32 b_0[3]; // 0x0
    struct {
      Unk720f40Scene *scene_0_; // 0x0
      i32 b_4; // 0x4
      i32 c; // 0x8
    };
    struct {
      u8 pad_0[0x4 - 0x0];
      Unk720f40Inst *inst; // 0x4
      Unk720f40Disp *disp; // 0x8
    };
  };
};
typedef struct nuhspecial_s NUHSPECIAL;
