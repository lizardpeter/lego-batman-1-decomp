#pragma once
// AI script system types; only fields with evidence.

#include "../../nu2api/nu3d/nuspecial.h"
#include "../../nu2api/nucore/nulist.h"
#include "../gameobject_unk.h"

#include "aisys/AIBugPit_api.h"
#include "../../nu2api/numath/nuvec.h"
#include "../../nu2api/nucore/common.h"

struct AISYS_s;
struct AISCRIPT_s;
struct AIPATHCNXIDX_s;

struct AIPATHCNX_s;
struct APIOBJECT_s;
struct AISCRIPTPROCESS_s;
struct AIAREA_s;
struct AILOCATOR_s;
struct AILOCATORSET_s;
struct AILOCALMESSAGE_s;

struct AICREATURE_s;
struct AIPATHSYS_s;
struct nugscn_s;

// TCS layouts (saga-pc gameapi/ai/aisys/aisys.h), grown to LB1's sizes.
struct AIPATHNODELINK_s {  // size 0x4
  u8 node_index;           // 0x0
  u8 unknown_1;            // 0x1
  i16 special_route_index; // 0x2
};

struct AIPATHROUTE_s {   // size 0x28
  char *name;            // 0x00
  u8 *node_routes;       // 0x04
  u8 *node_directions;   // 0x08
  u8 *exit_nodes;        // 0x0c
  u8 route_count;        // 0x10
  u8 exit_node_count;    // 0x11
  u8 pad_12[2];          // 0x12
  u8 **route_nodes;      // 0x14
  u32 character_mask[4]; // 0x18
};

struct AIPATHCNX_s { // size 0x28
  union {
    u32 traversal_flags[2]; // 0x0
    u32 cur0;               // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      u32 cur1; // 0x4
    };
  };
  union {
    u32 original_traversal_flags[2]; // 0x8
    u32 src0;                        // 0x8
    struct {
      u8 pad_8[0xc - 0x8];
      u32 src1; // 0xc
    };
  };
  union {
    u8 node_indices[2]; // 0x10
    u8 node_index0;     // 0x10
  };
  i16 rotation;                // 0x12
  u16 route_mask;              // 0x14
  u8 open;                     // 0x16
  u8 last_search_checksum;     // 0x17
  f32 distance;                // 0x18
  f32 horizontal_distance;     // 0x1c
  f32 max_horizontal_distance; // 0x20
  u8 pad_24[0x28 - 0x24];
};

struct AIPATHCNX_s;
struct GTNPATHCNX_s;
struct AIPATHNODE_s { // size 0x5c
  union {
    char *name; // 0x0
    u32 f0;     // 0x0
  };
  NUVEC position; // 0x4
  union {
    f32 radius; // 0x10
    u32 f10;    // 0x10
  };
  union {
    f32 radius_squared; // 0x14
    u32 f14;            // 0x14
  };
  f32 min_height; // 0x18
  union {
    f32 min_height_offset; // 0x1c
    u32 f1c;               // 0x1c
  };
  f32 max_height;             // 0x20
  f32 max_height_offset;      // 0x24
  u8 connection_count;        // 0x28
  u8 flags;                   // 0x29
  u8 has_special;             // 0x2a
  u8 runtime_flags;           // 0x2b
  i16 path_flags;             // 0x2c
  u8 distance_cache_nodes[2]; // 0x2e
  u8 special_route_index;     // 0x30
  u8 pad_31[0x34 - 0x31];
  union {
    AIPATHCNX_s **connections; // 0x34
    u32 **flags_list; // 0x34, entries whose words 0 and 1 may carry bit 0x4000
    int **ptrs;       // 0x34
    GTNPATHCNX_s **connections_34; // 0x34
  };
  f32 distance_cache[2]; // 0x38
  union {
    struct {
      nuhspecial_s special_handle; // 0x40
      NUVEC special_position;      // 0x4c
      u16 route_membership_mask;   // 0x58
      u16 route_boundary_mask;     // 0x5a
    };
    char special_handle_40[0x5c - 0x40]; // 0x40
  };
};

