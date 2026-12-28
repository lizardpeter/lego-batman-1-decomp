// nu2api/nu3d/nuspecial.h: the special handle (scene, legacy special, display
// special) that the NuSpecial* API works on. Names and layouts follow
// ref/saga/src/nu2api/nu3d/nuhspecial.h, nuspecial.h and nugscn.h; only
// evidenced fields declared.

#pragma once

#include "../numath/numath.h"
#include "nuhspecial.h"

struct numtl_s;
struct NUGSPLINE;

struct nuinstanim_s {
  numtx_s mtx;   // 0x0, matrix-first record
  float tfactor; // 0x40, saved to 0x54 by SaveSceneObjectAnimTFactors
  union {
    unsigned char pad0[0x4c - 0x44]; // 0x44
    f32 tfirst;                      // 0x44
  };
  float ltime; // 0x4c
  union {
    unsigned char flags50; // 0x50, bit 0: playing
    struct {
      u8 playing : 1; // 0x50:0
    };
    u32 f50; // 0x50
    struct {
      u32 playing_50_0 : 1; // 0x50:0
      u32 bits1 : 2;        // 0x50:1
      u32 repeating : 1;    // 0x50:3
    };
  };
  float saved_tfactor;    // 0x54
  float prev_eval_time;   // 0x58, (EvalAnim2)
  unsigned short anim_ix; // 0x5c, index into nugscn_s::instance_animation_data
  u16 instance_index;     // 0x5e
};

// Legacy scene instance, 0x50 bytes (saga NuLegacyInstanceLayout).
struct nuinstance_s {
  numtx_s mtx;        // 0x00
  short object_index; // 0x40
  unsigned char pad0[2];
  union {
    unsigned int flags; // 0x44, bit 0 = visible
    struct {
      unsigned int visible : 1;            // bit 0
      unsigned int on_screen : 1;          // bit 1
      unsigned int bit2 : 1;               // bit 2
      unsigned int no_visibility_test : 1; // bit 3
    };
  };
  nuinstanim_s *animation; // 0x48
  unsigned char pad1[0x50 - 0x4c];
};

struct nuinstance_s;
// Legacy scene special, 0x50 bytes (saga NuSpecialLegacyLayout).
struct nuspecial_s {
  unsigned char pad0[0x30]; // 0x0
  nuvec_s pos;              // 0x30
  u8 pad_3c[0x40 - 0x3c];
  nuinstance_s *instance; // 0x40
  char *name;             // 0x44
  unsigned int flags;     // 0x48, 0x200 = collision
  void *app_data;         // 0x4c
};

// Per-object bounds (saga NuSpecialLegacyObjectBoundsLayout).
struct numtllink_s {
  numtllink_s *next; // 0x00
  numtl_s *material; // 0x04
};

struct nugobject_s {
  unsigned char pad0[0xc];
  numtllink_s *materials; // 0x0c
  unsigned char pad10[0x14 - 0x10];
  float origin_radius; // 0x14
  unsigned char pad18[0x1c - 0x18];
  nuvec_s min;    // 0x1c
  nuvec_s max;    // 0x28
  nuvec_s center; // 0x34
  float radius;   // 0x40
  unsigned char pad44[0x4c - 0x44];
  nugobject_s *next; // 0x4c, LOD chain (NuSpecialGetMtl walks to the end)
};

// 0xc bytes per display-special LOD (saga clip_objects).
struct nuclipobject_s {
  int f0;
  int *material_ids; // 0x04
  int f8;
};

struct nuvec_s;
// 0xc bytes per entry in nugscn_s::splines. length is signed (movsx), pts is
// read as NUVEC[] (PointAlongSpline, SplineLength).
struct nugspline_s {
  short length;  // 0x0
  short pt_size; // 0x2, signed: MoveSplinePosition movsx
  char *name;    // 0x4
  union {
    nuvec_s *pts; // 0x8
    f32 *pos;     // 0x8, position at +0xc
  };
};

struct Unk721a80ClipObject;
struct numtx_s;
// Display-list special, 0xd0 bytes (saga NUDISPLAYSPECIAL).
struct NUDISPLAYSPECIAL {
  numtx_s instance_mtx;            // 0x0
  numtx_s draw_mtx;                // 0x40
  nuvec_s min;                     // 0x80
  f32 f_8c;                        // 0x8c
  nuvec_s max;                     // 0x90
  unsigned char pad0[0xa0 - 0x9c]; // 0x9c
  nuvec_s center;                  // 0xa0
  float radius;                    // 0xac
  union {
    nuclipobject_s *clip_objects;         // 0xb0
    Unk721a80ClipObject *clip_objects_b0; // 0xb0
  };
  char *name; // 0xb4
  union {
    unsigned int flags; // 0xb8, 0x200 = collision, bit 1 = visible
    u8 flags_b8;        // 0xb8
  };
  float *clip_range; // 0xbc, LOD distances, 0-terminated
  int instance_ix;   // 0xc0
  union {
    nuinstanim_s *instance_animation; // 0xc4, -1 when unset
    iptr handle;                      // 0xc4
    NUMTX *override;                  // 0xc4
  };
  u8 pad_c8[0xcc - 0xc8];
  void *app_data; // 0xcc
};

