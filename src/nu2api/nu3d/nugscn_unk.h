// nu2api/nu3d/nugscn_unk.h: NUGSCN (the loaded scene) and the visibility result
// it embeds: the one definition. TCS layout, matching Batman as far as matched
// code reaches. Types only.

#pragma once

#include "../numath/nuvec4.h"

typedef struct nuvisibilityresult_s {                 // size 0x2c
  i32 instance_count;                                 // 0x00
  struct nuvisioctree_s *octree;                      // 0x04
  struct NUGSCN_s *source_scene;                      // 0x08
  struct visibility_occlusion_grid_s *occlusion_data; // 0x0c
  u8 unknown_10[4];                                   // 0x10
  struct visibility_instance_tree_s *instance_tree;   // 0x14
  void *portal_marker;                                // 0x18
  u8 *portal_bits;                                    // 0x1c
  u8 *clip_results;                                   // 0x20
  u8 *instance_tree_bits;                             // 0x24
  u32 flags;                                          // 0x28
} NUVISIBILITYRESULT;

typedef struct nugscn_instance_bounds_s { // size 0x20
  NUVEC4 center;                          // 0x00
  NUVEC4 extent;                          // 0x10
} NUGSCN_INSTANCE_BOUNDS;

struct Unk006f0da0Native;
struct Unk7380a0SourceScene;
struct Unk7380a0Result {
  i32 instance_count;
  char pad4[4];
  Unk7380a0SourceScene *source_scene;
  char padc[0x14 - 0xc];
  void *instance_tree;
  void *portal_marker;
  char pad1c[0x20 - 0x1c];
  u8 *clip_results;
  u8 *instance_tree_bits;
  u32 flags;
};
struct Display738160;
struct Instance738160;
struct Lookup738160;
struct Unk0072d640Anim;
typedef struct NUGSCN_s {       // size 0x20c
  i32 *texture_ids;             // 0x0
  i32 texture_count;            // 0x4
  struct nutexdim_s **textures; // 0x8
  union {
    struct numtl_s **materials; // 0xc
    void **materials_c;         // 0xc
  };
  i32 material_count;                  // 0x10
  i32 num_objects;                     // 0x14
  struct nugobj_s **objects;           // 0x18
  i32 num_instances;                   // 0x1c
  struct nuinstance_s *instances;      // 0x20
  i32 special_count;                   // 0x24
  struct nuspecial_legacy_s *specials; // 0x28
  u8 pad_2c[0x30 - 0x2c];
  i32 spline_count;            // 0x30
  struct nugspline_s *splines; // 0x34
  u8 pad_38[0x40 - 0x38];
  struct NUGSCN_s **additional_scenes; // 0x40
  i32 frame_reset_marker;              // 0x44
  i16 num_instance_animations;         // 0x48
  i16 num_instance_animation_data;     // 0x4a
  union {
    struct nuinstanim_s *instance_animations; // 0x4c
    Instance738160 *instances_4c;             // 0x4c
  };
  union {
    struct numtx_s *instance_animation_matrices; // 0x50
    u8 *matrices;                                // 0x50
  };
  union {
    void **instance_animation_data; // 0x54
    Unk0072d640Anim **anims;        // 0x54
  };
  i32 num_instance_ids;                                      // 0x58
  void *instance_ids;                                        // 0x5c
  i32 num_texture_anims;                                     // 0x60
  struct SCENE_INGEST_TEXTURE_ANIMATION *texture_animations; // 0x64
  u16 *texture_anim_ids;                                     // 0x68
  i32 max_portals;                                           // 0x6c
  struct NUPORTAL_s *portals;                                // 0x70
  i32 num_rooms;                                             // 0x74
  union {
    struct NUGSCNROOM_s *rooms; // 0x78
    u8 *rooms_78; // 0x78, 0x18 bytes per room, byte 0x10 bit 2 = visible
  };
  u8 pad_7c[0x9c - 0x7c];
  struct NUPORTAL_FRUSTUM *portal_frusta[16]; // 0x9c
  i32 num_portal_frusta;                      // 0xdc
  i32 camera_room;                            // 0xe0
  i32 portal_depth;                           // 0xe4
  u8 pad_e8[0xf0 - 0xe8];
  i32 sphere_count;                      // 0xf0
  i32 portal_instance_count;             // 0xf4
  struct NUPORTALSPHERE *portal_spheres; // 0xf8
  NUGSCN_INSTANCE_BOUNDS *portal_boxes;  // 0xfc
  u8 pad_100[0x110 - 0x100];
  union {
    struct nudisplay_list_s *display_list; // 0x110
    i32 f110;                              // 0x110
    Display738160 *display;                // 0x110
  };
  u8 pad_114[0x120 - 0x114];
  union {
    NUVISIBILITYRESULT visibility;  // 0x120
    Unk7380a0Result visibility_120; // 0x120
  };
  u8 pad_14c[0x158 - 0x14c];
  i32 shader_texture_animation_enabled; // 0x158
  u8 pad_15c[0x168 - 0x15c];
  i32 character_version_selector; // 0x168
  u8 pad_16c[0x1d0 - 0x16c];
  union {
    struct SCENE_FIXUP_NATIVE *native_scene; // 0x1d0
    Unk006f0da0Native *native;               // 0x1d0
  };
  struct {          // size 0xc
    u8 *data;       // 0x1d4
    u32 size;       // 0x1d8
    u32 unknown_08; // 0x1dc
  } ingest;         // 0x1d4
  union {
    struct nugscn_anim_lookup_s *end_frame_lookup; // 0x1e0
    Lookup738160 *lookups;                         // 0x1e0
  };
  u8 pad_1e4[0x1f4 - 0x1e4];
  u32 legacy_format; // 0x1f4
  u8 pad_1f8[0x20c - 0x1f8];
} NUGSCN;
