// nu2api/nu3d/nuhgobj_unk.h: NUHGOBJ_EVAL and NUHGOBJ_RENDER_PART (the
// hierarchical-geometry object): the one definition. TCS layout, matching
// Batman as far as matched code reaches. Types only.

#pragma once

#include "nu3d_types.h"

struct nuhspecial_s;

typedef struct NUHGOBJ_RENDER_PART { // size 0x14
  const char *name;                  // 0x00
  nuhspecial_s **rigid;              // 0x04
  nuhspecial_s *smooth;              // 0x08
  nuhspecial_s **alternate_rigid;    // 0x0c
  nuhspecial_s *alternate_smooth;    // 0x10
} NUHGOBJ_RENDER_PART;

struct NUHGOBJ_RENDER_PART;
typedef struct NUHGOBJ_EVAL { // size 0x1c4
  u8 pad_0[0xc - 0x0];
  struct numtl_s **materials; // 0xc
  i32 material_count;         // 0x10
  u8 pad_14[0x60 - 0x14];
  i32 texture_count;              // 0x60
  NUHGOBJ_TEXTURE_ANIM *textures; // 0x64
  u8 pad_68[0x110 - 0x68];
  struct nudisplay_list_s *display_list; // 0x110
  u8 data_0x114[84];                     // 0x114
  i32 joint_count;                       // 0x168
  NUHGOBJ_EVAL_JOINT *joints;            // 0x16c
  NUMTX *bind_matrices;                  // 0x170
  NUMTX *inverse_bind;                   // 0x174
  i32 joint_override_map_count;          // 0x178
  u8 *joint_override_map;                // 0x17c
  u8 data_0x180[4];                      // 0x180
  NUHGOBJ_POI *points;                   // 0x184
  i32 point_index_count;                 // 0x188
  u8 *point_index_map;                   // 0x18c
  i32 render_count;                      // 0x190
  NUHGOBJ_RENDER_PART *render_parts;     // 0x194
  u8 pad_198[0x19c - 0x198];
  union {
    struct PC_HG_SHADOW_GROUP *shadow_groups; // 0x19c
    void *shadow_groups_19c;                  // 0x19c
  };
  u8 suppress_shadow_points; // 0x1a0
  u8 pad_1a1[0x1ac - 0x1a1];
  NUVEC bounds_min; // 0x1ac
  NUVEC bounds_max; // 0x1b8
  u8 pad_1c4[0x1fc - 0x1c4];
  u8 *remap;         // 0x1fc
  NUHGOBJ_EVAL *alt; // 0x200
} NUHGOBJ_EVAL;
