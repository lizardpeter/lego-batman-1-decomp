#pragma once

#include "../nucore/common.h"

struct nudisplaylist_s;

// Bit names from saga-pc nu2api/nu3d/numtl.h and the local views in
// game_deb_unk.cpp and gameliball.cpp. Names for unknown fields are guesses.
typedef struct numtlattrib_s {
  union {
    struct {
      u32 alpha_mode : 4; // bit 0
      u32 filter_mode : 2;
      u32 mip_mode : 2;
      u32 u_address : 2;
      u32 v_address : 2;
      u32 cull_mode : 2;
      u32 z_mode : 2; // bit 14
      u32 lighting : 2;
      u32 vertex_colour : 1;
      u32 alpha_write : 1;
      u32 alpha_test : 3;
      u32 alpha_ref : 8;
      u32 attrib31 : 1;
    };
    u32 word;
  };
  union {
    struct {
      u32 alpha_fail : 2;
      u32 flags2 : 30;
    };
    u32 word2;
  };
} NUMTLATTRIB;

typedef struct numtluvanim_s { // size 0x14
  u8 u_mode;
  u8 v_mode;
  u8 pad2[2];
  f32 u_amplitude;
  f32 v_amplitude;
  f32 u_frequency;
  f32 v_frequency;
} NUMTLUVANIM;

typedef struct numtlshader_s { // size 0x208, at material 0xb4
  i32 flags;                   // 0x00
  u32 tids[4];                 // 0x04
  u32 diffuse_colours[4];      // 0x14
  f32 default_scale;           // 0x24
  u8 pad28[0xa8 - 0x28];
  u8 texture_unit_count; // 0xa8
  u8 pada9[0x10c - 0xa9];
  i32 animation_ids[4];        // 0x10c
  f32 animation_offsets[4][2]; // 0x11c
  union {
    u32 vertex_format; // 0x13c
    struct {
      u32 flags1f0_lo : 11;
      u32 tex_units : 3;
      u32 flags1f0_mid : 4;
      u32 is_2d : 1;
      u32 flags1f0_hi : 13;
    };
  };
  i16 shader_id;                // 0x140
  i16 shader_variant_id;        // 0x142
  NUMTLUVANIM uv_animations[4]; // 0x144
  u8 pad194[0x1b8 - 0x194];
  u32 layer_flags; // 0x1b8
  u32 flags1bc;    // 0x1bc
  u8 pad1c0[0x208 - 0x1c0];
} NUMTLSHADER;

// Local name for the three floats also copied as a unit.
struct numtldiffuse_s {
  f32 r, g, b;
};

struct Unk_029f44d0_s;
struct nudisplaylist_s;
typedef struct numtl_s { // size 0x2c4
  union {
    u32 head;  // 0x0
    u16 flags; // 0x0
    struct {
      i16 in_use : 1;     // 0x0:0
      i16 flag_02 : 1;    // 0x0:1
      i16 flag_04 : 1;    // 0x0:2
      i16 flag_08 : 1;    // 0x0:3
      i16 sort_layer : 8; // 0x0:4, major display sort key
    };
    u8 prefix[4]; // 0x0
  };
  u8 stream_anchor; // 0x4
  u8 pad_5[0x30 - 0x5];
  struct numtl_s *next; // 0x30
  u8 pad_34[0x3c - 0x34];
  union {
    struct nudisplaylist_s *display_list; // 0x3c
    Unk_029f44d0_s *display_list_3c;      // 0x3c
    i32 flag;                             // 0x3c
  };
  NUMTLATTRIB attribs; // 0x40
  u8 pad_48[0x54 - 0x48];
  union {
    struct numtldiffuse_s diffuse; // 0x54
    struct {
      f32 diffuse_r; // 0x54
      f32 diffuse_g; // 0x58
      f32 diffuse_b; // 0x5c
    };
  };
  f32 transform_scale; // 0x60
  f32 unk64;           // 0x64
  u8 pad_68[0x70 - 0x68];
  f32 opacity; // 0x70
  union {
    i16 tex_id;     // 0x74
    u16 texture_id; // 0x74
  };
  i16 sort_priority; // 0x76
  u8 pad_78[0x7b - 0x78];
  u8 disable_u; // 0x7b
  u8 disable_v; // 0x7c
  u8 pad_7d[0x80 - 0x7d];
  f32 delta_u; // 0x80
  f32 delta_v; // 0x84
  u8 pad_88[0x99 - 0x88];
  u8 kind;         // 0x99
  u8 material_tag; // 0x9a
  u8 pad_9b[0xb4 - 0x9b];
  union {
    NUMTLSHADER shader; // 0xb4
    struct {
      u8 pad_b4[0xb8 - 0xb4];
      i32 diffuse_map_tex_id; // 0xb8
      u8 pad_bc[0xf8 - 0xbc];
      u8 f8; // 0xf8
      u8 f9; // 0xf9
      u8 fa; // 0xfa
      u8 pad_fb[0x26e - 0xfb];
      u8 f26e; // 0x26e
    };
  };
  i32 unk2bc;  // 0x2bc
  u16 version; // 0x2c0, bumped by NuMtlUpdate
  u8 pad_2c2[0x2c4 - 0x2c2];
} NUMTL;
