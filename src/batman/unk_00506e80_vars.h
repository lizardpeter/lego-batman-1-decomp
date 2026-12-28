#pragma once

// Variables of unk_00506e80.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../nu2api/nu3d/nuhspecial.h"
#include "../nu2api/nucore/common.h"

struct AIAREA_s;
struct GIZAIMESSAGE_s;
struct GIZTURRET_s;
struct TORPEDOPACKET_s;
typedef struct Unk_009ceaf0_s { // size 0x78
  GIZTURRET_s *f_0;             // 0x0
  u8 pad_4[0x8 - 0x4];
  GIZAIMESSAGE_s *f_8;   // 0x8
  nuhspecial_s f_c;      // 0xc
  AIAREA_s *f_18;        // 0x18
  TORPEDOPACKET_s *f_1c; // 0x1c
  u8 pad_20[0x28 - 0x20];
  GIZTURRET_s *f_28; // 0x28
  u8 pad_2c[0x30 - 0x2c];
  GIZAIMESSAGE_s *f_30;  // 0x30
  nuhspecial_s f_34;     // 0x34
  AIAREA_s *f_40;        // 0x40
  TORPEDOPACKET_s *f_44; // 0x44
  u8 pad_48[0x50 - 0x48];
  GIZTURRET_s *f_50; // 0x50
  u8 pad_54[0x58 - 0x54];
  GIZAIMESSAGE_s *f_58;  // 0x58
  nuhspecial_s f_5c;     // 0x5c
  AIAREA_s *f_68;        // 0x68
  TORPEDOPACKET_s *f_6c; // 0x6c
  u8 pad_70[0x78 - 0x70];
} Unk_009ceaf0_s;
// GLOBAL: LEGOBATMAN 0x009ceaf0
extern Unk_009ceaf0_s g_unk009ceaf0;
