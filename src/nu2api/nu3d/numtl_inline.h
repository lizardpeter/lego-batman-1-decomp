#pragma once

#include "../nucore/nuthread.h"
#include "numtl.h"
#include "nu3d_includes_api.h"
#include "nu3d_pc_includes_api.h"
#include <string.h>

// The original compiled these files together in nu3d_includes.cpp. Each
// needs to see the allocator to get its register convention (count in ecx,
// plane in eax), and the update body where it was inlined. The file
// including this header declares the pool and its size first, together
// with the local diagnostic hook NuErrorUnk006fceb0.
extern i32 g_unk029f45f4;
// GLOBAL: LEGOBATMAN 0x029f44ac
extern i32 g_unk029f44ac;
// GLOBAL: LEGOBATMAN 0x029f44b0
extern NUMTL **g_unk029f44b0;

static inline void NuMtlUpdateInline(NUMTL *mtl) {
  NuMtlUpdatePS(mtl);
  mtl->version++;
}

static __declspec(noinline) NUMTL *FUN_00727b60(i32 is_3d, i32 count,
                                                u32 plane) {
  NUMTL *next = NULL;
  NUMTL *mtl = NULL;
  i32 i;
  for (i = 0; i < count; ++i) {
    i32 j;
    mtl = NULL;
    for (j = 0; j < g_unk029f189c; ++j) {
      if ((g_unk029ee864[j].in_use) == 0 &&
          g_unk029ee864[j].display_list == NULL) {
        mtl = &g_unk029ee864[j];
        break;
      }
    }
    if (mtl == NULL) {
      NuErrorUnk006fceb0("");
    }
    memset(mtl, 0, sizeof(*mtl));
    mtl->diffuse_r = 1.0f;
    mtl->diffuse_g = 1.0f;
    mtl->diffuse_b = 1.0f;
    mtl->opacity = 1.0f;
    mtl->attribs.word = (mtl->attribs.word & 0xbf9e2fd0) | 0x3f962010;
    mtl->attribs.word2 |= 0x10;
    mtl->sort_layer = plane;
    mtl->in_use = 1;
    mtl->flag_04 = 1;
    if (is_3d != 0) {
      NuThreadCriticalSectionBegin(g_unk029f45f4);
      if (g_unk029f44ac == 0x80) {
        NuErrorUnk006fceb0("");
      } else {
        g_unk029f44b0[g_unk029f44ac++] = mtl;
        NuThreadCriticalSectionEnd(g_unk029f45f4);
      }
    } else {
      mtl->attribs.word2 |= 0x800000;
    }
    mtl->shader.is_2d = is_3d == 0;
    mtl->next = next;
    next = mtl;
  }
  NuMtlCreatePS(mtl, is_3d);
  return mtl;
}
