#pragma once

// Types of hubareainfo_unk.cpp that other files use too.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct GIZMO_s;
struct AREADATA_s;
struct nugspline_s;
// 0x40 bytes, terminated by a NULL area name.
typedef struct HUBAREAINFO_s {
  char *area;    // 0x00
  char *gizmo;   // 0x04
  char *special; // 0x08
  char *gizmo2;  // 0x0c
  char *camera;  // 0x10
  u8 pad14[4];
  f32 f_18; // 0x18
  u8 f_1c;  // 0x1c
  u8 b1d;   // 0x1d
  u8 pad1e[0x20 - 0x1e];
  AREADATA_s *areadata;     // 0x20
  GIZMO_s *gizmo_ptr;         // 0x24
  nuhspecial_s *sp_dummy[3];  // 0x28, an nuhspecial_s
  GIZMO_s *gizmo2_ptr;        // 0x34
  GIZMO_s *camera_gizmo;      // 0x38
  nugspline_s *camera_spline; // 0x3c
} HUBAREAINFO;

struct EDATA_s;
struct Hub4988f0Inner;
// 0x3c bytes, terminated by episode -1.
typedef struct HUBEPISODEINFO_s {
  i16 episode; // 0x0
  i16 f_2; // 0x2
  char *gizmo; // 0x4
  char *special; // 0x8
  char *special2; // 0xc
  char *spline; // 0x10
  u8 pad_14[0x15 - 0x14];
  u8 cursor; // 0x15
  u8 pad_16[0x18 - 0x16];
  union {
    EDATA_s *level; // 0x18
    Hub4988f0Inner *inner; // 0x18
  };
  GIZMO_s *gizmo_ptr; // 0x1c
  u32 sp[3]; // 0x20, an nuhspecial_s
  u32 sp2[3]; // 0x2c, an nuhspecial_s
  nugspline_s *spline_ptr; // 0x38
} HUBEPISODEINFO;