struct AIPATHNODE_s;
struct AIPATHCNX_s;
struct AIPATHNODE_s;
struct GoOrigNode_s;
struct AIPATHNODE_s;
struct AIPATH_s {       // size 0xa8
  char name[0x10];      // 0x0
  u8 node_count;        // 0x10
  u8 flags;             // 0x11
  u16 connection_count; // 0x12
  u8 route_count;       // 0x14
  u8 index;             // 0x15
  u8 pad_16[0x18 - 0x16];
  union {
    u8 updated_node_bits[0x20];  // 0x18
    u32 updated_node_bits_18[8]; // 0x18
  };
  union {
    struct {
      u8 previous_inside_node_bits[32]; // 0x38
      u8 inside_node_bits[0x20];        // 0x58
      u8 search_checksum;               // 0x78
      u8 search_reset_node;             // 0x79
      u8 special_route_count;           // 0x7a
    };
    u8 inside_node_bits_38[0x7c - 0x38]; // 0x38
    u32 previous_inside_bits[8];         // 0x38
    struct {
      u8 pad_38[0x58 - 0x38];
      u32 inside_bits[8]; // 0x58
    };
  };
  union {
    AIPATHNODE_s *nodes;     // 0x7c
    u8 *nodes_7c;            // 0x7c, stride 0x5c
    GoOrigNode_s *nodes_7c_; // 0x7c
  };
  union {
    AIPATHCNX_s *connections; // 0x80
    u8 *connections_80;       // 0x80, stride 0x28, node indices at +0x10/+0x11
  };
  u8 **route_matrix; // 0x84
  union {
    AIPATHROUTE_s *routes; // 0x88
    char *entries_88;      // 0x88
  };
  AIPATHNODELINK_s *special_routes; // 0x8c
  NUVEC bounds_min;                 // 0x90
  NUVEC bounds_max;                 // 0x9c
};

struct AIPATHSPECIALROUTE_s { // size 0x8
  u8 path_count;              // 0x0
  u8 pad_1[0x4 - 0x1];
  union {
    AIPATH_s **paths; // 0x4
    i32 **paths_4;    // 0x4
  };
};

struct AIPATH_s;
struct AIPATH_s;
struct AIPATHSPECIALROUTE_s;
struct AIPATH_s;
struct AIPATHSYS_s { // size 0x10
  u8 path_count;     // 0x0
  u8 pad_1[0x2 - 0x1];
  u16 special_route_count; // 0x2
  union {
    AIPATH_s **paths; // 0x4
    void **paths_4;   // 0x4
    char **names;     // 0x4
  };
  union {
    AIPATH_s *active_path; // 0x8
    char *current;         // 0x8
  };
  AIPATHSPECIALROUTE_s *special_routes; // 0xc
};

struct GTNPATHCNX_s;
struct AIPATH_s;
struct FaiCnx;
struct AIPATH_s;
// Per-character route cursor. This type is shared by the AI runtime packet,
// creature spawn records, and formation rows.
typedef struct AIPATHINFO_s {
  AIPATH_s *path; // 0x0
  union {
    AIPATHCNX_s *connection;    // 0x4
    GTNPATHCNX_s *connection_4; // 0x4
    FaiCnx *connection_4_;      // 0x4
  };
  u8 direction;   // 0x8
  u8 path_index;  // 0x9
  u16 game_flags; // 0xa
  u16 next_check; // 0xc
  union {
    u16 flags_word; // 0xe
    struct {
      u16 on_path : 1;       // 0xe:0
      u16 was_on_path : 1;   // 0xe:1
      u16 route_checked : 1; // 0xe:2
      u16 narrow_path : 1;   // 0xe:3
    };
    u8 flags; // 0xe
  };
  f32 distance; // 0x10
  f32 width;    // 0x14
  u32 unk_0x18; // 0x18, Batman only: copied as 7 dwords (rep movsd), role
                // unknown
} AIPATHINFO;

