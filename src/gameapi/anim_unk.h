#pragma once
// Character animation state, and the queries defined in apiobject_unk.cpp.
// Files with their own views (ANIMPACKET_s, CHARACTERMODEL_s, ...) cast to these.

#include "../nu2api/nucore/common.h"

// What a character is playing and blending.
struct ANIMPACKET_s {
  union {
    struct {
      union {
        f32 current_time; // 0x0
        f32 field_0x00; // 0x0
      };
      union {
        struct {
          union {
            f32 previous_time; // 0x4
            f32 field_0x04; // 0x4
          };
          f32 blend_elapsed; // 0x8
          f32 blend_duration; // 0xc
          union {
            f32 blend_source_time; // 0x10
            f32 time; // 0x10
          };
          union {
            f32 blend_target_time; // 0x14
            f32 time2; // 0x14
          };
          u8 pad_18[0x20 - 0x18];
          union {
            f32 field_0x20; // 0x20
            f32 time_secondary; // 0x20
          };
          u8 pad_24[0x30 - 0x24];
          union {
            u8 flags; // 0x30
            u8 field_0x30; // 0x30
          };
          u8 blending; // 0x31
          i16 blend_animation_a; // 0x32
          i16 blend_animation_b; // 0x34
          i16 animation_index; // 0x36
          union {
            i16 previous_animation; // 0x38
            i16 field_0x38; // 0x38
          };
          union {
            i16 requested_animation; // 0x3a
            i16 field_0x3a; // 0x3a
          };
          u8 blend_source_reversed; // 0x3c
          u8 blend_target_reversed; // 0x3d
          u8 current_reversed; // 0x3e
          u8 pad_3f[0x40 - 0x3f];
          u8 event_mask; // 0x40
          u8 pad_41[0x42 - 0x41];
          union {
            i16 overlay_animation; // 0x42, -1 when no overlay is active
            u16 frame; // 0x42
          };
          f32 field_0x44; // 0x44
        };
        u32 rest[0x44 / 4]; // 0x4
      };
    };
    u32 data[0x12]; // 0x0
    struct {
      u8 pad_0[0x36 - 0x0];
      u16 animation_index_36; // 0x36
      u16 previous_animation_38; // 0x38
      u16 requested_animation_3a; // 0x3a
    };
  };
};
struct MoveCharData;
struct PTH_Tab_s;
struct MoveCharData;
struct GRVHierarchy;
struct PTH_Tab_s;
struct MoveCharData;
struct MoveCharData;
struct MoveCharData;
struct PTH_Tab_s;
struct Hier006125f0;
struct CutDrawAnimConfig;
struct NUHGOBJ_EVAL;
// A loaded character model; APICHARSYS_s::models holds these.
struct CHARACTERMODEL_s {
  i16 model_id; // 0x0
  u8 flags; // 0x2
  u8 loaded; // 0x3
  union {
    struct GRVHierarchy *hierarchy; // 0x4
    GRVHierarchy *hierarchy_4; // 0x4
    Hier006125f0 *hierarchy_4_; // 0x4
    NUHGOBJ_EVAL *hierarchy_4__; // 0x4
  };
  union {
    void **model_data_a; // 0x8
    PTH_Tab_s **p8; // 0x8
    PTH_Tab_s **animation_configs; // 0x8
    u32 **anims; // 0x8
    MoveCharData *p08; // 0x8
    PTH_Tab_s **configs; // 0x8
    CutDrawAnimConfig **animation_configs_8; // 0x8
  };
  union {
    void **model_data_b; // 0xc
    i32 *tab; // 0xc
    MoveCharData *inner; // 0xc
    MoveCharData *p0c; // 0xc
    MoveCharData *data; // 0xc
    MoveCharData *ext; // 0xc
    MoveCharData *p0c_c; // 0xc
  };
  union {
    u8 pad10[0x6c - 0x10]; // 0x10
    struct {
      void **model_data_c; // 0x10
      void *poi; // 0x14
      i32 i18; // 0x18
      u8 pad_1c[0x64 - 0x1c];
      u32 model_size; // 0x64
      u32 anim_size; // 0x68
    };
    struct {
      u8 pad_10[0x14 - 0x10];
      i32 poi_14[1]; // 0x14
    };
    struct {
      u8 pad_10_[0x14 - 0x10];
      void *points_of_interest[1]; // 0x14
    };
  };
};
struct MINIANIMPACKET_s {
  f32 current_time;           // 0x00
  f32 previous_time;          // 0x04
  f32 blend_elapsed;          // 0x08
  f32 blend_duration;         // 0x0c
  f32 blend_source_time;      // 0x10
  f32 blend_target_time;      // 0x14
  u8 flags;                   // 0x18
  u8 blending;                // 0x19
  i16 blend_animation_a;      // 0x1a
  i16 blend_animation_b;      // 0x1c
  i16 current_animation_id;   // 0x1e
  i16 previous_animation_id;  // 0x20
  i16 requested_animation_id; // 0x22
};
#include "apiobject_unk_api.h"
