#pragma once
#include "common.h"

// A disc, a drive or a memory card. Layout from saga's NUFILE_DEVICE.
struct NUFILEDEVICE {  // size 0x234
  i32 id;              // 0x000
  i32 unit_id;         // 0x004
  i32 unk8;            // 0x008
  i32 present;         // 0x00c
  char separator;      // 0x010
  u8 pad11[3];         // 0x011
  i32 unk14;           // 0x014
  i32 unk18[3];        // 0x018
  u8 pad24[0x34 - 0x24];
  char name[16];       // 0x034
  i32 match_len;       // 0x044
  i32 name_len;        // 0x048
  char root[0x20];     // 0x04c
  char desc[0x40];     // 0x06c
  char app_dir[0x80];  // 0x0ac (saga cur_dir)
  char sys_dir[0x80];  // 0x12c
  char dll_dir[0x80];  // 0x1ac
  i32 (*format_name_fn)(NUFILEDEVICE *device, char *dst, char *path,
                        i32 size);             // 0x22c
  i32 (*interrogate_fn)(NUFILEDEVICE *device); // 0x230
};
// GLOBAL: LEGOBATMAN 0x0099f288
extern NUFILEDEVICE *g_unk0099f288; // the one that is used when a path names none