struct AISYS_s;
struct AISYS_s;
struct AIAREA_s {   // size 0x40
  char name[0x10];  // 0x0
  nuvec_s position; // 0x10
  f32 half_width;   // 0x1c
  f32 height;       // 0x20
  f32 half_depth;   // 0x24
  i16 rotation;     // 0x28
  u8 pad_2a[0x2b - 0x2a];
  u8 game_flags; // 0x2b
  u8 pad_2c[0x38 - 0x2c];
  AISYS_s *system; // 0x38
  u8 pad_3c[0x40 - 0x3c];
};

struct Unk0050ec00Rot {
  i32 v[7];
};
struct AILOCATOR_s { // size 0x44
  char name[0x10];   // 0x0
  nuvec_s position;  // 0x10
  i32 rotation;      // 0x1c
  union {
    AIPATHINFO path_info; // 0x20
    u8 path_info_20[1];   // 0x20
    Unk0050ec00Rot f_20;  // 0x20
  };
  i32 rotation_offset; // 0x3c
  u8 pad_40[0x44 - 0x40];
};

struct AILOCATORSET_s { // size 0x1c
  char name[0x10];      // 0x00
  i8 locator_count;     // 0x10
  u8 pad11[3];          // 0x11
  u8 *locator_entries;  // 0x14
  u8 *assigned;         // 0x18
};

struct AICREATURE_s {     // size 0xa8
  char name[0x10];        // 0x0
  char script_name[0x10]; // 0x10
  nuvec_s position;       // 0x20
  i32 y_rotation;         // 0x2c
  AIPATHINFO path_info;   // 0x30
  i32 flags;              // 0x4c
  i16 type;               // 0x50
  i16 variant;            // 0x52
  u8 count;               // 0x54
  u8 count_across;        // 0x55
  u8 set;                 // 0x56
  u8 pad_57[0x58 - 0x57];
  union {
    i32 active_mask;    // 0x58
    u32 active_mask_58; // 0x58
  };
  f32 x_spacing;           // 0x5c
  f32 z_spacing;           // 0x60
  f32 script_params[4];    // 0x64
  AIAREA_s *activate_area; // 0x74
  union {
    AIAREA_s *area; // 0x78
    i32 locator_78; // 0x78
  };
  union {
    AILOCATOR_s *locator;   // 0x7c
    i32 respawn_locator_7c; // 0x7c
  };
  union {
    AILOCATOR_s *respawn_locator; // 0x80
    i32 set_80;                   // 0x80
  };
  u8 activation_difficulty; // 0x84
  i8 min_respawn_count;     // 0x85
  i8 max_respawn_count;     // 0x86
  u8 activation_type;       // 0x87
  f32 min_respawn_time;     // 0x88
  f32 max_respawn_time;     // 0x8c
  f32 start_stagger;        // 0x90
  f32 view_distance;        // 0x94
  f32 hear_distance;        // 0x98
  f32 max_view_height;      // 0x9c
  f32 min_view_height;      // 0xa0
  u8 pad_a4[0xa8 - 0xa4];
};

// APIOBJECT_s in ref/saga/src/legoapi/items/base/apiobject.h: a GameObject_s*
// first, position at +0x5c.
struct AISCRIPTPROCESS_s;

struct AIPACKET_s;

