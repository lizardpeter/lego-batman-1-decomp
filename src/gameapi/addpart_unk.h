#pragma once
// The parameter block of AddPart (gameapi/unk_00584780.cpp).

#include "../nu2api/nu3d/nuspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/numtx.h"
#include "../nu2api/numath/nuvec.h"

struct GameObject_s;
struct PART_s;
struct AddPartLightData;

typedef void (*PART_ACTION)(PART_s *part);
typedef void (*PART_MOVE)(PART_s *part, f32 elapsed);
typedef i32 (*PART_DRAW)(PART_s *part);
typedef void (*PART_KILL)(PART_s *part, i32 mode);

struct GRDMtx;
struct AddPartParams {             // size 0xd8
  union {
    struct {
      NUMTX *matrix; // 0x0
      NUVEC *position; // 0x4
      NUVEC *velocity; // 0x8
      struct GameObject_s *owner; // 0xc
      struct GameObject_s *recipient; // 0x10
      f32 start_radius; // 0x14
      f32 end_radius; // 0x18
      f32 gravity; // 0x1c
      f32 bounce; // 0x20
      nuhspecial_s *special; // 0x24
      i32 part_id; // 0x28
      u32 flags; // 0x2c
      PART_ACTION callback_30; // 0x30
      PART_MOVE move_fn; // 0x34
      PART_ACTION deflect_fn; // 0x38
      PART_ACTION impact_fn; // 0x3c
      PART_ACTION collision_fn; // 0x40
      PART_KILL kill_fn; // 0x44
      PART_ACTION unknown_fn_48; // 0x48
      PART_ACTION update_fn; // 0x4c
      PART_ACTION stop_fn; // 0x50
      PART_ACTION destroy_fn; // 0x54
      PART_DRAW draw_fn; // 0x58
      i32 effect_id_5c; // 0x5c
      i32 *debris_handle; // 0x60
      i32 trail_effect_a; // 0x64
      i32 trail_effect_b; // 0x68
      f32 trail_rate_a; // 0x6c
      f32 trail_rate_b; // 0x70
      i32 impact_effect; // 0x74
      i32 impact_part; // 0x78
      i32 kill_effect; // 0x7c
      f32 effect_scale; // 0x80
      i32 word_84; // 0x84
      i32 word_88; // 0x88
      f32 float_8c; // 0x8c
      i32 *lighting_handle; // 0x90
      i32 lighting_id; // 0x94
      f32 lifetime; // 0x98
      f32 time_step; // 0x9c
      u32 hostility_group; // 0xa0
      AddPartLightData *lighting_data; // 0xa4
      f32 lighting_scale_x; // 0xa8
      f32 lighting_scale_y; // 0xac
      f32 lighting_scale_z; // 0xb0
      f32 fade_time; // 0xb4
      u32 rotation_parameters[6]; // 0xb8
      f32 model_scale; // 0xd0
      u8 flicker_flags; // 0xd4
    };
    u32 w[0x36]; // 0x0
    struct {
      GRDMtx *matrix_0; // 0x0
      void *matrix_4; // 0x4
      void *velocity_8; // 0x8
      void *obj; // 0xc
      void *target; // 0x10
      u8 pad_14[0x24 - 0x14];
      void *special_24; // 0x24
      u8 pad_28[0x30 - 0x28];
      u32 f30; // 0x30
      void *fn34; // 0x34
      u8 pad_38[0x3c - 0x38];
      void *f3c; // 0x3c
      void *f40; // 0x40
      void *fn44; // 0x44
      u8 pad_48[0x4c - 0x48];
      u32 f4c; // 0x4c
      void *fn50; // 0x50
      u32 f54; // 0x54
      void *fn58; // 0x58
      u8 pad_5c[0xa0 - 0x5c];
      i32 group; // 0xa0
      void *lighting; // 0xa4
      u8 pad_a8[0xbc - 0xa8];
      u32 fbc; // 0xbc
    };
    struct {
      u8 pad_0[0x34 - 0x0];
      u32 f34; // 0x34
    };
  };
};
