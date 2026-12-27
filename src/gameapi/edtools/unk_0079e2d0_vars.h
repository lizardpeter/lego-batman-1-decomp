#pragma once

// Variables of unk_0079e2d0.cpp that other files use or that are one object.
// Names of the form f_<offset> are made up.

#include "../../nu2api/nucore/common.h"

class SceneClassInterface;
struct EdClass;
struct EdType;
typedef struct theRegistry_vars { // size 0x60
  u8 pad_0[0x14];
  char *f_14;    // 0x14
  EdType *f_18;  // 0x18
  EdClass *f_1c; // 0x1c
  u8 pad_20[0x4];
  SceneClassInterface **f_24; // 0x24
  i32 (*f_28)(i32);           // 0x28
  u8 pad_2c[0x4];
  i32 f_30; // 0x30
  u8 pad_34[0x4];
  i32 f_38; // 0x38
  u8 pad_3c[0x4];
  i32 f_40; // 0x40
  u8 pad_44[0xc];
  i32 f_50; // 0x50
  u8 pad_54[0xc];
} theRegistry_vars;
// GLOBAL: LEGOBATMAN 0x009a92f0
extern theRegistry_vars theRegistry;