struct GTLCharacterData_s;
// What GameObject_s starts with (saga-pc APIOBJECT).
// Tag kept as tools/unchecked.tsv knows it.
struct APIOBJECT_s { // size 0x270
  union {
    GameObject_s *obj; // 0x0
    void *objptr;      // 0x0
  };
  struct AIPACKET_s *ai;                 // 0x4
  u8 pad08[0x50 - 0x08];                 // 0x8
  struct AICHARMODEL_s *character_model; // 0x50, model id (i16) first
  union {
    struct Unk_GameObject54 *character; // 0x54
    GTLCharacterData_s *character_data; // 0x54
    void *character_data_54;            // 0x54
  };
  u8 pad_58[0x5c - 0x58];
  nuvec_s position; // 0x5c
  u8 pad_68[0x80 - 0x68];
  nuvec_s collision_position; // 0x80
  u8 pad_8c[0xac - 0x8c];
  f32 collision_radius; // 0xac
  u8 pad_b0[0x178 - 0xb0];
  nuvec_s collision_min; // 0x178
  nuvec_s collision_max; // 0x184
  u8 pad_190[0x1b4 - 0x190];
  nuvec_s last_safe_position; // 0x1b4
  u8 pad_1c0[0x1cc - 0x1c0];
  nuvec_s respawn_position; // 0x1cc
  f32 respawn_timer;        // 0x1d8
  f32 bounds_radius;        // 0x1dc
  f32 bounds_half_height;   // 0x1e0
  u8 pad_1e4[0x1e8 - 0x1e4];
  unsigned __int64 collision_identity_mask; // 0x1e8
  unsigned __int64 collision_contact_mask;  // 0x1f0
  u32 motion_flags;                         // 0x1f8, Condition_Side
  union {
    u32 flags; // 0x1fc, bit 0: in use
    struct {
      u32 : 7;
      u32 player_controlled : 1; // 0x1fc:7
    };
  };
  u8 pad_200[0x20c - 0x200];
  nuhspecial_s collision_special; // 0x20c
  u8 pad_218[0x22c - 0x218];
  f32 horizontal_velocity_magnitude; // 0x22c
  f32 view_distance;                 // 0x230
  f32 hear_distance;                 // 0x234
  f32 max_view_height;               // 0x238
  f32 min_view_height;               // 0x23c
  f32 ai_visibility_extension;       // 0x240
  u8 pad_244[0x246 - 0x244];
  u16 f_246; // 0x246
  u8 pad_248[0x24a - 0x248];
  i16 supporting_platform_id; // 0x24a
  i8 locator_name_index; // 0x24c, Action_SetLocator "indexed" suffix (-1: none)
  u8 grounded;           // 0x24d
  u8 pad_24e[0x257 - 0x24e];
  u8 dead; // 0x257
  u8 pad_258[0x259 - 0x258];
  u8 object_id; // 0x259, line-of-sight index
  u8 pad_25a[0x25e - 0x25a];
  u16 collision_priority;          // 0x25e
  u16 resolved_collision_priority; // 0x260
  u8 pad_262[0x264 - 0x262];
  APIOBJECT_s *collision_link;               // 0x264
  unsigned __int64 collision_exclusion_mask; // 0x268
};

struct AIROW_s {                // size 0x38
  AIPATHINFO path_info;         // 0x00
  nuvec_s position;             // 0x1c
  i32 rotation;                 // 0x28
  AIPATHCNX_s *next_connection; // 0x2c
  u8 next_direction;            // 0x30
  u8 is_alive;                  // 0x31
  u8 pad32[2];
  union {
    u32 flags; // 0x34
    struct {
      u32 is_clockwise : 1;
      u32 is_turning : 1;
    };
  };
};

// ---- AddDynamicCreature (0x448f80): local views, offsets from the disassembly
// ----
struct DynPathInfo {
  void *path;       // 0x00
  void *connection; // 0x04
  u8 direction;     // 0x08
  u8 pad9[0x1c - 9];
};
struct DynRow {
  DynPathInfo path_info; // 0x00
  NUVEC position;        // 0x1c
  i32 rotation;          // 0x28
  void *next_connection; // 0x2c
  u8 pad30;              // 0x30
  u8 is_alive;           // 0x31
  u8 pad32[2];
  u32 flags; // 0x34
};
struct AIGROUP_s {     // size 0x144
  APIOBJECT_s *leader; // 0x0
  i16 rotation_speed;  // 0x4
  u8 row_count;        // 0x6
  u8 member_count;     // 0x7
  u8 count_across;     // 0x8
  u8 pad_9[0xc - 0x9];
  APIOBJECT_s *members[16]; // 0xc
  union {
    i32 member_is_alive;    // 0x4c
    u32 member_is_alive_4c; // 0x4c
  };
  union {
    u32 flags; // 0x50
    struct {
      u32 flags_bits_0_1 : 2;  // 0x50:0
      u32 is_reversed : 1;     // 0x50:2
      u32 is_in_formation : 1; // 0x50:3
      u32 is_row_turning : 1;  // 0x50:4
    };
  };
  union {
    AIROW_s rows[4];   // 0x54
    DynRow rows_54[1]; // 0x54, stride 0x38
  };
  f32 radius;    // 0x134
  f32 x_spacing; // 0x138
  f32 z_spacing; // 0x13c
  f32 max_speed; // 0x140
};

