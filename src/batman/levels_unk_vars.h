#pragma once

// Variables of levels_unk.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuvec.h"
#include "../gameapi/splinepos.h"

struct GIZAIMESSAGE_s;
struct NuDynamicLight;
// The state of EvilArctic_C (levels_unk.cpp). Made-up names.
typedef struct EVILARCTICC_s {    // size 0x78
  void *path;                     // 0x00
  f32 f_4;                        // 0x04
  f32 path_count;                 // 0x08
  SPLINEPOS_s position;           // 0x0c
  nuhspecial_s helispot;          // 0x2c
  nuhspecial_s helibeam;          // 0x38
  f32 f_44;                       // 0x44
  f32 f_48;                       // 0x48
  GIZAIMESSAGE_s *spawn_goons;    // 0x4c
  f32 speed;                      // 0x50
  nuhspecial_s dabomb;            // 0x54
  void **icebreak1;               // 0x60
  NuDynamicLight *light;          // 0x64
  NuDynamicLight *spinner3_light; // 0x68
  NuDynamicLight *spinner2_light; // 0x6c
  char *spinner3;                 // 0x70
  char *spinner2;                 // 0x74
} EVILARCTICC_s;
// GLOBAL: LEGOBATMAN 0x009cec00
extern EVILARCTICC_s EvilArcticC;

struct GIZOBSTACLE_s;
typedef struct g_fa0_vars {     // size 0x20
  struct GIZOBSTACLE_s *f_0[8]; // 0x0
} g_fa0_vars;
// GLOBAL: LEGOBATMAN 0x009ca128
extern g_fa0_vars g_fa0;

struct GIZMO_s;
struct GIZOBSTACLE_s;
typedef struct Unk_009ca180_s { // size 0x30
  union {
    i32 f_0[12]; // 0x0
    struct {
      GIZMO_s *f_0_2;     // 0x0
      GIZOBSTACLE_s *f_4; // 0x4
    };
  };
} Unk_009ca180_s;
// GLOBAL: LEGOBATMAN 0x009ca180
extern Unk_009ca180_s g_unk009ca180;

struct GIZMOBLOWUP_s;
struct Unk5081e0Blowup;
// The original has eight pointers here, but the loop in levels_unk.cpp reads
// nine: the last is g_unk009ca25c, a float (records/bugs.tsv). With the ninth
// here, what it reads doesn't depend on the linker.
typedef struct Unk_009ca23c_s { // size 0x24
  union {
    i32 f_0[8];              // 0x0
    GIZMOBLOWUP_s *f_0_2[9]; // 0x0
    struct {
      GIZMOBLOWUP_s *f_0_3; // 0x0
      u8 pad1_4[0x8];
      Unk5081e0Blowup *f_c; // 0xc
    };
  };
} Unk_009ca23c_s;
// GLOBAL: LEGOBATMAN 0x009ca23c
extern Unk_009ca23c_s g_unk009ca23c;

struct GIZMOBLOWUP_s;
struct AILOCATOR_s;
struct GameObject_s;
struct GIZAIMESSAGE_s;
typedef struct Unk_009ced8c_s { // size 0x28
  AILOCATOR_s *p0;              // 0x0
  uptr f_4;                     // 0x4
  GIZMOBLOWUP_s *f_8;           // 0x8
  GIZMOBLOWUP_s *pc;            // 0xc
  GIZAIMESSAGE_s *p10;          // 0x10
  GIZAIMESSAGE_s *p14;          // 0x14
  GIZAIMESSAGE_s *p18;          // 0x18
  GameObject_s *p1c;            // 0x1c
  void *p20;                    // 0x20
  GIZMO_s *p24;                 // 0x24
} Unk_009ced8c_s;
// GLOBAL: LEGOBATMAN 0x009ced8c
extern Unk_009ced8c_s g_unk009ced8c;

typedef struct Unk_009cede8_s { // size 0x28
  u8 pad_0[0x8];
  GIZMOBLOWUP_s *f_8; // 0x8
  u8 pad_c[0x1c];
} Unk_009cede8_s;
// GLOBAL: LEGOBATMAN 0x009cede8
extern Unk_009cede8_s g_unk009cede8;

typedef struct Unk_009cefbc_s { // size 0x28
  u8 pad_0[0x8];
  GIZMOBLOWUP_s *f_8; // 0x8
  u8 pad_c[0x1c];
} Unk_009cefbc_s;
// GLOBAL: LEGOBATMAN 0x009cefbc
extern Unk_009cefbc_s g_unk009cefbc;

