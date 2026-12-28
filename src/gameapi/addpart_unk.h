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

struct numtx_s;
struct AddPartParams { // size 0xd8
  union {
    struct {
      NUMTX *matrix;                   // 0x0
      NUVEC *position;                 // 0x4
      NUVEC *velocity;                 // 0x8
      struct GameObject_s *owner;      // 0xc
      struct GameObject_s *recipient;  // 0x10
      f32 start_radius;                // 0x14
      f32 end_radius;                  // 0x18
      f32 gravity;                     // 0x1c
      f32 bounce;                      // 0x20
      nuhspecial_s *special;           // 0x24
      i32 part_id;                     // 0x28
      u32 flags;                       // 0x2c
      PART_ACTION callback_30;         // 0x30
      PART_MOVE move_fn;               // 0x34
      PART_ACTION deflect_fn;          // 0x38
      PART_ACTION impact_fn;           // 0x3c
      PART_ACTION collision_fn;        // 0x40
      PART_KILL kill_fn;               // 0x44
      PART_ACTION unknown_fn_48;       // 0x48
      PART_ACTION update_fn;           // 0x4c
      PART_ACTION stop_fn;             // 0x50
      PART_ACTION destroy_fn;          // 0x54
      PART_DRAW draw_fn;               // 0x58
      i32 effect_id_5c;                // 0x5c
      iptr *debris_handle;             // 0x60
      i32 trail_effect_a;              // 0x64
      i32 trail_effect_b;              // 0x68
      f32 trail_rate_a;                // 0x6c
      f32 trail_rate_b;                // 0x70
      i32 impact_effect;               // 0x74
      i32 impact_part;                 // 0x78
      i32 kill_effect;                 // 0x7c
      f32 effect_scale;                // 0x80
      i32 word_84;                     // 0x84
      i32 word_88;                     // 0x88
      f32 float_8c;                    // 0x8c
      i32 *lighting_handle;            // 0x90
      i32 lighting_id;                 // 0x94
      f32 lifetime;                    // 0x98
      f32 time_step;                   // 0x9c
      u32 hostility_group;             // 0xa0
      AddPartLightData *lighting_data; // 0xa4
      f32 lighting_scale_x;            // 0xa8
      f32 lighting_scale_y;            // 0xac
      f32 lighting_scale_z;            // 0xb0
      f32 fade_time;                   // 0xb4
      u32 rotation_parameters[6];      // 0xb8
      f32 model_scale;                 // 0xd0
      u8 flicker_flags;                // 0xd4
    };
    uptr w[0x36]; // 0x0
    struct {
      u8 pad_0[0x4 - 0x0];
      void *matrix_4;   // 0x4
      void *velocity_8; // 0x8
      void *obj;        // 0xc
      void *target;     // 0x10
      u8 pad_14[0x20 - 0x14];
      u32 p20;          // 0x20
      void *special_24; // 0x24
      u32 p28;          // 0x28
      u8 pad_2c[0x30 - 0x2c];
      uptr f30;   // 0x30
      void *fn34; // 0x34
      u8 pad_38[0x3c - 0x38];
      void *f3c;           // 0x3c
      void *f40;           // 0x40
      void *fn44;          // 0x44
      void (*f48)(void *); // 0x48
      uptr f4c;            // 0x4c
      void *fn50;          // 0x50
      uptr f54;            // 0x54
      void *fn58;          // 0x58
      u32 p5c[16];         // 0x5c
      u8 pad_9c[0xa0 - 0x9c];
      i32 group;      // 0xa0
      void *lighting; // 0xa4
      u8 pad_a8[0xbc - 0xa8];
      u32 fbc; // 0xbc
      u8 pad_c0[0xc8 - 0xc0];
      u32 fc8; // 0xc8
    };
    struct {
      void *matrix_0_; // 0x0
      u32 p4;          // 0x4
      f32 *vel;        // 0x8
      uptr pc[2];      // 0xc
      u8 pad_14_[0x24 - 0x14];
      i32 *special_24_; // 0x24
      u8 pad_28[0x34 - 0x28];
      uptr f34; // 0x34
      u8 pad_38_[0x3c - 0x38];
      void (*f3c_3c)(void *);       // 0x3c
      void (*f40_40)(void *);       // 0x40
      void (*kill_fn_44)(PART_s *); // 0x44
      uptr f_48[2];                 // 0x48
      uptr f_50;                    // 0x50
      u8 pad_54[0x58 - 0x54];
      void (*draw_fn_58)(PART_s *); // 0x58
      u32 f5c;                      // 0x5c
      u8 pad_60[0xa8 - 0x60];
      u32 pa8[12]; // 0xa8
    };
    struct {
      u8 pad_0_[0x24 - 0x0];
      char *special_24__; // 0x24
      u8 pad_28_[0x30 - 0x28];
      u32 p30[3]; // 0x30
      u8 pad_3c[0x40 - 0x3c];
      u32 p40[4];          // 0x40
      void (*f50)(void *); // 0x50
      u8 pad_54_[0x58 - 0x54];
      void (*f58)(void *); // 0x58
    };
    struct {
      u8 pad_0__[0x44 - 0x0];
      void (*kill)(void *); // 0x44
      u8 pad_48[0x58 - 0x48];
      uptr f58_58; // 0x58
    };
  };
};