// TCS layout, from saga-pc gameapi/ai/aisys/aisys.h
struct AIANTINODE {            // size 0x58
  NUVEC position;              // 0x00
  f32 radius;                  // 0x0c
  f32 min_y;                   // 0x10
  f32 min_y_offset;            // 0x14
  f32 max_y;                   // 0x18
  f32 max_y_offset;            // 0x1c
  nuhspecial_s special_handle; // 0x20
  NUVEC special_position;      // 0x2c
  i32 rotation;                // 0x38
  i32 rotation_offset;         // 0x3c
  f32 base_radius;             // 0x40
  f32 base_height;             // 0x44
  u8 enabled;                  // 0x48
  u8 game_flags;               // 0x49
  u8 type;                     // 0x4a
  u8 has_special;              // 0x4b
  u8 unknown_4c_b[0x4];        // 0x4c

  union { // size 0x8

    struct {              // size 0x8
      u8 special_type;    // 0x50
      u8 unknown_51[0x7]; // 0x51
    };

    i64 object_mask; /* the grabber's single-frame node: the objects it keeps
                        away */

    u32 excluded_character_types[2]; /* one bit per object id */
  }; // 0x50
};

struct MGO_Area_s;
struct MGO_Creature_s;
struct GameObject_s;
struct AIPATHSYS_s;
struct AIPATHSYS_s;
struct AIPATHSYS_s;
struct GameObject_s;
struct GameObject_s;
struct AIPATHSYS_s;
struct AIPATHSYS_s;
struct AIPATHSYS_s;
struct Unk4467c0Area;
struct AIPATHSYS_s;
struct GetNamedAICreature_s;
struct AISysPathSys_s;
struct SetPathAIPathSys_s;
struct GoOrigSysPathSys_s;
struct AISYS_s {          // size 0x16a4
  void *storage;          // 0x0
  VARIPTR storage_end;    // 0x4
  VARIPTR storage_cursor; // 0x8
  i32 storage_size;       // 0xc
  union {
    struct {
      union {
        u8 pad10[0x21c - 0x10]; // 0x10
        VARIPTR buffer;         // 0x10
        struct {
          u8 pad_10[0x14 - 0x10];
          VARIPTR end;   // 0x14
          VARIPTR start; // 0x18
        };
      };
      AIPATHSYS_s *path_sys; // 0x21c
      i32 creature_count;    // 0x220
      union {
        AICREATURE_s *creatures;       // 0x224
        MGO_Creature_s *creatures_224; // 0x224
      };
    };
    struct {
      u8 pad_10_[0x1c - 0x10];
      char *script_names[0x83]; // 0x1c
    };
    struct {
      u8 pad_10__[0x21c - 0x10];
      AISysPathSys_s *path_sys_21c; // 0x21c
      u8 pad_220[0x224 - 0x220];
      GetNamedAICreature_s *creatures_224_; // 0x224
    };
    struct {
      u8 pad_10___[0x21c - 0x10];
      SetPathAIPathSys_s *path_sys_21c_; // 0x21c
      u8 pad_220_[0x224 - 0x220];
      u8 *creatures_224__; // 0x224
    };
    struct {
      u8 pad_10____[0x21c - 0x10];
      GoOrigSysPathSys_s *path_sys_21c__; // 0x21c
    };
  };
  union {
    NULISTHDR scripts;   // 0x228
    char scripts_228[1]; // 0x228
  };
  i32 locator_count; // 0x230
  union {
    AILOCATOR_s *locators; // 0x234
    char *arr;             // 0x234
    int time;              // 0x234
  };
  i32 locator_set_count;        // 0x238
  AILOCATORSET_s *locator_sets; // 0x23c
  i32 area_count;               // 0x240
  union {
    AIAREA_s *areas;           // 0x244
    MGO_Area_s *areas_244;     // 0x244
    char *f244;                // 0x244
    Unk4467c0Area *areas_244_; // 0x244
  };
  AIGROUP_s groups[16];  // 0x248
  i32 antinode_count;    // 0x1688
  AIANTINODE *antinodes; // 0x168c
  u8 next_area_check;    // 0x1690
  u8 goody_idx;          // 0x1691
  union {
    i16 reset_flags;      // 0x1692
    u16 reset_flags_1692; // 0x1692
  };
  u8 pad_1694[0x1698 - 0x1694];
  union {
    APIOBJECT_s *player_1;       // 0x1698
    GameObject_s *player_1_1698; // 0x1698
    iptr f1698;                  // 0x1698
  };
  union {
    APIOBJECT_s *player_2;       // 0x169c
    GameObject_s *player_2_169c; // 0x169c
    iptr f169c;                  // 0x169c
  };
  nugscn_s *scene; // 0x16a0
};