struct Unk4aa1b0Bounds;
struct nudisplay_list_s;
struct nudisplay_list_s;
struct nugscn_s {
  unsigned char pad0[0x18]; // 0x0
  nugobject_s **objects;    // 0x18, indexed by nuinstance_s::object_index
  int instance_count;       // 0x1c
  nuinstance_s *instances;  // 0x20
  int numspecial;           // 0x24
  nuspecial_s *specials;    // 0x28
  u8 pad_2c[0x30 - 0x2c];
  int numsplines;       // 0x30
  nugspline_s *splines; // 0x34
  u8 pad_38[0x4c - 0x38];
  nuinstanim_s *instance_animations;    // 0x4c, 0x60 bytes each (EvalAnim2)
  numtx_s *instance_animation_matrices; // 0x50, parallel to 0x4c
  void **instance_animation_data;       // 0x54
  u8 pad_58[0x74 - 0x58];
  i32 num_rooms; // 0x74
  u8 pad_78[0xf4 - 0x78];
  i32 portal_instance_count; // 0xf4
  u8 pad_f8[0xfc - 0xf8];
  Unk4aa1b0Bounds *portal_boxes; // 0xfc
  u8 pad_100[0x110 - 0x100];
  union {
    struct nudisplay_list_s
        *display_list; // 0x110, non-zero once specials became display specials
    u8 *extra;         // 0x110, flags dword at +0x74
  };
};

struct nudisplaylistitem_s;
struct nudisplaylist_s;
struct Unk720810Node;
struct nuglobalrndrstate_s;
struct nuvec4_s;

struct ClipObjects7338b0;
struct ClipObjects7338b0;
struct nudisplaylist_s;
struct numtl_s;
// A display scene: the clip objects, their materials and one display list for
// each material. unk<offset> and pad<offset> are not known.
typedef struct nudisplay_list_s { // size 0x84
  int unk00;                      // 0x0
  int item_count;                 // 0x4
  union {
    nudisplaylistitem_s *items; // 0x8
    char *verts;                // 0x8
  };
  float *fade_ranges; // 0xc
  union {
    unsigned int clip_count; // 0x10
    i32 clip_count_10;       // 0x10
  };
  ClipObjects7338b0 *clip_objects; // 0x14
  u16 *counts;                     // 0x18
  u8 pad_1c[0x28 - 0x1c];
  float *fade_levels;     // 0x28
  float *far_clip_ranges; // 0x2c
  union {
    void *clip_used[2];  // 0x30
    u8 *clip_used_30[2]; // 0x30
  };
  u8 pad_38[0x44 - 0x38];
  nuvec4_s *clip_bounds; // 0x44
  union {
    unsigned char *visibility_flags; // 0x48, per instance, bit 0 = visible
    signed char *material_flags;     // 0x48
  };
  union {
    unsigned int material_count; // 0x4c
    i32 count;                   // 0x4c
  };
  numtl_s **display_materials;      // 0x50
  nudisplaylist_s **material_lists; // 0x54
  union {
    void *material_used[2];  // 0x58
    u8 *material_used_58[2]; // 0x58
  };
  int sort_count;           // 0x60
  Unk720810Node *sort_pris; // 0x64
  union {
    int unk68;         // 0x68
    f32 *alpha_values; // 0x68
  };
  int special_count;          // 0x6c
  NUDISPLAYSPECIAL *specials; // 0x70
  union {
    unsigned int render_flags; // 0x74, bit 2 clipped, bit 16 hidden
    struct {
      unsigned int flags_74 : 5;            // 0x74:0
      unsigned int material_layer_mask : 8; // 0x74:5
    };
    struct {
      u8 pad_74[0x76 - 0x74];
      unsigned char instance_visibility_enabled; // 0x76, bit 0
    };
    struct {
      u32 : 14;
      u32 center_extent_bounds : 1; // 0x74:14
    };
  };
  union {
    nugscn_s *gscene; // 0x78
    struct {
      u8 pad[0x12c];
      u8 *bits12c;
    } *p78; // 0x78
  };
  int unk7c;                        // 0x7c
  nuglobalrndrstate_s *local_state; // 0x80
} NUDISPLAY_LIST;