typedef struct Unk_009ce9a0_s { // size 0x40
  u8 pad_0[0x30];
  f32 f_30; // 0x30
  f32 f_34; // 0x34
  f32 f_38; // 0x38
  u8 pad_3c[0x4];
} Unk_009ce9a0_s;
// GLOBAL: LEGOBATMAN 0x009ce9a0
extern Unk_009ce9a0_s g_unk009ce9a0;

struct GIZAIMESSAGE_s;
struct GIZAIMESSAGE_s;
typedef struct Unk_009ca264_s { // size 0x20
  union {
    i32 f_0[8]; // 0x0
    struct {
      GIZAIMESSAGE_s *f_0_2; // 0x0
      GIZAIMESSAGE_s *f_4;   // 0x4
      GIZAIMESSAGE_s *f_8;   // 0x8
      GIZAIMESSAGE_s *f_c;   // 0xc
      GIZAIMESSAGE_s *f_10;  // 0x10
    };
  };
} Unk_009ca264_s;
// GLOBAL: LEGOBATMAN 0x009ca264
extern Unk_009ca264_s g_unk009ca264;

struct AILOCATORSET_s;
struct GameObject_s;
struct NuDynamicLight;
typedef struct Unk_009cec88_s { // size 0x70
  nuvec_s pos;                  // 0x0
  f32 f_c;                      // 0xc
  i32 f_10;                     // 0x10
  GameObject_s *f_14;           // 0x14
  nuhspecial_s f_18;            // 0x18
  nuhspecial_s f_24;            // 0x24
  AILOCATORSET_s *f_30;         // 0x30
  AILOCATORSET_s *f_34;         // 0x34
  GIZAIMESSAGE_s *f_38;         // 0x38
  GIZAIMESSAGE_s *f_3c;         // 0x3c
  GIZAIMESSAGE_s *f_40;         // 0x40
  nuvec_s target;               // 0x44
  f32 f50;                      // 0x50
  f32 f_54;                     // 0x54
  f32 f_58;                     // 0x58
  u16 h60;                      // 0x5c
  u16 h62;                      // 0x5e
  GIZMOBLOWUP_s *f_60[3];       // 0x60
  NuDynamicLight *f_6c;         // 0x6c
} Unk_009cec88_s;
// GLOBAL: LEGOBATMAN 0x009cec88
extern Unk_009cec88_s g_unk009cec88;

struct AIAREA_s;
struct GIZOBSTACLE_s;
struct GIZTURRET_s;
struct TORPEDOPACKET_s;
// A turret that searches with its light. Names of the type and of f_24 are
// made up.
struct SEARCHLIGHT {       // size 0x28
  GIZTURRET_s *turret;     // 0x00
  GIZOBSTACLE_s *f_4;      // 0x04
  GIZAIMESSAGE_s *message; // 0x08
  nuhspecial_s f_c;        // 0x0c
  AIAREA_s *area;          // 0x18
  TORPEDOPACKET_s *packet; // 0x1c
  u8 *target;              // 0x20
  u8 *f_24;                // 0x24
};

// GLOBAL: LEGOBATMAN 0x009ceb88
extern SEARCHLIGHT g_unk009ceb88;

// GLOBAL: LEGOBATMAN 0x009cebb0
extern SEARCHLIGHT g_unk009cebb0;

// GLOBAL: LEGOBATMAN 0x009cebd8
extern SEARCHLIGHT g_unk009cebd8;

// Zeroed as a whole by a level of the engine's earlier game (saga's trenchrun);
// here the rooftops use it: the copter, the safe it lifts, and its bomb.
struct TRENCHRUN_s {        // size 0x20
  GameObject_s *objects[3]; // 0x00
  GameObject_s *copter;     // 0x0c
  GIZMOBLOWUP_s *safe;      // 0x10
  nuhspecial_s bomb;        // 0x14
};
// GLOBAL: LEGOBATMAN 0x009ceacc
extern TRENCHRUN_s trenchrun;

// The zoo level's state. Names made up.
struct Unk00508e60State {   // size 0x4c
  nuvec_s position;         // 0x00
  GameObject_s *object;     // 0x0c
  AILOCATORSET_s *locators; // 0x10
  GIZMOBLOWUP_s *blowup;    // 0x14
  nuhspecial_s f_18;        // 0x18
  nuhspecial_s f_24;        // 0x24
  GIZAIMESSAGE_s *f_30;     // 0x30
  GIZAIMESSAGE_s *f_34;     // 0x34
  f32 timer;                // 0x38
  u16 used_count;           // 0x3c
  u8 candidates[10];        // 0x3e
  u8 used[4];               // 0x48
};
// GLOBAL: LEGOBATMAN 0x009cea80
extern Unk00508e60State g_unk009cea80;