typedef struct AISCRIPTPARAMS_s {
  char *name;
  f32 default_val;
} AISCRIPTPARAMS;

typedef struct AISTATE_s {
  NULISTLNK list_node;
  NULISTHDR conditions;
  NULISTHDR actions;
  char *name;
  NULISTHDR ref_scripts;
} AISTATE;

typedef struct AISCRIPT_s {
  NULISTLNK list_node; // 0x0
  union {
    char *name; // 0x8
    i32 f8;     // 0x8
  };
  union {
    char *derived_from; // 0xc, ??
    short f0c;          // 0xc
  };
  char *derived_from_10; // 0x10
  NULISTHDR states;      // 0x14
  union {
    AISCRIPTPARAMS params[4]; // 0x1c
    struct {
      char *name;
      f32 default_value;
    } params_1c[4]; // 0x1c
  };
  AISTATE *base_state; // 0x3c
  union {
    struct {
      u32 is_level_script : 1;              // 0x40:0
      u32 is_derived : 1;                   // 0x40:1
      u32 is_derived_from_level_script : 1; // 0x40:2
    };
    u32 flags; // 0x40
  };
  NULISTHDR ref_scripts; // 0x44
  union {
    NULISTHDR condition_macros; // 0x4c
    char macros[1];             // 0x4c
  };
  NULISTHDR action_macros; // 0x54
} AISCRIPT;

typedef struct AISCRIPTPROCESSSTACK_s {
  f32 complex_params[4];
  u8 is_first_time_state;
  u8 force_complex_eval;
} AISCRIPTPROCESSSTACK;

typedef struct AIREFSCRIPT_s {
  NULISTLNK list_node;
  char *name;
  struct AISCRIPT_s *script;
  char *return_state_name;
  struct AISTATE_s *return_state;
  u32 check_global_scripts : 1;
  u32 check_level_scripts : 1;
  NULISTHDR conditions;
} AIREFSCRIPT;

typedef struct AISCRIPTPROCESS_s {
  AISCRIPT *base_script; // 0x0
  union {
    AISCRIPT *script; // 0x4
    char *sub;        // 0x4
  };
  union {
    AISTATE *state; // 0x8
    char *tail;     // 0x8
  };
  NULISTLNK *action_node;              // 0xc
  AISTATE *next_state;                 // 0x10
  f32 params[4];                       // 0x14
  f32 script_timer;                    // 0x24
  AISCRIPTPROCESSSTACK param_stack[2]; // 0x28
  u32 is_first_time_action : 1;        // 0x50:0
  u32 is_disabled : 1;                 // 0x50:1
  u32 unknown_flag_4 : 1;              // 0x50:2
  AIREFSCRIPT *active_refs[4];         // 0x54
  i32 active_ref_count;                // 0x64
  u8 hold_special_button;              // 0x68
  u8 action_data_2;                    // 0x69
  u16 action_data_6;                   // 0x6a
  union {
    void *action_data_3;                  // 0x6c
    APIOBJECT_s *override_control_object; // 0x6c
    i32 speeder_ahead_latched;            // 0x6c
  };
  union {
    f32 follow_direction_fire_range; // 0x70
    GameObject_s *action_object;     // 0x70
  };
  f32 follow_direction_fire_interval; // 0x74
  NUVEC action_pos;                   // 0x78
  AIPATHINFO path_info;               // 0x84, 0x1c bytes in Batman (saga 0x18)
  // Saga's names; every field below sits 4 bytes later than in saga.
  f32 action_timer;                 // 0xa0
  AIAREA_s *unknown_a0;             // 0xa4
  AILOCATOR_s *locator;             // 0xa8
  AILOCATORSET_s *locator_set;      // 0xac
  NUGSPLINE *unknown_ac;            // 0xb0
  u8 creature_set;                  // 0xb4
  u8 flags_b5;                      // 0xb5
  u16 unknown_b2;                   // 0xb6
  u8 interrupt_priority;            // 0xb8
  u8 interrupt_id;                  // 0xb9
  u16 action_data_7;                // 0xba
  f32 interrupt_timer;              // 0xbc
  AISTATE *interrupt_state;         // 0xc0
  AISTATE *return_to_state;         // 0xc4
  AILOCALMESSAGE_s *local_messages; // 0xc8
} AISCRIPTPROCESS;

