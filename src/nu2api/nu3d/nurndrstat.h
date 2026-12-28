#pragma once

// The render state the display lists compare theirs with. After
// ref/saga-pc/src/nu2api/nu3d/nurndrstat.h, whose layout is the shorter one of
// the console version; names in this file that end in an offset are made up.

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "../numath/nuvec.h"

struct RNDRPOINTLIGHT { // made-up name
  nuvec_s position;
  f32 inverse_range;
};

typedef struct nuglobalrndrstate_s {    // size 0x29c
  i32 mtl;                              // 0x000
  i32 tex_id;                           // 0x004
  u16 texture_slots;                    // 0x008
  u16 konst_id;                         // 0x00a
  i32 global_id;                        // 0x00c
  u16 lights_id;                        // 0x010
  u16 unknown_012[3];                   // 0x012
  u16 camera_id;                        // 0x018
  u16 fog_id;                           // 0x01a
  u16 vertex_groups_id;                 // 0x01c
  u16 reflection_id;                    // 0x01e
  u16 id_020;                           // 0x020
  void *light_packet_cache;             // 0x024
  nuvec_s ambient_intensity;            // 0x028
  nuvec_s light_direction[3];           // 0x034
  nuvec_s light_intensity[3];           // 0x058
  nuvec_s light_direction_07c[3];       // 0x07c
  nuvec_s light_intensity_0a0[3];       // 0x0a0
  RNDRPOINTLIGHT point_lights[5];       // 0x0c4
  nuvec_s point_light_colour[5];        // 0x114
  nuvec_s spot_colour;                  // 0x150
  nuvec_s spot_position;                // 0x15c
  f32 spot_inverse_range;               // 0x168
  nuvec_s spot_direction;               // 0x16c
  f32 spot_angle;                       // 0x178
  f32 global_specular;                  // 0x17c
  numtx_s specular_mtx;                 // 0x180
  nuvec_s specular_colour;              // 0x1c0
  nuvec_s specular_direction;           // 0x1cc
  u8 point_light_count;                 // 0x1d8
  u8 const_alpha_enabled;               // 0x1d9
  u8 const_tint_enabled;                // 0x1da
  f32 const_alpha;                      // 0x1dc
  struct numtl_s *const_alpha_material; // 0x1e0
  nuvec_s const_tint;                   // 0x1e4
  void *camera_packet_cache;            // 0x1f0
  numtx_s camera_matrix;                // 0x1f4
  f32 projection_m00;                   // 0x234
  f32 projection_m11;                   // 0x238
  f32 projection_m22;                   // 0x23c
  f32 projection_m23;                   // 0x240
  f32 projection_m32;                   // 0x244
  f32 projection_m33;                   // 0x248
  void *fog_packet_cache;               // 0x24c
  u32 fog_state_word;                   // 0x250
  f32 fog_value_0254;                   // 0x254
  f32 fog_value_0258;                   // 0x258
  u32 fog_pointer_025c;                 // 0x25c
  f32 fog_density;                      // 0x260
  f32 fog_value_0264;                   // 0x264
  f32 fog_value_0268;                   // 0x268
  void *konst_packet_cache;             // 0x26c
  f32 viewport_x;                       // 0x270
  f32 viewport_y;                       // 0x274
  f32 viewport_width;                   // 0x278
  f32 viewport_height;                  // 0x27c
  i32 reflection_state;                 // 0x280
  void *reflection_packet_cache;        // 0x284
  f32 value_288;                        // 0x288
  f32 value_28c;                        // 0x28c
  f32 value_290;                        // 0x290
  i32 unknown_294;                      // 0x294
  i32 value_298;                        // 0x298
} NUGLOBALRNDRSTATE;

// GLOBAL: LEGOBATMAN 0x00b102c8
extern NUGLOBALRNDRSTATE render_state;
