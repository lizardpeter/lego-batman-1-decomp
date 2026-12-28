#pragma once

#include "../gameapi/gameapi_types.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"

struct TubeCharModel;
struct nuvec_s;

struct CABLE_s;
struct TubeCharModel;
struct CableModelView;
struct CablePad;
struct TubeObj {
  union {
    u8 pad0[0x54]; // 0x0
    struct {
      u8 pad_0[0x28 - 0x0];
      nuvec_s obstacle_pos; // 0x28, when the target is an obstacle
      u8 pad_34[0x50 - 0x34];
      CableModelView *character_model; // 0x50
    };
    struct {
      u8 pad_0_[0x50 - 0x0];
      u8 *p50; // 0x50
    };
  };
  union {
    TubeCharModel *model; // 0x54
    u8 *p54;              // 0x54
  };
  u8 pad_58[0x68 - 0x58];
  nuvec_s velocity; // 0x68
  u8 pad_74[0x80 - 0x74];
  nuvec_s pos; // 0x80
  u8 pad_8c[0x1dc - 0x8c];
  f32 radius;      // 0x1dc
  f32 half_height; // 0x1e0
  u8 pad_1e4[0x1fc - 0x1e4];
  u32 flags1fc; // 0x1fc
  f32 move_x;   // 0x200
  u8 pad_204[0x208 - 0x204];
  f32 move_z; // 0x208
  u8 pad_20c[0x21c - 0x20c];
  f32 floor_height; // 0x21c
  u8 pad_220[0x251 - 0x220];
  i8 surface; // 0x251
  u8 pad_252[0x257 - 0x252];
  u8 dead; // 0x257
  u8 pad_258[0x259 - 0x258];
  u8 object_id; // 0x259
  u8 pad_25a[0x290 - 0x25a];
  union {
    struct {
      u8 pad_290[0x8b4 - 0x290];
      nuvec_s contact_normal; // 0x8b4
    };
    u8 script_processor[0x98c - 0x290]; // 0x290
  };
  f32 context_timer; // 0x98c
  u8 pad_990[0x9db - 0x990];
  i8 context; // 0x9db
  u8 pad_9dc[0xb98 - 0x9dc];
  union {
    f32 locator_matrices[16][4][4]; // 0xb98
    struct {
      u8 pad_b98[0xbc8 - 0xb98];
      struct {
        nuvec_s v;
        u8 pad[0x40 - 0xc];
      } slots[1]; // 0xbc8
    };
  };
  u8 pad_f98[0x112c - 0xf98];
  CablePad *f_112c; // 0x112c
  u8 pad_1130[0x1158 - 0x1130];
  TubeObj *linked; // 0x1158
  u8 pad_115c[0x130c - 0x115c];
  u8 flags130c; // 0x130c
  u8 pad_130d[0x1310 - 0x130d];
  u8 f_1310; // 0x1310
  u8 pad_1311[0x13c4 - 0x1311];
  nuvec_s *context_target; // 0x13c4
  u8 pad_13c8[0x1414 - 0x13c8];
  u32 flags1414; // 0x1414
  u8 pad_1418[0x157c - 0x1418];
  CABLE_s *cable; // 0x157c
  u8 pad_1580[0x15b0 - 0x1580];
  union {
    i16 id;      // 0x15b0
    u16 id_15b0; // 0x15b0
  };
  u8 pad_15b2[0x15c0 - 0x15b2];
  u8 contact_count; // 0x15c0
  u8 pad_15c1[0x1648 - 0x15c1];
};