struct Unk6ac2b0Node;
struct BugRouteGraph6ac580;
struct Unk6addf0Sel;
struct AIRoutePathView;
struct BugRouteGraph6ac580;
struct Unk6ad660Inner;
struct Unk6ad660Vec {
  i32 x, y, z;
};
struct Unk6addf0Sel;
struct BugRouteGraph6ac580;
struct Unk6ac4a0Ctx;
struct Unk6addf0Sel;
// saga-pc's AIPACKET with every AIPATHINFO 4 bytes larger, so the fields after
// 0x158 sit +4 and after 0x1cc +8.
struct AIPACKET_s {                // size 0x29c
  AISCRIPTPROCESS_s process;       // 0x0
  AIPACKET_s *alternate_processor; // 0xcc
  union {
    APIOBJECT_s *owner; // 0xd0
    struct {
      char pad0[0x5c];
      nuvec_s pos;
    } *inner;                 // 0xd0
    Unk6ad660Inner *inner_d0; // 0xd0
    u8 *owner_d0;             // 0xd0
  };
  APIOBJECT_s *nearest_opponent; // 0xd4
  f32 f_d8;                      // 0xd8
  u8 pad_dc[0xe4 - 0xdc];
  APIOBJECT_s *opponent; // 0xe4
  f32 f_e8;              // 0xe8
  u8 pad_ec[0xf4 - 0xec];
  APIOBJECT_s *dont_avoid_character; // 0xf4
  u8 pad_f8[0x104 - 0xf8];
  union {
    nuvec_s movement_destination; // 0x104
    Unk6ad660Vec v104;            // 0x104
  };
  f32 movement_stopping_distance; // 0x110
  nuvec_s movement_position;      // 0x114
  f32 mover_height;               // 0x120
  i16 inside_path_node;           // 0x124
  i16 animation_override_from;    // 0x126
  i16 animation_override_to;      // 0x128
  u8 pad_12a[0x130 - 0x12a];
  u32 route_mask_low;   // 0x130
  u32 route_mask_high;  // 0x134
  u8 creature_index;    // 0x138, into AISYS_s::creatures
  u8 path_update_flag;  // 0x139
  u16 available_routes; // 0x13a
  union {
    struct {
      u8 current_route; // 0x13c
      u8 next_route;    // 0x13d
      u8 pad_13e[0x13f - 0x13e];
      u8 goal_speed_mode; // 0x13f
      u8 pad_140[0x142 - 0x140];
      u8 b142;                      // 0x142
      u8 b143;                      // 0x143
      AIGROUP_s *group;             // 0x144
      u8 group_member_index;        // 0x148
      u8 group_column;              // 0x149
      u8 group_row;                 // 0x14a
      u8 movement_target_direction; // 0x14b
      nuvec_s terrain_origin;       // 0x14c, Action_SetLocator nearest origin
      union {
        struct {
          union {
            AIPATHINFO path_info;       // 0x158
            Unk6ac2b0Node *ctx;         // 0x158
            BugRouteGraph6ac580 *graph; // 0x158
            struct {
              u8 pad_158[0x15c - 0x158];
              Unk6addf0Sel *pair; // 0x15c
            };
            struct {
              AIRoutePathView *path;
              AIPATHCNX_s *connection;
            } path_info_158; // 0x158
            struct {
              u8 pad_158_[0x15c - 0x158];
              int a15c; // 0x15c
            };
          };
          nuvec_s last_path_position;         // 0x174, AIMoveInstruction target
          AIPATHNODE_s *goal_path_node;       // 0x180
          f32 movement_instruction_parameter; // 0x184
          void *path_target;                  // 0x188
          AIPATHCNX_s *movement_target;       // 0x18c
          f32 antinode_timer;                 // 0x190
          AIPATHCNX_s *intersection_connection;        // 0x194
          AIPATHCNX_s *intersection_target_connection; // 0x198
          nuvec_s right_diversion;                     // 0x19c
          nuvec_s left_diversion;                      // 0x1a8
        };
        char b158[0x1b8 - 0x158]; // 0x158
        struct {
          Unk6ac4a0Ctx *ctx_158; // 0x158
        };
      };
    };
    struct {
      u8 pad_13c[0x13f - 0x13c];
      u8 goal_speed[0x45]; // 0x13f
    };
  };
  union {
    struct {
      union {
        nuvec_s fallback_destination; // 0x1b8
        i32 i1b8;                     // 0x1b8
      };
      f32 fallback_stopping_distance; // 0x1c4
      f32 movement_parameter;         // 0x1c8
    };
    char b1b8[0x18];   // 0x1b8
    Unk6ad660Vec v1b8; // 0x1b8
  };
  union {
    AIPATHINFO fallback_path_info; // 0x1d0
    Unk6ac2b0Node *i1d0;           // 0x1d0
    struct {
      i32 *i1d0_1d0; // 0x1d0
      i32 i1d4;      // 0x1d4
      u8 pad_1d8[0x1dc - 0x1d8];
      i32 i1dc; // 0x1dc
      u8 pad_1e0[0x1e4 - 0x1e0];
      i32 i1e4; // 0x1e4
      i32 i1e8; // 0x1e8
    };
    struct {
      iptr i1d0_1d0_;    // 0x1d0
      Unk6addf0Sel *sel; // 0x1d4
    };
  };
  nuvec_s *movement_look_target; // 0x1ec
  union {
    u32 flags; // 0x1f0
    struct {
      u32 movement_mode : 3; // 0x1f0:0, bits 0-2, AIMoveInstruction
      u32 : 6;
      u32 circle_clockwise : 1; // 0x1f0:9, bit 9, Action_CircleLocator
      u32 : 1;
      u32 opponent_is_a_threat : 1; // 0x1f0:11, bit 11
      u32 : 3;
      u32 antinode_clockwise : 1; // 0x1f0:15, bit 15
    };
  };
  u32 navigation_flags;       // 0x1f4
  f32 movement_target_radius; // 0x1f8
  union {
    u32 capabilities; // 0x1fc
    i32 i1fc;         // 0x1fc
  };
  i32 frame_state; // 0x200
  u32 f_204;       // 0x204
  u8 pad_208[0x210 - 0x208];
  f32 time_off_path; // 0x210
  f32 turn_x;        // 0x214
  f32 turn_z;        // 0x218
  i32 route_count;   // 0x21c
  union {
    struct {
      i32 route_first;  // 0x220
      i32 route_second; // 0x224
    };
    i32 route_nodes[15]; // 0x220
  };
  i32 route_links[15]; // 0x25c
  i32 reset_route;     // 0x298

  i32 Init();
};

typedef APIOBJECT_s *AIGETNAMEDAPIOBJECT(AISYS_s *sys, char *name);

// GLOBAL: LEGOBATMAN 0x00ad695c
extern AIGETNAMEDAPIOBJECT *GetNamedAPIObjectFn;

f32 AIParamToFloat(AISCRIPTPROCESS_s *process, char *str);
f32 AIParamToFloatEx(AIPACKET_s *packet, AISCRIPTPROCESS_s *process, char *str);
