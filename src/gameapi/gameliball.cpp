// nu2api/gamelib/gameliball.cpp: CRC-32 (MSB first) over the table built by
// CRC_Init; after ref/saga/src/gamelib/crc/crc.cpp. File name unproven; it
// sits between the vorbis lsp.c and the sfx code, as on the Mac. The Mac
// symbols are unmangled, but the header statics below are also called by the
// C++ code after it. Probably one TU with its neighbours: the Mac
// unity has NuError/NuWarning/NuDebugMsg, NuSinApprox, CRC_*, then SfxBit*,
// and the PC NuSinApprox copy (0x557ef0) and the register-arg static matrix
// helpers right before CRC_Init are called from as far as 0x57d660.

#include "gameliball_api.h"

#include "../nu2api/nucore/common.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/numtx_inline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "gameliball.h"
#include <string.h>

#include "../nu2api/nucore/numem_unk_api.h"
#include "gameliball_vars.h"

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
typedef struct nusoundinfo_s {
  char *sfx_name; // 0x00
  u32 pad4[3];
  i16 next; // 0x10
  u16 pad12;
  u32 pad14[(0x40 - 0x14) / 4];
} NUSOUNDINFO;
// GLOBAL: LEGOBATMAN 0x00a0f7e4
NUSOUNDINFO *g_soundInfo;
typedef struct SOUNDINFO_00558c20 {
  char pad0[0x14];
  i16 group;
  char pad1[0x2a];
} SOUNDINFO_00558c20;

// FUNCTION: LEGOBATMAN 0x00557fc0
static void NuMtxCopyInline(f32 *dst, f32 *src);
// FUNCTION: LEGOBATMAN 0x00558020
static void NuMtxRotateXInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005580f0
static void NuMtxRotateYInline(f32 *m, i32 a);
// FUNCTION: LEGOBATMAN 0x005581c0
static void NuMtxRotateZInline(f32 *m, i32 a);

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00557d20
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x00557d40
static f32 NuFdiv(f32 a, f32 b);
// FUNCTION: LEGOBATMAN 0x00557d80
static f32 NuFsign(f32 f);
// FUNCTION: LEGOBATMAN 0x00557db0
static i16 NuASin(f32 sin);
// FUNCTION: LEGOBATMAN 0x00557ef0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557f90
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x00557fa0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

#define CRC32_POLY 0x04c11db7

extern "C" {

// GLOBAL: LEGOBATMAN 0x00a28b5c
i32 g_crc_initialised;
// GLOBAL: LEGOBATMAN 0x00a0f9c0
u32 *g_crc_table;

// FUNCTION: LEGOBATMAN 0x00558290
void CRC_Init(VARIPTR *buffer_start, VARIPTR buffer_end) {
  u32 i;
  u32 crc;
  u32 top;
  i32 j;

  if (g_crc_initialised != 0)
    return;
  g_crc_table = (u32 *)((buffer_start->addr + 3) & ~3);
  buffer_start->addr = ((buffer_start->addr + 3) & ~3) + 0x400;
  for (i = 0; i < 0x100; i++) {
    crc = i << 24;
    for (j = 0; j < 8; j++) {
      top = crc >> 31;
      crc <<= 1;
      if (top != 0)
        crc ^= CRC32_POLY;
    }
    g_crc_table[i] = crc;
  }
  g_crc_initialised = 1;
}

// FUNCTION: LEGOBATMAN 0x00558370
u32 CRC_Process(const void *data, u32 size) {
  u32 crc = 0;
  u32 i;

  for (i = 0; i < size; i++)
    crc = (crc << 8) ^ g_crc_table[((const u8 *)data)[i] ^ (crc >> 24)];
  return crc;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583b0
u32 CRC_ProcessString(const char *str) {
  u32 reg = 0;
  u32 top;

  while (*str != '\0') {
    top = (reg >> 24) ^ *str++;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005583f0
u32 CRC_ProcessStringN(const char *str, u32 size) {
  u32 reg = 0;
  u32 i;
  u32 top;

  i = 0;
  while (str[i] != '\0' && i < size) {
    top = (reg >> 24) ^ str[i++];
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHash there)
// FUNCTION: LEGOBATMAN 0x00558440
u32 CRC_ProcessStringIgnoreCase(const char *str) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0') {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// from saga-pc gameapi/gameliball.cpp (SfxNameHashN there)
// FUNCTION: LEGOBATMAN 0x00558480
u32 CRC_ProcessStringNIgnoreCase(const char *str, u32 size) {
  u32 reg = 0;
  u32 i = 0;
  u32 top;
  char c;

  while (str[i] != '\0' && i < size) {
    top = reg >> 24;
    c = str[i++];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    top ^= c;
    reg = (reg << 8) ^ g_crc_table[top];
  }
  return reg;
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_crc_unk(f32 *v, f32 a, i32 i) {
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  v[2] = NuFabs(a);
  v[3] = NuFdiv(a, v[4]);
  v[5] = NuFsign(a);
  NuVec4Set(v, a, a, a, a);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_2_crc_unk(f32 *v, f32 a, i32 i) {
  NuMtxCopyInline(v + 32, v + 16);
  NuMtxRotateYInline(v + 16, i);
}

// Keeps the NuASin copy above alive.
i32 Unk_InlineUser_NuASin_00557db0(f32 a) { return NuASin(a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_00558020(f32 *v, i32 i) {
  NuMtxRotateXInline(v + 16, i);
  NuMtxRotateZInline(v + 16, i);
}

#include "../nu2api/nucore/common.h"
#include <string.h>

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct SFX_GROUP { // size 0x8
  i16 first_sample;        // 0x0
  i16 sample_count;        // 0x2
  i16 cursor;              // 0x4
  i16 unknown_0006;        // 0x6
} SFX_GROUP;



// GLOBAL: LEGOBATMAN 0x009e81c8
Unk_009e81c8_s g_unk009e81c8;


// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005584d0
void SetSfxBit_OnEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      ((u16 *)SfxBits)[word] |= (u16)(1u << (sfx_id & 0xf));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558500
void SetSfxBit_OffEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      ((u16 *)SfxBits)[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558540
i32 SfxBitEx(i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      if (((u16 *)SfxBits)[word] & (u16)(1 << (sfx_id & 0xf))) {
        return 1;
      }
      return 0;
    }
  }
  return -1;
}

typedef struct SOUNDINFO_00558580 {
  char pad0[4];
  i32 sfx_id : 15;
  char pad1[0x38];
} SOUNDINFO_00558580;


// FUNCTION: LEGOBATMAN 0x00558580
void SetSfxBitOnByIndex(i32 index) {
  i32 sfx_id;
  i32 word;
  if (index >= 0 && g_soundInfo != 0) {
    sfx_id = ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id;
    if ((u32)sfx_id <= 0x63f) {
      word = sfx_id / 16;
      if (word < 100) {
        ((u16 *)SfxBits)[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005585d0
void SetSfxBit_Off(i32 index) {
  if (index >= 0 && g_soundInfo != 0) {
    SetSfxBit_OffEx(((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// FUNCTION: LEGOBATMAN 0x00558630
i32 SfxBit(i32 index) {
  if (index >= 0 && g_soundInfo != 0) {
    return SfxBitEx(((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
  return 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558660
void SetSfxBitTab_OnEx(u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      bits[word] |= (u16)(1u << (sfx_id & 0xf));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005586a0
void SetSfxBitTab_OffEx(u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      bits[word] &= (u16)(0xffff - (1u << (sfx_id & 0xf)));
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005586e0
i32 SfxBitTabEx(const u16 *bits, i32 sfx_id) {
  i32 word;
  if ((u32)sfx_id <= 0x63f) {
    word = sfx_id / 16;
    if (word < 100) {
      if (bits[word] & (u16)(1 << (sfx_id & 0xf))) {
        return 1;
      }
      return 0;
    }
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558720
void SetSfxBitTab_On(u16 *bits, i32 index) {
  if (index >= 0 && g_soundInfo != 0) {
    SetSfxBitTab_OnEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558770
void SetSfxBitTab_Off(u16 *bits, i32 index) {
  if (index >= 0 && g_soundInfo != 0) {
    SetSfxBitTab_OffEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
}

// FUNCTION: LEGOBATMAN 0x005587d0
i32 SfxBitTab(const u16 *bits, i32 index) {
  if (index >= 0 && g_soundInfo != 0) {
    return SfxBitTabEx(bits, ((SOUNDINFO_00558580 *)g_soundInfo)[index].sfx_id);
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558800
void SfxBitsSetAll(u16 *bits) { memset(bits, -1, 200); }


// FUNCTION: LEGOBATMAN 0x00558820
void SfxBitsCopyFromGlobal(u16 *bits) { NuMemCpy(bits, ((u16 *)SfxBits), 200); }

// FUNCTION: LEGOBATMAN 0x00558840
void SfxBitsCopyToGlobal(u16 *bits) { NuMemCpy(((u16 *)SfxBits), bits, 200); }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558860
void SfxBitMaskTable(u16 *bits, const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    bits[index] &= mask[index];
  }
}


// FUNCTION: LEGOBATMAN 0x005588c0
void SfxBitsCopyGlobalToGlobal(void) {
  NuMemCpy(((u16 *)SfxBits), ((u16 *)g_globalSfxBits), 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005588e0
void PrepareSounds(const u16 *sounds) {
  i32 index;
  for (index = 0; index < 100; index++) {
    ((u16 *)SfxBits)[index] |= sounds[index];
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558940
void PrepareAllSounds(void) {
  i32 index;
  for (index = 0; index < 100; index++) {
    ((u16 *)SfxBits)[index] = 0xffff;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558960
void MaskSounds(const u16 *mask) {
  i32 index;
  for (index = 0; index < 100; index++) {
    ((u16 *)SfxBits)[index] &= mask[index];
  }
}

// GLOBAL: LEGOBATMAN 0x00a28b3c
i32 g_numGroups;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005589c0
void GroupBuffer_MoveToEnd(i32 group_id) {
  i32 buffer_length = g_lenGroupBuffer;
  i32 first_sample = ((SFX_GROUP *)&g_unk009e81c8)[group_id].first_sample;
  i32 sample_count = ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count;
  i32 group_end = sample_count + first_sample;
  i32 index;

  if (group_end == buffer_length) {
    return;
  }
  ((SFX_GROUP *)&g_unk009e81c8)[group_id].first_sample = (i16)buffer_length;
  NuMemCpy(&((i16 *)g_groupBuffer)[buffer_length],
           &((i16 *)g_groupBuffer)[first_sample], sample_count * 2);
  NuMemCpy(&((i16 *)g_groupBuffer)[first_sample],
           &((i16 *)g_groupBuffer)[group_end],
           (g_lenGroupBuffer - first_sample) * 2);
  for (index = 0; index < g_numGroups; index++) {
    if (((SFX_GROUP *)&g_unk009e81c8)[index].first_sample > first_sample) {
      ((SFX_GROUP *)&g_unk009e81c8)[index].first_sample -= (i16)sample_count;
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558a60
void GroupBuffer_AddToGroup(i32 group_id, i32 sample_id) {
  if (g_lenGroupBuffer == 0x4b0) {
    return;
  }
  ((i16 *)g_groupBuffer)[g_lenGroupBuffer++] = (i16)sample_id;
  ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count++;
  ((SFX_GROUP *)&g_unk009e81c8)[group_id].cursor = 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558aa0
void GroupBuffer_RemoveFromGroup(i32 group_id, i32 sample_id) {
  i32 first_sample = ((SFX_GROUP *)&g_unk009e81c8)[group_id].first_sample;
  i32 group_end = first_sample + ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count;
  i32 found = -1;
  i32 index;

  for (index = first_sample; index < group_end; index++) {
    if (((i16 *)g_groupBuffer)[index] == sample_id) {
      found = index;
      break;
    }
  }
  if (found == -1) {
    return;
  }
  NuMemCpy(&((i16 *)g_groupBuffer)[found], &((i16 *)g_groupBuffer)[found + 1],
           (g_lenGroupBuffer - found - 1) * 2);
  g_lenGroupBuffer--;
  ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count--;
  ((SFX_GROUP *)&g_unk009e81c8)[group_id].cursor = 0;
}



// FUNCTION: LEGOBATMAN 0x00558c20
i32 GroupBuffer_MakeGroup(i32 sound_index) {
  i32 n = g_numGroups;
  if (n != 0xf0 && g_soundInfo != 0 && g_lenGroupBuffer != 0x4b0) {
    ((SFX_GROUP *)&g_unk009e81c8)[n].first_sample = (i16)g_lenGroupBuffer;
    ((SFX_GROUP *)&g_unk009e81c8)[n].sample_count = 1;
    ((SFX_GROUP *)&g_unk009e81c8)[g_numGroups].cursor = 0;
    ((SOUNDINFO_00558c20 *)g_soundInfo)[sound_index].group = (i16)n;
    ((i16 *)g_groupBuffer)[g_lenGroupBuffer] = (i16)sound_index;
    g_lenGroupBuffer++;
    return g_numGroups++;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ca0
i32 GroupBuffer_InGroup(i32 group_id, i32 sample_id) {
  i32 index = ((SFX_GROUP *)&g_unk009e81c8)[group_id].first_sample;
  i32 group_end = index + ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count;

  for (; index < group_end; index++) {
    if (((i16 *)g_groupBuffer)[index] == sample_id) {
      return 1;
    }
  }
  return 0;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558ce0
i32 GroupBuffer_GetSample(i32 group_id, i32 sequential) {
  SFX_GROUP *group = &((SFX_GROUP *)&g_unk009e81c8)[group_id];
  i32 first_sample = group->first_sample;
  i32 sample_count = group->sample_count;

  if (sequential != 0) {
    i32 cursor = group->cursor;
    i32 next_cursor = (u16)group->cursor + 1;
    group->cursor = (i16)next_cursor;
    if (group->cursor >= sample_count) {
      group->cursor = 0;
    }
    return ((i16 *)g_groupBuffer)[first_sample + cursor];
  }

  g_nuSoundSeed = NuRandIntSeeded(&g_nuSoundSeed);
  if (sample_count == 0) {
    sample_count = 1;
  }
  return ((i16 *)g_groupBuffer)[first_sample +
                                ((g_nuSoundSeed >> 16) % sample_count)];
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d60
i32 GroupBuffer_GetNumInGroup(i32 group_id) {
  return ((SFX_GROUP *)&g_unk009e81c8)[group_id].sample_count;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558d70
i32 GroupBuffer_GetSampleByIndex(i32 group_id, i32 sample_index) {
  return ((i16 *)g_groupBuffer)[((SFX_GROUP *)&g_unk009e81c8)[group_id].first_sample +
                                sample_index];
}

} // extern "C"

// nu2api/numusic/gameliball.cpp: placed by tools/new.py; file name unproven.


#include "../batman/pc/nusound_vars.h"
#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/nusound/nusound_api.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include <string.h>

#include "../batman/pc/nusound_api.h"
#include "../lib/libvorbis/lib/lsp_api.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nurndrstat_android_unk_api.h"
#include "../nu2api/nu3d/pc/nutex_pc_api.h"
#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/nufile/nufpar_unk_api.h"
#include "../nu2api/numath/nuvec_unk_api.h"
#include "../nu2api/nuportal_unk_api.h"
#include <windows.h>

// GLOBAL: LEGOBATMAN 0x00a28c78
f32 globaltime;

// GLOBAL: LEGOBATMAN 0x009e89a4
i32 freedebkeyptr;


i32 NuStrNICmp(const char *a, const char *b, i32 n);

// GLOBAL: LEGOBATMAN 0x009f7a30
i16 *g_soundMap;

typedef struct SoundGroup {
  i16 first_sample;
  i16 sample_count;
  i16 field_0x4;
  i16 field_0x6;
} SoundGroup;

// from saga-pc gameapi/gameliball.cpp
// GLOBAL: LEGOBATMAN 0x00a28b34
static i32 g_soundNameIndex = 0;

// FUNCTION: LEGOBATMAN 0x00558b20
void GroupBuffer_RemoveGroup(i32 group_id) {
  i32 first_sample;
  i32 sample_count;
  i32 index;

  if (group_id == -1) {
    return;
  }
  first_sample = ((SoundGroup *)&g_unk009e81c8)[group_id].first_sample;
  sample_count = ((SoundGroup *)&g_unk009e81c8)[group_id].sample_count;
  NuMemCpy(&((i16 *)g_groupBuffer)[first_sample],
           &((i16 *)g_groupBuffer)[first_sample + sample_count],
           (g_lenGroupBuffer - sample_count - first_sample) * 2);
  g_lenGroupBuffer -= sample_count;
  for (index = 0; index < g_numGroups; index++) {
    if (((SoundGroup *)&g_unk009e81c8)[index].first_sample > first_sample) {
      ((SoundGroup *)&g_unk009e81c8)[index].first_sample -= (i16)sample_count;
    }
  }
  NuMemCpy(&((SoundGroup *)&g_unk009e81c8)[group_id], &((SoundGroup *)&g_unk009e81c8)[group_id + 1],
           (g_numGroups - 1) * sizeof(SoundGroup));
  g_numGroups--;
  if (g_soundInfo != 0) {
    i32 count;

    index = g_sfxFileCount;
    for (count = g_soundNameIndex; index < count; index++) {
      if (((SOUNDINFO_00558c20 *)g_soundInfo)[index].group > group_id) {
        ((SOUNDINFO_00558c20 *)g_soundInfo)[index].group--;
      } else if (((SOUNDINFO_00558c20 *)g_soundInfo)[index].group == group_id) {
        ((SOUNDINFO_00558c20 *)g_soundInfo)[index].group = -1;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00558d90
// close: block layout only; orig puts the map/flag "return -1" inline and
// does not align the loop head, this moves it to the end and pads the loop.
i32 GetSfxId(const char *name) {
  if (name == 0)
    return -1;
  NUSOUNDINFO *info = g_soundInfo;
  if (info == 0)
    return -1;
  i16 *map = g_soundMap;
  if (map == 0)
    return -1;
  if (g_crc_table == 0)
    return -1;
  i32 index = map[CRC_ProcessStringIgnoreCase(name) & 0xff];
  if (index != -1) {
    do {
      if (NuStrNICmp(name, info[index].sfx_name, 32) == 0) {
        return index;
      }
      info = g_soundInfo;
      index = info[index].next;
    } while (index != -1);
  }
  return -1;
}

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/nuvec.h"

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

extern f32 debris_render_global_time;

// FUNCTION: LEGOBATMAN 0x00558e20
i32 FindSfxByName(const char *name, i32 n) {
  if (g_soundInfo == 0) {
    return -1;
  }
  i32 i = 0;
  do {
    if (NuStrNICmp(name, g_soundInfo[i].sfx_name, n) == 0) {
      return i;
    }
    i++;
  } while (i < 1600);
  Unk_00557d10(name);
  return -1;
}

// FUNCTION: LEGOBATMAN 0x00558e80
char *FUN_00558e80(i32 sfx_id) {
  if (sfx_id >= 0 && g_soundInfo != 0) {
    return g_soundInfo[sfx_id].sfx_name;
  }
  return 0;
}

// GLOBAL: LEGOBATMAN 0x0095da18
f32 g_masterVolume = 1.0f;

// FUNCTION: LEGOBATMAN 0x00558ea0
void SetSfxGlobalF32(f32 v) { g_masterVolume = v; }

// GLOBAL: LEGOBATMAN 0x0095da1c
f32 g_audioFadeLevel = 1.0f;
// GLOBAL: LEGOBATMAN 0x009e894e
i8 edbits_what_game;
// GLOBAL: LEGOBATMAN 0x009e89a8
i32 g_unk009e89a8;
// GLOBAL: LEGOBATMAN 0x009e89c4
i32 terrhitflags;
// GLOBAL: LEGOBATMAN 0x009eae84
i32 edanim_nearest;
// GLOBAL: LEGOBATMAN 0x009eae90
i32 g_unk009eae90;
// GLOBAL: LEGOBATMAN 0x009eaea4
i32 edanim_particle_type;
// GLOBAL: LEGOBATMAN 0x009eaeac
i32 edanim_sound_mode;
// GLOBAL: LEGOBATMAN 0x009eaeb0
i32 edanim_sound_type;
// GLOBAL: LEGOBATMAN 0x009f78f4
void *CurTerr;
// GLOBAL: LEGOBATMAN 0x009f797c
i32 edanim_nearest_particle;
// GLOBAL: LEGOBATMAN 0x009f7980
i32 numspherecolldata;
// GLOBAL: LEGOBATMAN 0x009f7984
i32 edgra_page_vectors_valid[8];
// GLOBAL: LEGOBATMAN 0x009f79d4
NUMTL *g_unk009f79d4;
// GLOBAL: LEGOBATMAN 0x009f7a10
i32 edanim_page_on[8];

// FUNCTION: LEGOBATMAN 0x00558eb0
f32 Unk_00558eb0(void) { return g_masterVolume; }

// FUNCTION: LEGOBATMAN 0x00558ec0
void Unk_00558ec0(f32 level) { g_audioFadeLevel = level; }

// FUNCTION: LEGOBATMAN 0x00558ed0
f32 Unk_00558ed0(void) { return g_audioFadeLevel; }

// FUNCTION: LEGOBATMAN 0x00558ee0
i32 IsSfxLooping(i32 id) {
  if (id == -1 || g_soundInfo == 0)
    return -1;
  return (g_soundInfo[id].pad4[0] >> 15) & 1;
}

struct SfxPlayInfo {
  char *name; // 0x00
  union {
    u32 sample_flags;
    struct {
      i32 index : 15;
      u32 loop : 1;
      u32 seq : 1;
      u32 global : 1;
      u32 disabled : 1;
      u32 comment : 1;
      u32 dirty : 1;
      u32 revertable : 1;
      u32 nofade : 1;
    };
  }; // 0x04
  i32 pitch;   // 0x08
  i8 priority; // 0x0c
  u8 pad0d[5];
  i16 volume; // 0x12
  i16 group;  // 0x14
  u16 pad16;
  f32 pan;             // 0x18
  f32 pitch_rnd;       // 0x1c
  f32 volume_rnd;      // 0x20
  f32 falloff_near;    // 0x24
  f32 falloff_far;     // 0x28
  f32 buzz_timer;      // 0x2c
  i32 rumble_strength; // 0x30
  f32 rumble_sustain;  // 0x34
  f32 rumble_release;  // 0x38
  u8 pad3c[4];
};

struct SfxListenerView {
  u8 pad0[0x20];
  nuvec_s forward; // 0x20
  f32 pad2c;
  nuvec_s position; // 0x30
};

extern "C" i32 GroupBuffer_GetSample(i32 group_id, i32 sequential);
void *FUN_00533d90(void);
extern "C" f32 numusicGetDuckVolume();
void NuSoundPlay3dLoopSfx(const float *pos, int chan, int vol, int p4, int p5,
                          float p6, int p7, float p8, float p9);
void NuSoundUnk00535470(int p1, int p2, int p3, int p4, int p5, float p6,
                        int p7, float p8, float p9);
void NuSoundUnk005352a0(int chan, int vol, int p3, int p4, float p5, int p6,
                        float p7, float p8, int p9);
void NuSoundUnk00535320(int p1, int p2, int p3, int p4, float p5, int p6,
                        float p7, float p8);

// GLOBAL: LEGOBATMAN 0x0094eaac
extern f32 g_nuSoundFadeStart;
// GLOBAL: LEGOBATMAN 0x0094eaa8
extern f32 g_nuSoundFadeEnd;
// GLOBAL: LEGOBATMAN 0x0095d914
u32 g_nuSoundSeed = 0x20558057;
// GLOBAL: LEGOBATMAN 0x00a2957c
extern nuvec_s g_listenerLoopPosition;

#define SFX_INFO(i) (((SfxPlayInfo *)g_soundInfo)[i])

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00558f10
void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch) {
  SfxListenerView *listener;
  i32 priority;
  i32 sample_id;
  i32 voice_volume;
  i32 pitch_parameter;
  i32 volume_left;
  i32 volume_right;
  i32 loop;
  i32 rumble_strength;
  f32 pan;
  f32 buzz_timer;
  f32 rumble_sustain;
  f32 rumble_release;
  f32 saved_fade_start = 0.0f;
  f32 saved_fade_end = 0.0f;
  f32 volume_scale;

  if (sfx_id == -1) {
    return;
  }

  if (g_soundInfo == 0 || SFX_INFO(sfx_id).disabled != 0 ||
      SFX_INFO(sfx_id).comment != 0) {
    return;
  }

  priority = SFX_INFO(sfx_id).priority;
  if ((i16)SFX_INFO(sfx_id).group != -1) {
    sfx_id = GroupBuffer_GetSample((i16)SFX_INFO(sfx_id).group,
                                   SFX_INFO(sfx_id).seq);
  }

  sample_id = SFX_INFO(sfx_id).index;
  pitch_parameter = (i32)((f64)SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  pan = SFX_INFO(sfx_id).pan;
  loop = SFX_INFO(sfx_id).loop;
  buzz_timer = SFX_INFO(sfx_id).buzz_timer;
  rumble_sustain = SFX_INFO(sfx_id).rumble_sustain;
  rumble_strength = SFX_INFO(sfx_id).rumble_strength;
  rumble_release = SFX_INFO(sfx_id).rumble_release;

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    saved_fade_start = g_nuSoundFadeStart;
    saved_fade_end = g_nuSoundFadeEnd;
    g_nuSoundFadeStart = saved_fade_start * SFX_INFO(sfx_id).falloff_near * 0.5;
    g_nuSoundFadeEnd = SFX_INFO(sfx_id).falloff_far * saved_fade_end / 15.0;
  }

  listener = (SfxListenerView *)FUN_00533d90();
  if (((u32)position < (u32)g_unk009e7bd8.nusound_special_positions_2 ||
       (u32)position > (u32)g_unk009e7bd8.nusound_special_positions_2 + 0x30) &&
      position != NULL) {
    if ((position->x - listener->position.x) *
                (position->x - listener->position.x) +
            (position->y - listener->position.y) *
                (position->y - listener->position.y) +
            (position->z - listener->position.z) *
                (position->z - listener->position.z) >
        g_nuSoundFadeEnd * g_nuSoundFadeEnd) {
      if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
          SFX_INFO(sfx_id).falloff_far != 0.0f) {
        g_nuSoundFadeStart = saved_fade_start;
        g_nuSoundFadeEnd = saved_fade_end;
      }
      return;
    }
  }

  if (pitch != 1.0f) {
    pitch_parameter =
        (i32)((f64)pitch * SFX_INFO(sfx_id).pitch * 3763.0 / 44100.0);
  }
  if (volume != 1.0f) {
    if (volume > 1.0f) {
      volume = 1.0f;
    }
    volume_scale = (f32)SFX_INFO(sfx_id).volume * volume;
  } else {
    volume_scale = (f32)SFX_INFO(sfx_id).volume;
  }
  if (SFX_INFO(sfx_id).nofade == 0) {
    volume_scale *= g_audioFadeLevel;
    volume_scale *= numusicGetDuckVolume();
  }
  voice_volume = (i32)(volume_scale * g_masterVolume);

  if (SFX_INFO(sfx_id).pitch_rnd != 0.0f) {
    f32 pitch_variation =
        NuRandFloatSeeded(&g_nuSoundSeed) * SFX_INFO(sfx_id).pitch_rnd;
    if ((NuRandIntSeeded(&g_nuSoundSeed) & 1u) != 0) {
      pitch_variation = 1.0f + pitch_variation;
    } else {
      pitch_variation = (f32)(1.0 - (f64)pitch_variation * 0.5);
    }
    pitch_parameter = (i32)(pitch_parameter * pitch_variation);
    if (SFX_INFO(sfx_id).loop) {
      pitch_parameter = -pitch_parameter;
    }
  }
  if (SFX_INFO(sfx_id).volume_rnd != 0.0f) {
    f32 volume_factor =
        1.0f + NuRandFloatSeeded(&g_nuSoundSeed) * SFX_INFO(sfx_id).volume_rnd;
    voice_volume = (i32)((f64)volume_factor * (f64)voice_volume);
  }

  if ((u32)sample_id <= 1599u) {
    if (position != NULL) {
      if (loop != 0) {
        NuSoundPlay3dLoopSfx((const float *)position, sample_id, voice_volume,
                             voice_volume, pitch_parameter, buzz_timer,
                             rumble_strength, rumble_sustain, rumble_release);
      } else if (priority != 0) {
        NuSoundUnk00535360((const float *)position, sample_id, voice_volume,
                           voice_volume, pitch_parameter, buzz_timer,
                           rumble_strength, rumble_sustain, rumble_release,
                           priority);
      } else {
        NuSoundUnk00535470((i32)position, sample_id, voice_volume, voice_volume,
                           pitch_parameter, buzz_timer, rumble_strength,
                           rumble_sustain, rumble_release);
      }
    } else {
      volume_left =
          pan < 0.0f ? voice_volume : (i32)((1.0f - pan) * voice_volume);
      volume_right =
          pan > 0.0f ? voice_volume : (i32)((1.0f + pan) * voice_volume);
      if (loop == 0) {
        if (priority != 0) {
          NuSoundUnk005352a0(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release, priority);
        } else {
          NuSoundUnk00535320(sample_id, volume_left, volume_right,
                             pitch_parameter, buzz_timer, rumble_strength,
                             rumble_sustain, rumble_release);
        }
      } else {
        listener = (SfxListenerView *)FUN_00533d90();
        g_listenerLoopPosition = listener->position;
        NuVecAdd(&g_listenerLoopPosition, &g_listenerLoopPosition,
                 &listener->forward);
        NuSoundPlay3dLoopSfx((const float *)&g_listenerLoopPosition, sample_id,
                             volume_left, volume_right, pitch_parameter,
                             buzz_timer, rumble_strength, rumble_sustain,
                             rumble_release);
      }
    }
  }

  if (SFX_INFO(sfx_id).falloff_near != 0.0f ||
      SFX_INFO(sfx_id).falloff_far != 0.0f) {
    g_nuSoundFadeStart = saved_fade_start;
    g_nuSoundFadeEnd = saved_fade_end;
  }
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x00559480
void PlaySfxAndSetVolume(char *name, nuvec_s *position, f32 volume) {
  i32 id = GetSfxId(name);
  if (id != -1) {
    PlaySfxByIdEx(id, position, volume, 1.0f);
  }
}


typedef struct reverbdef_s {
  char name[0x20]; // 0x00
  void *effect;    // 0x20
} REVERBDEF;

// GLOBAL: LEGOBATMAN 0x00a28b48
static f32 g_audioVersion;
// GLOBAL: LEGOBATMAN 0x009e8a08
i16 g_groupBuffer[1328];
// GLOBAL: LEGOBATMAN 0x00a28b38
i32 g_lenGroupBuffer;
// GLOBAL: LEGOBATMAN 0x00a28c60
i32 num_reverb_defs;
// GLOBAL: LEGOBATMAN 0x00a28c68
i32 DebrisCutSceneMode;
// GLOBAL: LEGOBATMAN 0x009eaef8
Unk_009eaef8_s g_unk009eaef8;
// GLOBAL: LEGOBATMAN 0x009e8948
char *g_reverbBufPtr;
// GLOBAL: LEGOBATMAN 0x009f6800
char g_reverbBase[4096];
// GLOBAL: LEGOBATMAN 0x00a28b60
char g_audioBasePath[256];
void Unk_0055a1f0(NUFPAR *fpar);
// GLOBAL: LEGOBATMAN 0x0095da20
nufpcomjmp_s audioCom[2] = {{"EndIfPlatform", (void (*)(NUFPAR *))Unk_0055a1f0}};

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005594c0
extern "C" void PlaySfxAndSetPitch(char *name, NUVEC *position, f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00559500
void PlaySfxAndSetVolumeAndPitch(char *name, NUVEC *position, f32 volume,
                                 f32 pitch) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxByIdEx(sfx_id, position, volume, pitch);
  }
}

struct SfxEntryView {
  char *name; // 0x00
  u32 flags;  // 0x04
  i32 f08;    // 0x08
  u8 f0c;     // 0x0c
  u8 pad0d[3];
  i16 f10;         // 0x10
  u16 f12;         // 0x12
  u16 f14;         // 0x14
  u16 f16;         // 0x16
  f32 f18;         // 0x18
  f32 f1c;         // 0x1c
  f32 f20;         // 0x20
  f32 f24;         // 0x24
  f32 f28;         // 0x28
  f32 f2c;         // 0x2c
  i32 f30;         // 0x30
  f32 f34;         // 0x34
  f32 f38;         // 0x38
  const char *f3c; // 0x3c
};

// GLOBAL: LEGOBATMAN 0x009f7a34
SfxEntryView *g_soundInfoDefaults;
// GLOBAL: LEGOBATMAN 0x009f7a38
NUVEC edanim_cam_pos;
i32 edanim_next_param;
i32 g_unk00a0f8cc[8];
// GLOBAL: LEGOBATMAN 0x00a02fa0
char g_soundNames[51232];

// FUNCTION: LEGOBATMAN 0x00559540
void SfxResetEntry(i32 id) {
  if (g_soundInfo == 0) {
    return;
  }
#define SFXE ((SfxEntryView *)g_soundInfo)[id]
  SFXE.flags |= 0x7fff;
  SFXE.name = g_soundNames + g_soundNameIndex * 32;
  SFXE.f08 = 0x5622;
  SFXE.f0c = 0;
  SFXE.f18 = 0.0f;
  SFXE.flags &= 0xffbfffff;
  SFXE.f12 = 0x3fff;
  SFXE.f1c = 0.0f;
  SFXE.f20 = 0.0f;
  SFXE.f14 = 0xffff;
  SFXE.flags &= 0xffff7fff;
  SFXE.flags &= 0xfffeffff;
  SFXE.flags &= 0xfffdffff;
  SFXE.flags &= 0xfffbffff;
  SFXE.flags &= 0xffefffff;
  SFXE.f24 = 0.0f;
  SFXE.f28 = 0.0f;
  SFXE.f2c = 0.0f;
  SFXE.f30 = 0;
  SFXE.f34 = 0.0f;
  SFXE.f38 = 0.0f;
  SFXE.f16 = 0;
  SFXE.flags &= 0xffdfffff;
  g_soundInfoDefaults[id] = SFXE;
#undef SFXE
}

// keyword "Audio" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x00559690
void fnAudioAudio(NUFPAR *fpar) { g_audioVersion = NuFParGetFloat(fpar); }

// GLOBAL: LEGOBATMAN 0x00a0f9b8
SFX_FILE_INFO *g_sfxFileInfo;
// GLOBAL: LEGOBATMAN 0x00a0fa10
NUVEC TerrImpactNormal;
// GLOBAL: LEGOBATMAN 0x00a28ab4
i32 edanim_particle_mode;
// GLOBAL: LEGOBATMAN 0x00a28ab8
i32 edanim_page_used[8];
// GLOBAL: LEGOBATMAN 0x00a28ae4
f32 DebrisGlassU1;
// GLOBAL: LEGOBATMAN 0x00a28b28
i32 edanim_nearest_param_id;
// GLOBAL: LEGOBATMAN 0x00a28b44
i32 g_sfxFileCount;
// GLOBAL: LEGOBATMAN 0x00a28b30
static i32 g_numSfxNames = 0;
// GLOBAL: LEGOBATMAN 0x00a0fa50
char g_sfxFilenameSlots[1601][64];
// GLOBAL: LEGOBATMAN 0x00a28b2c
static i32 g_sfxEntIdx = 0;
// GLOBAL: LEGOBATMAN 0x009e9580
i32 g_sfxRefCounts[1601];


// keyword "Sample" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x005596b0
void fnAudioSample(NUFPAR *fpar) {
  u32 hash;
  i32 i;
  f32 pan;
  f32 pitch_rnd;
  f32 volume_rnd;
  f32 falloff_near;
  f32 falloff_far;
  f32 buzz_timer;
  f32 rumble_sustain;
  f32 rumble_release;
  i32 priority;
  i32 volume;
  i32 rumble_strength;
  i32 category;
  char path[256];

  if (g_soundInfo == 0) {
    return;
  }
#define SFXE ((SfxEntryView *)g_soundInfo)[g_soundNameIndex]
  SfxResetEntry(g_soundNameIndex);
  while (NuFParGetWord(fpar) != 0) {
    if (NuStrICmp(fpar->word_buf, "disable") == 0) {
      SFXE.flags |= 0x40000;
    } else if (NuStrICmp(fpar->word_buf, "comment") == 0) {
      SFXE.flags |= 0x80000;
    } else if (NuStrICmp(fpar->word_buf, "name") == 0) {
      NuFParGetWord(fpar);
      NuStrNCpy(g_soundNames + g_soundNameIndex * 32, fpar->word_buf, 0x20);

      SFXE.name = g_soundNames + g_soundNameIndex * 32;
      hash = CRC_ProcessStringIgnoreCase(g_soundNames + g_soundNameIndex * 32) & 0xff;

      if (g_soundMap[hash] != -1) {
        SFXE.f10 = g_soundMap[hash];
        g_soundMap[hash] = g_soundNameIndex;
      } else {
        g_soundMap[hash] = g_soundNameIndex;
        SFXE.f10 = -1;
      }
    } else if (NuStrICmp(fpar->word_buf, "fname") == 0) {
      NuFParGetWord(fpar);
      NuStrCpy(path, g_audioBasePath);
      NuStrCat(path, fpar->word_buf);
      NuStrCat(path, ".wav");

      if ((SFXE.flags & 0xc0000) == 0) {
        i = 0;
        for (; i < g_sfxEntIdx; i++) {
          if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
            SFXE.flags = (SFXE.flags & ~0x7fffu) | (i & 0x7fff);
            SFXE.f3c = g_sfxFileInfo[i].filename;
            g_sfxRefCounts[i]++;
            break;
          }
        }
        if (i == g_sfxEntIdx) {
          g_sfxFileInfo[g_sfxEntIdx].filename =
              g_sfxFilenameSlots[g_numSfxNames];
          g_sfxFileInfo[g_sfxEntIdx].pitch = 0x75a;
          g_sfxFileInfo[g_sfxEntIdx].index = i - g_sfxFileCount + 0x1000;
          g_sfxFileInfo[g_sfxEntIdx].static_sample = 0;
          NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
          g_sfxRefCounts[g_sfxEntIdx] = 1;
          SFXE.f3c = g_sfxFileInfo[g_sfxEntIdx].filename;
          SFXE.flags = (SFXE.flags & ~0x7fffu) | (g_sfxEntIdx & 0x7fff);
          g_sfxEntIdx++;
        }
      } else {
        SFXE.flags = (SFXE.flags & ~0x7fffu) | (-1 & 0x7fff);
        i = 0;
        for (; i < g_sfxEntIdx; i++) {
          if (NuStrICmp(g_sfxFileInfo[i].filename, path) == 0) {
            SFXE.f3c = g_sfxFileInfo[i].filename;
            g_sfxRefCounts[i]++;
            break;
          }
        }
        if (i == g_sfxEntIdx) {
          NuStrNCpy(g_sfxFilenameSlots[g_numSfxNames++], path, 0x40);
          SFXE.f3c = g_sfxFilenameSlots[g_numSfxNames - 1];
        }
      }
    } else if (NuStrICmp(fpar->word_buf, "pitch") == 0) {
      SFXE.f08 = NuFParGetInt(fpar);
    } else if (NuStrICmp(fpar->word_buf, "pan") == 0) {
      pan = NuFParGetFloat(fpar);
      if (pan < -1.0f) {
        pan = -1.0f;
      } else if (pan > 1.0f) {
        pan = 1.0f;
      }
      SFXE.f18 = pan;
    } else if (NuStrICmp(fpar->word_buf, "pri") == 0) {
      priority = NuFParGetInt(fpar);
      SFXE.f0c = priority < -128 ? -128 : priority > 127 ? 127 : priority;
    } else if (NuStrICmp(fpar->word_buf, "loop") == 0) {
      SFXE.flags |= 0x8000;
    } else if (NuStrICmp(fpar->word_buf, "pitch_rnd") == 0) {
      pitch_rnd = NuFParGetFloat(fpar);
      if (pitch_rnd < 0.0f) {
        pitch_rnd = 0.0f;
      } else if (pitch_rnd > 1.0f) {
        pitch_rnd = 1.0f;
      }
      SFXE.f1c = pitch_rnd;
    } else if (NuStrICmp(fpar->word_buf, "volume") == 0) {
      volume = NuFParGetInt(fpar);
      SFXE.f12 = volume < 0 ? 0 : volume > 0x3fff ? 0x3fff : volume;
    } else if (NuStrICmp(fpar->word_buf, "nofade") == 0) {
      SFXE.flags |= 0x400000;
    } else if (NuStrICmp(fpar->word_buf, "volume_rnd") == 0) {
      volume_rnd = NuFParGetFloat(fpar);
      if (volume_rnd < -1.0f) {
        volume_rnd = -1.0f;
      } else if (volume_rnd > 0.0f) {
        volume_rnd = 0.0f;
      }
      SFXE.f20 = volume_rnd;
    } else if (NuStrICmp(fpar->word_buf, "near") == 0) {
      falloff_near = NuFParGetFloat(fpar);
      if (falloff_near < 0.0f) {
        falloff_near = 0.0f;
      }
      if (falloff_near > 250.0) {
        falloff_near = 250.0f;
      }
      SFXE.f24 = falloff_near;
    } else if (NuStrICmp(fpar->word_buf, "far") == 0) {
      falloff_far = NuFParGetFloat(fpar);
      if (falloff_far < 0.0f) {
        falloff_far = 0.0f;
      }
      if (falloff_far > 250.0) {
        falloff_far = 250.0f;
      }
      SFXE.f28 = falloff_far;
    } else if (NuStrICmp(fpar->word_buf, "global") == 0) {
      SFXE.flags |= 0x20000;
    } else if (NuStrICmp(fpar->word_buf, "rumble") == 0) {
      buzz_timer = NuFParGetFloat(fpar);
      rumble_strength = NuFParGetInt(fpar);
      if (buzz_timer < 0.0f) {
        buzz_timer = 0.0f;
      } else if (buzz_timer > 5.0f) {
        buzz_timer = 5.0f;
      }
      SFXE.f2c = buzz_timer;
      SFXE.f30 = rumble_strength < 0      ? 0
                 : rumble_strength > 0xff ? 0xff
                                          : rumble_strength;
      rumble_sustain = NuFParGetFloat(fpar);
      if (rumble_sustain < 0.0f) {
        rumble_sustain = 0.0f;
      } else if (rumble_sustain > 5.0f) {
        rumble_sustain = 5.0f;
      }
      SFXE.f34 = rumble_sustain;
      rumble_release = NuFParGetFloat(fpar);
      if (rumble_release < 0.0f) {
        rumble_release = 0.0f;
      } else if (rumble_release > 5.0f) {
        rumble_release = 5.0f;
      }
      SFXE.f38 = rumble_release;
    } else if (NuStrICmp(fpar->word_buf, "fcat") == 0) {
      category = NuFParGetInt(fpar);
      SFXE.f16 = category < 0 ? 0 : category > 0xffff ? 0xffff : category;
    }
  }
  SFXE.flags &= ~0x100000u;
  SFXE.flags |= 0x200000u;
  NuMemCpy(&g_soundInfoDefaults[g_soundNameIndex], &SFXE, 0x40);
  g_soundNameIndex++;
#undef SFXE
}

// keyword "Group" in table 0x0095da20
// FUNCTION: LEGOBATMAN 0x0055a060
void fnAudioGroup(NUFPAR *fpar) {
  i32 first = 1;
  i32 group_id = -1;

  while (NuFParGetWord(fpar) != 0) {
    i32 sfx_id = GetSfxId(fpar->word_buf);
    if (first) {
      if (sfx_id == -1) {
        return;
      }
      group_id = GroupBuffer_MakeGroup(sfx_id);
      first = 0;
    } else {
      sfx_id = GetSfxId(fpar->word_buf);
      if (sfx_id != -1 && g_lenGroupBuffer != 1200) {
        g_groupBuffer[g_lenGroupBuffer++] = sfx_id;
        ((SoundGroup *)&g_unk009e81c8)[group_id].sample_count++;
        ((SoundGroup *)&g_unk009e81c8)[group_id].field_0x4 = 0;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055a100
void fnReverb(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  if (num_reverb_defs < 0x40) {
    NuStrNCpy(((REVERBDEF *)((u8 *)&g_unk009eaef8 + 0xb008))[num_reverb_defs].name, fpar->word_buf, 0x20);
    void *effect =
        (void *)NuSoundParseReverbEffect(fpar, &g_reverbBufPtr,
                                 g_reverbBase + sizeof(g_reverbBase));
    if (effect != 0 || (effect = (void *)NuSoundCreateReverbEffect(
                            &g_reverbBufPtr,
                                 g_reverbBase + sizeof(g_reverbBase))) != 0) {
      ((REVERBDEF *)((u8 *)&g_unk009eaef8 + 0xb008))[num_reverb_defs++].effect = effect;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055a180
REVERBDEF *FUN_0055a180(i32 index) {
  if (index >= 0 && index < num_reverb_defs) {
    return &((REVERBDEF *)((u8 *)&g_unk009eaef8 + 0xb008))[index];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0055a1a0
void *FUN_0055a1a0(const char *name) {
  for (i32 i = 0; i < num_reverb_defs; i++) {
    if (NuStrICmp(((REVERBDEF *)((u8 *)&g_unk009eaef8 + 0xb008))[i].name, name) == 0) {
      return ((REVERBDEF *)((u8 *)&g_unk009eaef8 + 0xb008))[i].effect;
    }
  }
  return 0;
}

void NuFParPopCom(NUFPAR *parser);

// FUNCTION: LEGOBATMAN 0x0055a1f0
void Unk_0055a1f0(NUFPAR *fpar) { NuFParPopCom(fpar); }

// FUNCTION: LEGOBATMAN 0x0055a200
void fnIfPlatform(NUFPAR *fpar) {
  i32 match = 0;
  NuFParGetWord(fpar);
  while (fpar->word_buf[0] != '\0' && fpar->word_buf[0] != ';') {
    if (NuStrICmp(fpar->word_buf, "WINPC") == 0) {
      match = 1;
    }
    NuFParGetWord(fpar);
  }
  if (!match) {
    NuFParPushCom(fpar, audioCom);
  }
}

// FUNCTION: LEGOBATMAN 0x0055a270
void fnBasePath(NUFPAR *fpar) {
  NuFParGetWord(fpar);
  NuStrCpy(g_audioBasePath, fpar->word_buf);
}

#define NUSOUND3_TAG_END 1 /* ends the list */

#define NUSOUND3_TAG_NONE 0 /* no value */

#define NUSOUND3_TAG_VOLUME 6 /* both channels */

#define NUSOUND3_TAG_SAMPLE                                                    \
  3 /* a single sample (first, and last = first + 1) */

#define NUSOUND3_TAG_STREAM 2 /* the stream index */

// TCS layout, from saga-pc legoapi/render/core/gameliball.h
typedef struct music_playback_s { // size 0x24
  i16 state;                      // 0x00
  i16 requested_track;            // 0x02
  i16 primary_stream;             // 0x04
  i16 current_track;              // 0x06
  i16 transition_frames;          // 0x08
  i16 queued_track;               // 0x0a
  i16 secondary_stream;           // 0x0c
  i16 resume_frames;              // 0x0e
  u8 pause_requested;             // 0x10
  u8 restore_requested;           // 0x11
  u8 stream_ready;                // 0x12
  u8 stream_ready_secondary;      // 0x13
  f32 seek_offset;                // 0x14
  f32 transition;                 // 0x18
  u16 update_delay;               // 0x1c
  i16 resume_track;               // 0x1e
  void *track_data;               // 0x20
} MUSICPLAYBACK;

// GLOBAL: LEGOBATMAN 0x0095da68
Music_vars Music = {{0, 0, 255, 255, 0, 0, 255, 255, 0, 0, 255, 255}, 0.0f, {0, 0, 0, 0, 0, 0, 255, 255}};

#include "../nu2api/numusic/numusic_unk_api.h"

void NuSound3Update(void);

i32 NOMUSIC;

extern i32 g_unk00a28b4c;

typedef struct sfxent_s {
  i32 a, b, c, d, e, f, g;
} SFXENT;
// GLOBAL: LEGOBATMAN 0x0095da30
nufpcomjmp_s g_audioCom2[7] = {{"IfPlatform", (void (*)(NUFPAR *))fnIfPlatform}, {"BasePath", (void (*)(NUFPAR *))fnBasePath}, {"Audio", (void (*)(NUFPAR *))fnAudioAudio}, {"Sample", (void (*)(NUFPAR *))fnAudioSample}, {"Group", (void (*)(NUFPAR *))fnAudioGroup}, {"Reverb", (void (*)(NUFPAR *))fnReverb}};
extern i32 g_unk00a28b4c;
// GLOBAL: LEGOBATMAN 0x009e9468
u16 SfxBits[100];

// FUNCTION: LEGOBATMAN 0x0055a2a0
void LoadAudioConfig(char *filename, i32 a, i32 b) {
  NUFPAR *fpar;
  i32 count;
  g_reverbBufPtr = g_reverbBase;
  num_reverb_defs = 0;
  fpar = NuFParCreate(filename);
  if (fpar != 0) {
    NuFParPushCom(fpar, g_audioCom2);
    while (NuFParGetLine(fpar) != 0) {
      NuFParGetWord(fpar);
      if (*fpar->word_buf != 0) {
        NuFParInterpretWord(fpar);
      }
    }
    NuFParDestroy((NuPadUnk006dd5b0 *)fpar);
  }
  count = g_sfxEntIdx;
  g_sfxFileInfo[count].filename = 0;
  g_sfxFileInfo[count].pitch = 0;
  g_sfxFileInfo[count].static_sample = 0;
  g_sfxFileInfo[count].index = -1;
  FUN_00534c90(g_sfxFileInfo, a, b);
  memset(((char *)&SfxBits), 0, 0xc8);
  if (g_unk00a28b4c == 0) {
    NuSoundUnk00535970((i32)((char *)&SfxBits), 100);
  }
  NuSound3Update();
}

// GLOBAL: LEGOBATMAN 0x00a28b40
struct sfx_file_info_s;
extern sfx_file_info_s *SfxFileTable;
SFX_FILE_INFO *g_sfxFileTable;
// GLOBAL: LEGOBATMAN 0x0095d918
char g_sfxConfigFilename[256] = "Audio/audio.cfg";
// GLOBAL: LEGOBATMAN 0x00a0f8f0
u16 g_globalSfxBits[100];

// FUNCTION: LEGOBATMAN 0x0055a3b0
void InitSfx(VARIPTR *cursor, VARIPTR end, const char *file) {
  i32 i;
  i32 sample;
  cursor->addr = (cursor->addr + 3) & ~3u;
  g_soundMap = (i16 *)cursor->void_ptr;
  cursor->addr += 0x200;
  g_sfxFileInfo = (SFX_FILE_INFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(SFX_FILE_INFO);
  memset(g_sfxFileInfo, 0, 1600 * sizeof(SFX_FILE_INFO));
  g_soundInfo = (NUSOUNDINFO *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfo, 0, 1600 * sizeof(NUSOUNDINFO));
  g_soundInfoDefaults = (SfxEntryView *)((cursor->addr + 3) & ~3u);
  cursor->addr = ((cursor->addr + 3) & ~3u) + 1600 * sizeof(NUSOUNDINFO);
  memset(g_soundInfoDefaults, 0, 1600 * sizeof(NUSOUNDINFO));
  CRC_Init(cursor, end);
  for (i = 0; i < 256; ++i) {
    g_soundMap[i] = -1;
  }
  g_sfxEntIdx = 0;
  g_soundNameIndex = 0;
  for (i = 0; i < g_sfxFileCount; ++i) {
    g_sfxFileInfo[i] = SfxFileTable[i];
    g_sfxFileInfo[i].index = i;
    NuStrCpy(g_sfxFilenameSlots[i], g_sfxFileInfo[i].filename);
    ++g_sfxEntIdx;
    ++g_numSfxNames;
    g_sfxFileInfo[i].filename = g_sfxFilenameSlots[i];
  }
  g_sfxFileInfo[i].filename = 0;
  g_sfxFileInfo[i].pitch = 0;
  g_sfxFileInfo[i].static_sample = 0;
  g_sfxFileInfo[i].index = -1;
  NuStrCpy(g_sfxConfigFilename, file);
  LoadAudioConfig((char *)file, (i32)cursor, end.addr);
  memset(g_globalSfxBits, 0, 200);
  if (g_soundInfo != 0) {
    for (i = 0; i < g_soundNameIndex; ++i) {
      if (g_soundInfo[i].pad4[0] & 0x20000) {
        sample = ((i32)(g_soundInfo[i].pad4[0] << 17)) >> 17;
        g_globalSfxBits[sample >> 4] |= (u16)(1 << (sample & 15));
      }
    }
  }
  NuMemCpy(SfxBits, g_globalSfxBits, 200);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a600
void PauseGameAudio(i32 ignored) {
  if (g_unk00a28b4c == 0) {
    NuSound3StopSFX();
    NuSound3SetSFXPitch(0);
  }
}

#include <stddef.h>

// TCS layout, from saga-pc legoapi/render/core/gameliball.h

SFX_FILE_INFO *SfxFileTable;

// FUNCTION: LEGOBATMAN 0x0055a620
void Unk_0055a620(void) {}

// FUNCTION: LEGOBATMAN 0x0055a630
i32 Unk_0055a630(void) { return g_sfxEntIdx; }

// FUNCTION: LEGOBATMAN 0x0055a640
i32 Unk_0055a640(void) { return g_soundNameIndex; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a650
void SfxSetFileTable(SFX_FILE_INFO *records) {
  i32 index;

  SfxFileTable = records;
  g_sfxFileCount = 0;
  if (records == NULL) {
    return;
  }

  index = 0;
  while (records[index].filename != NULL) {
    NuStrLen(records[index].filename);
    index++;
    g_sfxFileCount++;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a710
void PlayAMusic(i32 stream, i32 track, i32 volume, i32 one_shot) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                       NUSOUND3_TAG_VOLUME, volume,
                       one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                       NUSOUND3_TAG_END);
    NuSound3Update();
    (*(MUSICPLAYBACK *)&Music).secondary_stream = (i16)stream;
    (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
  }
}

#define NUSOUND3_TAG_START_OFFSET 10 /* a double */

#define MUSIC_PLAYBACK_DUAL_STREAM_PENDING 13

#define MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP 12

#define MUSIC_PLAYBACK_DUAL_STREAM 11

#define MUSIC_PLAYBACK_STOPPED 0

#define MUSIC_PLAYBACK_PLAYING 4

// FUNCTION: LEGOBATMAN 0x0055a6a0
static void MusicPlayStream(i32 stream, i32 track, i32 volume, f32 seek_offset,
                            i32 one_shot) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(stream);
    NuSound3Update();
    NuSoundPlayStereoV(NUSOUND3_TAG_STREAM, stream, NUSOUND3_TAG_SAMPLE, track,
                       NUSOUND3_TAG_VOLUME, volume, NUSOUND3_TAG_START_OFFSET,
                       seek_offset, one_shot != 0 ? 12 : NUSOUND3_TAG_NONE,
                       NUSOUND3_TAG_END);
    NuSound3Update();
    (*(MUSICPLAYBACK *)&Music).secondary_stream = (i16)stream;
    (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0055a770
i32 Unk_0055a770(void) { return (*(MUSICPLAYBACK *)&Music).current_track; }

// FUNCTION: LEGOBATMAN 0x0055a780
i32 Unk_0055a780(void) { return (*(MUSICPLAYBACK *)&Music).queued_track; }


// FUNCTION: LEGOBATMAN 0x0055a790
void Unk_0055a790(f32 value) { Music.f_14 = value; }

// GLOBAL: LEGOBATMAN 0x0095d908
f32 MusicVolume = 1.0f;
// GLOBAL: LEGOBATMAN 0x00a28b4c
i32 g_unk00a28b4c;
void NuSound3SetStreamVolume(int which, int vol);

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a7a0
void SetMusicVolume(f32 volume) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    MusicVolume = volume;
    if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_PLAYING) {
      NuSound3SetStreamVolume(
          (*(MUSICPLAYBACK *)&Music).primary_stream,
          (i32)((f32)SfxFileTable[(*(MUSICPLAYBACK *)&Music).current_track].index * volume));
    }
  }
}

// GLOBAL: LEGOBATMAN 0x0095d90c
f32 g_unk0095d90c = 0.8f;

// FUNCTION: LEGOBATMAN 0x0055a800
void Unk_0055a800(f32 value) { g_unk0095d90c = value; }

// FUNCTION: LEGOBATMAN 0x0055a810
i32 Unk_0055a810(void) { return (*(MUSICPLAYBACK *)&Music).requested_track; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a820
void ResetPreSeek(void) {
  if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM) {
    (*(MUSICPLAYBACK *)&Music).current_track = -1;
  } else {
    (*(MUSICPLAYBACK *)&Music).queued_track = -1;
    (*(MUSICPLAYBACK *)&Music).requested_track = -1;
    (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
  }
  (*(MUSICPLAYBACK *)&Music).seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a860
void MusicPreSeek(i32 track) {
  if (g_unk00a28b4c != 0 || NOMUSIC != 0 || track < 0) {
    return;
  }
  if (track <= g_sfxFileCount - 1 &&
      ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_PLAYING ||
       (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_STOPPED) &&
      ((*(MUSICPLAYBACK *)&Music).requested_track != track || (*(MUSICPLAYBACK *)&Music).pause_requested != 0)) {
    (*(MUSICPLAYBACK *)&Music).resume_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).requested_track = (i16)track;
    (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
    if ((*(MUSICPLAYBACK *)&Music).transition_frames < 0x40 &&
        (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_STOPPED) {
      (*(MUSICPLAYBACK *)&Music).pause_requested = 1;
    } else {
      (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
      MusicPlayStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream, track, 0, (*(MUSICPLAYBACK *)&Music).seek_offset, 1);
      (*(MUSICPLAYBACK *)&Music).seek_offset = 0.0f;
    }
  }
  if (track <= g_sfxFileCount - 1 &&
      ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM ||
       (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
       (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) &&
      ((*(MUSICPLAYBACK *)&Music).current_track != track || (*(MUSICPLAYBACK *)&Music).pause_requested != 0)) {
    (*(MUSICPLAYBACK *)&Music).current_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).requested_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM;
    (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
    if ((*(MUSICPLAYBACK *)&Music).transition_frames >= 0x40) {
      (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
      MusicPlayStream((*(MUSICPLAYBACK *)&Music).primary_stream, track, 0, (*(MUSICPLAYBACK *)&Music).seek_offset, 1);
      (*(MUSICPLAYBACK *)&Music).seek_offset = 0.0f;
      (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
    } else {
      (*(MUSICPLAYBACK *)&Music).pause_requested = 1;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055a9f0
void MusicPreSeekNow(i32 track) {
  if (track < 0 || track > g_sfxFileCount - 1) {
    return;
  }
  (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
  (*(MUSICPLAYBACK *)&Music).requested_track = (i16)track;
  (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
  (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
  MusicPlayStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream, track, 0, (*(MUSICPLAYBACK *)&Music).seek_offset, 1);
  (*(MUSICPLAYBACK *)&Music).seek_offset = 0.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055aab0
void MusicSeekOffset(i32 track, f32 seek_offset) {
  if (seek_offset < 0.0f) {
    seek_offset = (*(MUSICPLAYBACK *)&Music).seek_offset;
  }
  if (track < 0) {
    return;
  }
  if (track <= g_sfxFileCount - 1 &&
      ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM ||
       (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
       (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING)) {
    if ((*(MUSICPLAYBACK *)&Music).current_track != track || (*(MUSICPLAYBACK *)&Music).pause_requested != 0) {
      (*(MUSICPLAYBACK *)&Music).current_track = (i16)track;
      (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
      (*(MUSICPLAYBACK *)&Music).requested_track = -1;
      (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM;
      (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
      if ((*(MUSICPLAYBACK *)&Music).transition_frames >= 0x40) {
        (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
        MusicPlayStream((*(MUSICPLAYBACK *)&Music).primary_stream, track,
                        (i32)((f32)SfxFileTable[track].index * MusicVolume),
                        seek_offset, 1);
        (*(MUSICPLAYBACK *)&Music).seek_offset = 0.0f;
        (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
      } else {
        (*(MUSICPLAYBACK *)&Music).pause_requested = 1;
      }
    }
    return;
  }
  if (track <= g_sfxFileCount - 1) {
    (*(MUSICPLAYBACK *)&Music).current_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).requested_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_PLAYING;
    (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
    (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
    (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
    MusicPlayStream((*(MUSICPLAYBACK *)&Music).primary_stream, track,
                    (i32)((f32)SfxFileTable[track].index * MusicVolume),
                    seek_offset, 1);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ac40
void SoundStopMusic(void) {
  if (g_unk00a28b4c == 0 && NOMUSIC == 0) {
    NuSound3StopStereoStream(0);
    NuSound3StopStereoStream(1);

    (*(MUSICPLAYBACK *)&Music).transition = 0.0f;
    (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_STOPPED;
    (*(MUSICPLAYBACK *)&Music).requested_track = -1;
    (*(MUSICPLAYBACK *)&Music).current_track = -1;
    (*(MUSICPLAYBACK *)&Music).queued_track = -1;
    (*(MUSICPLAYBACK *)&Music).primary_stream = 0;
    (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
    (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
    (*(MUSICPLAYBACK *)&Music).resume_frames = 0;
    (*(MUSICPLAYBACK *)&Music).stream_ready = 0;
    (*(MUSICPLAYBACK *)&Music).stream_ready_secondary = 0;
    (*(MUSICPLAYBACK *)&Music).update_delay = 0;
    (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
    (*(MUSICPLAYBACK *)&Music).resume_track = -1;
  }
}

// FUNCTION: LEGOBATMAN 0x0055acd0
void FUN_0055acd0(void) {
  SoundStopMusic();
  NuSound3FlushLoops();
  NuSoundMgrUnk00536140();
  NuSound3Update();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055acf0
i32 PlayingCutMusic(void) {
  u8 *delay = &(&(*(MUSICPLAYBACK *)&Music).stream_ready)[1 - (*(MUSICPLAYBACK *)&Music).primary_stream];
  if (*delay != 0) {
    --*delay;
    return 0;
  }
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return 0;
  }
  return NuSoundGetStereoStreamStatus(1 - (*(MUSICPLAYBACK *)&Music).primary_stream) != 2;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad40
void ClearLinkedCutSceneMusic(void *context) {
  if (context == NULL || context == (*(MUSICPLAYBACK *)&Music).track_data) {
    (*(MUSICPLAYBACK *)&Music).track_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ad60
void SetLinkedCutSceneMusic(void *context, i32 state) {
  (*(MUSICPLAYBACK *)&Music).track_data = context;
  if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM ||
      (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP ||
      (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    (*(MUSICPLAYBACK *)&Music).state = state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      ? MUSIC_PLAYBACK_DUAL_STREAM_PENDING
                      : MUSIC_PLAYBACK_DUAL_STREAM;
  }
}

#define MUSIC_PLAYBACK_CROSSFADE_FAST_START 10

#define MUSIC_PLAYBACK_CROSSFADE_FAST 9

#define MUSIC_PLAYBACK_CROSSFADE_START 8

#define MUSIC_PLAYBACK_CROSSFADE 7

#define MUSIC_PLAYBACK_SWAP_FADE_FAST 6

#define MUSIC_PLAYBACK_SWAP_FADE 5

extern i32 PCStereoChannel1B;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ada0
i32 PlayCutMusic(i32 track, i32 state, void *context) {
  i32 started = 0;
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return 0;
  }
  if (track >= 0 && track <= g_sfxFileCount - 1) {
    (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
    (*(MUSICPLAYBACK *)&Music).queued_track = (i16)track;
    (&(*(MUSICPLAYBACK *)&Music).stream_ready)[1 - (*(MUSICPLAYBACK *)&Music).primary_stream] = 6;
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
    NuSound3SetStreamVolume(
        (*(MUSICPLAYBACK *)&Music).primary_stream,
        (i32)((f32)SfxFileTable[track].index * g_unk0095d90c));
    if ((*(MUSICPLAYBACK *)&Music).requested_track == track && (*(MUSICPLAYBACK *)&Music).pause_requested == 0 &&
        NuSoundGetStereoStreamStatus(1 - (*(MUSICPLAYBACK *)&Music).primary_stream) != 2) {
      NuSound3ResumeStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
      NuSound3SetStreamVolume(
          1 - (*(MUSICPLAYBACK *)&Music).primary_stream,
          (i32)((f32)SfxFileTable[track].index * g_unk0095d90c));
      NuSound3Update();
    } else {
      started = 1;
      PlayAMusic(1 - (*(MUSICPLAYBACK *)&Music).primary_stream, track,
                 (i32)((f32)SfxFileTable[track].index * g_unk0095d90c), 0);
    }
    (*(MUSICPLAYBACK *)&Music).transition = 1.0f;
    (*(MUSICPLAYBACK *)&Music).requested_track = -1;
    (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
    if (state == MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
      (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM_PENDING;
    } else if (state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
      (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
    } else {
      (*(MUSICPLAYBACK *)&Music).state = (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_STOPPED
                        ? MUSIC_PLAYBACK_DUAL_STREAM
                        : MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP;
    }
    (*(MUSICPLAYBACK *)&Music).track_data = context;
  }
  return started;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b060
void PlayAltGameMusic(i32 track) {
  (*(MUSICPLAYBACK *)&Music).update_delay = 1;
  if ((*(MUSICPLAYBACK *)&Music).requested_track == track && (*(MUSICPLAYBACK *)&Music).pause_requested == 0) {
    NuSound3ResumeStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
    NuSound3SetStreamVolume(
        1 - (*(MUSICPLAYBACK *)&Music).primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3Update();
    (*(MUSICPLAYBACK *)&Music).resume_track = -1;
  } else {
    PlayAMusic(1 - (*(MUSICPLAYBACK *)&Music).primary_stream, track,
               (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055af60
void PauseGameMusic(void) {
  if (NOMUSIC == 0 && g_unk00a28b4c == 0 && PCStereoChannel1B != -1 &&
      (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM &&
      (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
      (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    NuSound3CancelCheckStereo();
    NuSound3PauseStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
    switch ((*(MUSICPLAYBACK *)&Music).state) {
    case MUSIC_PLAYBACK_SWAP_FADE:
    case MUSIC_PLAYBACK_SWAP_FADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE:
    case MUSIC_PLAYBACK_CROSSFADE_START:
    case MUSIC_PLAYBACK_CROSSFADE_FAST:
    case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
      NuSound3PauseStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
      break;
    }
  }
  (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055afe0
void RestoreGameMusic(void) {
  if ((NOMUSIC == 0 || g_unk00a28b4c == 0) && PCStereoChannel1B != -1) {
    if ((*(MUSICPLAYBACK *)&Music).transition_frames <= 0x18) {
      (*(MUSICPLAYBACK *)&Music).restore_requested = 1;
      return;
    }
    if ((*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM &&
        (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP &&
        (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
      NuSound3ResumeStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
      switch ((*(MUSICPLAYBACK *)&Music).state) {
      case MUSIC_PLAYBACK_SWAP_FADE:
      case MUSIC_PLAYBACK_SWAP_FADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE:
      case MUSIC_PLAYBACK_CROSSFADE_START:
      case MUSIC_PLAYBACK_CROSSFADE_FAST:
      case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
        NuSound3ResumeStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
        break;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b160
void StopAltGameMusic(void) {
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
  (*(MUSICPLAYBACK *)&Music).update_delay = 0;
  (*(MUSICPLAYBACK *)&Music).queued_track = -1;
  (*(MUSICPLAYBACK *)&Music).requested_track = -1;
  if ((*(MUSICPLAYBACK *)&Music).resume_track >= 0) {
    MusicPreSeek((*(MUSICPLAYBACK *)&Music).resume_track);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b1b0
void PauseGameCut(void) {
  struct music_playback_s *music;
  if (NOMUSIC != 0 || g_unk00a28b4c != 0 || PCStereoChannel1B == -1) {
    return;
  }

  music = &(*(MUSICPLAYBACK *)&Music);
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3CancelCheckStereo();
  NuSound3PauseStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b200
void RestoreGameCut(void) {
  MUSICPLAYBACK *music = &(*(MUSICPLAYBACK *)&Music);

  if (NOMUSIC != 0 && g_unk00a28b4c != 0) {
    return;
  }
  if (PCStereoChannel1B == -1) {
    return;
  }
  if (music->state != MUSIC_PLAYBACK_DUAL_STREAM &&
      music->state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING) {
    return;
  }
  NuSound3ResumeStereoStream(1 - music->primary_stream);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b250
void PauseGameSfx(void) {
  NuSound3StopSFX();
  NuSound3FlushLoops();
  NuSound3SetSFXPitch(0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b270
void PlayMusic(i32 track, i32 mode) {
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return;
  }
  if (track < 0 || track > g_sfxFileCount - 1) {
    (*(MUSICPLAYBACK *)&Music).primary_stream = (i16)(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
    (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
    (*(MUSICPLAYBACK *)&Music).state =
        mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
    (*(MUSICPLAYBACK *)&Music).queued_track = (*(MUSICPLAYBACK *)&Music).current_track;
    (*(MUSICPLAYBACK *)&Music).current_track = (i16)track;
    (*(MUSICPLAYBACK *)&Music).transition = 0.0f;
    return;
  }
  (*(MUSICPLAYBACK *)&Music).queued_track = (*(MUSICPLAYBACK *)&Music).current_track;
  (*(MUSICPLAYBACK *)&Music).current_track = (i16)track;
  (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
  if ((*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_STOPPED && mode != 1 &&
      PCStereoChannel1B != -1) {
    (*(MUSICPLAYBACK *)&Music).primary_stream = (i16)(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
    (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
    if ((*(MUSICPLAYBACK *)&Music).requested_track == track && (*(MUSICPLAYBACK *)&Music).pause_requested == 0) {
      (*(MUSICPLAYBACK *)&Music).state =
          mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST : MUSIC_PLAYBACK_CROSSFADE;
      NuSound3ResumeStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
      NuSound3SetStreamVolume((*(MUSICPLAYBACK *)&Music).primary_stream, 0);
      NuSound3Update();
    } else {
      (*(MUSICPLAYBACK *)&Music).state = mode == 3 ? MUSIC_PLAYBACK_CROSSFADE_FAST_START
                              : MUSIC_PLAYBACK_CROSSFADE_START;
      PlayAMusic((*(MUSICPLAYBACK *)&Music).primary_stream, track, 0, 0);
    }
    (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
    (*(MUSICPLAYBACK *)&Music).transition = 0.0f;
    (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
    (*(MUSICPLAYBACK *)&Music).requested_track = -1;
    return;
  }
  (&(*(MUSICPLAYBACK *)&Music).stream_ready)[(*(MUSICPLAYBACK *)&Music).primary_stream] = 0;
  if ((*(MUSICPLAYBACK *)&Music).requested_track == track &&
      (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM) {
    (*(MUSICPLAYBACK *)&Music).primary_stream = (i16)(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
  }
  NuSound3StopStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
  if ((*(MUSICPLAYBACK *)&Music).requested_track == track && (*(MUSICPLAYBACK *)&Music).pause_requested == 0 &&
      NuSoundGetStereoStreamStatus((*(MUSICPLAYBACK *)&Music).primary_stream) != 2) {
    NuSound3ResumeStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
    NuSound3SetStreamVolume(
        (*(MUSICPLAYBACK *)&Music).primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3Update();
  } else {
    PlayAMusic((*(MUSICPLAYBACK *)&Music).primary_stream, track,
               (i32)((f32)SfxFileTable[track].index * MusicVolume), 0);
  }
  (*(MUSICPLAYBACK *)&Music).pause_requested = 0;
  (*(MUSICPLAYBACK *)&Music).transition = 1.0f;
  (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
  (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_PLAYING;
  (*(MUSICPLAYBACK *)&Music).requested_track = -1;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055b520
void SwapMusic(i32 mode) {
  i32 previous_track;
  i32 track;
  if (g_unk00a28b4c != 0 || NOMUSIC != 0) {
    return;
  }
  previous_track = (*(MUSICPLAYBACK *)&Music).current_track;
  (*(MUSICPLAYBACK *)&Music).primary_stream = (i16)(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
  (*(MUSICPLAYBACK *)&Music).current_track = (*(MUSICPLAYBACK *)&Music).queued_track;
  (*(MUSICPLAYBACK *)&Music).queued_track = (i16)previous_track;
  track = (*(MUSICPLAYBACK *)&Music).current_track;
  NuSound3ResumeStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
  if (mode == 1) {
    NuSound3SetStreamVolume(
        (*(MUSICPLAYBACK *)&Music).primary_stream,
        (i32)((f32)SfxFileTable[track].index * MusicVolume));
    NuSound3PauseStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
    NuSound3SetStreamVolume(1 - (*(MUSICPLAYBACK *)&Music).primary_stream, 0);
    (*(MUSICPLAYBACK *)&Music).transition = 1.0f;
    (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_PLAYING;
  } else {
    if ((*(MUSICPLAYBACK *)&Music).state == 5 || (*(MUSICPLAYBACK *)&Music).state == 6) {
      (*(MUSICPLAYBACK *)&Music).transition = 1.0f - (*(MUSICPLAYBACK *)&Music).transition;
    } else {
      (*(MUSICPLAYBACK *)&Music).transition = 0.0f;
    }
    NuSound3SetStreamVolume(
        (*(MUSICPLAYBACK *)&Music).primary_stream,
        (i32)((f32)SfxFileTable[track].index * (*(MUSICPLAYBACK *)&Music).transition));
    (*(MUSICPLAYBACK *)&Music).state = mode == 3 ? 6 : 5;
  }
  NuSound3Update();
}

extern f32 MusicVolume;
struct INSTNUGCUTSCENE {
  char pad0[0x88];
  u32 flags_88;
};
#define NUGCUTSCENE_INST_PLAYING 2
// FUNCTION: LEGOBATMAN 0x0055b660
void SoundUpdate(f32 frame_time) {
  if ((*(MUSICPLAYBACK *)&Music).update_delay != 0 || frame_time == 0.0f) {
    return;
  }
  switch ((*(MUSICPLAYBACK *)&Music).state) {
  case MUSIC_PLAYBACK_CROSSFADE_START:
  case MUSIC_PLAYBACK_CROSSFADE_FAST_START:
    if (NuSoundGetStereoStreamStatus((*(MUSICPLAYBACK *)&Music).primary_stream) != 2) {
      (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_CROSSFADE;
    }
    break;
  case MUSIC_PLAYBACK_SWAP_FADE:
  case MUSIC_PLAYBACK_SWAP_FADE_FAST:
  case MUSIC_PLAYBACK_CROSSFADE:
  case MUSIC_PLAYBACK_CROSSFADE_FAST:
    if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_CROSSFADE_FAST ||
        (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
      (*(MUSICPLAYBACK *)&Music).transition = frame_time + frame_time + (*(MUSICPLAYBACK *)&Music).transition;
    } else {
      (*(MUSICPLAYBACK *)&Music).transition = frame_time * 0.2f + (*(MUSICPLAYBACK *)&Music).transition;
    }
    if ((*(MUSICPLAYBACK *)&Music).transition >= 1.0f) {
      (*(MUSICPLAYBACK *)&Music).transition = 1.0f;
      if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_SWAP_FADE ||
          (*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_SWAP_FADE_FAST) {
        NuSound3PauseStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
      } else {
        NuSound3StopStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
      }
      (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_PLAYING;
      (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
    }
    if ((*(MUSICPLAYBACK *)&Music).current_track != -1) {
      NuSound3SetStreamVolume(
          (*(MUSICPLAYBACK *)&Music).primary_stream,
          (i32)((f32)SfxFileTable[(*(MUSICPLAYBACK *)&Music).current_track].index *
                (*(MUSICPLAYBACK *)&Music).transition * MusicVolume));
    }
    if ((*(MUSICPLAYBACK *)&Music).queued_track != -1) {
      NuSound3SetStreamVolume(
          1 - (*(MUSICPLAYBACK *)&Music).primary_stream,
          (i32)((f32)SfxFileTable[(*(MUSICPLAYBACK *)&Music).queued_track].index *
                (1.0f - (*(MUSICPLAYBACK *)&Music).transition) * MusicVolume));
    }
    break;
  case MUSIC_PLAYBACK_DUAL_STREAM:
  case MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP:
  case MUSIC_PLAYBACK_DUAL_STREAM_PENDING:
    if (((*(MUSICPLAYBACK *)&Music).track_data != NULL &&
         (((INSTNUGCUTSCENE *)(*(MUSICPLAYBACK *)&Music).track_data)->flags_88 &
          NUGCUTSCENE_INST_PLAYING) != 0) ||
        NuSoundGetStereoStreamStatus(1 - (*(MUSICPLAYBACK *)&Music).primary_stream) == 2) {
      (*(MUSICPLAYBACK *)&Music).resume_frames = 0;
    } else {
      if ((*(MUSICPLAYBACK *)&Music).resume_frames < 0x40) {
        (*(MUSICPLAYBACK *)&Music).resume_frames++;
      }
      if ((*(MUSICPLAYBACK *)&Music).resume_frames > 8 && (*(MUSICPLAYBACK *)&Music).current_track != -1 &&
          (*(MUSICPLAYBACK *)&Music).state != MUSIC_PLAYBACK_DUAL_STREAM_PENDING &&
          NuSoundGetStereoStreamStatus((*(MUSICPLAYBACK *)&Music).primary_stream) != 2 &&
          (*(MUSICPLAYBACK *)&Music).pause_requested == 0) {
        if ((*(MUSICPLAYBACK *)&Music).state == MUSIC_PLAYBACK_DUAL_STREAM_THEN_STOP) {
          (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_STOPPED;
          NuSound3StopStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
          NuSound3StopStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
        } else {
          (*(MUSICPLAYBACK *)&Music).state = MUSIC_PLAYBACK_PLAYING;
          NuSound3StopStereoStream(1 - (*(MUSICPLAYBACK *)&Music).primary_stream);
          NuSound3ResumeStereoStream((*(MUSICPLAYBACK *)&Music).primary_stream);
        }
        (*(MUSICPLAYBACK *)&Music).transition = 1.0f;
        NuSound3SetStreamVolume(
            (*(MUSICPLAYBACK *)&Music).primary_stream,
            (i32)((f32)SfxFileTable[(*(MUSICPLAYBACK *)&Music).current_track].index * MusicVolume));
        NuSound3Update();
        (*(MUSICPLAYBACK *)&Music).transition_frames = 0;
        (*(MUSICPLAYBACK *)&Music).requested_track = -1;
      }
    }
    if (NuSoundGetStereoStreamStatus((*(MUSICPLAYBACK *)&Music).secondary_stream) != 2) {
      if ((*(MUSICPLAYBACK *)&Music).transition_frames < 0x80) {
        (*(MUSICPLAYBACK *)&Music).transition_frames++;
      }
      if ((*(MUSICPLAYBACK *)&Music).transition_frames > 0x40 && (*(MUSICPLAYBACK *)&Music).pause_requested != 0) {
        MusicPreSeek((*(MUSICPLAYBACK *)&Music).requested_track);
      }
    }
    break;
  case MUSIC_PLAYBACK_PLAYING:
    if (NuSoundGetStereoStreamStatus((*(MUSICPLAYBACK *)&Music).secondary_stream) != 2) {
      if ((*(MUSICPLAYBACK *)&Music).transition_frames < 0x80) {
        (*(MUSICPLAYBACK *)&Music).transition_frames++;
      }
      if ((*(MUSICPLAYBACK *)&Music).transition_frames > 0x40 && (*(MUSICPLAYBACK *)&Music).pause_requested != 0) {
        MusicPreSeek((*(MUSICPLAYBACK *)&Music).requested_track);
      }
      if ((*(MUSICPLAYBACK *)&Music).transition_frames > 0x18 && (*(MUSICPLAYBACK *)&Music).restore_requested != 0) {
        RestoreGameMusic();
        (*(MUSICPLAYBACK *)&Music).restore_requested = 0;
      }
    }
    break;
  }
}

// FUNCTION: LEGOBATMAN 0x0055ba10
i32 Unk_0055ba10(void) { return (*(MUSICPLAYBACK *)&Music).state; }

// FUNCTION: LEGOBATMAN 0x0055ba20
i32 Unk_0055ba20(void) { return 0; }


// FUNCTION: LEGOBATMAN 0x0055ba30
static __declspec(noinline) void Unk_0055ba30(void *p) { Sleep((DWORD)p); }

// Keeps Unk_0055ba30 alive and static until its caller is in this file.
void Unk_InlineUser_0055ba30(void *p) { Unk_0055ba30(p); }

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ba40
i32 SolveQuadratic(f32 a, f32 b, f32 c, f32 *first, f32 *second) {
  f64 four_ac;
  f64 b_squared;
  f32 root;
  if (a == 0.0f) {
    if (b == 0.0f) {
      return 0;
    }
    *first = *second = -c / b;
    return 1;
  }
  four_ac = 4.0 * a * c;
  b_squared = (f64)b * b;
  if (four_ac > b_squared) {
    return 0;
  }
  if (four_ac == b_squared) {
    *first = *second = -b / (a * 2.0f);
    return 1;
  }
  root = NuFsqrt(b_squared - four_ac);
  *first = (-b - root) / (a * 2.0f);
  *second = (root - b) / (a * 2.0f);
  return 1;
}

#include <stdlib.h>

#include "../nu2api/numusic/debris_types.h"

static volatile i32 g_unk00a28c74;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

// write it here

struct debris_info_s;
extern debris_info_s *effecttypes;

struct Unk0055bb80Entry {
  char pad0[0x185];
  char flag;
  char pad1[0x330 - 0x186];
};
struct debris_key_s;
extern debris_key_s *debkeydata;

// FUNCTION: LEGOBATMAN 0x0055bb40
void FUN_0055bb40() {
  while (g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bb70
void Unk_0055bb70(void) { g_unk00a28c74 = 0; }

// FUNCTION: LEGOBATMAN 0x0055bb80
void FUN_0055bb80(i32 index) {
  if (((Unk0055bb80Entry *)debkeydata)[index].flag != 0) {
    do {
      Sleep(1);
    } while (((Unk0055bb80Entry *)debkeydata)[index].flag != 0);
  }
  ((Unk0055bb80Entry *)debkeydata)[index].flag = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bbc0
void FUN_0055bbc0(i32 index) {
  ((Unk0055bb80Entry *)debkeydata)[index].flag = 0;
}

// FUNCTION: LEGOBATMAN 0x0055bbe0
void DebrisInfoLock(i32 index) {
  if (effecttypes[index].disabled != 0) {
    do {
      Sleep(1);
    } while (effecttypes[index].disabled != 0);
  }
  effecttypes[index].disabled = 1;
}

// FUNCTION: LEGOBATMAN 0x0055bc20
void FUN_0055bc20(i32 index) { effecttypes[index].disabled = 0; }

// FUNCTION: LEGOBATMAN 0x0055cc10
void FUN_0055cc10(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)2.0f;
  particle->momentum.z = particle->position.z * (f64)2.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc30
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)5.4f;
  particle->momentum.y = particle->position.y * (f64)5.4f;
  particle->momentum.z = particle->position.z * (f64)5.4f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055cc60
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle) {
  particle->momentum.x = -particle->position.x;
  particle->momentum.z = -particle->position.z;
}

// FUNCTION: LEGOBATMAN 0x0055cc80
void FUN_0055cc80(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)4.0f;
  particle->momentum.z = particle->position.z * (f64)4.0f;
}

// FUNCTION: LEGOBATMAN 0x0055cca0
void FUN_0055cca0(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle) {
  particle->momentum.x = particle->position.x * (f64)16.0f;
  particle->momentum.z = particle->position.z * (f64)16.0f;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ccc0
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect,
                                DEBRISPARTICLE *particle) {
  particle->momentum.x += particle->position.x * -(f64)0.6f;
  particle->momentum.z += particle->position.z * -(f64)0.6f;
  particle->position.y -= NuFsqrt(particle->position.x * particle->position.x +
                                  particle->position.z * particle->position.z) *
                          (f64)0.4f;
  particle->inverse_lifetime =
      64.0 / ((f32)rand() * effect->particle_lifetime / 1503238528.0 +
              effect->particle_lifetime);
}

#include "../nu2api/numath/numtx.h"

u32 debris_trash_size;

extern i32 EDPP_MAX_DMADEBTYPES;

extern i32 debrischunksglass;

extern i32 debrischunks;

extern u32 debris_trash_space;

// FUNCTION: LEGOBATMAN 0x0055cd50
extern "C" NUMTL *CreateCopyMat(NUMTL *source, i32 enable_uv_mode,
                                i32 alpha_mode, i32 depth_mode,
                                i32 filter_mode) {
  NUMTL *material;
  NUMTL *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = NuMtlCreate3D(1);
  material->diffuse_r = 1.0f;
  material->diffuse_g = 1.0f;
  material->diffuse_b = 1.0f;
  material->opacity = 0.999f;
  material->attribs.word =
      (material->attribs.word & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->attribs.word2 |= 4;
  }
  material->attribs.word = (material->attribs.word & 0xfffff5ff) | 0x500;
  material->tex_id = original->tex_id;
  material->sort_priority = original->sort_priority;
  material->attribs.word2 = (material->attribs.word2 & 0xfffffffd) | 1;
  NuMtlUpdate(material);
  return material;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ce00
void DebrisReserveTrashableSpace(VARIPTR *buffer, VARIPTR end, i32 chunk_count,
                                 i32 glass_chunk_count) {
  if (debris_trash_space == 0) {
    u32 start = (buffer->addr + 0x7f) & ~0x7f;
    buffer->addr = start;
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
    debris_trash_space = start;
    buffer->addr += EDPP_MAX_DMADEBTYPES * 0xa4c + chunk_count * 0x430 +
                    glass_chunk_count * 0x1b0;
    debris_trash_size = buffer->addr - start;
  }
}

struct debris_particle_chunk_s;
struct debris_particle_chunk_s **freedebchunks;
struct debris_particle_chunk_s **freedebchunksglass;
DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
i32 freedebchkptr;
i32 freedebchkptrg;
extern struct debris_part_header_s **DmaDebTypes;

// FUNCTION: LEGOBATMAN 0x0055d0c0
static NUMTL *FUN_0055d0c0(char *path, VARIPTR *buffer, VARIPTR buffer_end,
                           i32 disable_depth_write, i32 alpha_mode,
                           i32 sort_priority, i32 depth_mode) {
  i32 texture_id = NuTexRead(path, buffer, buffer_end);
  NUMTL *material;
  buffer->addr = (buffer->addr + 15) & ~15;
  material = NuMtlCreate3D(1);
  material->diffuse_r = 1.0f;
  material->diffuse_g = 1.0f;
  material->diffuse_b = 1.0f;
  material->opacity = 0.999f;
  material->attribs.word = (material->attribs.word & 0xfffe2ff0) |
                           (((u32)depth_mode & 3) << 14) |
                           ((u32)alpha_mode & 15) | 0x22000;
  if (disable_depth_write != 0) {
    material->attribs.word2 |= 4;
  }
  material->tex_id = (i16)texture_id;
  material->sort_priority = (i16)sort_priority;
  NuMtlUpdate(material);
  return material;
}

// Keeps FUN_0055d0c0 alive and static until its caller is in this file.
NUMTL *Unk_InlineUser_0055d0c0(char *path, VARIPTR *buffer, VARIPTR buffer_end,
                               i32 a, i32 b, i32 c, i32 d) {
  return FUN_0055d0c0(path, buffer, buffer_end, a, b, c, d);
}

// FUNCTION: LEGOBATMAN 0x0055d150
extern "C" void AddChunkToRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                      DEBRIS_RENDER_CHUNK **stack) {
  DEBRIS_RENDER_CHUNK *current;
  DEBRIS_RENDER_CHUNK *next;
  chunk->next = NULL;
  chunk->previous = NULL;
  if (*stack == NULL) {
    *stack = chunk;
    return;
  }
  current = *stack;
  next = current->next;
  if (chunk->render_priority > current->render_priority) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  if (chunk->render_priority == current->render_priority &&
      (u32)chunk->effect <= (u32)current->effect) {
    chunk->next = current;
    current->previous = chunk;
    *stack = chunk;
    return;
  }
  while (next != NULL && (chunk->render_priority < next->render_priority ||
                          (chunk->render_priority == next->render_priority &&
                           (u32)chunk->effect > (u32)next->effect))) {
    current = next;
    next = next->next;
  }
  current->next = chunk;
  chunk->previous = current;
  if (next != NULL) {
    chunk->next = next;
    next->previous = chunk;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d1d0
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack) {
  if (*stack == chunk) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    *stack = next;
    if (next != NULL) {
      next->previous = NULL;
    }
  } else if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
extern i32 debrisseed;

// FUNCTION: LEGOBATMAN 0x0055bc40
// from saga-pc gameapi/gameliball.cpp
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  DEBRISPARTICLE *particle =
      effect->particle_type == 7
          ? &key->particle_chunks[key->particle_cursor / 12]
                 ->particles[key->particle_cursor % 12]
          : &key->particle_chunks[key->particle_cursor / 32]
                 ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC random_position;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);

  random_position.x = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.x -
                      effect->emitter_random_extent.x;
  random_position.y = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.y -
                      effect->emitter_random_extent.y;
  random_position.z = NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                          effect->emitter_random_extent.z -
                      effect->emitter_random_extent.z;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->position.x = random_position.x + displacement.x;
  particle->position.y = random_position.y + displacement.y;
  particle->position.z = random_position.z + displacement.z;

  random_position.x =
      NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->momentum_random_x -
      effect->momentum_random_x;
  random_position.y =
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->momentum_base;
  random_position.z =
      NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_y -
      effect->rotor_speed_y;
  FUN_006928c0(&random_position, &random_position, &key->emitter_orientation);
  particle->momentum.x = random_position.x;
  particle->momentum.y = random_position.y;
  particle->momentum.z = random_position.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;

  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *trail_particle =
        effect->particle_type == 7
            ? &key->particle_chunks[key->particle_cursor / 12]
                   ->particles[key->particle_cursor % 12]
            : &key->particle_chunks[key->particle_cursor / 32]
                   ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *trail_particle = *particle;
    trail_particle->start_time +=
        static_cast<f32>(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055bf20
DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                  float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  i32 angle_y = static_cast<i32>(
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->emitter_random_extent.y);
  i32 angle_z = static_cast<i32>(
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_y -
       effect->rotor_speed_y) +
      effect->emitter_random_extent.z);
  NUVEC vector;
  vector.y = effect->scale_in_time != 0.0f &&
                     effect->scale_in_time > globaltime - key->last_update_time
                 ? (globaltime - key->last_update_time) /
                       effect->scale_in_time * effect->emitter_random_extent.x
                 : effect->emitter_random_extent.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c210
DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect,
                                       float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  i32 angle_y = static_cast<i32>(displacement.y +
                                 static_cast<f32>(key->emitter_rotation_x));
  i32 angle_z = static_cast<i32>(displacement.z +
                                 static_cast<f32>(key->emitter_rotation_y));
  NUVEC vector;
  vector.y = displacement.x;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  if (effect->rotor_speed_x == 0.0f) {
    key->emitter_rotation_x = 0;
  } else {
    key->emitter_rotation_x +=
        static_cast<i16>(static_cast<i32>(effect->rotor_speed_x));
  }
  if (effect->rotor_speed_y == 0.0f) {
    key->emitter_rotation_y = 0;
  } else {
    key->emitter_rotation_y +=
        static_cast<i16>(static_cast<i32>(effect->rotor_speed_y));
  }
  return particle;
}

#include "../nu2api/numath/nuinline_unk.h"

// FUNCTION: LEGOBATMAN 0x0055c540
DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                          float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC displacement;
  NuVecScale(&displacement, &effect->emitter_velocity,
             time - key->emission_time);
  NuVecAdd(&displacement, &displacement, &effect->emitter_random_extent);
  i32 random_angle = static_cast<i32>(
      NuRandFloatSeeded((u32 *)&debrisseed) * 65536.0 - 32768.0);
  f32 lower_sine =
      NuSinApprox(static_cast<i32>(displacement.z - effect->rotor_speed_y));
  f32 upper_sine =
      NuSinApprox(static_cast<i32>(effect->rotor_speed_y + displacement.z));
  f32 sine = NuRandFloatSeeded((u32 *)&debrisseed) * (upper_sine - lower_sine) +
             lower_sine;
  i32 angle_z = static_cast<i16>(NuASin(sine));
  i32 angle_y = static_cast<i32>(displacement.y) +
                static_cast<i32>(static_cast<f32>(random_angle) *
                                 effect->rotor_speed_x * 0.000030517578125);
  NUVEC vector;
  vector.x = displacement.x;
  vector.z = 0.0f;
  vector.y = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.y = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055c890
DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect,
                                      float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  DEBRISPARTICLE *particle = &key->particle_chunks[key->particle_cursor / 32]
                                  ->particles[key->particle_cursor % 32];
  key->particle_cursor++;
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;
  NUVEC vector;
  i32 angle_y = static_cast<i32>(
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_x -
       effect->rotor_speed_x) +
      effect->emitter_random_extent.y);
  i32 angle_z = static_cast<i32>(
      (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f * effect->rotor_speed_y -
       effect->rotor_speed_y) +
      effect->emitter_random_extent.z);
  if (effect->scale_in_time != 0.0f &&
      effect->scale_in_time > globaltime - key->last_update_time) {
    vector.y = (globaltime - key->last_update_time) / effect->scale_in_time *
               effect->emitter_random_extent.x;
  } else {
    vector.y = effect->emitter_random_extent.x;
  }
  i32 segment_angle = 0x10000 / effect->radial_segments;
  f32 fraction =
      static_cast<f32>((angle_y + 0x10000) % segment_angle) / segment_angle;
  i32 phase = static_cast<i32>(fraction * 32768.0);
  fraction = 1.0f - NuSinApprox(phase);
  fraction = (1.0f - effect->radial_floor) * fraction + effect->radial_floor;
  vector.y = fraction * vector.y;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.y = (NuRandFloatSeeded((u32 *)&debrisseed) * 2.0f *
                  effect->momentum_random_x -
              effect->momentum_random_x) +
             effect->momentum_base;
  vector.z = 0.0f;
  vector.x = 0.0f;
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  for (i32 trail = 0; trail < effect->trail_count; ++trail) {
    if (key->particle_cursor >= key->particle_count) {
      key->particle_cursor = 0;
    }
    DEBRISPARTICLE *copy = &key->particle_chunks[key->particle_cursor / 32]
                                ->particles[key->particle_cursor % 32];
    key->particle_cursor++;
    *copy = *particle;
    copy->start_time += static_cast<f32>(trail + 1) * effect->trail_time;
  }
  if (effect->native_data == NULL) {
    FUN_006eea60(effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0055cbf0
DEBRISPARTICLE *FUN_0055cbf0(DEBRISKEY *key, DEBRIS_INFO *effect, f32 time) {
  return GenDebIndex(key, effect, time);
}

i32 debris_sort_this_stack;

struct debris_render_chunk_s *ParticleChunkRenderStack[5];

i32 debris_update_this_stack;

extern i32 debris_update_delay;

// FUNCTION: LEGOBATMAN 0x0055d220
void RemoveParticleChunkFromRenderStack(struct debris_render_chunk_s *chunk) {
  struct debris_render_chunk_s **p;
  for (p = ParticleChunkRenderStack;
       (i32)p < (i32)(ParticleChunkRenderStack + 5); p++) {
    if (*p == chunk) {
      *p = chunk->next;
      if (*p != NULL) {
        (*p)->previous = NULL;
      }
      chunk->previous = NULL;
      chunk->next = NULL;
    }
  }
  if (chunk->previous != NULL) {
    chunk->previous->next = chunk->next;
    if (chunk->next != NULL) {
      chunk->next->previous = chunk->previous;
    }
  }
  chunk->previous = NULL;
  chunk->next = NULL;
}

extern i32 g_unk0095df3c;

// FUNCTION: LEGOBATMAN 0x0055d280
void SortDebrisRenderStack(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--g_unk0095df3c > 0) {
    return;
  }
  g_unk0095df3c = 6;
  stack_index = debris_sort_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_sort_this_stack = stack_index;
  }
  chunk = ParticleChunkRenderStack[stack_index];
  while (chunk != NULL) {
    DEBRIS_RENDER_CHUNK *next = chunk->next;
    if (next == NULL) {
      return;
    }
    if (chunk->render_priority < next->render_priority ||
        (chunk->render_priority == next->render_priority &&
         (u32)chunk->effect > (u32)next->effect)) {
      break;
    }
    chunk = chunk->next;
  }
  if (chunk != NULL) {
    chunk = chunk->next;
    if (chunk != NULL) {
      RemoveChunkFromRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
      AddChunkToRenderStack(chunk, &ParticleChunkRenderStack[stack_index]);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d330
void UpdateDebrisRenderStackPriority(void) {
  i32 stack_index;
  i32 start;
  DEBRIS_RENDER_CHUNK *chunk;
  if (--debris_update_delay > 0) {
    return;
  }
  debris_update_delay = 6;
  stack_index = debris_update_this_stack;
  start = stack_index;
  if (ParticleChunkRenderStack[stack_index] == NULL) {
    do {
      if (++stack_index >= 5) {
        stack_index = 0;
      }
      if (stack_index == start) {
        break;
      }
    } while (ParticleChunkRenderStack[stack_index] == NULL);
    debris_update_this_stack = stack_index;
    if (ParticleChunkRenderStack[stack_index] == NULL) {
      return;
    }
  }
  for (chunk = ParticleChunkRenderStack[debris_sort_this_stack]; chunk != NULL;
       chunk = chunk->next) {
    DEBRISKEY *key = chunk->key;
    if (key != NULL) {
      if (key->timed_flags != 0) {
        f32 priority = key->render_priority + key->cutoff_distance * 25.0;
        if (priority > 65535.0) {
          priority = 65535.0f;
        }
        chunk->render_priority = (u16)(i32)priority;
      } else {
        chunk->render_priority = key->render_priority;
      }
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d440
i32 DebAlloc(void) {
  i32 i;
  i32 slot;
  if (freedebkeyptr >= maxdebkeys) {
    return -1;
  }

  slot = freedebkeys[freedebkeyptr++];
  for (i = 0; i < 32; ++i) {
    debkeydata[slot].particle_chunks[i] = NULL;
  }
  debkeydata[slot].allocated_chunk_count = 0;
  debkeydata[slot].particle_cursor = 0;
  debkeydata[slot].particle_count = 0;
  debkeydata[slot].previous_allocated_chunk_count = 0;
  debkeydata[slot].previous_particle_count = 0;
  debkeydata[slot].controlled_chunk_count = 0;
  debkeydata[slot].portal_room = -1;
  debkeydata[slot].gscene = NULL;
  debkeydata[slot].status = 1;
  debkeydata[slot].visible = 1;
  debkeydata[slot].draw_enabled = 1;
  debkeydata[slot].user_data = NULL;
  debkeydata[slot].allocation_index = slot;
  debkeydata[slot].custom_facing = 0;
  return slot;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d560
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5a0
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack) {
  DEBRIS_CHUNK_CONTROL **link = stack;
  while (*link != NULL) {
    if (*link == control) {
      *link = control->next;
      break;
    }
    link = &(*link)->next;
  }
  control->next = NULL;
}

// TCS layout, from saga-pc nu2api/nustencilshadows_PC.h
typedef struct debris_particle_chunk_s DEBRIS_PARTICLE_CHUNK;

i32 freechunkcontrolsptr;

DEBRIS_CHUNK_CONTROL **freechunkcontrols;

DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d5e0
void RemoveAnyChunkControls(DEBRIS_PARTICLE_CHUNK *chunk) {
  i32 i;
  for (i = 0; i < 2; ++i) {
    DEBRIS_CHUNK_CONTROL *control = debris_chunk_control_stack[i];
    while (control != NULL) {
      DEBRIS_CHUNK_CONTROL *next = control->next;
      if (control->particle_chunk == chunk) {
        RemoveChunkControlFromStack(control, &debris_chunk_control_stack[i]);
        freechunkcontrols[--freechunkcontrolsptr] = control;
        control->particle_chunk = NULL;
      }
      control = next;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d650
extern "C" void DebrisStatusAlwaysOff(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d670
extern "C" void DebrisStatusAlwaysOn(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 2;
  }
}

void DebFreeChunksInstantly(i32 *);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d690
void DebrisStatusNormal(i32 *handle) {
  if (*handle != -1) {
    debkeydata[*handle].status = 1;
  }
}

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6b0
void DebrisTypeStatusAlwaysOff(i32 type) {
  if (type != -1) {
    debtab[type]->status = 0;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6d0
void DebrisTypeStatusAlwaysOn(i32 type) {
  if (type != -1) {
    debtab[type]->status = 2;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d6f0
void DebrisTypeStatusNormal(i32 index) {
  if (index != -1) {
    debtab[index]->status = 1;
  }
}

i32 freeDmaDebType;

extern i32 debinf_count;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055d710
void DebrisTypesReleaseDmaData(void) {
  i32 i;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      DmaDebTypes[--freeDmaDebType] = debtab[i]->native_data;
      debtab[i]->native_data = NULL;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0055d780
void DebFreeChunksInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (debkeydata[*handle].effect_index == 0) {
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count == 0) {
    return;
  }
  FUN_0055bb40();
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        debkeydata[*handle].particle_chunks[i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 9;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 2;
    }
    freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
      panel_time = 0;
    }
    control = freechunkcontrols[freechunkcontrolsptr];
    AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].particle_chunk ==
        debkeydata[*handle].particle_chunks[0]) {
      if (debkeydata[*handle].visible != 0) {
        RemoveChunkFromRenderStack(
            &ParticleChunkToRender[i],
            &ParticleChunkRenderStack[effect->time_group]);
      }
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].particle_count = 0;
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].previous_particle_count = 0;
  debkeydata[*handle].previous_allocated_chunk_count = 0;
  debkeydata[*handle].controlled_chunk_count = 0;
  debkeydata[*handle].particle_cursor = 0;
}

// FUNCTION: LEGOBATMAN 0x0055dab0
extern "C" void DebFreeOrphansInstantly(DEBRIS_INFO *effect) {
  i32 i;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  FUN_0055bb40();
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (ParticleChunkToRender[i].key == NULL &&
        ParticleChunkToRender[i].effect == effect) {
      RemoveAnyChunkControls(ParticleChunkToRender[i].particle_chunk);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          ParticleChunkToRender[i].particle_chunk;
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 9;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 2;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = panelglobaltime;
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time = globaltime;
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
      RemoveChunkFromRenderStack(&ParticleChunkToRender[i],
                                 &ParticleChunkRenderStack[effect->time_group]);
      ParticleChunkToRender[i].particle_chunk = NULL;
      ParticleChunkToRender[i].effect = NULL;
    }
  }
  g_unk00a28c74 = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dc80
void DebFreeAllChunksInstantly(void) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    i32 handle;
    if (debkeydata[i].effect_index == 0) {
      continue;
    }
    handle = i;
    DebFreeChunksInstantly(&handle);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dcd0
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].position.x = x;
    debkeydata[handle].position.y = y;
    debkeydata[handle].position.z = z;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd30
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].emitter_momentum.x = x;
    debkeydata[handle].emitter_momentum.y = y;
    debkeydata[handle].emitter_momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dd80
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z) {
  if (handle != -1) {
    debkeydata[handle].momentum.x = x;
    debkeydata[handle].momentum.y = y;
    debkeydata[handle].momentum.z = z;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055ddd0
void DebrisPosOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].position.x = source->m30;
    debkeydata[handle].position.y = source->m31;
    debkeydata[handle].position.z = source->m32;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055de60
void DebrisOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].effect_orientation = *source;
    debkeydata[handle].effect_orientation.m30 = 0.0f;
    debkeydata[handle].effect_orientation.m31 = 0.0f;
    debkeydata[handle].effect_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dec0
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source) {
  if (handle != -1) {
    debkeydata[handle].emitter_orientation = *source;
    debkeydata[handle].emitter_orientation.m30 = 0.0f;
    debkeydata[handle].emitter_orientation.m31 = 0.0f;
    debkeydata[handle].emitter_orientation.m32 = 0.0f;
    debkeydata[handle].orientation_dirty = 0.0f;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df30
void DebrisReflectionOrientation(i32 handle, i16 x, i16 y, f32 plane,
                                 f32 scale) {
  if (handle != -1) {
    debkeydata[handle].reflection_x = x;
    debkeydata[handle].reflection_y = y;
    debkeydata[handle].collision_plane = plane;
    debkeydata[handle].reflection_scale = scale;
  }
}

#define DEBRIS_GENERATOR_RADIAL_ROTOR 7 /* GenDebIndexRadialRotor */

#define DEBRIS_DRAW_PANEL 4 /* timed by panelglobaltime */

extern i32 debrisseed;

extern struct debris_info_s **debtab;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055df90
i32 DebrisGetParticleCount(i32 handle) {
  if (handle == -1) {
    return 0;
  }
  return debkeydata[handle].allocated_chunk_count;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055dfc0
void DebrisStartOffsetEx(DEBRISKEY *key, f32 offset) {
  i32 frame_count = (i32)(60.0 * offset);
  DEBRIS_INFO *effect;
  f32 now;
  f32 start;
  f32 interval;
  if (key == NULL) {
    return;
  }
  effect = debtab[key->effect_index];
  now = effect->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime : globaltime;

  if (effect->emission_period_random == 0.0f &&
      effect->emission_pause_random == 0.0f) {
    interval = effect->emission_period + effect->emission_pause;
    start = (f32)((i32)(now / interval)) * interval;
    if (effect->generator_type == DEBRIS_GENERATOR_RADIAL_ROTOR &&
        effect->emission_pause == 0.0f) {
      key->emitter_rotation_x =
          (i16)((i32)(effect->rotor_speed_x * (f32)frame_count));
      key->emitter_rotation_y =
          (i16)((i32)(effect->rotor_speed_y * (f32)frame_count));
      key->emission_time = start + interval;
    } else {
      key->emission_time = start + offset + interval;
    }
    while (now < key->emission_time) {
      key->emission_time -= interval;
    }
  } else {
    key->emission_time = now;
  }
  key->emission_end_time =
      NuRandFloatSeeded((u32 *)&debrisseed) * effect->emission_period_random +
      (effect->emission_period + key->emission_time);
  key->previous_emission_time = -10.0f;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e130
void DebrisStartOffset(i32 handle, f32 offset) {
  DebrisStartOffsetEx(debkeydata + handle, offset);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e160
void DebrisSetTrigger(i32 handle, i32 first, i32 second, f32 third) {
  if (handle != -1) {
    debkeydata[handle].trigger_first = first;
    debkeydata[handle].trigger_second = second;
    debkeydata[handle].switch_variable = third;
  }
}

extern struct debris_key_s *debris_keystack;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1b0
void DebrisSetGroupID(i32 handle, i16 group) {
  if (handle != -1) {
    debkeydata[handle].render_group = group;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e1e0
void DebrisSetPriority(i32 handle, i16 priority, u8 automatic) {
  if (handle != -1) {
    debkeydata[handle].timed_flags = automatic;
    if (automatic == 0) {
      debkeydata[handle].render_priority = priority;
    }
  }
}

#define DEBRIS_PARTICLE_GLASS 7

#define DEBRIS_PARTICLE_SUBTRACTIVE 3

#define DEBRIS_PARTICLE_MODULATIVE 2

#define DEBRIS_PARTICLE_ADDITIVE 0

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e220
u16 DebrisQueryPriority(i32 effect_index) {
  if (effect_index >= 0 && effect_index < debinf_count &&
      debtab[effect_index] != NULL) {
    switch (debtab[effect_index]->particle_type) {
    case DEBRIS_PARTICLE_ADDITIVE:
      return 20000;
    case DEBRIS_PARTICLE_MODULATIVE:
      return 40000;
    case DEBRIS_PARTICLE_SUBTRACTIVE:
      return 30000;
    case DEBRIS_PARTICLE_GLASS:
      return 10000;
    }
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e290
void DebrisSetDrawFlag(i32 handle, i8 draw_flag) {
  if (handle != -1) {
    debkeydata[handle].draw_enabled = draw_flag;
  }
}

struct NUGSCN_s;
// FUNCTION: LEGOBATMAN 0x0055e2c0
void DebrisSetRoomID(i32 handle, NUGSCN_s *scene) {
  if (scene != NULL) {
    debkeydata[handle].portal_room =
        NuPortalWhichRoom(scene, &debkeydata[handle].position);
    debkeydata[handle].gscene =
        debkeydata[handle].portal_room != -1 ? scene : NULL;
  } else {
    debkeydata[handle].portal_room = -1;
    debkeydata[handle].gscene = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e350
void DebrisSetDetailLevels(i32 handle, i32 detail_levels) {
  debkeydata[handle].orientation_flags = (u8)detail_levels;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e370
void AddDebrisEffectToStack(DEBRISKEY *key) {
  if (debris_keystack != NULL) {
    debris_keystack->next = key;
  }
  key->previous = debris_keystack;
  debris_keystack = key;
}

// FUNCTION: LEGOBATMAN 0x0055e3a0
void RemoveDebrisEffectFromStack(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

extern f32 debris_render_panel_time;

void DebrisTimeSlip(i32);

extern f32 debris_render_global_time;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e410
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite) {
  if (time >= key->sphere_next_time) {
    if (key->sphere_skip_count > 0) {
      --key->sphere_skip_count;
      return;
    }
    key->process_spheres[key->sphere_index].time = time;
    key->process_spheres[key->sphere_index].position.x =
        key->position.x + particle->position.x;
    key->process_spheres[key->sphere_index].position.y =
        key->position.y + particle->position.y;
    key->process_spheres[key->sphere_index].position.z =
        key->position.z + particle->position.z;
    key->process_spheres[key->sphere_index].momentum = particle->momentum;
    if (++key->sphere_index >= effect->process_spheres) {
      key->sphere_index = 0;
    }
    if (finite != 0) {
      key->sphere_skip_count = key->sphere_index;
    }
    key->sphere_next_time =
        time + effect->particle_lifetime / (f32)effect->process_spheres;
  }
}

#include "../nu2api/numath/numtx_inline_unk.h"
static __inline f32 DebrisFabs(f32 value) {
  u32 bits = *(u32 *)&value & 0x7fffffff;
  return *(f32 *)&bits;
}
#define DebrisMtxCopyPrivate(d, s) NuMtxCopyInline((f32 *)(d), (f32 *)(s))
#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

extern i32 debris_render_group;

// FUNCTION: LEGOBATMAN 0x0055e560
void SetUnk00a28cd0(i32 v) { debris_render_group = v; }

// FUNCTION: LEGOBATMAN 0x0055e570
// from saga-pc gameapi/gameliball.cpp
extern "C" void DebrisDrawCalculateClipBoxes(DEBRIS_INFO *effect,
                                             DEBRISKEY *key) {
  NUMTX matrix;
  f32 padding;
  f32 radius;
  NUVEC extent;
  NUVEC minimum;
  DebrisMtxCopyPrivate(&matrix, &key->effect_orientation);
  NuMtxTranslate(&matrix, &key->position);
  extent.x = (DebrisFabs(effect->emitter_velocity.x) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->momentum_random_x * effect->particle_lifetime) +
             effect->emitter_random_extent.x;
  extent.y = (DebrisFabs(effect->emitter_velocity.y) *
                  (effect->emission_period_random + effect->emission_period) +
              (DebrisFabs(effect->momentum_base) + effect->rotor_speed_x) *
                  effect->particle_lifetime) +
             effect->emitter_random_extent.y;
  extent.z = (DebrisFabs(effect->emitter_velocity.z) *
                  (effect->emission_period_random + effect->emission_period) +
              effect->rotor_speed_y * effect->particle_lifetime) +
             effect->emitter_random_extent.z;
  NuVecMtxRotate(&extent, &extent, &key->emitter_orientation);
  if (extent.x < 0.0f) {
    extent.x = -extent.x;
  }
  if (extent.y < 0.0f) {
    extent.y = -extent.y;
  }
  if (extent.z < 0.0f) {
    extent.z = -extent.z;
  }
  padding = 0.0001f * effect->max_size;
  /* Rounds after each padding pass. */
  extent.x += padding;
  extent.y += padding;
  extent.z += padding;
  extent.x = (f32)(extent.x + (f64)0.2f);
  extent.y = (f32)(extent.y + (f64)0.2f);
  extent.z = (f32)(extent.z + (f64)0.2f);
  minimum.x = -extent.x;
  minimum.y = -extent.y;
  minimum.z = -extent.z;
  if (effect->gravity > 0.0f) {
    extent.y += (effect->gravity * effect->particle_lifetime) *
                effect->particle_lifetime;
  } else if (effect->gravity < 0.0f) {
    minimum.y += (effect->gravity * effect->particle_lifetime) *
                 effect->particle_lifetime;
  }
  radius = MAX(MAX(extent.x, extent.z), MAX(extent.y, -minimum.y));
  key->clip_radius = radius;
  key->clip_min = minimum;
  key->clip_max = extent;
  DebrisMtxCopyPrivate(&key->clip_matrix, &matrix);
}

// FUNCTION: LEGOBATMAN 0x0055e830
DEBRISKEY *FUN_0055e830(i32 id) {
  for (DEBRISKEY *key = debris_keystack; key != NULL; key = key->previous) {
    if (key->trigger_second != -1 && key->trigger_second == id) {
      return key;
    }
  }
  return NULL;
}

void LinkDmaParticalSets(DEBRIS_PARTICLE_CHUNK **chunks, i32 count);
i16 *freedebkeys;

extern f32 g_debrisSetterF32;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055e860
extern "C" void DebrisProcessControlChunks(i32 panel_time) {
  const f32 now = panel_time == 1 ? panelglobaltime : globaltime;
  FUN_0055bb40();
  DEBRIS_CHUNK_CONTROL *control = debris_chunk_control_stack[panel_time];
  i32 i;

  while (control != NULL && control->expiry_time <= now) {
    debris_chunk_control_stack[panel_time] = control->next;
    control->next = NULL;

    if (control->active == 5) {
      DEBRIS_INFO *effect = debtab[control->effect_index];
      i32 requeued = 0;
      if (effect != NULL) {
        DEBRISPARTICLE *particle =
            &control->particle_chunk->particles[control->particle_index];
        f32 old_momentum;
        f32 new_momentum;
        f32 old_term;
        f32 new_term;
        f32 first;
        f32 second;
        f32 interval;
        old_term = particle->momentum.y * control->collision_time;
        old_momentum = particle->momentum.y +
                       effect->gravity * control->collision_time * 2.0f;
        new_momentum = -control->restitution * old_momentum;
        particle->momentum.y =
            new_momentum - effect->gravity * control->collision_time * 2.0f;
        new_term = particle->momentum.y * control->collision_time;
        particle->position.y -= new_term - old_term;
        if (SolveQuadratic(effect->gravity, particle->momentum.y,
                           particle->position.y - control->collision_plane,
                           &first, &second) != 0) {
          if (MAX(first, second) < effect->particle_lifetime) {
            interval = MAX(first, second) - control->collision_time;
            control->collision_time = MAX(first, second);
            if (!(interval <= 0.02f)) {
              control->expiry_time += interval;
              AddChunkControlToStack(control,
                                     &debris_chunk_control_stack[panel_time]);
              requeued = 1;
            }
          }
        }
      }
      if (requeued == 0) {
        freechunkcontrols[--freechunkcontrolsptr] = control;
        control->particle_chunk = NULL;
      }
    } else if (control->active == 6) {
      NUVEC normal = {1.0f, 0.0f, 0.0f};
      DEBRISPARTICLE *particle =
          &control->particle_chunk->particles[control->particle_index];
      f32 dot_product;
      f32 old_x;
      f32 old_z;
      f32 new_x;
      f32 new_z;
      NuVecRotateY(&normal, &normal, control->rotation_y);
      dot_product =
          normal.x * particle->momentum.x + normal.z * particle->momentum.z;
      dot_product = -(dot_product * (control->restitution + 1.0));
      old_x = particle->momentum.x * control->collision_time;
      old_z = particle->momentum.z * control->collision_time;
      particle->momentum.x = dot_product * normal.x + particle->momentum.x;
      particle->momentum.z = dot_product * normal.z + particle->momentum.z;
      new_x = particle->momentum.x * control->collision_time;
      new_z = particle->momentum.z * control->collision_time;
      particle->position.x -= new_x - old_x;
      particle->position.z -= new_z - old_z;
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 3) {
      --freedebchkptr;
      freedebchunks[freedebchkptr] = control->particle_chunk;
      for (i = 0; i < 32; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 8) {
      --freedebchkptrg;
      freedebchunksglass[freedebchkptrg] = control->particle_chunk;
      for (i = 0; i < 12; ++i) {
        control->particle_chunk->particles[i].start_time = 10000000000.0f;
        control->particle_chunk->particles[i].inverse_lifetime = 128.0f;
      }
      freechunkcontrols[--freechunkcontrolsptr] = control;
      control->particle_chunk = NULL;
    } else if (control->active == 2) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 3;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 9) {
      LinkDmaParticalSets(&control->particle_chunk, 1);
      control->active = 8;
      control->expiry_time += 0.1f;
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 0 || control->active == 7) {
      for (i = 0; i < debrischunks + debrischunksglass; ++i) {
        if (ParticleChunkToRender[i].particle_chunk ==
            control->particle_chunk) {
          RemoveChunkFromRenderStack(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[ParticleChunkToRender[i]
                                            .effect->time_group]);
          ParticleChunkToRender[i].particle_chunk = NULL;
          ParticleChunkToRender[i].effect = NULL;
          ParticleChunkToRender[i].key = NULL;
          break;
        }
      }
      control->expiry_time += 0.1f;
      if (control->active == 0) {
        control->active = 2;
      } else if (control->active == 7) {
        control->active = 9;
      }
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    } else if (control->active == 1) {
      DEBRIS_INFO *effect = debtab[control->owner->effect_index];
      i32 chunk_index = 0;
      for (i = 0; i < control->owner->allocated_chunk_count; ++i) {
        if (control->owner->particle_chunks[i] == control->particle_chunk) {
          chunk_index = i;
          break;
        }
      }
      for (i = chunk_index; i < control->owner->allocated_chunk_count - 1;
           ++i) {
        control->owner->particle_chunks[i] =
            control->owner->particle_chunks[i + 1];
      }
      control->owner
          ->particle_chunks[control->owner->allocated_chunk_count - 1] = NULL;
      --control->owner->allocated_chunk_count;
      --control->owner->previous_allocated_chunk_count;
      --control->owner->controlled_chunk_count;

      if (control->owner->allocated_chunk_count > 0) {
        if (effect != NULL && effect->particle_type == 7) {
          control->owner->particle_count -= 12;
          control->owner->previous_particle_count -= 12;
          if (control->owner->particle_cursor > (chunk_index + 1) * 12) {
            control->owner->particle_cursor -= 12;
          }
        } else {
          control->owner->particle_count -= 32;
          control->owner->previous_particle_count -= 32;
          if (control->owner->particle_cursor > (chunk_index + 1) * 32) {
            control->owner->particle_cursor -= 32;
          }
        }
      } else {
        control->owner->particle_count = 0;
        control->owner->previous_particle_count = 0;
      }
      if (control->owner->allocated_chunk_count > 0) {
        LinkDmaParticalSets(control->owner->particle_chunks,
                            control->owner->allocated_chunk_count);
      } else if (effect != NULL) {
        for (i = 0; i < 8; ++i) {
          if (effect->particle_keys[i] != -1 &&
              &debkeydata[effect->particle_keys[i]] == control->owner) {
            control->owner->effect_index = 0;
            control->owner->allocation_index = -1;
            --freedebkeyptr;
            freedebkeys[freedebkeyptr] = effect->particle_keys[i];
            effect->particle_keys[i] = -1;
          }
        }
        control->owner->particle_chunks[0] = NULL;
      }

      if (chunk_index == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk ==
              control->particle_chunk) {
            ParticleChunkToRender[i].particle_chunk =
                control->owner->particle_chunks[0];
            if (control->owner->allocated_chunk_count == 0) {
              if (effect != NULL) {
                RemoveChunkFromRenderStack(
                    &ParticleChunkToRender[i],
                    &ParticleChunkRenderStack[effect->time_group]);
              } else {
                RemoveParticleChunkFromRenderStack(&ParticleChunkToRender[i]);
              }
              ParticleChunkToRender[i].effect = NULL;
              ParticleChunkToRender[i].key = NULL;
            }
            break;
          }
        }
      }

      control->expiry_time += 0.1f;
      if (effect != NULL && effect->particle_type == 7) {
        control->active = 9;
      } else {
        control->active = 2;
      }
      AddChunkControlToStack(control, &debris_chunk_control_stack[panel_time]);
    }
    control = debris_chunk_control_stack[panel_time];
  }
  g_unk00a28c74 = 0;
}

// FUNCTION: LEGOBATMAN 0x0055f190
void SetDebrisF32(f32 v) { g_debrisSetterF32 = v; }

struct debris_part_header_s {
  char pad0[0x14];
  f32 last_render_time; // 0x14
};

struct debris_glass_chunk_slip_s {
  char pad0[0x20];
  DEBRISPARTICLE particles[12];
};

union debris_chunk_pointer_slip_u {
  struct debris_particle_chunk_s *normal;
  struct debris_glass_chunk_slip_s *glass;
};

struct debris_key_slip_s {
  char pad0[0x100];
  union debris_chunk_pointer_slip_u particle_chunks[32]; // 0x100
  i16 allocated_chunk_count;                             // 0x180
  i16 effect_index;                                      // 0x182
  char pad184[0x1dc - 0x184];
  f32 previous_emission_time; // 0x1dc
  f32 emission_time;          // 0x1e0
  f32 emission_end_time;      // 0x1e4
  char pad1e8[0x320 - 0x1e8];
  f32 last_update_time; // 0x320
  f32 emission_epoch;   // 0x324
  char pad328[0x330 - 0x328];
};

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f1a0
void DebrisTimeSlip(i32 group) {
#define SLIP_KEYS ((struct debris_key_slip_s *)debkeydata)
  DEBRIS_CHUNK_CONTROL *control;
  i32 i;
  i32 chunk_index;
  i32 particle_index;
  i32 glass;
  if (group == 0) {
    globaltime = debris_render_global_time;
    for (control = debris_chunk_control_stack[0]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  } else if (group == 1) {
    panelglobaltime = debris_render_panel_time;
    for (control = debris_chunk_control_stack[1]; control != NULL;
         control = control->next) {
      control->expiry_time -= 800.0;
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    if ((debtab[SLIP_KEYS[i].effect_index]->time_group == 4 && group == 1) ||
        (debtab[SLIP_KEYS[i].effect_index]->time_group != 4 && group == 0)) {
      if (debtab[SLIP_KEYS[i].effect_index]->particle_type == 7) {
        glass = 1;
      } else {
        glass = 0;
      }
      SLIP_KEYS[i].last_update_time -= 800.0;
      SLIP_KEYS[i].emission_epoch -= 800.0;
      SLIP_KEYS[i].emission_time -= 800.0;
      SLIP_KEYS[i].previous_emission_time -= 800.0;
      SLIP_KEYS[i].emission_end_time -= 800.0;
      for (chunk_index = 0; chunk_index < 32; ++chunk_index) {
        if (SLIP_KEYS[i].particle_chunks[chunk_index].normal != NULL) {
          if (glass) {
            for (particle_index = 0; particle_index < 12; ++particle_index) {
              SLIP_KEYS[i]
                  .particle_chunks[chunk_index]
                  .glass->particles[particle_index]
                  .start_time -= 800.0;
            }
          } else {
            for (particle_index = 0; particle_index < 32; ++particle_index) {
              SLIP_KEYS[i]
                  .particle_chunks[chunk_index]
                  .normal->particles[particle_index]
                  .start_time -= 800.0;
            }
          }
        }
      }
    }
  }
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && ((debtab[i]->time_group == 4 && group == 1) ||
                              (debtab[i]->time_group != 4 && group == 0))) {
      debtab[i]->last_render_time -= 800.0;
      if (debtab[i]->native_data != NULL) {
        debtab[i]->native_data->last_render_time -= 800.0;
      }
    }
  }
#undef SLIP_KEYS
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f570
void DebrisProcessTimeSlip(void) {
  if (debris_render_global_time < globaltime - 1.0) {
    DebrisTimeSlip(0);
  } else if (globaltime > 900.0) {
    debris_render_global_time -= 800.0;
  }
  if (debris_render_panel_time < panelglobaltime - 1.0) {
    DebrisTimeSlip(1);
  } else if (panelglobaltime > 900.0) {
    debris_render_panel_time -= 800.0;
  }
}

extern i32 globalframes;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f610
void DebrisFreeOldestDmaDebTypeTable(void) {
  i32 i;
  i32 oldest = 0;
  f32 oldest_age = 0.0f;
  f32 age;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] != NULL && debtab[i]->native_data != NULL) {
      age = (debtab[i]->time_group == DEBRIS_DRAW_PANEL ? panelglobaltime
                                                        : globaltime) -
            debtab[i]->last_render_time;
      if (age > oldest_age) {
        oldest_age = age;
        oldest = i;
      }
    }
  }
  if (oldest != 0) {
    DmaDebTypes[--freeDmaDebType] = debtab[oldest]->native_data;
    debtab[oldest]->native_data = NULL;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055f850
void DebrisResetGlobalTime(void) {
  globalframes = 0;
  panelglobaltime = 0.0f;
  debris_render_panel_time = 0.0f;
  globaltime = 0.0f;
  debris_render_global_time = 0.0f;
}

#define DEBRIS_GENERATOR_NORMAL 0
#define DEBRIS_GENERATOR_SPHEROID 8
#define DEBRIS_GENERATOR_BOUNCE_Y 9
#define DEBRIS_GENERATOR_BOUNCE_XZ 10
#define DEBRIS_GENERATOR_RADIAL 6
#define DEBRIS_GENERATOR_IMPROVED_RADIAL 11
#define DEBRIS_GENERATOR_STAR_RADIAL 12
// FUNCTION: LEGOBATMAN 0x0055f880
// from saga-pc gameapi/gameliball.cpp
void DebrisReScale(i32 effect_index, f32 scale) {
  DEBRIS_INFO *effect;
  i32 i;
  u8 generator;
  if (effect_index < 0 || effect_index >= debinf_count) {
    return;
  }
  effect = debtab[effect_index];
  if (effect == NULL) {
    return;
  }
  for (i = 0; i < 8; ++i) {
    effect->width_keys[i].value *= scale;
    effect->height_keys[i].value *= scale;
  }
  effect->min_size *= scale;
  effect->max_size *= scale;
  effect->momentum_base *= scale;
  effect->gravity *= scale;
  generator = (u8)effect->generator_type;
  if (generator == DEBRIS_GENERATOR_NORMAL ||
      generator == DEBRIS_GENERATOR_SPHEROID ||
      generator == DEBRIS_GENERATOR_BOUNCE_Y ||
      generator == DEBRIS_GENERATOR_BOUNCE_XZ) {
    effect->emitter_random_extent.x *= scale;
    effect->emitter_random_extent.y *= scale;
    effect->emitter_random_extent.z *= scale;
    effect->momentum_random_x *= scale;
    effect->rotor_speed_x *= scale;
    effect->rotor_speed_y *= scale;
  } else if (generator == DEBRIS_GENERATOR_RADIAL ||
             generator == DEBRIS_GENERATOR_RADIAL_ROTOR ||
             generator == DEBRIS_GENERATOR_IMPROVED_RADIAL ||
             generator == DEBRIS_GENERATOR_STAR_RADIAL) {
    effect->emitter_random_extent.x *= scale;
    effect->momentum_random_x *= scale;
  }
  effect->jib_x_amplitude *= scale;
  effect->jib_y_amplitude *= scale;
  FUN_006eea60(effect);
}

struct DebColView {
  char pad0[0xc4];
  u8 col[8][8];
};

// FUNCTION: LEGOBATMAN 0x0055fa60
void DebrisReColour(i32 index, i32 r, i32 g, i32 b) {
  if (index >= 0 && index < debinf_count) {
    DebColView *e = (DebColView *)debtab[index];
    if (e != NULL) {
      f32 fr = (f32)r / 255.0;
      f32 fg = (f32)g / 255.0;
      f32 fb = (f32)b / 255.0;
      for (i32 i = 0; i < 8; i++) {
        e->col[i][0] = (u8)(e->col[i][0] * fr);
        e->col[i][1] = (u8)(e->col[i][1] * fg);
        e->col[i][2] = (u8)(e->col[i][2] * fb);
      }
      FUN_006eea60((DEBRIS_INFO *)e);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fb90
DEBRIS_INFO *DebrisGetInfo(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    return debtab[index];
  }
  return NULL;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0055fbc0
f32 DebrisGetCycleTime(i32 index) {
  if (index >= 0 && index < debinf_count && debtab[index] != NULL) {
    DEBRIS_INFO *info = debtab[index];
    return info->emission_period_random + info->emission_period +
           info->emission_pause + info->emission_pause_random;
  }
  return 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0055fc00
extern "C" i32 edpp_page_used[8];
extern "C" i32 LookupDebrisEffectPageIgnore(char *name, i8 page, i32 ignore) {
  i32 i;

  if (name == NULL) {
    return -1;
  }

  if ((u8)page <= 7 && edpp_page_used[page] != 0) {
    for (i = 1; i < debinf_count; ++i) {
      if (i != ignore && debtab[i] != NULL && (i8)debtab[i]->page == page &&
          NuStrICmp(debtab[i]->name, name) == 0) {
        return i;
      }
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        (((i8)debtab[i]->page == 0 && edpp_page_used[0] != 0) ||
         ((i8)debtab[i]->page == 1 && edpp_page_used[1] != 0)) &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }

  for (i = 1; i < debinf_count; ++i) {
    if (i != ignore && debtab[i] != NULL &&
        edpp_page_used[(i8)debtab[i]->page] != 0 &&
        NuStrICmp(debtab[i]->name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// gameapi/gameliball.cpp: placed by tools/new.py; file name unproven.


#include "../batman/displaymaterials.h"

#include "../nu2api/nucore/common.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/numtx_identity.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numusic/numusic_types.h"
#include "../nu2api/numusic/sfx_id.h"
#include "gameapi_types.h"
#include <stdio.h>
#include <string.h>

#include "../batman/players_unk_api.h"
#include "../nu2api/nu3d/numtl.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/nurndrstat_android_unk_api.h"
#include "../nu2api/nu3d/pc/nutex_pc_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_unk_api.h"
#include "../nu2api/numath/nufloat_unk_api.h"
#include "../nu2api/numath/nuvec_unk_api.h"
#include "apiobject_unk_api.h"
#include "characters_unk_api.h"
#include "gamelib/terrain_api.h"
#include "unk_00631020_api.h"
#include "unk_0065c4a0_api.h"
#include "unk_00674d10_api.h"

typedef struct WORLDINFO_s {
  unsigned char pad0[0x80];
  char config_file[0x84]; // 0x80
  variptr_u buf104;       // 0x104
  variptr_u bufEnd108;    // 0x108
  unsigned char pad10c[0x140 - 0x10c];
  struct nugscn_s *scn140; // 0x140
  unsigned char pad144[0x2af4 - 0x144];
  void *rtl_set; // 0x2af4
  unsigned char pad2af8[0x52fc - 0x2af8];
  struct PUZZLE_s *puzzle; // 0x52fc
} WORLDINFO;

i32 NuFileExists(char *name);

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "../nu2api/numath/nuvec.h"

#include "../nu2api/numath/numtx.h"

extern f32 g_debrisSetterF32;

#include "../nu2api/nufile/nufpar.h"
#include "../nu2api/numath/numtx_inline_unk.h"

struct SfxMtxEntry {
  char pad0[0x40];
  f32 mtx[16];
  char pad80[0xc0 - 0x80];
  f32 mtx2[16];
  char pad100[0x182 - 0x100];
  u16 f182;
  char pad184[0x2f9 - 0x184];
  u8 f2f9;
  char pad2fa[0x300 - 0x2fa];
  f32 f300;
  char pad304[0x330 - 0x304];
};
struct debris_key_s;
extern debris_key_s *debkeydata;
void DebFreeInstantly(i32 *handle);

void DebrisSetup2(VARIPTR *, VARIPTR, VARIPTR *, VARIPTR, char *, i32, i32, i32,
                  i32);

struct SpVec3 {
  f32 x, y, z;
};
struct SpPart {
  SpVec3 position;
  f32 start;
  SpVec3 momentum;
  f32 inv;
};
struct SpChunk {
  char hdr[0x20];
  SpPart p[32];
};
struct SpKey;
struct SpEff;
struct SpKey {
  char pad0[0x80];
  NUMTX emitter;
  char padc0[0x100 - 0xc0];
  SpChunk *chunks[32];
  char pad180[6];
  i16 count;
  char pad188[2];
  i16 cursor;
  char pad18c[0x19c - 0x18c];
  SpVec3 epos;
  SpVec3 mom;
  char pad1b4[0x1c4 - 0x1b4];
  void (*adjuster)(SpKey *, SpEff *, SpPart *);
  char pad1c8[0x324 - 0x1c8];
  f32 epoch;
};
struct SpEff {
  char pad0[0x2e];
  u8 particle_type;
  char pad2f[0x48 - 0x2f];
  f32 mbase, mrx, rsx, rsy;
  f32 ex, ey, ez;
  char pad64[0xa4 - 0x64];
  f32 lifetime;
  char pada8[0x2a8 - 0xa8];
  i32 native_data;
  char pad2ac[0x410 - 0x2ac];
  i8 trail_count;
  char pad411[3];
  f32 trail_time;
};
void FUN_006928c0(NUVEC *out, NUVEC *v, NUMTX *m);
extern i32 debrisseed;

#include "../nu2api/numusic/debris_types.h"
#include "thing.h"

// FUNCTION: LEGOBATMAN 0x005798d0
// from saga-pc gameapi/gameliball.cpp
SpPart *GenDebIndexSpheroid(SpKey *key, SpEff *effect, float time) {
  i32 trail;
  SpPart *particle;
  NUVEC vector;
  i32 angle_y;
  f64 random;
  f32 sine;
  i32 angle_z;
  NUMTX scale;
  SpPart *trail_particle;
  if (key->cursor >= key->count) {
    key->cursor = 0;
  }
  if (effect->particle_type == 7) {
    particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
  } else {
    particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
  }
  ++key->cursor;
  particle->start = time;
  key->epoch = time;
  particle->inv = 64.0f / effect->lifetime;

  vector.x = NuFsqrt(NuRandFloatSeeded((unsigned int *)&debrisseed));
  vector.y = vector.z = 0.0f;
  angle_y = (i32)(NuRandFloatSeeded((unsigned int *)&debrisseed) * 65536.0f);
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  sine = random + random - 1.0f;
  angle_z = (i16)NuASin(sine);
  NuVecRotateZ(&vector, &vector, angle_z);
  NuVecRotateY(&vector, &vector, angle_y);

  NuMtxCopyInline((f32 *)&scale, (f32 *)&vumtx_identity);
  scale.m00 = effect->ex;
  scale.m11 = effect->ey;
  scale.m22 = effect->ez;
  FUN_006928c0(&vector, &vector, &scale);
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.x = (random + random) * effect->mrx - effect->mrx;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.y = (random + random) * effect->rsx - effect->rsx + effect->mbase;
  random = NuRandFloatSeeded((unsigned int *)&debrisseed);
  vector.z = (random + random) * effect->rsy - effect->rsy;
  FUN_006928c0(&vector, &vector, &key->emitter);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;
  if (key->adjuster != 0) {
    key->adjuster(key, effect, particle);
  }
  particle->position.x = key->epos.x + particle->position.x;
  particle->position.y = key->epos.y + particle->position.y;
  particle->position.z = key->epos.z + particle->position.z;
  particle->momentum.x = key->mom.x + particle->momentum.x;
  particle->momentum.y = key->mom.y + particle->momentum.y;
  particle->momentum.z = key->mom.z + particle->momentum.z;

  for (trail = 0; trail < effect->trail_count; ++trail) {
    if (key->cursor >= key->count) {
      key->cursor = 0;
    }
    if (effect->particle_type == 7) {
      trail_particle = &key->chunks[key->cursor / 12]->p[key->cursor % 12];
    } else {
      trail_particle = &key->chunks[key->cursor / 32]->p[key->cursor % 32];
    }
    ++key->cursor;
    *trail_particle = *particle;
    trail_particle->start += (f32)(trail + 1) * effect->trail_time;
  }

  if (effect->native_data == 0) {
    FUN_006eea60((debris_info_s *)effect);
  }
  return particle;
}

void FUN_0055bb40();
// GLOBAL: LEGOBATMAN 0x00a0f7e0
extern i32 freechunkcontrolsptr;
// GLOBAL: LEGOBATMAN 0x009eae88
extern DEBRIS_CHUNK_CONTROL **freechunkcontrols;
// GLOBAL: LEGOBATMAN 0x009f7890
extern DEBRIS_CHUNK_CONTROL *debris_chunk_control_stack[2];
// GLOBAL: LEGOBATMAN 0x0095dec4
extern i32 debrischunks;
// GLOBAL: LEGOBATMAN 0x0095dec8
extern i32 debrischunksglass;
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);


#define MAX(a, b) ((a) > (b) ? (a) : (b))

// FUNCTION: LEGOBATMAN 0x00579bf0
DEBRISPARTICLE *GenDebIndexBounceY(DEBRISKEY *key, DEBRIS_INFO *effect,
                                   float time) {
  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  f32 first;
  f32 second;
  if (SolveQuadratic(effect->gravity, particle->momentum.y,
                     particle->position.y - key->collision_plane, &first,
                     &second)) {
    if (MAX(first, second) > 0.0f &&
        MAX(first, second) < effect->particle_lifetime) {
      FUN_0055bb40();
      if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            MAX(first, second) + time;
        freechunkcontrols[freechunkcontrolsptr]->active = 5;
        freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
        freechunkcontrols[freechunkcontrolsptr]->effect_index =
            key->effect_index;
        freechunkcontrols[freechunkcontrolsptr]->rotation_y = 0;
        freechunkcontrols[freechunkcontrolsptr]->frame = 0;
        freechunkcontrols[freechunkcontrolsptr]->collision_plane =
            key->collision_plane;
        freechunkcontrols[freechunkcontrolsptr]->restitution =
            key->reflection_scale;
        freechunkcontrols[freechunkcontrolsptr]->particle_index =
            key->particle_cursor % 32;
        freechunkcontrols[freechunkcontrolsptr]->collision_time =
            MAX(first, second);
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[0]);
        ++freechunkcontrolsptr;
      }
      g_unk00a28c74 = 0;
    }
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((debris_info_s *)effect);
  }
  return particle;
}

// FUNCTION: LEGOBATMAN 0x0057a000
DEBRISPARTICLE *GenDebIndexBounceXZ(DEBRISKEY *key, DEBRIS_INFO *effect,
                                    float time) {
  NUVEC normal = {1.0f, 0.0f, 0.0f};
  DEBRIS_INFO *effect_local = effect;

  if (key->particle_cursor >= key->particle_count) {
    key->particle_cursor = 0;
  }
  if (effect->particle_type == 7) {
    return NULL;
  }
  debris_particle_chunk_s *chunk =
      key->particle_chunks[key->particle_cursor / 32];
  DEBRISPARTICLE *particle = &chunk->particles[key->particle_cursor % 32];
  particle->start_time = time;
  key->emission_epoch = time;
  particle->inverse_lifetime = 64.0 / effect_local->particle_lifetime;

  NUVEC vector;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.x -
             effect->emitter_random_extent.x;
  vector.y = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.y -
             effect->emitter_random_extent.y;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->emitter_random_extent.z -
             effect->emitter_random_extent.z;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->position.x = vector.x;
  particle->position.y = vector.y;
  particle->position.z = vector.z;
  vector.x = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->momentum_random_x -
             effect->momentum_random_x;
  vector.y = (NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                  effect->rotor_speed_x -
              effect->rotor_speed_x) +
             effect->momentum_base;
  vector.z = NuRandFloatSeeded((unsigned int *)&debrisseed) * 2.0f *
                 effect->rotor_speed_y -
             effect->rotor_speed_y;
  FUN_006928c0(&vector, &vector, &key->emitter_orientation);
  particle->momentum.x = vector.x;
  particle->momentum.y = vector.y;
  particle->momentum.z = vector.z;

  NuVecRotateY(&normal, &normal, key->reflection_y);
  NUVEC plane_position;
  NuVecScale(&plane_position, &normal, key->collision_plane);
  NUVEC end_position;
  NUVEC *mom = &particle->momentum;
  NUVEC *pos = &particle->position;
  end_position.x = pos->x + mom->x * effect->particle_lifetime;
  end_position.y = 0.0f;
  end_position.z = pos->z + mom->z * effect->particle_lifetime;
  NUVEC start_delta;
  NUVEC end_delta;
  NuVecSub(&start_delta, &plane_position, &particle->position);
  NuVecSub(&end_delta, &plane_position, &end_position);
  f32 start_distance = start_delta.x * normal.x + start_delta.z * normal.z;
  f32 end_distance = normal.x * end_delta.x + normal.z * end_delta.z;
  if ((start_distance < 0.0f && end_distance > 0.0f) ||
      (start_distance > 0.0f && end_distance < 0.0f)) {
    f32 collision_time = (0.0f - start_distance) /
                         (end_distance - start_distance) *
                         effect->particle_lifetime;
    FUN_0055bb40();
    if (freechunkcontrolsptr < debrischunks + debrischunksglass) {
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk = chunk;
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          collision_time + time;
      freechunkcontrols[freechunkcontrolsptr]->active = 6;
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      freechunkcontrols[freechunkcontrolsptr]->effect_index = key->effect_index;
      freechunkcontrols[freechunkcontrolsptr]->rotation_y = key->reflection_y;
      freechunkcontrols[freechunkcontrolsptr]->frame = 0;
      freechunkcontrols[freechunkcontrolsptr]->collision_plane =
          key->collision_plane;
      freechunkcontrols[freechunkcontrolsptr]->restitution =
          key->reflection_scale;
      freechunkcontrols[freechunkcontrolsptr]->particle_index =
          key->particle_cursor % 32;
      freechunkcontrols[freechunkcontrolsptr]->collision_time = collision_time;
      AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                             &debris_chunk_control_stack[0]);
      ++freechunkcontrolsptr;
    }
    g_unk00a28c74 = 0;
  }
  if (key->momentum_adjuster != NULL) {
    key->momentum_adjuster(key, effect, particle);
  }
  ++key->particle_cursor;
  particle->position.x += key->emission_position.x;
  particle->position.y += key->emission_position.y;
  particle->position.z += key->emission_position.z;
  particle->momentum.x += key->momentum.x;
  particle->momentum.y += key->momentum.y;
  particle->momentum.z += key->momentum.z;
  if (effect->native_data == NULL) {
    FUN_006eea60((debris_info_s *)effect);
  }
  return particle;
}

// The copy of CreateCopyMat (0x55cd50) that is inlined into DebrisSetup2.
static __forceinline NUMTL *CreateCopyMatInline(NUMTL *source,
                                                i32 enable_uv_mode,
                                                i32 alpha_mode, i32 depth_mode,
                                                i32 filter_mode) {
  NUMTL *material;
  NUMTL *original = source;
  if (source == NULL) {
    return NULL;
  }
  material = NuMtlCreate3D(1);
  material->diffuse_r = 1.0f;
  material->diffuse_g = 1.0f;
  material->diffuse_b = 1.0f;
  material->opacity = 0.999f;
  material->attribs.word =
      (material->attribs.word & 0xffff2fc0) |
      ((((((u32)depth_mode & 3) << 10) | ((u32)filter_mode & 3)) | 0x200)
       << 4) |
      ((u32)alpha_mode & 15);
  if (enable_uv_mode != 0) {
    material->attribs.word2 |= 4;
  }
  material->attribs.word = (material->attribs.word & 0xfffff5ff) | 0x500;
  material->tex_id = original->tex_id;
  material->sort_priority = original->sort_priority;
  material->attribs.word2 = (material->attribs.word2 & 0xfffffffd) | 1;
  NuMtlUpdate(material);
  return material;
}

static __forceinline NUMTL *
CreateAlphaBlendTexture(variptr_u *buffer, variptr_u buffer_end, char *name,
                        i32 disable_depth_write, i32 alpha_mode,
                        i32 sort_priority, i32 depth_mode) {
  i32 texture_id = NuTexRead(name, buffer, buffer_end);
  buffer->addr = (buffer->addr + 15) & ~15;
  NUMTL *material = NuMtlCreate3D(1);
  material->diffuse_r = 1.0f;
  material->diffuse_g = 1.0f;
  material->diffuse_b = 1.0f;
  material->opacity = 0.999f;
  material->attribs.cull_mode = 2;
  material->attribs.z_mode = depth_mode;
  material->attribs.lighting = 2;
  material->attribs.alpha_mode = alpha_mode;
  if (disable_depth_write != 0) {
    material->attribs.word2 |= 4;
  }
  material->tex_id = (i16)texture_id;
  material->sort_priority = (i16)sort_priority;
  NuMtlUpdate(material);
  return material;
}

struct DebCollEntry {
  i32 key_index;
  i32 flags;
};

// GLOBAL: LEGOBATMAN 0x00a28c8c
extern u32 debris_trash_space;
// GLOBAL: LEGOBATMAN 0x00a28c94
extern i32 debris_setup_called;
// GLOBAL: LEGOBATMAN 0x00a28c98
extern i32 DebrisArenaInitialized;
// GLOBAL: LEGOBATMAN 0x00a28cb4
extern i32 debinf_count;
// GLOBAL: LEGOBATMAN 0x00a0f9d0
DEBRIS_CHUNK_CONTROL *debris_chunk_controls;
// GLOBAL: LEGOBATMAN 0x00a28ca0
extern i16 *freedebkeys;
// GLOBAL: LEGOBATMAN 0x00a28cbc
extern DEBRIS_INFO *effecttypes;
// GLOBAL: LEGOBATMAN 0x00a28cb8
extern DEBRIS_INFO **debtab;
// GLOBAL: LEGOBATMAN 0x00a28cac
extern struct debris_part_header_s **DmaDebTypes;
// GLOBAL: LEGOBATMAN 0x0095ded8
extern i32 EDPP_MAX_DMADEBTYPES;
// GLOBAL: LEGOBATMAN 0x009f7a50
extern DebCollEntry *spherecolldata;
// GLOBAL: LEGOBATMAN 0x00a28b10
extern DebCollEntry *toruscolldata;
struct DebScale;
// GLOBAL: LEGOBATMAN 0x00a28cc8
DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x0095da90
DEBRIS_INFO DebrisNullEffect = {"null",
                                0,
                                0,
                                0,
                                0,
                                100,
                                60,
                                0.0f,
                                1.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                0,
                                0,
                                0,
                                0,
                                40000.0f,
                                0.0f,
                                25.0f,
                                0.0f,
                                0.0f,
                                0.5f,
                                1.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                {0},
                                {0},
                                {0.0f},
                                0.0f,
                                1.0f,
                                0,
                                0,
                                0,
                                {0},
                                0.0f,
                                0.0f,
                                0.0f,
                                0.0f,
                                {{0.0f, 64, 64, 64}, {1.0f}},
                                {{0.0f, 64.0f}, {1.0f}},
                                0.125f,
                                0.125f,
                                0.0f,
                                500.0f,
                                {{0.0f, 500.0f}, {1.0f, 500.0f}},
                                {{0.0f, 500.0f}, {1.0f, 500.0f}},
                                -360.0f,
                                360.0f,
                                {{0}, {1.0f}},
                                {{0}, {1.0f}},
                                {{0}, {1.0f}},
                                0.0f,
                                0.0f,
                                256.0f,
                                256.0f,
                                0,
                                0.0f,
                                {{0}, {1.0f}},
                                0,
                                0,
                                3,
                                0,
                                4.0f,
                                {1.0f, 1.0f, 1.0f},
                                1.0f,
                                0.1f,
                                0.0f,
                                {{0}, {1.0f, 1.0f}},
                                {{0}, {1.0f, 1.0f}},
                                {{0}, {1.0f, 1.0f}},
                                {-1, -1, -1, -1, -1, -1, -1, -1},
                                {-1, 0, 0, -1, 0, 0, -1, 0, 0, -1},
                                0,
                                0,
                                0,
                                0,
                                0.0f,
                                0.0f,
                                0.5f,
                                1.0f};
// GLOBAL: LEGOBATMAN 0x009f7980
extern i32 numspherecolldata;
// GLOBAL: LEGOBATMAN 0x009e818c
extern i32 numtoruscolldata;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
// GLOBAL: LEGOBATMAN 0x009f79c0
NUMTL *DebMat[5];
// GLOBAL: LEGOBATMAN 0x009eaeec
extern i32 freeDmaDebType;
// GLOBAL: LEGOBATMAN 0x00a28c6c
i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x00a0f880
NUMTX xzfacingmtx;
// GLOBAL: LEGOBATMAN 0x00a28b14
extern DEBRIS_RENDER_CHUNK *ParticleChunkToRender;
// GLOBAL: LEGOBATMAN 0x009e89b0
extern debris_particle_chunk_s **freedebchunksglass;
// GLOBAL: LEGOBATMAN 0x009e89b4
extern debris_particle_chunk_s **freedebchunks;

void NuRegisterEndFrameCallBackFn(void (*callback)(void));
void DebrisProcessTimeSlip(void);
extern u32 debris_trash_size;
extern i32 freedebchkptr;
extern i32 freedebchkptrg;
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
struct debris_particle_chunk_s *CreateDmaParticleSet(void *memory, i32 *size);
struct debris_particle_chunk_s *CreateDmaParticleSetGlass(void *memory,
                                                          i32 *size);
struct debris_part_header_s *CreateDmaPartEffectList(void *memory, i32 *size);

// The trash space's overflow report, compiled out. The test in front of it is
// what tells DebrisSetup2's compile that the end is read.
static inline void DebrisTrashReport(u32 cursor, u32 end) {}

// FUNCTION: LEGOBATMAN 0x0055ce60
// from saga-pc gameapi/gameliball.cpp
void DebrisTrashableSetup(VARIPTR *buffer, VARIPTR *end) {
  u32 cursor;
  i32 i;
  i32 size;
  if (debris_setup_called == 0) {
    return;
  }
  cursor = debris_trash_space;
  if (cursor == 0) {
    if (buffer == NULL) {
      return;
    }
    buffer->addr = (buffer->addr + 0xf) & ~0xf;
    cursor = buffer->addr;
  }
  memset(debris_chunk_controls, 0,
         (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL));
  memset(freechunkcontrols, 0,
         (debrischunks + debrischunksglass) * 2 *
             sizeof(DEBRIS_CHUNK_CONTROL *));
  memset(freedebchunks, 0, debrischunks * sizeof(debris_particle_chunk_s *));
  memset(freedebchunksglass, 0,
         debrischunksglass * sizeof(debris_particle_chunk_s *));
  memset(ParticleChunkToRender, 0,
         (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK));
  for (i = 0; i < debrischunks; ++i) {
    freedebchunks[i] = CreateDmaParticleSet((void *)cursor, &size);
    cursor += size;
  }
  for (i = 0; i < debrischunksglass; ++i) {
    freedebchunksglass[i] = CreateDmaParticleSetGlass((void *)cursor, &size);
    cursor += size;
  }
  freedebchkptr = 0;
  freedebchkptrg = 0;
  for (i = 0; i < EDPP_MAX_DMADEBTYPES; ++i) {
    DmaDebTypes[i] = CreateDmaPartEffectList((void *)cursor, &size);
    cursor += size;
  }
  if (cursor > end->addr) {
    DebrisTrashReport(cursor, end->addr);
  }
  if (debris_trash_space == 0) {
    debris_trash_space = buffer->addr;
    debris_trash_size = cursor - buffer->addr;
    buffer->addr = cursor;
  }
  debris_chunk_control_stack[0] = NULL;
  debris_chunk_control_stack[1] = NULL;
  for (i = 0; i < (debrischunks + debrischunksglass) * 2; ++i) {
    freechunkcontrols[i] = &debris_chunk_controls[i];
  }
  freechunkcontrolsptr = 0;
  for (i = 0; i < (debrischunks + debrischunksglass); ++i) {
    ParticleChunkToRender[i].particle_chunk = NULL;
    ParticleChunkToRender[i].effect = NULL;
    ParticleChunkToRender[i].key = NULL;
    ParticleChunkToRender[i].previous = NULL;
    ParticleChunkToRender[i].next = NULL;
  }
  for (i = 0; i < 5; ++i) {
    ParticleChunkRenderStack[i] = NULL;
  }
}

// FUNCTION: LEGOBATMAN 0x0057a450
void DebrisSetup2(VARIPTR *buffer, VARIPTR buffer_end, VARIPTR *trash_buffer,
                  VARIPTR trash_end, char *texture_name, i32 chunk_count,
                  i32 glass_chunk_count, i32 key_count, i32 effect_count) {
  i32 i;
  i32 texture_id;
  if (debris_trash_space == 0) {
    debrischunks = chunk_count;
    debrischunksglass = glass_chunk_count;
  }
  debris_setup_called = 1;
  maxdebkeys = key_count;
  debinf_count = effect_count;
  DebrisArenaInitialized = 1;
  NuRegisterEndFrameCallBackFn(DebrisProcessTimeSlip);
  buffer->addr = (buffer->addr + 15) & ~15;
  debris_chunk_controls = (DEBRIS_CHUNK_CONTROL *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL);
  freechunkcontrols = (DEBRIS_CHUNK_CONTROL **)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * 2 * sizeof(DEBRIS_CHUNK_CONTROL *);
  freedebchunks = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunks * sizeof(debris_particle_chunk_s *);
  freedebchunksglass = (debris_particle_chunk_s **)buffer->addr;
  buffer->addr += debrischunksglass * sizeof(debris_particle_chunk_s *);
  ParticleChunkToRender = (DEBRIS_RENDER_CHUNK *)buffer->addr;
  buffer->addr +=
      (debrischunks + debrischunksglass) * sizeof(DEBRIS_RENDER_CHUNK);
  buffer->addr = (buffer->addr + 15) & ~15;
  debkeydata = (DEBRISKEY *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DEBRISKEY);
  freedebkeys = (i16 *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(i16);
  effecttypes = (DEBRIS_INFO *)buffer->addr;
  buffer->addr += debinf_count * sizeof(DEBRIS_INFO);
  debtab = (DEBRIS_INFO **)buffer->addr;
  buffer->addr += debinf_count * sizeof(DEBRIS_INFO *);
  DmaDebTypes = (struct debris_part_header_s **)buffer->addr;
  buffer->addr += EDPP_MAX_DMADEBTYPES * sizeof(void *);
  spherecolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  toruscolldata = (DebCollEntry *)buffer->addr;
  buffer->addr += maxdebkeys * sizeof(DebCollEntry);
  debscale = (DebScale *)buffer->addr;
  buffer->addr += EDPP_SCALE_TYPES * 12;
  memset(freedebkeys, 0, maxdebkeys * sizeof(i16));
  memset(debkeydata, 0, maxdebkeys * sizeof(DEBRISKEY));
  memset(effecttypes, 0, debinf_count * sizeof(DEBRIS_INFO));
  memset(debtab, 0, debinf_count * sizeof(DEBRIS_INFO *));
  memset(debscale, 0, EDPP_SCALE_TYPES * sizeof(u32));
  for (i = 0; i < maxdebkeys; ++i) {
    spherecolldata[i].key_index = i;
    spherecolldata[i].flags = 3;
    toruscolldata[i].key_index = i;
    toruscolldata[i].flags = 3;
  }
  effecttypes[0] = DebrisNullEffect;
  debtab[0] = effecttypes;
  numspherecolldata = maxdebkeys;
  numtoruscolldata = maxdebkeys;
  edpp_types_used = 1;
  DebMat[0] =
      CreateAlphaBlendTexture(buffer, buffer_end, texture_name, 1, 2, 256, 0);
  texture_id = DebMat[0]->tex_id;
  DebMat[0]->attribs.z_mode = 1;
  DebMat[0]->attribs.alpha_test = 1;
  NuMtlUpdate(DebMat[0]);
  DebMat[1] = CreateCopyMat(DebMat[0], 1, 0, 3, 0);
  DebMat[2] = CreateCopyMat(DebMat[0], 1, 1, 1, 1);
  DebMat[3] = CreateCopyMat(DebMat[0], 1, 3, 1, 1);
  DebMat[4] = CreateCopyMatInline(DebMat[0], 0, 1, 1, 1);
  DebMat[5] = CreateCopyMatInline(DebMat[0], 0, 2, 1, 1);
  DebMat[6] = CreateCopyMatInline(DebMat[0], 0, 0, 0, 1);
  DebMat[0]->shader.vertex_format |= 0x100000;
  DebMat[1]->shader.vertex_format |= 0x100000;
  DebMat[2]->shader.vertex_format |= 0x100000;
  DebMat[3]->shader.vertex_format |= 0x100000;
  DebMat[4]->shader.vertex_format |= 0x100000;
  DebMat[5]->shader.vertex_format |= 0x100000;
  DebMat[6]->shader.vertex_format |= 0x100000;
  DebMat[6]->tex_id = texture_id;
  DebMat[5]->tex_id = texture_id;
  DebMat[4]->tex_id = texture_id;
  DebMat[3]->tex_id = texture_id;
  DebMat[2]->tex_id = texture_id;
  DebMat[1]->tex_id = texture_id;
  DebMat[0]->tex_id = texture_id;
  DebMat[7] = NuMtlCreateEx3D(1, 2);
  DebMat[7]->diffuse_r = 1.0f;
  DebMat[7]->diffuse_g = 1.0f;
  DebMat[7]->diffuse_b = 1.0f;
  DebMat[7]->attribs.cull_mode = 2;
  DebMat[7]->attribs.z_mode = 1;
  DebMat[7]->attribs.filter_mode = 0;
  DebMat[7]->attribs.lighting = 2;
  DebMat[7]->attribs.vertex_colour = 1;
  DebMat[7]->attribs.u_address = 1;
  DebMat[7]->attribs.v_address = 1;
  DebMat[7]->opacity = 0.999f;
  DebMat[7]->attribs.alpha_mode = 1;
  DebMat[7]->attribs.alpha_fail = 1;
  DebMat[7]->tex_id = 1;
  DebMat[7]->sort_priority = 128;
  DebMat[7]->shader.vertex_format |= 0x100000;
  DebMat[7]->transform_scale = 0.25f;
  DebMat[7]->unk99 = 0x97;
  NuMtlUpdate(DebMat[7]);
  DebMat[8] = CreateCopyMatInline(DebMat[0], 0, 6, 0, 1);
  DebMat[10] = CreateCopyMatInline(DebMat[2], 0, 1, 1, 1);
  DebMat[11] = CreateCopyMatInline(DebMat[3], 0, 3, 1, 1);
  DebMat[12] = CreateCopyMat(DebMat[0], 1, 2, 1, 1);
  DebMat[13] = CreateCopyMat(DebMat[0], 1, 1, 1, 1);
  DebMat[14] = CreateCopyMat(DebMat[0], 1, 3, 1, 1);
  DebMat[12]->shader.vertex_format |= 0x100000;
  DebMat[13]->shader.vertex_format |= 0x100000;
  DebMat[14]->shader.vertex_format |= 0x100000;
  DebMat[14]->tex_id = texture_id;
  DebMat[13]->tex_id = texture_id;
  DebMat[12]->tex_id = texture_id;
  for (i = 0; debtab[i] != NULL; ++i) {
    if (debtab[i]->frame_divisor == 0) {
      debtab[i]->frame_divisor = 1;
    }
    debtab[i]->animation_rate.rate =
        (f32)(debtab[i]->texture_frames * 60.0 / debtab[i]->frame_divisor);
    debtab[i]->animation_rate.packed_rate =
        (debtab[i]->animation_rate.packed_rate & 0xfffff800) +
        (((u16)debtab[i]->texture_frames * (debtab[i]->texture_rows - 1)) &
         0x3ff);
    debtab[i]->alpha_keys[0].value /= debtab[i]->particle_lifetime;
    debtab[i]->texture_u0 += 524288.0;
    debtab[i]->texture_u1 += 524288.0;
    debtab[i]->texture_v0 += 524288.0;
    debtab[i]->texture_v1 += 524288.0;
  }
  for (i = 0; i < debinf_count; ++i) {
    effecttypes[i].native_data = NULL;
  }
  freeDmaDebType = 0;
  if (debris_suspended == 0) {
    if (trash_buffer != NULL) {
      DebrisTrashableSetup(trash_buffer, &trash_end);
    } else {
      DebrisTrashableSetup(buffer, &buffer_end);
    }
  }
  for (i = 0; i < maxdebkeys; ++i) {
    freedebkeys[i] = (i16)i;
  }
  for (i = 0; i < maxdebkeys; ++i) {
    debkeydata[i].finite = 0;
    debkeydata[i].particle_cursor = 0;
    debkeydata[i].emitter_rotation_x = 0;
    debkeydata[i].emitter_rotation_y = 0;
    debkeydata[i].finite_count = 0;
    debkeydata[i].effect_index = 0;
    debkeydata[i].allocation_index = -1;
  }
  NuMtxSetIdentity(&xzfacingmtx);
  NuMtxRotateX(&xzfacingmtx, -0x4000);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057af30
void DebrisSetup(VARIPTR *buffer, VARIPTR buffer_end, char *texture_name,
                 i32 chunk_count, i32 key_count, i32 effect_count) {
  DebrisSetup2(buffer, buffer_end, buffer, buffer_end, texture_name,
               chunk_count, 0x20, key_count, effect_count);
}

// GLOBAL: LEGOBATMAN 0x009f79a4
extern DEBRIS_RENDER_CHUNK *ParticleChunkRenderStack[];
// GLOBAL: LEGOBATMAN 0x00a0f9c4
extern i32 freedebchkptrg;
// GLOBAL: LEGOBATMAN 0x00a0f9d4
extern i32 freedebchkptr;
// GLOBAL: LEGOBATMAN 0x00a28c78
extern f32 globaltime;
// GLOBAL: LEGOBATMAN 0x00a28c7c
extern f32 panelglobaltime;
void LinkDmaParticalSets(debris_particle_chunk_s **chunks, i32 count);

void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack);


// FUNCTION: LEGOBATMAN 0x0057af60
extern "C" void DebReAlloc2(DEBRISKEY *key) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  i32 extra = key->previous_allocated_chunk_count - key->allocated_chunk_count;
  i32 i;
  i32 j;
  i32 panel_time;
  if (extra == 0) {
    return;
  }
  if (extra > 0) {
    if (effect->particle_type == 7) {
      if (freedebchkptrg + extra >= debrischunksglass) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunksglass[freedebchkptrg + i];
        for (j = 0; j < 12; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunks + debrischunksglass; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              AddChunkToRenderStack(
                  &ParticleChunkToRender[i],
                  &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 12;
      }
      freedebchkptrg += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    } else {
      if (freedebchkptr + extra >= debrischunks) {
        return;
      }
      for (i = 0; i < extra; ++i) {
        key->particle_chunks[key->allocated_chunk_count + i] =
            freedebchunks[freedebchkptr + i];
        for (j = 0; j < 32; ++j) {
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count + i]
              ->particles[j]
              .inverse_lifetime = 32768.0f;
        }
      }
      if (key->allocated_chunk_count == 0) {
        for (i = 0; i < debrischunksglass + debrischunks; ++i) {
          if (ParticleChunkToRender[i].particle_chunk == NULL) {
            ParticleChunkToRender[i].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[i].effect = effect;
            ParticleChunkToRender[i].key = key;
            ParticleChunkToRender[i].render_priority = key->render_priority;
            if (key->visible != 0) {
              AddChunkToRenderStack(
                  &ParticleChunkToRender[i],
                  &ParticleChunkRenderStack[effect->time_group]);
            }
            break;
          }
        }
      }
      key->allocated_chunk_count += extra;
      if (key->allocated_chunk_count == key->previous_allocated_chunk_count) {
        key->particle_count = key->previous_particle_count;
      } else {
        key->particle_count += 32;
      }
      freedebchkptr += extra;
      LinkDmaParticalSets(key->particle_chunks, key->allocated_chunk_count);
    }
    return;
  }
  if (freechunkcontrolsptr - extra > (debrischunks + debrischunksglass) * 2) {
    return;
  }
  FUN_0055bb40();
  for (i = extra; i < 0; ++i) {
    freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
        key->particle_chunks[key->allocated_chunk_count + i];
    if (effect->particle_type == 7) {
      freechunkcontrols[freechunkcontrolsptr]->active = 7;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->active = 0;
    }
    if (effect->time_group == 4) {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + panelglobaltime);
      panel_time = 1;
    } else {
      freechunkcontrols[freechunkcontrolsptr]->expiry_time =
          debtab[key->effect_index]->trail_count *
              debtab[key->effect_index]->trail_time +
          (debtab[key->effect_index]->particle_lifetime + globaltime);
      panel_time = 0;
    }
    AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                           &debris_chunk_control_stack[panel_time]);
    ++freechunkcontrolsptr;
  }
  g_unk00a28c74 = 0;
  if (extra == -key->allocated_chunk_count) {
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == key->particle_chunks[0]) {
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        break;
      }
    }
  } else {
    LinkDmaParticalSets(
        &key->particle_chunks[key->allocated_chunk_count + extra], -extra);
    for (i = 0; i < debrischunksglass + debrischunks; ++i) {
      if (ParticleChunkToRender[i].particle_chunk == NULL) {
        ParticleChunkToRender[i].particle_chunk =
            key->particle_chunks[key->allocated_chunk_count + extra];
        ParticleChunkToRender[i].effect = debtab[key->effect_index];
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation = key->effect_orientation;
        ParticleChunkToRender[i].position.x = key->position.x;
        ParticleChunkToRender[i].position.y = key->position.y;
        ParticleChunkToRender[i].position.z = key->position.z;
        ParticleChunkToRender[i].render_priority = key->render_priority;
        if (key->visible != 0) {
          AddChunkToRenderStack(
              &ParticleChunkToRender[i],
              &ParticleChunkRenderStack[debtab[key->effect_index]->time_group]);
        }
        break;
      }
    }
  }
  for (i = extra; i < 0; ++i) {
    key->particle_chunks[key->allocated_chunk_count + i] = NULL;
  }
  key->allocated_chunk_count = key->previous_allocated_chunk_count;
  key->particle_count = key->previous_particle_count;
  if (key->previous_particle_count != 0) {
    LinkDmaParticalSets(key->particle_chunks,
                        key->previous_allocated_chunk_count);
  }
}

// FUNCTION: LEGOBATMAN 0x0057b880
extern "C" void DebReAlloc(DEBRISKEY *key, i32 particle_count) {
  DEBRIS_INFO *effect = debtab[key->effect_index];
  key->previous_particle_count = (i16)particle_count;
  if (effect->particle_type == 7) {
    key->previous_allocated_chunk_count = (i16)((particle_count + 11) / 12);
  } else {
    key->previous_allocated_chunk_count = (i16)((particle_count + 31) / 32);
  }
  if (key->previous_allocated_chunk_count > 32) {
    key->previous_allocated_chunk_count = 32;
    key->previous_particle_count = effect->particle_type == 7 ? 0x180 : 0x400;
  }
  if (key->previous_allocated_chunk_count == key->allocated_chunk_count) {
    key->particle_count = key->previous_particle_count;
  } else if (key->previous_allocated_chunk_count != 0 &&
             key->allocated_chunk_count == 0) {
    DebReAlloc2(key);
  }
}

void FUN_0055bb80(i32 index);
void DebFreeChunksInstantly(i32 *handle);
void RemoveDebrisEffectFromStack(DEBRISKEY *key);

// GLOBAL: LEGOBATMAN 0x00a28cc4
extern DEBRISKEY *debris_keystack;

static __forceinline void DebGetLockInline() {
  while (g_unk00a28c74 != 0)
    Sleep(1);
  g_unk00a28c74 = 1;
}

static inline void DebReleaseLockInline() { g_unk00a28c74 = 0; }

// The bodies of AddChunkControlToStack and RemoveDebrisEffectFromStack as
// DebFree inlines them.
static inline void AddChunkControlInline(DEBRIS_CHUNK_CONTROL *control,
                                         DEBRIS_CHUNK_CONTROL **stack) {
  while (*stack != NULL && control->expiry_time > (*stack)->expiry_time) {
    stack = &(*stack)->next;
  }
  control->next = *stack;
  *stack = control;
}

static inline void RemoveDebrisEffectInline(DEBRISKEY *key) {
  if (key->next == NULL) {
    debris_keystack = key->previous;
    if (debris_keystack != NULL) {
      debris_keystack->next = NULL;
    }
  } else {
    key->next->previous = key->previous;
    if (key->previous != NULL) {
      key->previous->next = key->next;
    }
  }
  key->next = NULL;
  key->previous = NULL;
}

// FUNCTION: LEGOBATMAN 0x0057b940
extern "C" void DebFree(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  i32 panel_time;
  DEBRIS_CHUNK_CONTROL *control;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  if (debkeydata[*handle].allocated_chunk_count != 0) {
    DebGetLockInline();
    for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
      RemoveAnyChunkControls(debkeydata[*handle].particle_chunks[i]);
      freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
          debkeydata[*handle].particle_chunks[i];
      if (effect->particle_type == 7) {
        freechunkcontrols[freechunkcontrolsptr]->active = 7;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->active = 0;
      }
      freechunkcontrols[freechunkcontrolsptr]->owner = NULL;
      if (effect->time_group == 4) {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             panelglobaltime);
        panel_time = 1;
      } else {
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            debtab[debkeydata[*handle].effect_index]->trail_count *
                debtab[debkeydata[*handle].effect_index]->trail_time +
            (debtab[debkeydata[*handle].effect_index]->particle_lifetime +
             globaltime);
        panel_time = 0;
      }
      control = freechunkcontrols[freechunkcontrolsptr];
      AddChunkControlInline(control, &debris_chunk_control_stack[panel_time]);
      ++freechunkcontrolsptr;
    }
    DebReleaseLockInline();
    for (i = 0; i < debrischunks + debrischunksglass; ++i) {
      if (ParticleChunkToRender[i].particle_chunk ==
          debkeydata[*handle].particle_chunks[0]) {
        ParticleChunkToRender[i].effect = effect;
        ParticleChunkToRender[i].key = NULL;
        ParticleChunkToRender[i].effect_orientation =
            debkeydata[*handle].effect_orientation;
        ParticleChunkToRender[i].position.x = debkeydata[*handle].position.x;
        ParticleChunkToRender[i].position.y = debkeydata[*handle].position.y;
        ParticleChunkToRender[i].position.z = debkeydata[*handle].position.z;
        break;
      }
    }
  }
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectInline(&debkeydata[*handle]);
  }
  for (i = 0; i < debkeydata[*handle].allocated_chunk_count; ++i) {
    debkeydata[*handle].particle_chunks[i] = NULL;
  }
  debkeydata[*handle].allocated_chunk_count = 0;
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057be20
void DebFreeInstantly(i32 *handle) {
  DEBRIS_INFO *effect;
  i32 i;
  i32 linked;
  if (*handle == -1) {
    return;
  }
  FUN_0055bb80(*handle);
  for (i = freedebkeyptr; i < maxdebkeys; ++i) {
    if (freedebkeys[i] == *handle) {
      debkeydata[*handle].allocation_locked = 0;
      *handle = -1;
      return;
    }
  }
  if (debkeydata[*handle].effect_index == 0) {
    debkeydata[*handle].allocation_locked = 0;
    return;
  }
  effect = debtab[debkeydata[*handle].effect_index];
  DebFreeChunksInstantly(handle);
  linked = 0;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] == *handle) {
      linked = 1;
      effect->particle_keys[i] = -1;
    }
  }
  if (linked == 0) {
    RemoveDebrisEffectFromStack(&debkeydata[*handle]);
  }
  debkeydata[*handle].effect_index = 0;
  debkeydata[*handle].allocation_index = -1;
  freedebkeys[--freedebkeyptr] = (i16)*handle;
  debkeydata[*handle].allocation_locked = 0;
  *handle = -1;
}

// FUNCTION: LEGOBATMAN 0x0057bf70
void DebrisKeyFree(DEBRISKEY *key) {
  i32 handle = key->allocation_index;
  DebFree(&handle);
}

// FUNCTION: LEGOBATMAN 0x0057bf90
void DebFreeAllCreatedEffects(void) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    SfxMtxEntry *key = &((SfxMtxEntry *)debkeydata)[i];
    if (key->f182 != 0 && key->f2f9 != 0) {
      i32 handle = i;
      DebFreeInstantly(&handle);
    }
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057bff0
void DebFreeAllPanelEffects(void) {
  i32 j;
  for (j = 0; j < maxdebkeys; ++j) {
    if (debkeydata[j].effect_index != 0 &&
        debtab[debkeydata[j].effect_index]->time_group == 4) {
      i32 key = j;
      DebFreeInstantly(&key);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057c050
void DebrisOrientation(i32 index, i16 rot_z, i16 rot_y) {
  if (index != -1) {
    NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx,
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_z);
    NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx, rot_y);
    ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c0b0
void DebrisEmitterOrientation(i32 index, i16 rot_z, i16 rot_y, i16 rot_x) {
  if (index != -1) {
    NuMtxCopyInline((f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80),
                    (f32 *)&vumtx_identity);
    NuMtxRotateZInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_z);
    NuMtxRotateYInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_y);
    NuMtxRotateXInline(
        (f32 *)((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x80), rot_x);
    ((SfxMtxEntry *)debkeydata)[index].f300 = 0.0f;
  }
}

// FUNCTION: LEGOBATMAN 0x0057c130
void DebrisSetFacing(i32 index, u8 val, i16 rot_x, i16 rot_y) {
  if (index != -1) {
    *((u8 *)&((SfxMtxEntry *)debkeydata)[index] + 0x2fa) = val;
    NuMtxCopyInline(((SfxMtxEntry *)debkeydata)[index].mtx2,
                    (f32 *)&vumtx_identity);
    NuMtxRotateXInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_x);
    NuMtxRotateYInline(((SfxMtxEntry *)debkeydata)[index].mtx2, rot_y);
  }
}

extern i32 debinf_count;
struct debris_info_s;
extern debris_info_s *effecttypes;

typedef struct DebScale {
  i32 base_effect_index;   // 0x0
  i32 scaled_effect_index; // 0x4
  f32 scale;               // 0x8
} DebScale;

// GLOBAL: LEGOBATMAN 0x00a28cc8
extern DebScale *debscale;
// GLOBAL: LEGOBATMAN 0x0095ded4
extern i32 EDPP_SCALE_TYPES;
// GLOBAL: LEGOBATMAN 0x00a29558
extern i32 edpp_types_used;
extern "C" void Unk_00557d00(const char *fmt, ...);
void DebrisReScale(i32 effect_index, f32 scale);

// FUNCTION: LEGOBATMAN 0x0057c1a0
extern "C" i32 CreateScaledEffect(i32 effect_index, f32 requested_scale) {
  i32 i;
  i32 result;
  i32 closest_index;
  f32 ratio;
  f32 distance;
  f32 closest_distance;
  char shortened[16];
  i32 scans;
  result = 0;
  scans = 0;
  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->scale != 1.0f) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  if (requested_scale > (f64)0.9f && requested_scale < 1.1f) {
    result = effect_index;
  }
  if (requested_scale < 0.01f) {
    requested_scale = 0.01f;
  }
  if (result == 0) {
    for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
      if (debscale[i].base_effect_index == effect_index &&
          debscale[i].scale == requested_scale) {
        result = debscale[i].scaled_effect_index;
      }
      if (result != 0) {
        if (debtab[result] != NULL && debtab[result]->base_effect_index ==
                                          debscale[i].base_effect_index) {
          break;
        }
        debscale[i].scale = 0.0f;
        result = 0;
      }
      ++scans;
    }
    if (result == 0) {
      ratio = requested_scale / debtab[effect_index]->scale;
      if (ratio <= 1.0f) {
        ratio = 1.0f - ratio;
      } else {
        ratio = ratio - 1.0;
      }
      closest_index = effect_index;
      closest_distance = ratio;
      for (i = 1; i < debinf_count; ++i) {
        if (debtab[i] != NULL && debtab[i]->base_effect_index == effect_index) {
          ratio = NuFdiv(requested_scale, debtab[i]->scale);
          distance = ratio <= 1.0f ? 1.0f - ratio : ratio - 1.0;
          if (distance < closest_distance) {
            closest_distance = distance;
            closest_index = i;
          }
        }
      }
      if (closest_index != 0 && closest_distance < (f64)0.1f) {
        result = closest_index;
      } else {
        for (i = 1; i < debinf_count; ++i) {
          if (debtab[i] == NULL) {
            result = i;
            debtab[result] = &effecttypes[result];
            *debtab[result] = *debtab[effect_index];
            debtab[result]->native_data = NULL;
            for (i = 0; i < 8; ++i) {
              debtab[result]->particle_keys[i] = -1;
            }
            DebrisReScale(result, requested_scale);
            if (debtab[result]->time_group == 4) {
              debtab[result]->last_render_time = panelglobaltime;
            } else {
              debtab[result]->last_render_time = globaltime;
            }
            debtab[result]->scale = requested_scale;
            debtab[result]->base_effect_index = effect_index;
            if (strlen(debtab[effect_index]->name) <= 12) {
              sprintf(debtab[result]->name, "%s%03d",
                      debtab[effect_index]->name, result);
            } else {
              sprintf(shortened, "%s", debtab[effect_index]->name);
              shortened[12] = 0;
              sprintf(debtab[result]->name, "%s%03d", shortened, result);
            }
            ++edpp_types_used;
            for (i = 0; i < EDPP_SCALE_TYPES; ++i) {
              if (debscale[i].scale == 0.0f) {
                debscale[i].base_effect_index = effect_index;
                debscale[i].scale = requested_scale;
                debscale[i].scaled_effect_index = result;
                break;
              }
            }
            break;
          }
        }
        if (result == 0) {
          Unk_00557d00((const char *)debtab[effect_index], (f64)requested_scale,
                       scans);
          result = closest_index;
        }
      }
    }
  }
  return result;
}

void DebrisReColour(i32 index, i32 r, i32 g, i32 b);

// FUNCTION: LEGOBATMAN 0x0057c640
i32 FUN_0057c640(i32 effect_index, i32 r, i32 g, i32 b) {
  i32 result;
  i32 i;
  char shortened[16];
  DEBRIS_INFO *copy;

  if (effect_index < 1) {
    return -1;
  }
  if (effect_index > debinf_count) {
    return -1;
  }
  if (debtab[effect_index] == NULL) {
    return -1;
  }
  if (debtab[effect_index]->base_effect_index != 0) {
    effect_index = debtab[effect_index]->base_effect_index;
    if (debtab[effect_index] == NULL) {
      return -1;
    }
  }
  result = 0;
  for (i = 1; i < debinf_count; ++i) {
    if (debtab[i] == NULL) {
      result = i;
      debtab[i] = &effecttypes[i];
      *debtab[i] = *debtab[effect_index];
      debtab[i]->native_data = NULL;
      debtab[i]->particle_keys[0] = -1;
      debtab[i]->particle_keys[1] = -1;
      debtab[i]->particle_keys[2] = -1;
      debtab[i]->particle_keys[3] = -1;
      debtab[i]->particle_keys[4] = -1;
      debtab[i]->particle_keys[5] = -1;
      debtab[i]->particle_keys[6] = -1;
      debtab[i]->particle_keys[7] = -1;
      DebrisReColour(i, r, g, b);
      copy = debtab[i];
      if (copy->time_group == 4) {
        copy->last_render_time = panelglobaltime;
      } else {
        copy->last_render_time = globaltime;
      }
      debtab[i]->base_effect_index = effect_index;
      if (strlen(debtab[effect_index]->name) <= 12) {
        sprintf(debtab[i]->name, "%s%03d", debtab[effect_index]->name, i);
      } else {
        sprintf(shortened, "%s", debtab[effect_index]->name);
        shortened[12] = 0;
        sprintf(debtab[i]->name, "%s%03d", shortened, i);
      }
      ++edpp_types_used;
      break;
    }
  }
  if (result == 0) {
    Unk_00557d00(debtab[effect_index]->name);
    result = effect_index;
  }
  return result;
}

// GLOBAL: LEGOBATMAN 0x00a28c6c
extern i32 debris_suspended;
// GLOBAL: LEGOBATMAN 0x0095deb8
extern i32 update_debris_enabled;
// GLOBAL: LEGOBATMAN 0x00a28cd4
extern i32 forced_debris_thinning;
// GLOBAL: LEGOBATMAN 0x0095dee4
extern f32 debris_thinning_level;
// GLOBAL: LEGOBATMAN 0x009e89a4
extern i32 freedebkeyptr;
// GLOBAL: LEGOBATMAN 0x009696f0
struct numtx_s;
extern numtx_s numtx_identity;
f32 CameraEmitterDistance(NUVEC *position);
void DebrisEmitterOrientationMtx(i32 handle, NUMTX *source);
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 flag);
void NuVecAddScale(NUVEC *out, NUVEC *a, NUVEC *b, f32 k);
void RemoveChunkControlFromStack(DEBRIS_CHUNK_CONTROL *control,
                                 DEBRIS_CHUNK_CONTROL **stack);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
DEBRISPARTICLE *GenDebIndex(DEBRISKEY *key, DEBRIS_INFO *effect, float time);
DEBRISPARTICLE *FUN_0055cbf0(DEBRISKEY *key, DEBRIS_INFO *effect, f32 time);
DEBRISPARTICLE *GenDebIndexRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                  float time);
DEBRISPARTICLE *GenDebIndexRadialRotor(DEBRISKEY *key, DEBRIS_INFO *effect,
                                       float time);
DEBRISPARTICLE *GenDebIndexImprovedRadial(DEBRISKEY *key, DEBRIS_INFO *effect,
                                          float time);
DEBRISPARTICLE *GenDebIndexRadialStar(DEBRISKEY *key, DEBRIS_INFO *effect,
                                      float time);
// GLOBAL: LEGOBATMAN 0x0095deec
DEBRISGENERATOR g_gensorttab_95deec[13] = {(debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndex, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))FUN_0055cbf0, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))FUN_0055cbf0, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))FUN_0055cbf0, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))FUN_0055cbf0, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))FUN_0055cbf0, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexRadial, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexRadialRotor, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexSpheroid, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexBounceY, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexBounceXZ, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexImprovedRadial, (debris_particle_s *(*)(debris_key_s *, debris_info_s *, float))GenDebIndexRadialStar};
void FUN_0055cc10(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosRev(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle);
void FUN_0055cc80(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void FUN_0055cca0(DEBRISKEY *key, DEBRIS_INFO *effect,
                  DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosRevTree(DEBRISKEY *key, DEBRIS_INFO *effect,
                                DEBRISPARTICLE *particle);
void GenDebMomAdjFromPosAll(DEBRISKEY *key, DEBRIS_INFO *effect,
                            DEBRISPARTICLE *particle);
// GLOBAL: LEGOBATMAN 0x0095df20
DEBRISMOMENTUMADJUSTER g_gencodetab_95df20[7] = {0, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))FUN_0055cc10, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))GenDebMomAdjFromPosRev, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))FUN_0055cc80, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))FUN_0055cca0, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))GenDebMomAdjFromPosRevTree, (void (*)(debris_key_s *, debris_info_s *, debris_particle_s *))GenDebMomAdjFromPosAll};

#define DEB5_RETURN()                                                          \
  {                                                                            \
    effecttypes[effect_index].disabled = 0;                                    \
    return;                                                                    \
  }

// FUNCTION: LEGOBATMAN 0x0057c890
extern "C" void AddVariableShotDebrisEffectTimed5(
    i32 effect_index, NUVEC *position, NUVEC *momentum, NUVEC *position_delta,
    i32 count, f32 duration, NUMTX *emitter_orientation,
    NUMTX *particle_orientation, u16 render_priority, i8 timed_flags) {
  DEBRIS_INFO *effect;
  f32 distance = 1.0f;
  f32 thinning;
  f32 emission_interval;
  f32 rate;
  f32 now;
  f32 end_time;
  f32 emission_time;
  f64 first_emission_time;
  f32 emission_epoch;
  i32 panel_time;
  i32 emission_count;
  i32 i;
  i32 j;
  i32 particle;
  i32 particle_count;
  i32 particle_key_slot;
  DEBRISKEY *key;
  i32 required_chunks;
  i32 new_chunk_count;
  i32 new_key_index;
  DEBRISPARTICLE *generated;
  i32 chunk_index;
  DEBRIS_CHUNK_CONTROL *control;
  DEBRIS_CHUNK_CONTROL **stack;
  debris_particle_chunk_s *last_chunk;

  if (debris_suspended != 0 || update_debris_enabled == 0 ||
      effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
    return;
  }
  DebrisInfoLock(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    DEB5_RETURN();
  }
  if (count == -1) {
    count = effect->frequency;
  }
  if (count <= 0) {
    DEB5_RETURN();
  }
  if (effect->time_group != 4) {
    distance = CameraEmitterDistance(position);
    if (distance < effect->cut_on ||
        (effect->clip_extent > 0.0f && effect->clip_extent <= distance)) {
      DEB5_RETURN();
    }
  }
  thinning = forced_debris_thinning != 0
                 ? debris_thinning_level
                 : NuFmin(effect->thinning, debris_thinning_level);
  rate = NuFdiv((f32)count, thinning);
  if (rate < 4.0f) {
    thinning = NuFmax(1.0f, NuFdiv((f32)count, 4.0f));
  }
  rate = NuFdiv((f32)count, thinning);
  emission_interval = NuFdiv(1.0f, rate);
  if (emitter_orientation == NULL) {
    emitter_orientation = &numtx_identity;
  }
  if (particle_orientation == NULL) {
    particle_orientation = &numtx_identity;
  }
  if (effect->time_group == 4) {
    now = panelglobaltime;
    panel_time = 1;
  } else {
    now = globaltime;
    panel_time = 0;
  }
  end_time = now + duration;
  emission_epoch = (i32)NuFdiv(now, emission_interval) * emission_interval;
  first_emission_time = emission_epoch + emission_interval;
  emission_count = 0;
  emission_time = first_emission_time;
  i = 0;
  while (emission_time <= end_time && ++i < 100) {
    ++emission_count;
    emission_time += emission_interval;
  }
  if (emission_count == 0) {
    DEB5_RETURN();
  }
  particle_count = emission_count * (effect->trail_count + 1);
  key = NULL;
  particle_key_slot = -1;
  for (i = 0; i < 8; ++i) {
    if (effect->particle_keys[i] != -1) {
      key = &debkeydata[effect->particle_keys[i]];
      if (effect->particle_type == 7) {
        if (key->particle_count + particle_count <= 0x180) {
          particle_key_slot = i;
          break;
        }
      } else if (key->particle_count + particle_count <= 0x400) {
        particle_key_slot = i;
        break;
      }
    } else if (freedebkeyptr < maxdebkeys) {
      new_key_index = DebAlloc();
      effect->particle_keys[i] = (i16)new_key_index;
      key = &debkeydata[(i16)new_key_index];
      key->effect_index = (i16)effect_index;
      key->finite_count = 0;
      key->generator = g_gensorttab_95deec[effect->generator_type];
      key->momentum_adjuster =
          g_gencodetab_95df20[effect->momentum_adjustment_type];
      key->effect_orientation = *particle_orientation;
      key->effect_orientation.m30 = 0.0f;
      key->effect_orientation.m31 = 0.0f;
      key->effect_orientation.m32 = 0.0f;
      DebrisEmitterPos(effect->particle_keys[i], 0.0f, 0.0f, 0.0f);
      key->render_priority = render_priority;
      key->timed_flags = timed_flags;
      particle_key_slot = i;
      break;
    }
  }
  if (key == NULL) {
    DEB5_RETURN();
  }
  key->cutoff_distance = distance;
  if (effect->particle_type == 7) {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 12) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 11) / 12;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptrg + new_chunk_count >= debrischunksglass) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunksglass[freedebchkptrg];
        ++freedebchkptrg;
        for (particle = 0; particle < 12; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunks + debrischunksglass; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            AddChunkToRenderStack(
                &ParticleChunkToRender[j],
                &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  } else {
    if (particle_count + key->particle_count >
        key->allocated_chunk_count * 32) {
      if (key->allocated_chunk_count < 0) {
        key->allocated_chunk_count = 0;
      }
      required_chunks = (particle_count + key->particle_count + 31) / 32;
      new_chunk_count = required_chunks - key->allocated_chunk_count;
      if (freedebchkptr + new_chunk_count >= debrischunks) {
        DEB5_RETURN();
      }
      if (required_chunks > 32) {
        DEB5_RETURN();
      }
      for (i = 0; i < new_chunk_count; ++i) {
        key->particle_chunks[key->allocated_chunk_count] =
            freedebchunks[freedebchkptr];
        ++freedebchkptr;
        for (particle = 0; particle < 32; ++particle) {
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .start_time = 0.0f;
          key->particle_chunks[key->allocated_chunk_count]
              ->particles[particle]
              .inverse_lifetime = 32768.0f;
        }
        ++key->allocated_chunk_count;
      }
      key->allocated_chunk_count = (i16)required_chunks;
      LinkDmaParticalSets(key->particle_chunks, required_chunks);
      if (required_chunks == new_chunk_count) {
        for (j = 0; j < debrischunksglass + debrischunks; ++j) {
          if (NULL == ParticleChunkToRender[j].particle_chunk) {
            ParticleChunkToRender[j].particle_chunk = key->particle_chunks[0];
            ParticleChunkToRender[j].effect = effect;
            ParticleChunkToRender[j].key = key;
            ParticleChunkToRender[j].render_priority = render_priority;
            AddChunkToRenderStack(
                &ParticleChunkToRender[j],
                &ParticleChunkRenderStack[effect->time_group]);
            break;
          }
        }
      }
    }
  }
  key->particle_count += (i16)particle_count;
  if (momentum != NULL) {
    key->momentum.x = momentum->x;
    key->momentum.y = momentum->y;
    key->momentum.z = momentum->z;
  } else {
    key->momentum.x = 0.0f;
    key->momentum.y = 0.0f;
    key->momentum.z = 0.0f;
  }
  DebrisEmitterOrientationMtx(effect->particle_keys[particle_key_slot],
                              emitter_orientation);
  key->emission_epoch = emission_epoch;
  i = 0;
  emission_time = first_emission_time;
  while (emission_time <= end_time && ++i < 100) {
    if (position_delta != NULL) {
      NuVecAddScale(&key->emission_position, position, position_delta,
                    emission_time - end_time);
    } else {
      key->emission_position.x = position->x;
      key->emission_position.y = position->y;
      key->emission_position.z = position->z;
    }
    key->emission_time = emission_time;
    generated = key->generator(key, effect, emission_time);
    if (effect->process_spheres != 0 && i == 1 && generated != NULL) {
      DebrisProcessSpheres(generated, emission_time, effect, key, 1);
    }
    emission_time = emission_interval + key->emission_epoch;
  }
  FUN_0055bb40();
  if (key->controlled_chunk_count < key->allocated_chunk_count) {
    for (chunk_index = key->controlled_chunk_count;
         chunk_index < key->allocated_chunk_count; ++chunk_index) {
      if (freechunkcontrolsptr < (debrischunks + debrischunksglass) * 2) {
        freechunkcontrols[freechunkcontrolsptr]->particle_chunk =
            key->particle_chunks[chunk_index];
        freechunkcontrols[freechunkcontrolsptr]->expiry_time =
            now + effect->particle_lifetime +
            (f32)effect->trail_count * effect->trail_time;
        freechunkcontrols[freechunkcontrolsptr]->active = 1;
        freechunkcontrols[freechunkcontrolsptr]->owner = key;
        AddChunkControlToStack(freechunkcontrols[freechunkcontrolsptr],
                               &debris_chunk_control_stack[panel_time]);
        ++freechunkcontrolsptr;
        ++key->controlled_chunk_count;
      }
    }
  }
  if (key->controlled_chunk_count == key->allocated_chunk_count) {
    stack = &debris_chunk_control_stack[panel_time];
    control = *stack;
    if (control != NULL) {
      last_chunk = key->particle_chunks[key->allocated_chunk_count - 1];
      do {
        if (control->particle_chunk == last_chunk) {
          RemoveChunkControlFromStack(control, stack);
          control->expiry_time = now + effect->particle_lifetime +
                                 (f32)effect->trail_count * effect->trail_time;
          AddChunkControlToStack(control, stack);
          break;
        }
        control = control->next;
      } while (control != NULL);
    }
  }
  g_unk00a28c74 = 0;
  key->previous_particle_count = key->particle_count;
  key->previous_allocated_chunk_count = key->allocated_chunk_count;
  DEB5_RETURN();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d450
void AddVariableShotDebrisEffectMtx4(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation, u16 priority,
                                     i8 flags) {
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, g_debrisSetterF32,
      emitter_orientation, particle_orientation, priority, flags);
}

struct DebrisTabEntry {
  char pad0[0x2e];
  i8 particle_type;
};
struct debris_info_s;
extern debris_info_s **debtab;

// FUNCTION: LEGOBATMAN 0x0057d4a0
extern "C" void AddVariableShotDebrisEffectTimed3(i32 effect, NUVEC *position,
                                                  NUVEC *momentum, i32 count,
                                                  f32 time,
                                                  NUMTX *emitter_orientation,
                                                  NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || ((DebrisTabEntry **)debtab)[effect] == NULL) {
    return;
  }
  switch (((DebrisTabEntry **)debtab)[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(effect, position, momentum, NULL, count,
                                    time, emitter_orientation,
                                    particle_orientation, priority, 0);
}

// FUNCTION: LEGOBATMAN 0x0057d520
void AddVariableShotDebrisEffectMtx3(i32 effect, NUVEC *position,
                                     NUVEC *momentum, i32 count,
                                     NUMTX *emitter_orientation,
                                     NUMTX *particle_orientation) {
  u16 priority;
  if (effect < 0 || ((DebrisTabEntry **)debtab)[effect] == NULL) {
    return;
  }
  switch (((DebrisTabEntry **)debtab)[effect]->particle_type) {
  case 2:
    priority = 40000;
    break;
  case 3:
    priority = 30000;
    break;
  case 7:
    priority = 10000;
    break;
  default:
    priority = 20000;
    break;
  }
  AddVariableShotDebrisEffectTimed5(
      effect, position, momentum, NULL, count * 30, g_debrisSetterF32,
      emitter_orientation, particle_orientation, priority, 0);
}

struct nuvec_s;
// GLOBAL: LEGOBATMAN 0x00ad3b60
nuvec_s nuvec_zero;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d5a0
extern "C" void AddVariableShotDebrisEffectTimed1(i32 effect, NUVEC *position,
                                                  i32 count, f32 time,
                                                  i16 z_rotation,
                                                  i16 y_rotation,
                                                  NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectTimed3(effect, position, (NUVEC *)&nuvec_zero,
                                    count, time, (NUMTX *)m,
                                    particle_orientation);
}

// FUNCTION: LEGOBATMAN 0x0057d600
void AddVariableShotDebrisEffectRot(i32 effect, NUVEC *position, i32 count,
                                    i16 rot_z, i16 rot_y,
                                    NUMTX *particle_orientation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, rot_z);
  NuMtxRotateYInline(m, rot_y);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, particle_orientation);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d660
extern "C" void AddVariableShotDebrisEffect(i32 effect, NUVEC *position,
                                            i32 count, i16 z_rotation,
                                            i16 y_rotation) {
  f32 m[16];
  NuMtxCopyInline(m, (f32 *)&vumtx_identity);
  NuMtxRotateZInline(m, z_rotation);
  NuMtxRotateYInline(m, y_rotation);
  AddVariableShotDebrisEffectMtx3(effect, position, (NUVEC *)&nuvec_zero, count,
                                  (NUMTX *)m, NULL);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d6b0
i32 AddScaledVariableShotDebrisEffect(i32 effect, NUVEC *position, i32 count,
                                      f32 time, i16 z_rotation, i16 y_rotation,
                                      f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, NULL);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d700
i32 AddScaledVariableShotDebrisEffect1(i32 effect, NUVEC *position, i32 count,
                                       f32 time, i16 z_rotation, i16 y_rotation,
                                       NUMTX *orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed1(scaled, position, count, time, z_rotation,
                                      y_rotation, orientation);
  }
  return scaled;
}

// FUNCTION: LEGOBATMAN 0x0057d750
i32 AddScaledVariableShotDebrisEffect2(i32 effect, NUVEC *position, i32 count,
                                       f32 time, NUMTX *emitter,
                                       NUMTX *particle, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, &nuvec_zero, count,
                                      time, emitter, particle);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d7a0
i32 AddScaledVariableShotDebrisEffect3(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed3(scaled, position, momentum, count, time,
                                      emitter_orientation,
                                      particle_orientation);
  }
  return scaled;
}

// FUNCTION: LEGOBATMAN 0x0057d7f0
i32 AddScaledVariableShotDebrisEffect4(i32 effect, NUVEC *position,
                                       NUVEC *momentum, i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(scaled, position, momentum, NULL, count,
                                      time, emitter_orientation,
                                      particle_orientation, priority, flags);
  }
  return scaled;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057d850
i32 AddScaledVariableShotDebrisEffect5(i32 effect, NUVEC *position,
                                       NUVEC *momentum, NUVEC *position_delta,
                                       i32 count, f32 time,
                                       NUMTX *emitter_orientation,
                                       NUMTX *particle_orientation,
                                       u16 priority, i8 flags, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddVariableShotDebrisEffectTimed5(
        scaled, position, momentum, position_delta, count, time,
        emitter_orientation, particle_orientation, priority, flags);
  }
  return scaled;
}

void FUN_0055bb80(i32 index);
i32 DebAlloc(void);
void DebrisEmitterPos(i32 handle, f32 x, f32 y, f32 z);
void DebrisStartOffset(i32 handle, f32 offset);




// FUNCTION: LEGOBATMAN 0x0057d8b0
void AddDebrisEffect(i32 *handle, i32 effect_index, f32 x, f32 y, f32 z) {
  i32 i;
  DEBRIS_INFO *effect;
  i32 newly_allocated;
  i32 key_index;
  f32 now;
  newly_allocated = 0;
  if (effect_index == -1 || effect_index == 0 || effect_index >= debinf_count) {
    return;
  }
  DebrisInfoLock(effect_index);
  effect = debtab[effect_index];
  if (effect == NULL) {
    effecttypes[effect_index].disabled = 0;
    return;
  }

  if (*handle == -1) {
    *handle = DebAlloc();
    newly_allocated = 1;
  }
  key_index = *handle;
  if (key_index == -1) {
    effecttypes[effect_index].disabled = 0;
    return;
  }

  now = effect->time_group == 4 ? panelglobaltime : globaltime;
  FUN_0055bb80(key_index);
  debkeydata[key_index].effect_index = (i16)(effect_index);
  debkeydata[key_index].finite = 0;
  DebrisStartOffset(key_index, effect->emission_start_offset);
  debkeydata[key_index].generator = g_gensorttab_95deec[effect->generator_type];
  debkeydata[key_index].momentum_adjuster =
      g_gencodetab_95df20[effect->momentum_adjustment_type];
  debkeydata[key_index].finite_count = 0;
  debkeydata[key_index].emitter_rotation_x = 0;
  debkeydata[key_index].emitter_rotation_y = 0;
  debkeydata[key_index].sphere_index = 0;
  debkeydata[key_index].sphere_next_time = 0.0f;
  for (i = 0; i < debtab[effect_index]->process_spheres; ++i) {
    debkeydata[key_index].process_spheres[i].time = -1.0f;
  }
  debkeydata[key_index].emission_position.x = 0.0f;
  debkeydata[key_index].emission_position.y = 0.0f;
  debkeydata[key_index].emission_position.z = 0.0f;
  debkeydata[key_index].momentum.x = 0.0f;
  debkeydata[key_index].momentum.y = 0.0f;
  debkeydata[key_index].momentum.z = 0.0f;
  debkeydata[key_index].emitter_momentum.x = 0.0f;
  debkeydata[key_index].emitter_momentum.y = 0.0f;
  debkeydata[key_index].emitter_momentum.z = 0.0f;
  debkeydata[key_index].portal_room = -1;
  debkeydata[key_index].orientation_flags = 7;
  debkeydata[key_index].gscene = NULL;
  debkeydata[key_index].orientation_dirty = 0.0f;
  debkeydata[key_index].cutoff_distance = 999999.0f;
  debkeydata[key_index].process_collision_sound = 0;
  debkeydata[key_index].last_update_time = now;
  debkeydata[key_index].runtime_created = 1;
  debkeydata[key_index].user_data = NULL;
  debkeydata[key_index].custom_facing = 0;
  if (debkeydata[key_index].emission_end_time < now) {
    debkeydata[key_index].emission_epoch =
        debkeydata[key_index].emission_end_time;
  } else {
    debkeydata[key_index].emission_epoch = now;
  }
  debkeydata[key_index].emission_disabled = 0;

  switch (effect->particle_type) {
  case 3:
    debkeydata[key_index].render_priority = 40000;
    break;
  case 7:
    debkeydata[key_index].render_priority = 20000;
    break;
  case 2:
    debkeydata[key_index].render_priority = 50000;
    break;
  default:
    debkeydata[key_index].render_priority = 30000;
    break;
  }
  for (i = 0; i < 4; ++i) {
    debkeydata[key_index].collision_timers[i] = 9999;
    if (effect->sound_data[i * 3] != -1 && effect->sound_data[i * 3] != 9998) {
      if (effect->sound_data[i * 3 + 1] == 4 ||
          effect->sound_data[i * 3 + 1] == 3) {
        debkeydata[key_index].collision_timers[i] = 1;
      }
      debkeydata[key_index].process_collision_sound = 1;
    }
  }
  DebrisEmitterPos(key_index, x, y, z);
  DebrisEmitterOrientation(key_index, 0, 0, 0);
  DebrisOrientation(key_index, 0, 0);
  DebrisReflectionOrientation(key_index, 0, 0, 0, 0.9f);
  DebrisSetTrigger(key_index, 0, -1, 0);
  if (newly_allocated) {
    AddDebrisEffectToStack(debkeydata + key_index);
  }
  debkeydata[key_index].allocation_locked = 0;
  effecttypes[effect_index].disabled = 0;
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x00674bd0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

// GLOBAL: LEGOBATMAN 0x00ad2a50
extern GameThingManager *g_sfxThingManager;

inline ThingManager::~ThingManager() {}

// FUNCTION: LEGOBATMAN 0x00674bf0
GameThingManager::GameThingManager() { g_sfxThingManager = this; }

// FUNCTION: LEGOBATMAN 0x00674c10
GameThingManager::~GameThingManager() { g_sfxThingManager = 0; }

// FUNCTION: LEGOBATMAN 0x00674c30
void Unk_00674c30(void) {}

// FUNCTION: LEGOBATMAN 0x00674c40
void Unk_00674c40(void) {}

// FUNCTION: LEGOBATMAN 0x00674c50
void GameThingManager_Create(void) {
  g_sfxThingManager = new GameThingManager();
}

// SYNTHETIC: LEGOBATMAN 0x00674cd0 GameThingManager::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x00674d00
void Unk_00674d00(void) {}

struct Unk675ab0B {
  char pad0[0x24];
  char *p24;
};
struct Unk675ab0Obj {
  char pad0[0x50];
  int *p50;
  Unk675ab0B *p54;
};

i32 RotDiff(u16 current, u16 target);
extern f32 FRAMETIME;

// FUNCTION: LEGOBATMAN 0x006756d0
static void Unk_006756d0(char *obj, NUVEC *in, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  NUVEC c;
  i32 d = RotDiff(*(u16 *)(obj + 0x15aa), *(u16 *)(obj + 0x246));
  a = *in;
  NuVecSub(&b, &a, (NUVEC *)(obj + 0x5c));
  NuVecRotateY(&c, &b, -d);
  NuVecAdd(&c, &c, (NUVEC *)(obj + 0x8c));
  NuVecSub(&b, &a, &c);
  NuVecScale(&b, &b, 1.0f / FRAMETIME);
  out->x -= b.x;
  out->z -= b.z;
}

// FUNCTION: LEGOBATMAN 0x00675ab0
int FUN_00675ab0(Unk675ab0Obj *obj, void **out, int *flags, f32 *vals,
                 int count) {
  int n = 0;
  int j = 0;
  int off = 0x38;
  do {
    if (n >= count)
      break;
    char *d = obj->p54->p24;
    int idx = d[j + 0x30];
    if (idx == -1)
      break;
    if (obj->p50[idx + 5] != 0) {
      out[n] = (char *)obj + idx * 64 + 0xbc8;
      if (flags)
        flags[n] = (unsigned char)obj->p54->p24[j + 0x34];
      if (vals)
        vals[n] = *(f32 *)(obj->p54->p24 + off);
      n++;
    }
    j++;
    off += 4;
  } while (off < 0x48);
  return n;
}

struct Obj0065cc10;
// GLOBAL: LEGOBATMAN 0x009605a8
extern i32 g_unk009605a8;
// GLOBAL: LEGOBATMAN 0x009605ac
extern i32 g_unk009605ac;
// GLOBAL: LEGOBATMAN 0x00960574
extern i32 g_unk00960574;
// GLOBAL: LEGOBATMAN 0x00960528
extern i32 LEGOCONTEXT_SPECIALMOVE;
// GLOBAL: LEGOBATMAN 0x0093648c
extern u16 g_unk0093648c;
// GLOBAL: LEGOBATMAN 0x00aca588
extern i32 g_unk00aca588;
// GLOBAL: LEGOBATMAN 0x009623b4
extern u32 g_unk009623b4;
i32 ClimbType_Allowed(void *obj, u32 type);
extern "C" i32 NewRayCastGetImpactTerrainType(void);
extern "C" void PlatOnOff(i32 index, i32 enabled);
void FUN_00643e20(char *obj, f32 *out, f32 *add);

// Vehicle/beast/cannon contact pass: gathers up to 8 contact points (the held
// object, the grabbed item, the linked object's hit points) and pushes the
// object away from each one with a ray cast.
struct GameObject_s;
// FUNCTION: LEGOBATMAN 0x00675b60
void FUN_00675b60(GameObject_s *obj_, i32 a2, i32 a3, i32 a4) {
  char *obj = (char *)obj_;
  f32 vals[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *ptrs[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 flags[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  i32 kind[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  void *list2[3] = {obj, 0, 0};
  i32 count2 = 1;
  i32 n;
  NUVEC v, d, nrm, hit, out;
  NUVEC points[8];
  f32 t;

  if (*(u8 *)(obj + 0x258) == 0 || *(u8 *)(obj + 0x254) == 0)
    return;
  n = 0;
  signed char hold = *(signed char *)(obj + 0x9db);
  if (hold != -1 && (hold == g_unk009605a8 || hold == g_unk009605ac))
    return;
  if (a3 != 0) {
    if (!(*(u8 *)(obj + 0x1fc) & 0x80))
      return;
    if (g_unk00960574 == -1 || hold != g_unk00960574)
      return;
    signed char s =
        *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x214);
    if (s == -1 || (*(i32 **)(obj + 0x50))[s + 5] == 0)
      return;
    vals[0] = 0.075f;
    ptrs[0] = obj + s * 64 + 0xbc8;
    flags[0] = 1;
    n = 1;
  } else if (a2 != 0) {
    FUN_00643e20(obj, &out.x, &points[0].x);
    vals[0] = 0.1f;
    ptrs[0] = &points[0];
    flags[0] = 1;
    n = 1;
  } else {
    if (a4 != 0 ||
        ((*(u8 *)(obj + 0x1fc) & 0x80) && LEGOCONTEXT_SPECIALMOVE != -1 &&
         hold == LEGOCONTEXT_SPECIALMOVE && *(u8 *)(obj + 0x9d9) != -1)) {
      char *held = *(char **)(obj + 0x9a8);
      if (held != 0 && (*(u8 *)(held + 0x1310) & 0x20)) {
        i32 s = *(signed char *)(*(char **)(*(char **)(held + 0x54) + 0x24) +
                                 0x214);
        if (s != -1 && (*(i32 **)(held + 0x50))[s + 5] != 0) {
          vals[0] = 0.125f;
          ptrs[0] = held + s * 64 + 0xbc8;
          flags[0] = 3;
          n = 1;
        }
      }
      list2[1] = held;
      count2 = 2;
    }
  }
  if ((*(u8 *)(obj + 0x1fc) & 0x80) &&
      *(u16 *)(obj + 0x15b0) == g_unk0093648c && g_unk00aca588 != 0) {
    if (*(u8 **)(obj + 0x114c) != 0 && (*(u8 **)(obj + 0x114c))[0] != 0 &&
        *(f32 *)(*(u8 **)(obj + 0x114c) + 8) >= 0.4f) {
      for (i32 k = 0; k < (*(u8 **)(obj + 0x114c))[0]; k++) {
        if (n < 8) {
          ptrs[n] = *(u8 **)(obj + 0x114c) + (n * 3 + 15) * 4;
          vals[n] = 0.0f;
          flags[n] = 2;
          kind[n] = 1;
          n++;
        }
      }
    }
  }
  if (*(i32 *)(obj + 0x1164) != 0 && *(void **)(obj + 0x1160) != 0)
    list2[count2++] = *(void **)(obj + 0x1160);
  n += FUN_00675ab0((Unk675ab0Obj *)obj, ptrs + n, flags + n, vals + n, 8 - n);
  for (i32 i = 0; i < n; i++) {
    char *p = (char *)ptrs[i];
    if ((f32)kind[i] <= 0.0f)
      kind[i] = 3;
    if (p == 0)
      continue;
    i32 mode = 1;
    if (*(i16 *)(obj + 0x15bc) != -1) {
      signed char s =
          *(signed char *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x222);
      if (s != -1 && (*(i32 **)(obj + 0x50))[s + 5] != 0)
        mode = 0x21;
    }
    PushAway((NUVEC *)p, vals[i], 0, 0, 0, (i32)list2, count2, 2.0f, mode);
    if (flags[i] == 0)
      continue;
    if (!(*(u8 *)(obj + 0x1fc) & 0x80) && !(*(u32 *)(obj + 0x1414) & 0x400) &&
        !(*(u32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0x14c) &
          0x1000)) {
      if (*(i32 *)(obj + 0x1164) != 2 || *(i32 *)(obj + 0x1160) == 0)
        continue;
    }
    i32 flat;
    if (flags[i] == 1) {
      v = *(NUVEC *)(obj + 0x80);
      if (*(f32 *)(obj + 0x21c) != 2000000.0) {
        f32 half = vals[i] * 0.5;
        if (((NUVEC *)p)->y - half < *(f32 *)(obj + 0x21c))
          continue;
      }
      flat = 0;
    } else {
      v.x = *(f32 *)(obj + 0x80);
      v.y = flags[i] == 4 ? ((NUVEC *)p)->y : *(f32 *)(obj + 0x84);
      flat = 1;
      v.z = *(f32 *)(obj + 0x88);
    }
    NuVecSub(&d, (NUVEC *)p, &v);
    if (flat)
      d.y = 0.0f;
    NuVecNorm(&nrm, &d);
    NuVecScale(&nrm, &nrm, vals[i]);
    NuVecAdd(&d, &d, &nrm);
    u16 plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 0);
    if (NewRayCastScaleYMask(&v, &d, 0.0f, 1.0f, 0, g_unk009623b4 | 0x1f)) {
      NuVecAdd(&hit, &v, &d);
      t = (f32)kind[i];
      if (a3 != 0) {
        if (ClimbType_Allowed(obj, NewRayCastGetImpactTerrainType()) != 0)
          continue;
        t = Obj_GetAnimSpeed((Obj0065cc10 *)obj) /
            *(f32 *)(*(char **)(*(char **)(obj + 0x54) + 0x24) + 0xb0) * 1.25;
      }
      char *who = obj;
      if (*(i32 *)(obj + 0x1164) == 2 && *(char **)(obj + 0x1160) != 0)
        who = *(char **)(obj + 0x1160);
      PushAway(&hit, 10.0f, 0, 0, (i32)who, 0, 0, t, 0x41);
    }
    plat = *(u16 *)(obj + 0x15bc);
    if (plat != 0xffff)
      PlatOnOff((i16)plat, 1);
  }
}

void PlaySfxByIdEx(i32 sfx_id, nuvec_s *position, f32 volume, f32 pitch);

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005797f0
void PlaySfxById(i32 sfx_id, nuvec_s *position) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, 1.0f);
}

// PlaySfxByIdEx with pitch 1 (Mac PlaySfxByIdAndSetVolume)
// FUNCTION: LEGOBATMAN 0x00579810
void PlaySfxByIdAndSetVolume(i32 sfx_id, nuvec_s *position, f32 volume) {
  PlaySfxByIdEx(sfx_id, position, volume, 1.0f);
}

// PlaySfxByIdEx with volume 1 (Mac PlaySfxByIdAndSetPitch)
// FUNCTION: LEGOBATMAN 0x00579840
void PlaySfxByIdAndSetPitch(i32 sfx_id, nuvec_s *position, f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, 1.0f, pitch);
}

// FUNCTION: LEGOBATMAN 0x00579870
void PlaySfxByIdAndSetVolumeAndPitch(i32 sfx_id, nuvec_s *position, f32 volume,
                                     f32 pitch) {
  PlaySfxByIdEx(sfx_id, position, volume, pitch);
}

// from saga legoapi/audio/sfx.cpp
// FUNCTION: LEGOBATMAN 0x005798a0
void PlaySfx(char *name, struct nuvec_s *position) {
  i32 sfx_id = GetSfxId(name);
  if (sfx_id != -1) {
    PlaySfxById(sfx_id, position);
  }
}

// FUNCTION: LEGOBATMAN 0x00675430
void LoadSpecialSfxFile(WORLDINFO *world) {
  char path[256];
  sprintf(path, "%s.sfx", world->config_file);
  if (NuFileExists(path)) {
    SpecialSfxLoad(path, (SpecialSfxWorld *)world);
  }
}

typedef struct CHARPIVOT_s {
  i16 action;       // 0x00
  i16 locator;      // 0x02
  f32 start_frame;  // 0x04
  f32 end_frame;    // 0x08
  i16 character_id; // 0x0c
  u16 pad;
} CHARPIVOT;

// GLOBAL: LEGOBATMAN 0x00ad2a54
static CHARPIVOT *CharPivot;

#include "anim_unk.h"

struct Unk6757a0Ctx {
  char pad0[0xa8];
  f32 fa8;
  char padac[4];
  f32 fb0;
  char padb4[0x13c - 0xb4];
  u32 flags;
  char pad140[0x20c - 0x140];
  signed char loc0;
  signed char loc1;
  char pad20e[0x230 - 0x20e];
  u8 state;
};
struct Unk6757a0Data {
  char pad0[0x24];
  Unk6757a0Ctx *ctx;
};
// FUNCTION: LEGOBATMAN 0x006757a0
void FUN_006757a0(char *obj, NUVEC *out) {
  NUVEC a;
  NUVEC b;
  f32 bb[12];
  i32 s;
  f32 t;
  i32 k;
  if (*(u16 *)(obj + 0x246) == *(u16 *)(obj + 0x15aa)) {
    return;
  }
  s = 0;
  if (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state != 0 &&
      (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->flags & 0x200000) != 0) {
    Unk631040((Unk631040Obj *)obj, 0, (nuvec_s *)bb);
    b.x = (bb[0] + bb[3]) * 0.5;
    s = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->state;
    b.z = (bb[2] + bb[5]) * 0.5;
    a.x = (bb[6] + bb[9]) * 0.5;
    a.z = (bb[8] + bb[11]) * 0.5;
  } else {
    k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc0;
    if (k != -1) {
      if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) == 0) {
        return;
      }
      if ((obj[0x1310] & 0x20) == 0) {
        return;
      }
      a.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
      s = 2;
      a.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      b = a;
      k = ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->loc1;
      if (k != -1 && *(i32 *)(*(char **)(obj + 0x50) + 0x14 + k * 4) != 0) {
        b.x = *(f32 *)(obj + k * 0x40 + 0xbc8);
        s = 4;
        b.z = *(f32 *)(obj + k * 0x40 + 0xbd0);
      }
    }
  }
  if (s != 0) {
    if (s == 1) {
      t = 0.5f;
    } else if (s == 2) {
      t = 0.0f;
    } else if (s == 3) {
      t = 1.0f;
    } else {
      t = (NuFsqrt(*(f32 *)(obj + 0x68) * *(f32 *)(obj + 0x68) +
                   *(f32 *)(obj + 0x70) * *(f32 *)(obj + 0x70)) -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8) /
          (((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fb0 -
           ((Unk6757a0Data *)*(char **)(obj + 0x54))->ctx->fa8);
      t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
      if (s == 5) {
        t = 1.0f - t;
      }
    }
    a.x = t * (b.x - a.x) + a.x;
    a.z = a.z + (b.z - a.z) * t;
    Unk_006756d0(obj, &a, out);
  }
  if (s == 0) {
    if (CharPivot != 0) {
      CHARPIVOT *e = CharPivot;
      if (e->character_id != -1) {
        for (;;) {
          if (*(i16 *)(obj + 0x15b0) == e->character_id) {
            if (e->action == -1) {
              break;
            }
            f32 *f = AnimPlaying((ANIMPACKET_s *)(obj + 8), e->action, 1, 1);
            if (f != 0 && *f >= e->start_frame && *f <= e->end_frame) {
              break;
            }
          }
          e++;
          if (e->character_id == -1) {
            return;
          }
        }
        if (e->locator == -1) {
          u16 v = *(u16 *)(obj + 0x15aa);
          *(u16 *)(obj + 0x246) = v;
          *(u16 *)(obj + 0x5a) = v;
          *(u16 *)(obj + 0x58) = v;
          return;
        }
        if (*(i32 *)(*(char **)(obj + 0x50) + 0x14 + e->locator * 4) != 0 &&
            (obj[0x1310] & 0x20) != 0) {
          Unk_006756d0(obj, (NUVEC *)(obj + e->locator * 0x40 + 0xbc8), out);
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x006754c0
void CharPivot_Init(char *file, VARIPTR *buf) {
  i32 count = 0;
  CharPivot = 0;
  if (file == 0)
    return;
  NUFPAR *parser = NuFParCreate(file);
  if (parser == 0)
    return;
  buf->addr = (buf->addr + 3) & ~3;
  CharPivot = (CHARPIVOT *)buf->addr;
  while (NuFParGetLine(parser)) {
    CharPivot[count].start_frame = 0.0f;
    CharPivot[count].end_frame = 0.0f;
    CharPivot[count].character_id = -1;
    CharPivot[count].action = -1;
    CharPivot[count].locator = -1;
    while (NuFParGetWord(parser)) {
      if (NuStrICmp(parser->word_buf, "character") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].character_id = CharIDFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "action") == 0) {
        if (NuFParGetWord(parser))
          CharPivot[count].action = ActionFromName(parser->word_buf);
      } else if (NuStrICmp(parser->word_buf, "locator") == 0) {
        i32 locator = NuFParGetInt(parser);
        if (locator >= 0 && locator < 20)
          CharPivot[count].locator = locator;
      } else if (NuStrICmp(parser->word_buf, "start_frame") == 0) {
        CharPivot[count].start_frame = NuFParGetFloat(parser);
      } else if (NuStrICmp(parser->word_buf, "end_frame") == 0) {
        CharPivot[count].end_frame = NuFParGetFloat(parser);
      }
    }
    if (CharPivot[count].character_id != -1 && CharPivot[count].action != -1)
      count++;
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)parser);
  if (count > 0) {
    CharPivot[count].character_id = -1;
    buf->addr += (count + 1) * sizeof(CHARPIVOT);
  } else {
    CharPivot = 0;
  }
}

#include "../batman/worldmap.h"

// GLOBAL: LEGOBATMAN 0x009c5a00
extern i32 g_unk009c5a00;
// GLOBAL: LEGOBATMAN 0x00968c74
f32 g_unk00968c74 = 4.0f;

// FUNCTION: LEGOBATMAN 0x00679ca0
void WorldMapBase::InitializePerm(char *name, variptr_u *buffer,
                                  variptr_u *buffer_end) {
  fade_end = 1.0f;
  alpha = 1.0f;
  fade_duration = 2.0f;
  pointer_pos.y = 0.5f;
  pointer_pos.x = 0.5f;
  pointer_pos.z = 0.0f;
  mode = 0;
  fade_mode = 0;
  LoadSettings(name);
  InteractiveDisplay::InitializePerm(name, buffer, buffer_end);
  mtl974 =
      DynamicMaterialManager::m_oSingleton.GetMaterial_Internal(NULL, NULL, 2);
  f34c = 0.005f;
  if (g_unk009c5a00)
    f350 = g_unk00968c74;
  else
    f350 = g_unk00968c74 * 0.5;
  pointer_scene = NULL;
  memset(pointer_mtls, 0, sizeof(pointer_mtls) + sizeof(angles));
  active = 1;
}

// FUNCTION: LEGOBATMAN 0x00678ef0
void WorldMapBase::InitializeLevel(WORLDINFO_s *world) {
  nuhspecial_s special;
  InteractiveDisplay::InitializeLevel(world);
  if (NuStrICmp((char *)world, level_name) == 0) {
    pointer_scene = NULL;
    memset(pointer_mtls, 0, sizeof(pointer_mtls));
    i32 plane = NuMtlSetCurrentRenderPlane(3);
    pointer_scene = NuGScnRead(
        &world->buf104, world->bufEnd108,
        "stuff/interactivedisplay/worldmap/map_pointers/map_pointers.gsc");
    NuMtlSetCurrentRenderPlane(plane);
    for (i32 i = 0; i < 3; i++) {
      NuSpecialFind(pointer_scene, &special, GetPointerSpecialName(world, i),
                    0);
      if (NuSpecialExistsFn(&special))
        pointer_mtls[i] = NuSpecialGetMtl(&special, 0);
    }
  }
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_sfx_unk(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// gameapi/gameliball.cpp: placed by tools/new.py; file name unproven.


#include "../batman/game_deb_unk_vars.h"
#include "../nu2api/nucore/common.h"
#include "gamelib/terrain_init.h"
#include <stddef.h>

#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nuvec.h"
#include "../nu2api/numusic/numusic_types.h"
#include "gameapi_types.h"

#include "../batman/game_deb_unk_api.h"
#include "../batman/unk_0067b780_api.h"
#include "../nu2api/gamelib/unk_0067d2d0_api.h"
#include "../nu2api/nu3d/nucamera_gen_api.h"
#include "../nu2api/nu3d/nurndrstat_android_unk_api.h"
#include "../nu2api/nu3d/nu3d_includes_api.h"
#include "../nu2api/nu3d/pc/nutex_pc_api.h"
#include "../nu2api/nu3d/unk_006f3b70_api.h"
#include "../nu2api/numath/nufloat_unk_api.h"
#include "../nu2api/numath/nuvec_unk_api.h"
#include "../nu2api/nuportal_unk_api.h"
#include "edtools/edfile_unk_api.h"
#include "edtools/edtoolsall_plain_unk_api.h"
#include "gamelib/terrain_api.h"

void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count);

#include "../nu2api/numath/numtx.h"

#include "../nu2api/numusic/debris_types.h"

// TCS layout, from saga-pc legoapi/legoapi_types.h
typedef struct edpp_particle_s { // size 0x58
  NUVEC position;                // 0x00
  i32 effect_index;              // 0x0c
  i32 instance_id;               // 0x10
  i16 rotation_z;                // 0x14
  i16 rotation_y;                // 0x16
  i16 emitter_rotation_z;        // 0x18
  i16 emitter_rotation_y;        // 0x1a
  i16 emitter_rotation_x;        // 0x1c
  u8 unknown_01e[2];             // 0x1e
  f32 start_offset;              // 0x20
  char name[16];                 // 0x24
  i32 switch_type;               // 0x34
  i32 switch_id;                 // 0x38
  f32 switch_variable;           // 0x3c
  i16 reflection_rotation_z;     // 0x40
  i16 reflection_rotation_y;     // 0x42
  f32 reflection_offset;         // 0x44
  f32 reflection_bounce;         // 0x48
  i16 render_group;              // 0x4c
  u16 render_priority;           // 0x4e
  i8 dynamic_priority;           // 0x50
  i8 page;                       // 0x51
  i8 detail_levels;              // 0x52
  i8 facing_mode;                // 0x53
  i16 facing_rotation_x;         // 0x54
  i16 facing_rotation_y;         // 0x56
} EDPP_PARTICLE;

void DebrisSetRoomID(i32, struct NUGSCN_s *);

extern "C" struct NUGSCN_s *EdppPageScenes[8];

void DebrisReflectionOrientation(i32, i16, i16, f32, f32);

void DebrisSetTrigger(i32, i32, i32, f32);

void DebrisStartOffsetEx(struct debris_key_s *, f32);

debris_key_s *debkeydata;

void AddDebrisEffect(i32 *, i32, f32, f32, f32);

#include <string.h>
// GLOBAL: LEGOBATMAN 0x00a28cb0
i32 maxdebkeys;
// GLOBAL: LEGOBATMAN 0x00a0fa1c
Unk_00a0fa1c_s g_unk00a0fa1c;

// GLOBAL: LEGOBATMAN 0x00a2953c
i32 edgra_clumps_used;

// GLOBAL: LEGOBATMAN 0x00a29534
i32 edgra_ind_clumps_used;

// GLOBAL: LEGOBATMAN 0x00a29530
i32 *IndGrassClumpsUsed;

// GLOBAL: LEGOBATMAN 0x00a2951c
i32 EdgraMaxClumps;

// TCS layout, from saga-pc gameapi/edtools/edanim_internal.h

void edanimSoundPlace(i32 sound_index, NUVEC *position);

extern i32 edanim_sound_type;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057dd20
void AddRotatedDebrisEffect(i32 *handle, i32 effect, f32 x, f32 y, f32 z,
                            i16 rotation_x, i16 rotation_y) {
  AddDebrisEffect(handle, effect, x, y, z);
  DebrisEmitterOrientation(*handle, rotation_x, rotation_y, 0);
}

struct Unk57faSlot {
  i32 id;
  char pad4[0x2d0 - 4];
  i8 owner;
  char pad2d1[3];
};
// GLOBAL: LEGOBATMAN 0x009f7a10
extern i32 edanim_page_on[8];
struct edanim_param_s;
extern edanim_param_s AnimParams[64];
i32 edanim_params_used;
// GLOBAL: LEGOBATMAN 0x00a28ab8
extern i32 edanim_page_used[8];
extern i32 g_unk00a0f8cc[8];

struct DebrisKeyView {
  char pad0[0x186];
  u16 previous_particle_count;
  char pad188[6];
  u16 particle_count;
  char pad190[0x1c8 - 0x190];
  DebrisKeyView *previous;
};
struct debris_key_s;
struct debris_key_s;
debris_key_s *debris_keystack;

struct DsKey {
  char pad0[0x40];
  NUMTX effect_orientation;
  char pad80[0x100 - 0x80];
  void *chunks[32];
  char pad180[2];
  u16 effect_index;
  char pad184[4];
  i16 chunk_count;
  char pad18a[6];
  NUVEC position;
  char pad19c[0x300 - 0x19c];
  f32 dirty;
  char pad304[0x330 - 0x304];
};
struct DsCtl {
  void *chunk;
  char pad4[0xc];
  DsCtl *next;
};
struct DsEff {
  char pad0[0x2f1];
  u8 group;
  char pad2f2[0x3d0 - 0x2f2];
  i16 keys[8];
};
struct DsChunk {
  void *chunk;
  char pad4[4];
  void *key;
  NUMTX effect_orientation;
  char pad4c[0x64 - 0x4c];
};
extern i32 freechunkcontrolsptr;
struct debris_chunk_control_s;
extern debris_chunk_control_s **freechunkcontrols;
struct debris_render_chunk_s;
extern debris_render_chunk_s *ParticleChunkToRender;
i32 debrischunks = 256;
i32 debrischunksglass = 32;
struct debris_key_s;
extern debris_key_s *debkeydata;
struct debris_info_s;
debris_info_s **debtab;
extern debris_chunk_control_s *debris_chunk_control_stack[2];
void NuMtxMulR(NUMTX *m, NUMTX *m0, NUMTX *m1);

// GLOBAL: LEGOBATMAN 0x008513fc
f32 g_unk008513fc = 4.0f;
extern f32 globaltime;
f32 panelglobaltime;
f32 g_debrisSetterF32 = 0.016666668f;
f32 debris_thinning_level = 1.0f;
i32 forced_debris_thinning;
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);

// from saga-pc gameapi/gameliball.cpp DebrisPopulateInstance
// FUNCTION: LEGOBATMAN 0x0057dd70
void FUN_0057dd70(i32 handle, f32 duration) {
  if (duration < 0.0f || handle == -1)
    return;
  DEBRISKEY *key = (DEBRISKEY *)((DsKey *)debkeydata) + handle;
  DEBRIS_INFO *effect = ((DEBRIS_INFO **)((DsEff **)debtab))[key->effect_index];
  if (effect->frequency == 0.0)
    return;
  if (duration == 0.0f)
    duration = effect->particle_lifetime;
  f32 end_time;
  f32 emission_time;
  if (effect->time_group == 4) {
    end_time = panelglobaltime + g_debrisSetterF32;
    emission_time = panelglobaltime - duration;
  } else {
    end_time = globaltime + g_debrisSetterF32;
    emission_time = globaltime - duration;
  }
  // Set only when chunks are (re)allocated, yet read below either way.
  f32 thin;
  if (key->previous_allocated_chunk_count == 0) {
    thin = forced_debris_thinning != 0
               ? debris_thinning_level
               : NuFmin(effect->thinning, debris_thinning_level);
    f32 frequency = (f32)effect->frequency;
    if (NuFdiv(frequency, thin) < g_unk008513fc)
      thin = NuFmax(1.0f, NuFdiv(frequency, g_unk008513fc));
    DebReAlloc((debris_key_s *)key,
               (i32)NuFdiv((f32)effect->max_particles, thin));
  }
  key->finite = 1;
  if (key->allocated_chunk_count <= 0)
    return;
  f32 interval = 1.0f / ((f32)effect->frequency / thin);
  key->emission_epoch = emission_time;
  f32 time = emission_time + interval;
  i32 count = 0;
  while (time < end_time && ++count < 1000) {
    DEBRISPARTICLE *particle = key->generator(key, effect, time);
    if (effect->process_spheres != 0 && particle != 0)
      DebrisProcessSpheres(particle, time, effect, key, 0);
    time = key->emission_epoch + interval;
  }
}

// FUNCTION: LEGOBATMAN 0x0057dfd0
void DebrisShift(NUMTX *transform) {
  i32 i;
  for (i = 0; i < maxdebkeys; ++i) {
    DsKey *key = &((DsKey *)debkeydata)[i];
    i32 slot;
    i32 found;
    i32 group;
    if (key->effect_index == 0) {
      continue;
    }
    found = 0;
    for (slot = 0; slot < 8; ++slot) {
      if (i == ((DsEff **)debtab)[(i16)key->effect_index]->keys[slot]) {
        found = 1;
        break;
      }
    }
    group = ((DsEff **)debtab)[(i16)key->effect_index]->group == 4;
    if (found) {
      if (key->chunk_count != 0) {
        i32 chunk;
        for (chunk = 0; chunk < key->chunk_count; ++chunk) {
          DsCtl *control;
          for (control = ((DsCtl **)&debris_chunk_control_stack)[group];
               control != NULL; control = control->next) {
            if (control->chunk == key->chunks[chunk]) {
              DsCtl **pp = &((DsCtl **)&debris_chunk_control_stack)[group];
              while (*pp != NULL) {
                if (*pp == control) {
                  *pp = control->next;
                  break;
                }
                pp = &(*pp)->next;
              }
              control->next = NULL;
              ((DsCtl **)freechunkcontrols)[--freechunkcontrolsptr] = control;
              break;
            }
          }
        }
        key->chunk_count = 0;
      }
      DebReAlloc((debris_key_s *)&((DsKey *)debkeydata)[i], 0);
    } else {
      NuMtxMulR(&((DsKey *)debkeydata)[i].effect_orientation, transform,
                &((DsKey *)debkeydata)[i].effect_orientation);
      NuVecMtxTransform(&((DsKey *)debkeydata)[i].position,
                        &((DsKey *)debkeydata)[i].position, transform);
      ((DsKey *)debkeydata)[i].dirty = 0.0f;
    }
  }
  for (i = 0; i < debrischunks + debrischunksglass; ++i) {
    if (((DsChunk *)ParticleChunkToRender)[i].chunk != NULL &&
        ((DsChunk *)ParticleChunkToRender)[i].key == NULL) {
      NuMtxMulR(&((DsChunk *)ParticleChunkToRender)[i].effect_orientation,
                transform,
                &((DsChunk *)ParticleChunkToRender)[i].effect_orientation);
      NuVecMtxTransform(
          (NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c),
          (NUVEC *)((char *)&((DsChunk *)ParticleChunkToRender)[i] + 0x4c),
          transform);
    }
  }
}

struct DebEffectView {
  char pad0[0x2f2];
  u8 collision_flags;
};
struct DebKeyView2 {
  char pad0[0x182];
  i16 effect_index;
  u8 finite;
  char pad185[0x1c8 - 0x185];
  DebKeyView2 *previous;
  char pad1cc[0x32a - 0x1cc];
  i16 allocation_index;
};
struct debris_key_s;
extern debris_key_s *debris_keystack;
struct debris_info_s;
extern debris_info_s **debtab;
struct PtEff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x3e0 - 0x44];
  i32 sound_data[12];
};
u8 debris_object_switches[4];
struct nuvec_s;
struct nuvec_s;
nuvec_s *g_unk_00a28c9c;
extern nuvec_s *g_unk_00a28c9c;

// GLOBAL: LEGOBATMAN 0x009e9468

void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

#include "../nu2api/numath/numtx_inline_unk.h"

struct DdChunk {            // size 0x64
  void *particle_chunk;     // 0x00
  struct DdEffect *effect;  // 0x04
  DEBRISKEY *key;           // 0x08
  NUMTX effect_orientation; // 0x0c
  NUVEC position;           // 0x4c
  char pad58[0x5c - 0x58];
  DdChunk *next; // 0x5c
  char pad60[4];
};
struct DdEffect {
  char name[16];
  u8 unused10;
  i8 unused11;
  u8 cutscene_only; // 0x12
  char pad13[0x2c - 0x13];
  u8 generator_type; // 0x2c
  char pad2d;
  i8 particle_type; // 0x2e
  char pad2f[0x38 - 0x2f];
  f32 clip_extent; // 0x38
  f32 sound_range; // 0x3c
  f32 pad40;
  f32 camera_cutoff_radius; // 0x44
  char pad48[0x140 - 0x48];
  f32 particle_parameter_a; // 0x140
  f32 particle_parameter_b; // 0x144
  char pad148[0x2a8 - 0x148];
  void *native_data;    // 0x2a8
  f32 last_render_time; // 0x2ac
  char pad2b0[0x2f3 - 0x2b0];
  u8 use_explicit_clip_box; // 0x2f3
  char pad2f4[0x2f8 - 0x2f4];
  NUVEC particle_box; // 0x2f8
  char pad304[0x3d0 - 0x304];
  i16 particle_keys[8]; // 0x3d0
  char pad3e0[0x412 - 0x3e0];
  u8 camera_facing; // 0x412
};
struct DdMaterial {
  char pad0[0x74];
  i16 texture_id;
};

extern i32 debris_suspended;
struct numtl_s;
extern numtl_s *DebMat[];
// GLOBAL: LEGOBATMAN 0x00a28ccc
i32 debris_rt;
struct debris_render_chunk_s;
extern debris_render_chunk_s *ParticleChunkRenderStack[];
extern i32 DebrisCutSceneMode;
i32 DebrisSuspendDrawObjectSwitch = -1;
extern i32 freeDmaDebType;
i32 EDPP_MAX_DMADEBTYPES = 64;
// Made-up name.
// GLOBAL: LEGOBATMAN 0x00a28cf8
int edbits_editor_enabled_Default;
// GLOBAL: LEGOBATMAN 0x0095df48
i32 *edbits_editor_enabled = (i32 *)&edbits_editor_enabled_Default;
i32 edbits_editmode;
i32 g_renderingDebris;
f32 debris_render_scale = 1.0f;
f32 debris_render_global_time;
f32 debris_render_panel_time;
extern NUMTX xzfacingmtx;
struct nuvec_s;
extern nuvec_s *g_unk_00a28c9c;
void DebrisFreeOldestDmaDebTypeTable(void);
i32 NuPortalClipTest(struct NUGSCN_s *, NUVEC *, f32, i16);
void NuMtxMulVU0(NUMTX *result, NUMTX *left, NUMTX *right);
void NuMtxPreScaleX(NUMTX *matrix, f32 scale_x);
void FUN_006fb1e0(void *, void *, DdMaterial *, f32, NUMTX *, i32, f32, f32,
                  f32, f32);
void NuRndrSetDebBox(NUVEC *);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);

// FUNCTION: LEGOBATMAN 0x0057e1d0
void DebrisDraw(i32 unused, i32 pass) {
  NUVEC minimum;
  NUVEC maximum;
  DdChunk *chunk;
  NUMTX matrix;
  NUVEC position;
  i32 visible;
  // Not steering: the Mac build (GCC) also stores and reloads `pass` here.
  volatile i32 saved_pass = pass;
  i32 drawn = 0;
  if (debris_suspended != 0) {
    return;
  }
  if (pass == 4) {
    pass = saved_pass;
  }
  NuTimeBarSlotBegin(0, 12, (i32) "deb");
  ((DdMaterial **)&DebMat)[7]->texture_id = (i16)debris_rt;
  chunk = ((DdChunk **)&ParticleChunkRenderStack)[pass];
  while (chunk != NULL) {
    if (chunk->particle_chunk != NULL) {
      DdEffect *effect;
      DEBRISKEY *key;
      f32 render_time;
      effect = chunk->effect;
      key = chunk->key;
      if (DebrisCutSceneMode != 0 && effect->cutscene_only != 0) {
        chunk = chunk->next;
        continue;
      }
      if (DebrisSuspendDrawObjectSwitch != -1 && key != NULL &&
          key->trigger_second == DebrisSuspendDrawObjectSwitch) {
        chunk = chunk->next;
        continue;
      }
      if (effect->native_data == NULL) {
        if (freeDmaDebType == EDPP_MAX_DMADEBTYPES) {
          DebrisFreeOldestDmaDebTypeTable();
        }
        FUN_006eea60((debris_info_s *)effect);
      }
      if (effect->native_data != NULL) {
        visible = 1;
        if (key != NULL) {
          i32 assigned = 0;
          i32 i;
          for (i = 0; i < 8; ++i) {
            if (effect->particle_keys[i] != -1 &&
                &debkeydata[effect->particle_keys[i]] == key) {
              assigned = 1;
              break;
            }
          }
          if (!assigned && effect->sound_range > 0.0f &&
              effect->use_explicit_clip_box == 0 &&
              key->cutoff_distance > effect->sound_range) {
            visible = 0;
          }
          if (key->draw_enabled == 0) {
            visible = 0;
          }
          if (pass != 4 && visible && effect->generator_type == 0 &&
              effect->use_explicit_clip_box == 0 && !assigned) {
            if (key->clip_radius == 0.0f || *edbits_editor_enabled != 0) {
              DebrisDrawCalculateClipBoxes((debris_info_s *)effect, key);
            }
            if (edbits_editmode == 0 && key->gscene != NULL &&
                key->portal_room != -1) {
              if (NuPortalClipTest(key->gscene, &key->position,
                                   key->clip_radius, key->portal_room) == 0) {
                visible = 0;
              }
            }
            minimum = key->clip_min;
            maximum = key->clip_max;
            if (NuCameraClipTestExtents(&minimum, &maximum, &key->clip_matrix,
                                        0.0f, 0) == 0) {
              visible = 0;
            }
          }
          if (visible) {
            NuMtxCopyInline((f32 *)&matrix, (f32 *)&key->effect_orientation);
            position.x = key->position.x;
            position.y = key->position.y;
            position.z = key->position.z;
          }
        } else {
          f32 distance = !g_unk_00a28c9c ? 0.0f
                                         : NuVecDist(&chunk->position,
                                                     g_unk_00a28c9c, NULL);
          if (effect->sound_range > 0.0f &&
              effect->use_explicit_clip_box == 0 &&
              distance > effect->sound_range) {
            visible = 0;
          }
          if (visible) {
            matrix = chunk->effect_orientation;
            position.x = chunk->position.x;
            position.y = chunk->position.y;
            position.z = chunk->position.z;
          }
        }
        if (visible) {
          drawn = 1;
          NuMtxTranslate(&matrix, &position);
          if (pass == 4) {
            NuMtxMulVU0(&matrix, &matrix, NuCameraGetMtx());
            render_time = debris_render_panel_time;
            effect->last_render_time = panelglobaltime;
          } else {
            render_time = debris_render_global_time;
            effect->last_render_time = globaltime;
          }
          if (key != NULL && key->custom_facing != 0) {
            Unk_SetGlobal_006ee540((i32)&key->particle_orientation);
          } else if (effect->camera_facing != 0) {
            Unk_SetGlobal_006ee540((i32)&xzfacingmtx);
          } else {
            Unk_SetGlobal_006ee540(NULL);
          }
          NuMtxPreScaleX(&matrix, debris_render_scale);
          if (effect->particle_type == 7) {
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         ((DdMaterial **)&DebMat)[chunk->effect->particle_type],
                         render_time, &matrix, 4, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          } else if (effect->use_explicit_clip_box != 0) {
            NuRndrSetDebBox(&effect->particle_box);
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         ((DdMaterial **)&DebMat)[chunk->effect->particle_type],
                         render_time, &matrix, 6, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          } else {
            FUN_006fb1e0(chunk->particle_chunk, chunk->effect->native_data,
                         ((DdMaterial **)&DebMat)[chunk->effect->particle_type],
                         render_time, &matrix, 0, effect->particle_parameter_a,
                         effect->particle_parameter_b, effect->clip_extent,
                         effect->camera_cutoff_radius);
          }
        }
      }
    }
    chunk = chunk->next;
  }
  if (drawn != 0) {
    g_renderingDebris = g_renderingDebris == 0;
  }
  NuTimeBarSlotEnd(0, 12);
}

// from saga gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057e6a0
extern "C" void DebrisProcessTriggers(void) {
  i32 last_switch_change;
  PtEff *effect;
  DEBRISKEY *next;
  f32 shift;
  f32 range;
  f32 volume;
  DEBRISKEY *key;
  i32 i;
  i32 switch_changes[32][2];
  last_switch_change = -1;
  for (key = (DEBRISKEY *)((DebKeyView2 *)debris_keystack); key != NULL;
       key = next) {
    next = key->previous;
    effect = ((PtEff **)((DebEffectView **)debtab))[key->effect_index];
    switch (key->trigger_first) {
    case 1:
      if (key->finite == 2) {
        continue;
      }
      if (key->trigger_second != -1) {
        switch (debris_object_switches[key->trigger_second]) {
        case 0:
          key->finite = 0;
          break;
        case 1:
          key->finite = 1;
          break;
        case 2:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 3;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 3:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        case 4:
          last_switch_change = (last_switch_change + 1) & 31;
          switch_changes[last_switch_change][1] = 0;
          key->finite = 2;
          switch_changes[last_switch_change][0] = key->trigger_second;
          break;
        }
      }
      if (key->finite != 2) {
        continue;
      }
      DebrisStartOffsetEx(key, 0.0f);
      key->emission_disabled = 0;
      shift = key->emission_time - globaltime;
      key->emission_time -= shift;
      key->emission_end_time -= shift;
      key->emission_epoch = globaltime;
      if (key->process_collision_sound == 0) {
        continue;
      }
      volume = 0.0f;
      key->cutoff_distance =
          g_unk_00a28c9c ? NuVecDist(&key->position, g_unk_00a28c9c, NULL)
                         : 0.0f;
      range = effect->sound_range_override == 0.0f
                  ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                 : effect->sound_range)
                  : effect->sound_range_override;
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e) {
            SetSfxBitOnByIndex(effect->sound_data[i * 3]);
          }
        }
        volume = (range - key->cutoff_distance) / range;
      }
      if (range > key->cutoff_distance) {
        for (i = 0; i < 4; ++i) {
          if (effect->sound_data[i * 3] != -1 &&
              effect->sound_data[i * 3] != 0x270e &&
              effect->sound_data[i * 3 + 1] == 1) {
            PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                          1.0f);
          }
        }
      }
      break;
    }
  }
  for (i = 0; i <= last_switch_change; ++i) {
    debris_object_switches[switch_changes[i][0]] = (u8)switch_changes[i][1];
  }
}

// FUNCTION: LEGOBATMAN 0x0057e920
void DebrisProcessAllocation(void) {
  DebrisKeyView *key = ((DebrisKeyView *)((DebKeyView2 *)debris_keystack));
  while (key != 0) {
    DebrisKeyView *next = key->previous;
    if (key->particle_count != key->previous_particle_count) {
      DebReAlloc2((debris_key_s *)key);
    }
    key = next;
  }
}

extern f32 debris_thinning_level;
extern i32 forced_debris_thinning;
i32 debris_render_group;
i32 debris_detail_level = 4;
i32 debrisseed = 0x5c0999;
void DebrisProcessSpheres(DEBRISPARTICLE *particle, f32 time,
                          DEBRIS_INFO *effect, DEBRISKEY *key, i32 finite);

// The inlined form of 0x00558580 (see the stand-in above).
static inline void SetSfxBitInline(i32 index) {
  if (index >= 0 && ((char *)g_soundInfo) != NULL) {
    i32 sfx_id =
        (i32)(*(u32 *)(((char *)g_soundInfo) + index * 0x40 + 4) << 17) >> 17;
    if ((u32)sfx_id <= 0x63f) {
      i32 word = sfx_id / 16;
      if (word < 100) {
        SfxBits[word] |= (u16)(1u << (sfx_id & 0xf));
      }
    }
  }
}

extern DebCollEntry *spherecolldata;
extern DebCollEntry *toruscolldata;
void FUN_0055bb80(i32 index);
extern struct debris_chunk_control_s *debris_chunk_control_stack[2];
void FUN_0055bb40();
void RemoveAnyChunkControls(struct debris_particle_chunk_s *chunk);
void AddChunkControlToStack(DEBRIS_CHUNK_CONTROL *control,
                            DEBRIS_CHUNK_CONTROL **stack);
void RemoveChunkFromRenderStack(DEBRIS_RENDER_CHUNK *chunk,
                                DEBRIS_RENDER_CHUNK **stack);

void RemoveDebrisEffectFromStack(debris_key_s *key);

void DebFreeInstantly(i32 *handle);

// from saga-pc gameapi/gameliball.cpp DebrisProcessGeneration
// FUNCTION: LEGOBATMAN 0x0057e960
void FUN_0057e960(void) {
  DEBRISKEY *next;
  DEBRIS_INFO *effect;
  f32 now;
  f32 sound_range;
  f32 volume;
  f32 emission_interval;
  f32 emission_time;
  f32 pause;
  f32 thin;
  i32 transitions;
  DEBRISPARTICLE *particle;
  DEBRISKEY *key;
  i32 i;
  i32 emission;
  for (key = (DEBRISKEY *)((DebKeyView2 *)debris_keystack); key != NULL;
       key = next) {
    emission_interval = 0.0f;
    pause = 0.0f;
    volume = 1.0f;
    emission = 0;
    next = key->previous;
    effect = ((DEBRIS_INFO **)((DebEffectView **)debtab))[key->effect_index];
    if (effect->time_group == 4) {
      now = panelglobaltime;
    } else {
      now = globaltime;
    }
    if (effect->status == 0) {
      key->finite = 0;
    }
    if (effect->status == 2) {
      key->finite = 1;
    }
    if (key->status == 0) {
      key->finite = 0;
    }
    if (key->status == 2) {
      key->finite = 1;
    }
    if (key->emission_disabled != 0) {
      continue;
    }
    f32 distance;
    if (g_unk_00a28c9c == NULL) {
      distance = 0.0f;
    } else {
      distance = NuVecDist(&key->position, g_unk_00a28c9c, NULL);
    }
    key->cutoff_distance = distance;
    if (key->finite != 0) {
      if (distance < effect->cut_on ||
          (effect->clip_extent > 0.0f && effect->clip_extent < distance)) {
        if (effect->use_explicit_clip_box == 0 && effect->time_group != 4) {
          key->finite = 0;
        }
      }
      if (debris_render_group != 0 && key->render_group != 0 &&
          key->render_group != debris_render_group) {
        key->finite = 0;
      }
      if ((debris_detail_level & (i8)key->orientation_flags) == 0) {
        key->finite = 0;
      }
    }
    sound_range = effect->sound_range_override == 0.0f
                      ? (effect->sound_range == 0.0f ? effect->clip_extent
                                                     : effect->sound_range)
                      : effect->sound_range_override;
    if (sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        i32 sfx = effect->sound_data[i * 3];
        if (sfx != -1 && sfx != 0x270e) {
          SetSfxBitInline(sfx);
        }
      }
      volume = (sound_range - key->cutoff_distance) / sound_range;
    }
    if (key->process_collision_sound != 0 && key->finite != 0 &&
        sound_range > key->cutoff_distance) {
      for (i = 0; i < 4; ++i) {
        if (effect->sound_data[i * 3] != -1 &&
            effect->sound_data[i * 3] != 0x270e &&
            effect->sound_data[i * 3 + 1] == 4) {
          PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                        1.0f);
        }
      }
    }
    if (forced_debris_thinning != 0) {
      thin = debris_thinning_level;
    } else {
      thin = NuFmin(effect->thinning, debris_thinning_level);
    }
    {
      if (NuFdiv((f32)effect->frequency, thin) < 4.0f) {
        thin = NuFmax(1.0f, NuFdiv((f32)effect->frequency, 4.0f));
      }
    }
    if (key->finite != 0 && key->previous_allocated_chunk_count == 0) {
      DebReAlloc((debris_key_s *)key,
                 (i32)NuFdiv((f32)effect->max_particles, thin));
    }
    key->emission_position.x =
        key->emitter_momentum.x * (now - key->last_update_time);
    key->emission_position.y =
        key->emitter_momentum.y * (now - key->last_update_time);
    key->emission_position.z =
        key->emitter_momentum.z * (now - key->last_update_time);
    if (effect->frequency > 0.0) {
      emission_interval = NuFdiv(1.0f, NuFdiv((f32)effect->frequency, thin));
    }
    emission_time = emission_interval + key->emission_epoch;
    while (emission_time < now + g_debrisSetterF32 && ++emission < 100) {
      transitions = 0;
      while (emission_time >= key->emission_end_time &&
             key->emission_time <= emission_time && ++transitions < 100) {
        pause = 0.0f;
        if (key->emission_time >= key->emission_end_time) {
          key->emission_end_time = effect->emission_period +
                                   key->emission_time +
                                   NuRandFloatSeeded((u32 *)&debrisseed) *
                                       effect->emission_period_random;
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 1) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        } else {
          key->previous_emission_time = key->emission_time;
          pause =
              effect->emission_pause + NuRandFloatSeeded((u32 *)&debrisseed) *
                                           effect->emission_pause_random;
          key->emission_time = pause + key->emission_end_time;
          if (key->finite == 2) {
            key->finite = 0;
          }
          if (key->finite_count > 0) {
            if (--key->finite_count == 0) {
              i32 handle = key->allocation_index;
              DebFree(&handle);
              key->process_collision_sound = 0;
              emission_time = emission_time + 99999.0;
            }
          }
          if (key->finite_count < 0 && ++key->finite_count == 0) {
            key->status = 0;
            key->finite = 0;
          }
          if (key->process_collision_sound != 0 && key->finite != 0 &&
              key->cutoff_distance < sound_range) {
            for (i = 0; i < 4; ++i) {
              if (effect->sound_data[i * 3] != -1 &&
                  effect->sound_data[i * 3] != 0x270e &&
                  effect->sound_data[i * 3 + 1] == 2) {
                PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                              1.0f);
              }
            }
          }
        }
      }
      if (pause > 0.0f) {
        emission_time = key->emission_time - emission_interval;
      } else if (key->allocated_chunk_count > 0 && key->finite != 0) {
        particle = (DEBRISPARTICLE *)key->generator(key, effect, emission_time);
        if (effect->process_spheres != 0 && emission == 1 && particle != NULL) {
          DebrisProcessSpheres(particle, emission_time, effect, key, 0);
        }
        if (key->process_collision_sound != 0 &&
            key->cutoff_distance < sound_range) {
          for (i = 0; i < 4; ++i) {
            if (effect->sound_data[i * 3] != -1 &&
                effect->sound_data[i * 3] != 0x270e &&
                effect->sound_data[i * 3 + 1] == 3) {
              PlaySfxByIdEx(effect->sound_data[i * 3], &key->position, volume,
                            1.0f);
            }
          }
        }
      }
      key->emission_epoch = emission_time;
      emission_time += emission_interval;
    }
    if (key->finite == 0) {
      if (key->status != 0 && key->trigger_second == -1 &&
          key->cutoff_distance >= effect->cut_on &&
          (effect->clip_extent == 0.0f ||
           key->cutoff_distance <= effect->clip_extent) &&
          (debris_render_group == 0 || key->render_group == 0 ||
           key->render_group == debris_render_group) &&
          (debris_detail_level & (i8)key->orientation_flags) != 0) {
        key->finite = 1;
      }
      if (key->finite == 0 && key->previous_allocated_chunk_count != 0) {
        DebReAlloc((debris_key_s *)key, 0);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0057f230
i32 DebrisPreCheckCollisions(void *position, f32 radius) {
  DebKeyView2 *key = (DebKeyView2 *)debris_keystack;
  numspherecolldata = 0;
  numtoruscolldata = 0;
  while (key != NULL) {
    i32 effect_index = key->effect_index;
    i32 key_index = key->allocation_index;
    DebKeyView2 *previous = key->previous;
    if (((DebEffectView **)debtab)[effect_index] == NULL) {
      DebFreeInstantly(&key_index);
      key->allocation_index = -1;
    }
    if (key->finite != 0) {
      if (DebrisSingleCollisionCheckScaleYFlag(key_index, (nuvec_s *)position,
                                               radius, 1.0f, 3) != 0) {
        spherecolldata[numspherecolldata].key_index = key_index;
        spherecolldata[numspherecolldata++].flags =
            ((DebEffectView **)debtab)[effect_index]->collision_flags;
      }
      if (DebrisSingleTorusCollisionCheckScaleYFlag(
              key_index, (nuvec_s *)position, radius, 1.0f, 3) != 0) {
        toruscolldata[numtoruscolldata].key_index = key_index;
        toruscolldata[numtoruscolldata++].flags =
            ((DebEffectView **)debtab)[effect_index]->collision_flags;
      }
    }
    key = previous;
  }
  return numspherecolldata + numtoruscolldata;
}

extern i32 DebrisGlassInitialized;
i32 g_unk0095da8c = -1;
extern i32 freedebchkptrg;
void NuRndrEndScene(void);

// FUNCTION: LEGOBATMAN 0x0057f370
void FUN_0057f370(i32 flicker) {
  if (DebrisGlassInitialized != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(debris_rt, 0));
    g_unk0095da8c = h;
    // Both arms are the same call: only a branch here keeps the argument pops
    // above apart from this call's.
    if (flicker != 0) {
      FUN_00713aa0(1, 2, 1);
    } else {
      FUN_00713aa0(1, 2, 1);
    }
    if (freedebchkptrg > 0) {
      DebrisDraw(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

// FUNCTION: LEGOBATMAN 0x0057f3e0
void FUN_0057f3e0(void) {
  if (DebrisGlassInitialized != 0) {
    int h = NuTexUnk006e6230(NuTexUnk006e6220(debris_rt, 0));
    g_unk0095da8c = h;
    FUN_00713aa0(1, 2, 1);
    if (freedebchkptrg > 0) {
      DebrisDraw(0, 2);
    }
    Unk_0067dca0(h);
    NuRndrEndScene();
    NuTexUnk006e6240(g_unk0095da8c);
  }
}

#include "../nu2api/nu3d/nuspecial.h"
struct PortalRefOut;
struct RiaScene;
struct LpPlatform {
  char pad0[0x40];
  void *scene_object; // 0x40
  char pad44[6];
  i16 instance_index; // 0x4a
  char pad4c[8];
  f32 bounce_impulse;  // 0x54
  f32 bounce_offset;   // 0x58
  f32 bounce_velocity; // 0x5c
  f32 bounce_spring;   // 0x60
  f32 bounce_damping;  // 0x64
  char pad68[4];
};
struct LpTerrain {
  char pad0[0x68];
  LpPlatform *platforms; // 0x68
  char pad6c[0xa48c - 0x6c];
  i32 max_platforms; // 0xa48c
};
// GLOBAL: LEGOBATMAN 0x009f78f4
extern void *CurTerr;
#define CurrentTerrain_x ((LpTerrain *)CurTerr)
i32 NuGScnFindSpecialByName(char *name, struct NUGSCN_s *scene);
extern i32 edanim_next_param;
i32 edbits_anim_page;

extern void *edanim_page_terrain[8];
extern i32 edanim_nearest;
extern i32 edanim_nearest_param_id;
extern i32 edanim_particle_mode;
extern "C" i16 EdFileReadShort(void);
extern "C" i32 EdFileReadInt(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileClose(void);

static i32 EdAnimFindFreePage(void) {
  i32 i;
  for (i = 0; i < 8; ++i) {
    if (!edanim_page_used[i]) {
      return i;
    }
  }
  return -1;
}

static __inline i32 LpFindPlat(i32 instance) {
  i32 i;
  i32 found;
  if (instance == -1) {
    return -1;
  }
  found = -1;
  for (i = 0; i < CurrentTerrain_x->max_platforms; i++) {
    LpPlatform *platform = &CurrentTerrain_x->platforms[i];
    if (platform->scene_object != NULL &&
        platform->instance_index == instance) {
      found = i;
      break;
    }
  }
  return found;
}

// FUNCTION: LEGOBATMAN 0x0057f450
extern "C" i32 edanimLoadPage(char *path, struct NUGSCN_s *scene,
                              void *terrain) {
  i32 page;
  i32 version;
  i32 count;
  i32 slot;
  i32 index;
  i32 item;
  i32 extra;
  i32 interval;
  i32 instance;
  f32 impulse;
  f32 spring;
  f32 damping;
  char name[20];
  char discarded_name[16];
  NUVEC discarded_position;
  nuhspecial_s special;
  i32 found;
  if (scene == NULL) {
    return -1;
  }
  page = EdAnimFindFreePage();
  if (page != -1) {
    EdFileSetMedia(1);
    if (EdFileOpen(path, 0)) {
      EdFileSetReadWrongEndianess(1);
      version = EdFileReadInt();
      if (version > 6) {
        EdFileSetReadWrongEndianess(0);
        EdFileClose();
        return -1;
      }
      count = EdFileReadInt();
      if (count + edanim_params_used > 64) {
        count = 64 - edanim_params_used;
      }
      slot = 0;
      for (index = 0; index < count; ++index) {
        while (AnimParams[slot].instance_id != -1 && slot < 64) {
          ++slot;
        }
        if (slot >= 64) {
          continue;
        }
        EdFileRead(name, 20);
        AnimParams[slot].instance_id = NuGScnFindSpecialByName(name, scene);
        AnimParams[slot].effect_count = EdFileReadInt();
        if (version >= 2) {
          AnimParams[slot].sound_count = EdFileReadInt();
        } else {
          AnimParams[slot].sound_count = 0;
        }
        AnimParams[slot].control_mode = EdFileReadInt();
        AnimParams[slot].control_switch = EdFileReadInt();
        AnimParams[slot].control_distance = EdFileReadFloat();
        AnimParams[slot].switch_delay = EdFileReadFloat();
        extra = 0;
        if (AnimParams[slot].effect_count > 8) {
          extra = 8 - AnimParams[slot].effect_count;
          AnimParams[slot].effect_count = 8;
        }
        for (item = 0; item < AnimParams[slot].effect_count; ++item) {
          EdFileRead(AnimParams[slot].effect_names[item], 16);
          AnimParams[slot].effect_ids[item] = -1;
          if (version < 5) {
            interval = EdFileReadInt();
            if (interval > 0) {
              AnimParams[slot].effect_intervals[item] = interval * 60;
            } else if (interval < 0) {
              AnimParams[slot].effect_intervals[item] = -60 / interval;
            } else {
              AnimParams[slot].effect_intervals[item] = 0;
            }
          } else {
            AnimParams[slot].effect_intervals[item] =
                version == 5 ? (i32)EdFileReadFloat() : EdFileReadInt();
          }
          AnimParams[slot].effect_flags[item] = EdFileReadInt();
          EdFileReadNuVec((NUVEC *)AnimParams[slot].effect_positions[item]);
          if (version >= 3) {
            AnimParams[slot].effect_angles[item] = EdFileReadShort();
            AnimParams[slot].effect_angle_ranges[item] = EdFileReadShort();
          } else {
            AnimParams[slot].effect_angles[item] = 0;
            AnimParams[slot].effect_angle_ranges[item] = 0;
          }
        }
        for (item = 0; item < extra; ++item) {
          EdFileRead(discarded_name, 16);
          EdFileReadInt();
          EdFileReadInt();
          EdFileReadNuVec(&discarded_position);
          if (version >= 3) {
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        AnimParams[slot].previous_time = 0.99f;
        if (version >= 2) {
          extra = 0;
          if (AnimParams[slot].sound_count > 8) {
            extra = 8 - AnimParams[slot].sound_count;
            AnimParams[slot].sound_count = 8;
          }
          for (item = 0; item < AnimParams[slot].sound_count; ++item) {
            EdFileRead(AnimParams[slot].sound_names[item], 16);
            AnimParams[slot].sound_ids[item] = -1;
            AnimParams[slot].sound_flags[item] = EdFileReadInt();
            AnimParams[slot].sound_values[item] = EdFileReadFloat();
            EdFileReadNuVec(&AnimParams[slot].sound_positions[item]);
          }
          for (item = 0; item < extra; ++item) {
            EdFileRead(discarded_name, 16);
            EdFileReadInt();
            EdFileReadFloat();
            EdFileReadNuVec(&discarded_position);
          }
        }
        NuGScnGetSpecial((PortalRefOut *)&special, (RiaScene *)scene,
                         AnimParams[slot].instance_id);
        instance = NuSpecialGetInstanceix(&special);
        AnimParams[slot].platform_id = LpFindPlat(instance);
        if (version >= 4) {
          AnimParams[slot].bounce_impulse = EdFileReadFloat();
          AnimParams[slot].bounce_spring = EdFileReadFloat();
          AnimParams[slot].bounce_damping = EdFileReadFloat();
        } else {
          AnimParams[slot].bounce_impulse = 0;
          AnimParams[slot].bounce_spring = 0;
          AnimParams[slot].bounce_damping = 0;
        }
        if (AnimParams[slot].platform_id != -1) {
          item = AnimParams[slot].platform_id;
          impulse = AnimParams[slot].bounce_impulse;
          spring = AnimParams[slot].bounce_spring;
          damping = AnimParams[slot].bounce_damping;
          if (item >= 0 && item < CurrentTerrain_x->max_platforms) {
            if (CurrentTerrain_x->platforms[item].bounce_impulse == 0.0f) {
              CurrentTerrain_x->platforms[item].bounce_offset = 0.0f;
              CurrentTerrain_x->platforms[item].bounce_velocity = 0.0f;
            }
            CurrentTerrain_x->platforms[item].bounce_impulse = impulse;
            CurrentTerrain_x->platforms[item].bounce_spring = spring;
            CurrentTerrain_x->platforms[item].bounce_damping = damping;
          }
        }
        AnimParams[slot].page = (i8)page;
        ++edanim_params_used;
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      edanim_page_used[page] = 1;
      g_unk009f78a0[page] = (i32)terrain;
      ((RiaScene **)&g_unk00a0f8cc)[page] = (RiaScene *)scene;
      edbits_anim_page = page;
      edanim_next_param = count;
      edanim_particle_mode = 0;
      edanim_nearest = -1;
      edanim_nearest_param_id = -1;
      return page;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0057fa30
i32 FUN_0057fa30(char *path, struct NUGSCN_s *scene) {
  return edanimLoadPage(path, scene, (void *)-1);
}

// FUNCTION: LEGOBATMAN 0x0057fa50
void FUN_0057fa50(i32 page) {
  i32 count;
  i32 i;
  if (edanim_page_on[page] != 0) {
    edanim_page_on[page] = 0;
  }
  count = edanim_params_used;
  for (i = 0; i < 64; i++) {
    if (((Unk57faSlot *)&AnimParams)[i].owner == page) {
      ((Unk57faSlot *)&AnimParams)[i].id = -1;
      count--;
    }
  }
  edanim_params_used = count;
  edanim_page_used[page] = 0;
  g_unk009f78a0[page] = -1;
  g_unk00a0f8cc[page] = 0;
}

#include "../nu2api/nu3d/nuspecial.h"

struct PortalRefOut;
struct RiaScene;
extern "C" void PlatInstBounce(i32 index, f32 impulse, f32 spring, f32 damping);
extern i32 edanim_next_param;
extern void *edbits_base_scene;
extern i32 edbits_anim_page;

// Flags and lap time of nuinstanim_s, read as one dword here.
struct EdAnimInstView {
  u8 pad0[0x4c];
  f32 ltime; // 0x4c
  u32 flags; // 0x50
};

float edanimPlayerAnimDistance(i32 parameter_index);
void edanimParticleDestroy(i32 parameter_index, i32 particle_index);
void edanimSoundDestroy(i32 parameter_index, i32 sound_index);
extern numtx_s numtx_identity;
// GLOBAL: LEGOBATMAN 0x009eaeac
extern i32 edanim_sound_mode;
// GLOBAL: LEGOBATMAN 0x00a29588
i32 g_unk00a29588;
// GLOBAL: LEGOBATMAN 0x0095ded4
i32 EDPP_SCALE_TYPES = 20;
i32 g_unk0095df3c = 6;
// GLOBAL: LEGOBATMAN 0x0095df40
i32 debris_update_delay = 3;

static f32 EdAnimFabs(f32 value) {
  f32 result;
  *(u32 *)&result = *(u32 *)&value & 0x7fffffff;
  return result;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x0057fac0
void edanimUpdateObjects(f32 elapsed) {
  EdAnimInstView *animation;
  nuhspecial_s special;
  i32 index;
  i32 particle_index;
  i32 sound_index;
  i32 play;

  for (index = 0; index < 64; ++index) {
    if (AnimParams[index].instance_id == -1 ||
        edanim_page_on[AnimParams[index].page] == 0) {
      continue;
    }
    animation = NULL;
    if (((RiaScene **)&g_unk00a0f8cc)[AnimParams[index].page] != NULL) {
      NuGScnGetSpecial((PortalRefOut *)&special,
                       ((RiaScene **)&g_unk00a0f8cc)[AnimParams[index].page],
                       AnimParams[index].instance_id);
      animation = (EdAnimInstView *)NuSpecialGetInstAnim(&special);
      NuSpecialGetInstanceix(&special);
    }
    if (animation != NULL) {
      switch (AnimParams[index].control_mode) {
      case 1:
        animation->flags &= ~1;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 2:
        animation->flags &= ~8;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0 &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 3:
        animation->flags |= 8;
        if (AnimParams[index].control_switch != -1 &&
            debris_object_switches[AnimParams[index].control_switch] != 0) {
          animation->flags |= 1;
        }
        break;
      case 4:
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        } else {
          animation->flags &= ~1;
        }
        break;
      case 5:
        animation->flags &= ~8;
        if (edanimPlayerAnimDistance(index) <
                AnimParams[index].control_distance &&
            (animation->flags & 1) == 0) {
          animation->ltime = 1.0f;
          animation->flags = (animation->flags & ~6U) | 1;
        }
        break;
      case 6:
        animation->flags |= 8;
        if (edanimPlayerAnimDistance(index) <
            AnimParams[index].control_distance) {
          animation->flags |= 1;
        }
        break;
      case 10:
        animation->ltime = 1.0f;
        animation->flags &= ~1;
        break;
      case 11:
        animation->flags |= 1;
        break;
      case 12:
        animation->flags |= 9;
        break;
      }
      if (index == edanim_nearest_param_id &&
          (edanim_particle_mode != 0 || edanim_sound_mode != 0)) {
        animation->ltime = 1.0f;
      }
    }
    if (NuSpecialGetVisibilityFn(&special) != 0) {
      for (particle_index = 0; particle_index < AnimParams[index].effect_count;
           ++particle_index) {
        if (AnimParams[index].effect_ids[particle_index] != -1 &&
            ((DebEffectView **)
                 debtab)[AnimParams[index].effect_ids[particle_index]] !=
                NULL) {
          if (AnimParams[index].effect_flags[particle_index] == 0 ||
              (animation != NULL && (animation->flags & 1) != 0)) {
            NUMTX matrix;
            NUVEC position;
            NUMTX orientation;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            position =
                *(NUVEC *)AnimParams[index].effect_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
            orientation = numtx_identity;
            NuMtxRotateZ(&orientation,
                         AnimParams[index].effect_angles[particle_index]);
            NuMtxRotateY(&orientation,
                         AnimParams[index].effect_angle_ranges[particle_index]);
            NuMtxMul(&matrix, &orientation, &matrix);
            AddVariableShotDebrisEffectTimed3(
                AnimParams[index].effect_ids[particle_index], &position,
                &nuvec_zero, AnimParams[index].effect_intervals[particle_index],
                elapsed, &matrix, &numtx_identity);
          }
        } else if (AnimParams[index].effect_names[particle_index][0] != 0) {
          i8 page = g_unk009f78a0[AnimParams[index].page];
          AnimParams[index].effect_ids[particle_index] =
              LookupDebrisEffectPageIgnore(
                  AnimParams[index].effect_names[particle_index], page, 0);
          if (AnimParams[index].effect_ids[particle_index] == -1) {
            edanimParticleDestroy(index, particle_index);
            --particle_index;
          }
        }
      }
      for (sound_index = 0; sound_index < AnimParams[index].sound_count;
           ++sound_index) {
        if (AnimParams[index].sound_ids[sound_index] != -1) {
          play = -1;
          if (AnimParams[index].sound_flags[sound_index] == 1) {
            if ((i32)(g_unk00a29588 + elapsed) /
                    (i32)AnimParams[index].sound_values[sound_index] >
                g_unk00a29588 /
                    (i32)AnimParams[index].sound_values[sound_index]) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          } else if (animation != NULL) {
            if (animation->ltime >=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] >
                    AnimParams[index].previous_time) {
              play = AnimParams[index].sound_ids[sound_index];
            }
            if ((animation->flags & 0x10) != 0 &&
                animation->ltime <=
                    AnimParams[index].sound_values[sound_index] &&
                AnimParams[index].sound_values[sound_index] <
                    EdAnimFabs(AnimParams[index].previous_time)) {
              play = AnimParams[index].sound_ids[sound_index];
            }
          }
          if (play != -1) {
            NUMTX matrix;
            NUVEC position;
            NuMtxInvRSS(&matrix, NuSpecialGetMtx(&special));
            NuMtxMul(&matrix, &matrix, NuSpecialGetDrawMtx(&special));
            // Uses the completed particle-loop index.
            position = AnimParams[index].sound_positions[particle_index];
            NuVecMtxTransform(&position, &position, &matrix);
          }
        } else if (AnimParams[index].sound_names[sound_index][0] != 0) {
          AnimParams[index].sound_ids[sound_index] = -1;
          edanimSoundDestroy(index, sound_index);
          --sound_index;
        }
      }
    }
    if (animation != NULL) {
      if ((animation->flags & 0x10) != 0) {
        AnimParams[index].previous_time = -animation->ltime;
      } else {
        AnimParams[index].previous_time = animation->ltime;
      }
    }
  }
  g_unk00a29588 += (i32)elapsed;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580130
i32 edanimParamCreate(i32 instance_id) {
  i32 start;
  i32 index;
  i32 found;
  nuhspecial_s special;
  if (edanim_params_used == 64) {
    return -1;
  }
  start = edanim_next_param;
  found = 1;
  while (AnimParams[edanim_next_param].instance_id != -1) {
    edanim_next_param++;
    if (edanim_next_param > 64) {
      edanim_next_param = 0;
    }
    if (edanim_next_param == start) {
      found = 0;
      break;
    }
  }
  if (found != 0) {
    AnimParams[edanim_next_param].instance_id = instance_id;
    AnimParams[edanim_next_param].effect_count = 0;
    NuGScnGetSpecial((PortalRefOut *)&special, (RiaScene *)edbits_base_scene,
                     instance_id);
    AnimParams[edanim_next_param].platform_id =
        FindPlatInst(NuSpecialGetInstanceix(&special));
    AnimParams[edanim_next_param].bounce_impulse = 0.0f;
    AnimParams[edanim_next_param].bounce_spring = 0.0f;
    AnimParams[edanim_next_param].bounce_damping = 0.0f;
    if (AnimParams[edanim_next_param].platform_id != -1) {
      PlatInstBounce(AnimParams[edanim_next_param].platform_id,
                     AnimParams[edanim_next_param].bounce_impulse,
                     AnimParams[edanim_next_param].bounce_spring,
                     AnimParams[edanim_next_param].bounce_damping);
    }
    AnimParams[edanim_next_param].page = (i8)edbits_anim_page;
    edanim_page_used[edbits_anim_page] = 1;
    edanim_page_on[edbits_anim_page] = 1;
    if (!((RiaScene **)&g_unk00a0f8cc)[edbits_anim_page]) {
      ((RiaScene **)&g_unk00a0f8cc)[edbits_anim_page] =
          (RiaScene *)edbits_base_scene;
    }
    index = edanim_next_param++;
    ++edanim_params_used;
    return index;
  }
  return -1;
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580290
void edanimSoundCreate(NUVEC *position) {
  i32 index = AnimParams[edanim_nearest_param_id].sound_count;
  if (index != 8 && edanim_sound_type != -1) {
    edanimSoundPlace(index, position);
    AnimParams[edanim_nearest_param_id].sound_ids[index] = edanim_sound_type;
    AnimParams[edanim_nearest_param_id].sound_flags[index] = 1;
    strcpy(AnimParams[edanim_nearest_param_id].sound_names[index], NULL);
    AnimParams[edanim_nearest_param_id].sound_values[index] = 50.0f;
    ++AnimParams[edanim_nearest_param_id].sound_count;
  }
}

void edgraStartPage(i8 page);

extern i32 edgra_page_vectors_valid[8];

i32 edgra_page_calculate_done[8];

void NuFadeObjInit(void);

void NuWindInit(void);

i32 edgra_units_used;

struct EdgraClumpView { // size 0x50
  i32 special_index;    // 0x00
  i32 element_count;    // 0x04
  NUVEC position;       // 0x08
  f32 size;             // 0x14
  f32 wind;             // 0x18
  i32 flags;            // 0x1c
  f32 bend_height;      // 0x20
  u8 page;              // 0x24
  u8 area_shape;        // 0x25
  u8 distribution;      // 0x26
  u8 kind;              // 0x27
  i32 seed;             // 0x28
  f32 min_model_size;   // 0x2c
  f32 max_model_size;   // 0x30
  i16 rotation_z;       // 0x34
  i16 rotation_y;       // 0x36
  f32 near_distance;    // 0x38
  f32 far_distance;     // 0x3c
  i16 individual_index; // 0x40
  u8 follow_terrain;    // 0x42
  u8 follow_slope;      // 0x43
  f32 terrain_offset;   // 0x44
  void *matrices;       // 0x48
  NUVEC *vector_buffer; // 0x4c
};
struct EdgraIndividualView { // size 0x20
  NUVEC position;            // 0x00
  f32 scale;                 // 0x0c
  i16 rotation_z;            // 0x10
  i16 rotation_y;            // 0x12
  u8 unknown_14[0xc];        // 0x14
};
EdgraClumpView *GrassClumps;
extern void *CurTerr;

struct FadeSource;
struct FadeMtx;
struct FadeGrpFull;
struct NuWSrc;
struct NuWMtx;
struct NuWNewGrp;
NuWNewGrp *NuWindCreateMtx(NuWSrc *source, NuWMtx *matrices, i16 count,
                           f32 value20, f32 value24, i32 flags,
                           f32 near_distance, f32 far_distance);
void *edgra_page_terrain[8];

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580330
void edgraStartPage(i8 page) {
  i32 i;
  void *saved_terrain;
  nuhspecial_s special;
  if (!edgra_page_used[page] || !edgra_page_scene[page] ||
      edgra_page_on[page]) {
    return;
  }
  saved_terrain = CurTerr;
  CurTerr = edgra_page_terrain[page];
  if (!edgra_page_calculate_done[page]) {
    if (edgra_page_vectors_valid[page] == 0) {
      edgraCalculatePage(page, 1);
      edgra_page_vectors_valid[page] = 1;
    } else {
      edgraCalculatePage(page, 0);
    }
    edgra_page_calculate_done[page] = 1;
  }
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      i32 count = GrassClumps[i].element_count;
      if (edgra_units_used + count > 0x3000) {
        count = 0x3000 - edgra_units_used;
      }
      if (count > 0) {
        special.scene = (nugscn_s *)edgra_page_scene[page];
        if (special.scene->display_list == NULL) {
          special.special =
              &special.scene->specials[GrassClumps[i].special_index];
          special.display_special = NULL;
        } else {
          special.special = NULL;
          special.display_special =
              &special.scene->display_list
                   ->specials[GrassClumps[i].special_index];
        }
        if (GrassClumps[i].kind == 2 || GrassClumps[i].kind == 3) {
          NuFadeObjCreateMtx((FadeSource *)&special,
                             (numtx_s *)GrassClumps[i].matrices, (i16)count,
                             GrassClumps[i].near_distance,
                             GrassClumps[i].far_distance, GrassClumps[i].flags);
        } else {
          NuWindCreateMtx((NuWSrc *)&special, (NuWMtx *)GrassClumps[i].matrices,
                          (i16)count, GrassClumps[i].wind,
                          GrassClumps[i].bend_height, GrassClumps[i].flags,
                          GrassClumps[i].near_distance,
                          GrassClumps[i].far_distance);
        }
        edgra_units_used += count;
      }
    }
  }
  edgra_page_on[page] = 1;
  CurTerr = saved_terrain;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580520
void edgraStopPage(i8 page) {
  i32 i;
  if (edgra_page_on[page]) {
    edgra_page_on[page] = 0;
    edgra_units_used = 0;
    NuWindInit();
    NuFadeObjInit();
    for (i = 0; i < 8; ++i) {
      if (edgra_page_on[i]) {
        edgra_page_on[i] = 0;
        edgraStartPage((i8)i);
      }
    }
  }
}

struct numtx_s;
extern numtx_s *edgra_page_matrix_stack[8];

// FUNCTION: LEGOBATMAN 0x00580580
void edgraClearPage(i8 page) {
  i32 i;
  edgraStopPage(page);
  for (i = 0; i < EdgraMaxClumps; ++i) {
    if (GrassClumps[i].element_count && GrassClumps[i].page == (u8)page) {
      if (GrassClumps[i].kind == 3) {
        IndGrassClumpsUsed[GrassClumps[i].individual_index] = 0;
        --edgra_ind_clumps_used;
      }
      GrassClumps[i].element_count = 0;
      --edgra_clumps_used;
    }
  }
  edgra_page_used[page] = 0;
  edgra_page_scene[page] = NULL;
  ((void **)&edgra_page_matrix_stack)[page] = NULL;
  edgra_page_vectors_valid[page] = 0;
  edgra_page_calculate_done[page] = 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580620
void edgraInitAllClumps(void) {
  i32 page;
  edgra_units_used = 0;
  NuWindInit();
  NuFadeObjInit();
  for (page = 0; page < 8; ++page) {
    edgra_page_on[page] = 0;
  }
  for (page = 0; page < 8; ++page) {
    if (edgra_page_used[page]) {
      edgra_page_calculate_done[page] = 0;
      edgra_page_vectors_valid[page] = 0;
      edgraStartPage((i8)page);
    }
  }
}

extern i32 edbits_editmode;
void *edgra_mtxbuffer;
void *edgra_vecbuffer;
void *edgra_free_vecbuffer;
f32 edgra_global_fadein = 15.0f;
f32 edgra_global_fadeout = 25.0f;
i32 edgra_last_clump_in_buffer = -1;
i32 edgra_clumpthin = 1;
i32 edgra_elementthin = 1;
i32 EdgraMaxIndividualClumps;
i32 EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
struct PC_EDGRAINDIVIDUAL;
PC_EDGRAINDIVIDUAL *IndGrassClumps;

extern "C" void EdFileSetMedia(i32 media);
extern "C" i32 EdFileOpen(char *filepath, i32 mode);
extern "C" void EdFileSetReadWrongEndianess(i32 value);
extern "C" i32 EdFileReadInt(void);
extern "C" i32 EdFileClose(void);
extern "C" f32 EdFileReadFloat(void);
extern "C" void EdFileRead(void *buf, i32 len);
extern "C" char EdFileReadChar(void);
extern "C" i16 EdFileReadShort(void);
i32 edbitsFindSpecialByName(char *name, struct nugscn_s *scene);

static inline EdgraIndividualView *GetIndGrassClumpInline(i32 clump,
                                                          i32 element) {
  return &((EdgraIndividualView *)
               IndGrassClumps)[clump * EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP +
                               element];
}

static __inline i32 EdVersionOk(i32 version) {
  if (version > 9) {
    return 0;
  }
  if (version < 1) {
    return 0;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00580690
extern "C" i32 edgraLoadPage(char *path, struct nugscn_s *scene, void *terrain,
                             VARIPTR *buffer, void **) {
  i32 page;
  i32 version;
  i32 clump_count;
  i32 matrix_count;
  i32 slot;
  i32 file_index;
  u32 matrix_base;
  u32 vector_cursor;
  page = -1;
  for (slot = 0; slot < 8; ++slot) {
    if (edgra_page_used[slot] == 0) {
      page = slot;
      break;
    }
  }
  if (page == -1) {
    return -1;
  }
  matrix_base = edbits_editmode == 1 && edgra_mtxbuffer != NULL
                    ? (u32)edgra_mtxbuffer
                    : buffer->addr;
  matrix_base = (matrix_base + 15) & ~15u;
  ((void **)&edgra_page_matrix_stack)[page] = (void *)matrix_base;
  EdFileSetMedia(1);
  if (EdFileOpen(path, 0)) {
    EdFileSetReadWrongEndianess(1);
    version = EdFileReadInt();
    if (EdVersionOk(version)) {
      if (version >= 9) {
        edgra_global_fadein = EdFileReadFloat();
        edgra_global_fadeout = EdFileReadFloat();
      } else {
        edgra_global_fadein = 15.0f;
        edgra_global_fadeout = 25.0f;
      }
      clump_count = EdFileReadInt();
      if (clump_count + edgra_clumps_used > EdgraMaxClumps) {
        clump_count = EdgraMaxClumps - edgra_clumps_used;
      }
      matrix_count = version >= 8 ? EdFileReadInt() : 0x3000;
      vector_cursor = edbits_editmode == 1 && edgra_vecbuffer != NULL
                          ? (u32)edgra_vecbuffer
                          : matrix_base + matrix_count * 64;
      slot = 0;
      for (file_index = 0; file_index < clump_count; ++file_index) {
        EdgraClumpView *clump;
        char name[20];
        i32 skipped_individuals;
        i32 individual;
        i32 element;
        while (GrassClumps[slot].element_count != 0 && slot < EdgraMaxClumps) {
          ++slot;
        }
        clump = &GrassClumps[slot];
        EdFileRead(name, sizeof(name));
        clump->special_index = edbitsFindSpecialByName(name, scene);
        clump->element_count = EdFileReadInt();
        clump->position.x = EdFileReadFloat();
        clump->position.y = EdFileReadFloat();
        clump->position.z = EdFileReadFloat();
        clump->size = EdFileReadFloat();
        clump->wind = EdFileReadFloat();
        if (version >= 2) {
          clump->flags = EdFileReadInt();
        } else {
          clump->flags = 1;
        }
        if (version >= 3) {
          clump->bend_height = EdFileReadFloat();
        } else {
          clump->bend_height = 1.0f;
        }
        clump->page = (u8)page;
        if (version >= 5) {
          clump->area_shape = (u8)EdFileReadChar();
          clump->distribution = (u8)EdFileReadChar();
        } else {
          clump->area_shape = 1;
          clump->distribution = 1;
        }
        if (version >= 6) {
          clump->kind = (u8)EdFileReadChar();
        } else {
          clump->kind = 1;
        }
        if (version >= 4) {
          clump->seed = EdFileReadInt();
          clump->min_model_size = EdFileReadFloat();
          clump->max_model_size = EdFileReadFloat();
        } else {
          clump->seed = 0;
          clump->min_model_size = 0.2f;
          clump->max_model_size = 1.7625f;
        }
        if (version >= 5) {
          clump->rotation_z = EdFileReadShort();
          clump->rotation_y = EdFileReadShort();
        } else {
          clump->rotation_z = 0;
          clump->rotation_y = 0;
        }
        if (version >= 6) {
          clump->near_distance = EdFileReadFloat();
          clump->far_distance = EdFileReadFloat();
        } else {
          clump->near_distance = 15.0f;
          clump->far_distance = 25.0f;
        }
        if (version >= 7) {
          clump->follow_terrain = (u8)EdFileReadChar();
          clump->follow_slope = (u8)EdFileReadChar();
          clump->terrain_offset = EdFileReadFloat();
        } else if (clump->kind == 1) {
          clump->follow_terrain = 0;
          clump->terrain_offset = 0.0f;
          clump->follow_slope = 0;
          clump->far_distance = clump->near_distance = 20.0f;
        } else if (clump->kind == 2) {
          clump->follow_terrain = 1;
          clump->follow_slope = 1;
          clump->terrain_offset = 0.05f;
        } else if (clump->kind == 3) {
          clump->follow_terrain = 0;
          clump->follow_slope = 0;
          clump->terrain_offset = 0.0f;
        }
        if (version >= 6 && clump->kind == 3) {
          individual = 0;
          skipped_individuals = 0;
          if (edgra_ind_clumps_used == EdgraMaxIndividualClumps) {
            skipped_individuals = clump->element_count;
            clump->element_count = 0;
          } else {
            while (IndGrassClumpsUsed[individual] != 0) {
              ++individual;
            }
            clump->individual_index = (i16)individual;
            IndGrassClumpsUsed[individual] = 1;
            if (clump->element_count > EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP) {
              skipped_individuals =
                  clump->element_count - EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
              clump->element_count = EDGRA_MAX_UNITS_PER_INDIVIDUAL_CLUMP;
            }
          }
          for (element = 0; element < clump->element_count; ++element) {
            GetIndGrassClumpInline(individual, element)->position.x =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.y =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->position.z =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->scale =
                EdFileReadFloat();
            GetIndGrassClumpInline(individual, element)->rotation_z =
                EdFileReadShort();
            GetIndGrassClumpInline(individual, element)->rotation_y =
                EdFileReadShort();
          }
          for (element = 0; element < skipped_individuals; ++element) {
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadFloat();
            EdFileReadShort();
            EdFileReadShort();
          }
        }
        clump->vector_buffer = (NUVEC *)vector_cursor;
        if (version >= 8) {
          edgra_page_vectors_valid[page] = 1;
          for (element = 0; element < clump->element_count; ++element) {
            clump->vector_buffer[element].x = EdFileReadFloat();
            clump->vector_buffer[element].y = EdFileReadFloat();
            clump->vector_buffer[element].z = EdFileReadFloat();
          }
        } else {
          edgra_page_vectors_valid[page] = 0;
        }
        if (clump->element_count < 4) {
          clump->element_count = 4;
        }
        if (clump->special_index == -1) {
          clump->element_count = 0;
        }
        if (file_index % edgra_clumpthin != 0 && edbits_editmode == 0) {
          clump->element_count = 0;
        } else if (edgra_elementthin != 1 && edbits_editmode == 0) {
          clump->element_count =
              (edgra_elementthin - 1 + clump->element_count) /
              edgra_elementthin;
        }
        if (clump->element_count > 0) {
          ++edgra_clumps_used;
          vector_cursor += clump->element_count * sizeof(NUVEC);
          edgra_last_clump_in_buffer = slot;
          edgra_free_vecbuffer = (void *)vector_cursor;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      {
        void *saved_terrain = CurTerr;
        if (edgra_page_vectors_valid[page]) {
          CurTerr = terrain;
          edgraCalculatePage(page, 0);
          CurTerr = saved_terrain;
        }
      }
      if (edbits_editmode != 1 || edgra_vecbuffer == NULL) {
        buffer->addr = vector_cursor;
      }
      return page;
    }
    EdFileSetReadWrongEndianess(0);
    EdFileClose();
    return -1;
  }
  return -1;
}

// GLOBAL: LEGOBATMAN 0x00851130
extern const f64 g_unk00851130;

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00580ce0
static void UpdateTotalPtls(DEBRIS_INFO *effect) {
  f32 active = 0.0f;
  f32 elapsed = 0.0f;
  if (elapsed < effect->particle_lifetime) {
    f64 emission =
        (f64)effect->emission_period_random + effect->emission_period;
    do {
      f32 remaining = effect->particle_lifetime - elapsed;
      if (remaining < emission) {
        active += remaining;
        elapsed += remaining;
      } else {
        active += emission;
        elapsed += emission;
      }
      remaining = effect->particle_lifetime - elapsed;
      if (remaining < effect->emission_pause) {
        elapsed += remaining;
      } else {
        elapsed += effect->emission_pause;
      }
    } while (elapsed < effect->particle_lifetime);
  }
  f32 ratio = active / elapsed;
  effect->max_particles =
      (i16)(i32)(effect->frequency * ratio * effect->particle_lifetime);
  if (effect->max_particles < 1) {
    effect->max_particles = 1;
  }
  effect->max_particles =
      (i16)(effect->max_particles * (i16)(effect->trail_count + 1));
  for (i32 i = 0; i < 512; ++i) {
    i32 id = ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id;
    if (id != -1 && id != 99999) {
      if (((DEBRIS_INFO **)((
              DebEffectView **)debtab))[debkeydata[id].effect_index] ==
          effect) {
        DebReAlloc((debris_key_s *)&debkeydata[id], effect->max_particles);
      }
    }
  }
}

extern "C" u16 EdFileReadUnsignedShort(void);
extern "C" char EdFileReadChar(void);
extern "C" i32 LookupDebrisEffectPageOnly(char *name, char page);
void FileLoadSingleEffectType(DEBRIS_INFO *destination, i32 version,
                              i8 category);
extern "C" i32 edpp_page_used[8];
// GLOBAL: LEGOBATMAN 0x00a29550
i32 g_unk00a29550;
i32 debinf_count;
// GLOBAL: LEGOBATMAN 0x00a2954c
i32 EdppUseMemcard;
// GLOBAL: LEGOBATMAN 0x00a29558
i32 edpp_types_used;
// GLOBAL: LEGOBATMAN 0x00a29554
i32 edpp_num_orphans;
// GLOBAL: LEGOBATMAN 0x00a2955c
i32 g_unk00a2955c;
// GLOBAL: LEGOBATMAN 0x00a29560
i32 g_unk00a29560;
// GLOBAL: LEGOBATMAN 0x00a28d10
i32 EdppTypesError;
// GLOBAL: LEGOBATMAN 0x00a28cbc
DEBRIS_INFO *effecttypes;

// FUNCTION: LEGOBATMAN 0x00580e30
extern "C" i32 edppLoadPage(char *path, i8 flag, struct NUGSCN_s *scene) {
  i32 page;
  i32 n;
  i32 version;
  i32 requested;
  i32 skipped = 0;
  i8 original_flag = flag;
  i32 type_index;
  DEBRIS_INFO discarded;
  i32 page_index = -1;
  if (flag == 6) {
    flag = 1;
  } else if (flag == 0) {
    page_index = 0;
  } else if (flag == 5) {
    page_index = 1;
  }
  if (page_index == -1) {
    for (page = 2; page < 8; ++page) {
      if (edpp_page_used[page] == 0) {
        page_index = page;
        break;
      }
    }
    if (page_index == -1) {
      return -1;
    }
  }
  if (EdppUseMemcard) {
    EdFileSetMedia(2);
  } else {
    EdFileSetMedia(1);
  }
  if (EdFileOpen(path, 0) == 0) {
    return -1;
  }
  type_index = 1;
  EdFileSetReadWrongEndianess(1);
  version = EdFileReadInt();
  switch (version < 5) {
  case 0:
    if (version <= 42) {
      edpp_page_used[page_index] = 1;
      EdppPageScenes[page_index] = scene;

      requested = EdFileReadInt();
      if (requested + edpp_types_used > debinf_count) {
        skipped = requested + edpp_types_used - debinf_count;
        requested = debinf_count - edpp_types_used;
        EdppTypesError = 300;
      }
      for (n = 0; n < requested; n++) {
        while (((DEBRIS_INFO **)((DebEffectView **)debtab))[type_index] !=
               NULL) {
          type_index++;
        }
        FileLoadSingleEffectType(&effecttypes[type_index], version, flag);
        effecttypes[type_index].page = (u8)page_index;
        effecttypes[type_index].native_data = NULL;
        effecttypes[type_index].last_render_time = 0.0f;
        ((DEBRIS_INFO **)((DebEffectView **)debtab))[type_index] =
            &effecttypes[type_index];
        UpdateTotalPtls(
            ((DEBRIS_INFO **)((DebEffectView **)debtab))[type_index]);
        edpp_types_used++;
      }
      for (n = 0; n < skipped; ++n) {
        FileLoadSingleEffectType(&discarded, version, flag);
      }

      if (original_flag == 1 || original_flag == 2) {
        i32 index;
        i32 instances = EdFileReadInt();
        if (instances + g_unk00a29550 > 512) {
          instances = 512 - g_unk00a29550;
        }
        edpp_num_orphans = 0;
        index = 0;
        for (n = 0; n < instances; ++n) {
          while (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != -1) {
            ++index;
          }
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].page = (i8)page_index;
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.x =
              EdFileReadFloat();
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.y =
              EdFileReadFloat();
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.z =
              EdFileReadFloat();
          if (version < 7) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_z = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_y = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_z =
                (i16)EdFileReadInt();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_y =
                (i16)EdFileReadInt();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_z =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_y =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_z =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_y =
                EdFileReadShort();
          }
          if (version >= 22) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_x =
                EdFileReadShort();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_x = 0;
          }
          if (version >= 34) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].start_offset =
                EdFileReadFloat();
          } else if (version >= 8) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].start_offset =
                (f32)(EdFileReadInt() / 60.0);
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].start_offset = 0.0f;
          }
          EdFileRead(((EDPP_PARTICLE *)&g_unk009eaef8)[index].name, 16);
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id = 99999;
          ((EDPP_PARTICLE *)&g_unk009eaef8)[index].effect_index =
              LookupDebrisEffectPageOnly(
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].name,
                  (char)page_index);
          if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].effect_index == -1) {
            ++edpp_num_orphans;
          }
          if (version >= 9) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_type =
                EdFileReadInt();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_id =
                EdFileReadInt();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_variable =
                EdFileReadFloat();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_type = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_id = -1;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_variable = 0.0f;
          }
          if (version >= 12) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_z =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_y =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_offset =
                EdFileReadFloat();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_z = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_y = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_offset = 0.0f;
          }
          if (version >= 13) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_bounce =
                EdFileReadFloat();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_bounce = 0.9f;
          }
          if (version >= 15) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_group =
                EdFileReadShort();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_group = 0;
          }
          if (version >= 27) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority =
                EdFileReadUnsignedShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].dynamic_priority =
                EdFileReadChar();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority = 20000;
            if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].effect_index != -1) {
              u8 particle_type =
                  ((DEBRIS_INFO **)((DebEffectView **)debtab))
                      [((EDPP_PARTICLE *)&g_unk009eaef8)[index].effect_index]
                          ->particle_type;
              if (particle_type == 2) {
                ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority =
                    40000;
              } else if (particle_type == 3) {
                ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority =
                    30000;
              } else if (particle_type == 0) {
                ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority =
                    20000;
              } else if (particle_type == 7) {
                ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_priority =
                    10000;
              }
            }
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].dynamic_priority = 0;
          }
          if (version >= 36) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].detail_levels =
                EdFileReadChar();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].detail_levels = 7;
          }
          if (version >= 38) {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_mode =
                EdFileReadChar();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_x =
                EdFileReadShort();
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_y =
                EdFileReadShort();
          } else {
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_mode = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_x = 0;
            ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_y = 0;
          }
          ++g_unk00a29550;
        }
      }
      EdFileSetReadWrongEndianess(0);
      EdFileClose();
      return page_index;
    }
  }
  EdFileSetReadWrongEndianess(0);
  EdFileClose();
  return -1;
}

struct DebKeyView {
  char pad0[0x2d0];
  i32 switch_type;
  i32 switch_id;
  f32 switch_variable;
  i16 refl_z;
  i16 refl_y;
  f32 refl_offset;
  f32 refl_bounce;
  char pad2e8[0x330 - 0x2e8];
};
static __forceinline void DebSetTriggerInline(i32 id, i32 type, i32 switch_id,
                                              f32 variable) {
  if (id != -1) {
    ((DebKeyView *)debkeydata)[id].switch_type = type;
    ((DebKeyView *)debkeydata)[id].switch_id = switch_id;
    ((DebKeyView *)debkeydata)[id].switch_variable = variable;
  }
}

static __forceinline void DebReflectionInline(i32 id, i16 z, i16 y, f32 offset,
                                              f32 bounce) {
  if (id != -1) {
    ((DebKeyView *)debkeydata)[id].refl_z = z;
    ((DebKeyView *)debkeydata)[id].refl_y = y;
    ((DebKeyView *)debkeydata)[id].refl_offset = offset;
    ((DebKeyView *)debkeydata)[id].refl_bounce = bounce;
  }
}

// FUNCTION: LEGOBATMAN 0x005813b0
void FUN_005813b0(void) {
  for (i32 i = 0; i < 512; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id == -1) {
      continue;
    }
    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = -1;
    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index =
        LookupDebrisEffectPageIgnore(((EDPP_PARTICLE *)&g_unk009eaef8)[i].name,
                                     0, 0);
    AddDebrisEffect(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].position.x,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].position.y,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[i].position.z);
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1) {
      debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id]
          .runtime_created = 0;
      DebrisOrientation(((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
                        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].rotation_z,
                        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].rotation_y);
      DebrisEmitterOrientation(
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].emitter_rotation_z,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].emitter_rotation_y,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].emitter_rotation_x);
      DebrisStartOffsetEx(
          &debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id],
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].start_offset);
      DebSetTriggerInline(((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
                          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].switch_type,
                          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].switch_id,
                          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].switch_variable);
      DebReflectionInline(
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].reflection_rotation_z,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].reflection_rotation_y,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].reflection_offset,
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].reflection_bounce);
      DebrisSetFacing(((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
                      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].facing_mode,
                      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].facing_rotation_x,
                      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].facing_rotation_y);
      if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1) {
        debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id]
            .render_group = ((EDPP_PARTICLE *)&g_unk009eaef8)[i].render_group;
      }
      DebrisSetRoomID(
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id,
          EdppPageScenes[((EDPP_PARTICLE *)&g_unk009eaef8)[i].page]);
    } else {
      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = 99999;
    }
    ((i32 *)&g_unk00a0fa1c)[((EDPP_PARTICLE *)&g_unk009eaef8)[i].page] = 1;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581590
void edppStartSingleEffect(i32 index) {
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != -1) {
    return;
  }
  AddDebrisEffect(&((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].effect_index,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.x,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.y,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].position.z);
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id == -1) {
    return;
  }
  debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id]
      .runtime_created = 0;
  DebrisOrientation(((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_z,
                    ((EDPP_PARTICLE *)&g_unk009eaef8)[index].rotation_y);
  DebrisEmitterOrientation(
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_z,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_y,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].emitter_rotation_x);
  DebrisStartOffsetEx(
      &debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id],
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].start_offset);
  DebrisSetTrigger(((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
                   ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_type,
                   ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_id,
                   ((EDPP_PARTICLE *)&g_unk009eaef8)[index].switch_variable);
  DebrisReflectionOrientation(
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_z,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_rotation_y,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_offset,
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].reflection_bounce);
  DebrisSetFacing(((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_mode,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_x,
                  ((EDPP_PARTICLE *)&g_unk009eaef8)[index].facing_rotation_y);
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != -1) {
    debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id]
        .render_group = ((EDPP_PARTICLE *)&g_unk009eaef8)[index].render_group;
  }
  DebrisSetRoomID(
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id,
      EdppPageScenes[((EDPP_PARTICLE *)&g_unk009eaef8)[index].page]);
  debkeydata[((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id]
      .orientation_flags =
      (u8)((EDPP_PARTICLE *)&g_unk009eaef8)[index].detail_levels;
}

#define EDPP_SHELVED 99999

void DebFreeInstantly(i32 *);

i32 g_unk00a29564;

struct Unk581730Eff {
  char pad0[0x34];
  f32 f34;
  f32 f38;
};

// FUNCTION: LEGOBATMAN 0x00581730
void FUN_00581730(i32 count) {
  i32 first;
  i32 end;
  if (count < 1) {
    first = 0;
    end = 0x200;
  } else {
    first = g_unk00a29564;
    end = g_unk00a29564 + count;
    if (end >= 0x200) {
      end = 0x200;
      g_unk00a29564 = 0;
    } else {
      g_unk00a29564 = end;
    }
  }
  for (i32 i = first; i < end; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1 &&
        ((i32 *)&g_unk00a0fa1c)[((EDPP_PARTICLE *)&g_unk009eaef8)[i].page] !=
            0 &&
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index != -1 &&
        ((i32 *)((DebEffectView **)debtab))[((EDPP_PARTICLE *)&g_unk009eaef8)[i]
                                                .effect_index] != 0) {
      Unk581730Eff *e = 0;
      f32 dist = 0.0f;
      if (((i32 *)&g_unk009e8954)[((EDPP_PARTICLE *)&g_unk009eaef8)[i].page] !=
          0) {
        dist = g_unk_00a28c9c != 0
                   ? NuVecDist(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].position,
                               g_unk_00a28c9c, 0)
                   : 0.0f;
        e = ((Unk581730Eff **)((
            DebEffectView *
                *)debtab))[((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index];
      }
      i32 start = 0;
      i32 stop = 0;
      if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id == 99999) {
        start = 1;
        if (((i32 *)&g_unk009e8954)[((EDPP_PARTICLE *)&g_unk009eaef8)[i]
                                        .page] != 0 &&
            (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
          start = 0;
        }
      } else if (((i32 *)&g_unk009e8954)[((EDPP_PARTICLE *)&g_unk009eaef8)[i]
                                             .page] != 0 &&
                 (dist < e->f34 || (e->f38 > 0.0f && e->f38 < dist))) {
        stop = 1;
      }
      if (start) {
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = -1;
        edppStartSingleEffect(i);
        if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id == -1) {
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = 99999;
        }
      } else if (stop) {
        DebFree(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id);
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = 99999;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005818d0
void FUN_005818d0(i32 page) {
  for (i32 i = 0; i < 512; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1 &&
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].page == (i8)page) {
      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index =
          LookupDebrisEffectPageIgnore(
              ((EDPP_PARTICLE *)&g_unk009eaef8)[i].name, page, 0);
    }
  }
  ((i32 *)&g_unk00a0fa1c)[(i8)page] = 1;
  FUN_00581730(-1);
}

// GLOBAL: LEGOBATMAN 0x009e8954
Unk_009e8954_s g_unk009e8954;
// GLOBAL: LEGOBATMAN 0x009e89a8
extern i32 g_unk009e89a8;

// FUNCTION: LEGOBATMAN 0x00581930
void Unk_00581930(i32 page) {
  ((i32 *)&g_unk009e8954)[(i8)page] = 1;
  g_unk009e89a8 = 1;
  FUN_005818d0(page);
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00581960
void edppPtlShelve(i32 index) {
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != -1 &&
      ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != EDPP_SHELVED) {
    DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id);
    ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id = EDPP_SHELVED;
  }
}

// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005819a0
void edppPtlDestroy(i32 index) {
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != -1) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id != EDPP_SHELVED) {
      DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id);
    }
    --g_unk00a29550;
    ((EDPP_PARTICLE *)&g_unk009eaef8)[index].instance_id = -1;
  }
}

extern i32 g_unk009eae90;

struct Unk5819e0Eff {
  char pad0[0x11];
  i8 page;
};

// FUNCTION: LEGOBATMAN 0x005819e0
extern "C" void edppStopPage(i8 page) {
  ((i32 *)&g_unk00a0fa1c)[page] = 0;
  ((i32 *)&g_unk009e8954)[page] = 0;
  g_unk009e89a8 = 0;
  for (i32 i = 0; i < 8; i++) {
    if (((i32 *)&g_unk009e8954)[i] != 0) {
      g_unk009e89a8 = 1;
      break;
    }
  }
  for (i32 i = 0; i < 512; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1 &&
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != 99999) {
      if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].page == page) {
        DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id);
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = 99999;
      } else if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index > 0 &&
                 ((Unk5819e0Eff **)((DebEffectView **)debtab))
                         [((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index] !=
                     0 &&
                 ((Unk5819e0Eff **)((DebEffectView **)debtab))
                         [((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index]
                             ->page == page) {
        DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id);
        g_unk00a29550--;
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = -1;
      }
    }
  }
  for (i32 e = 1; e < debinf_count; e++) {
    if (((Unk5819e0Eff **)((DebEffectView **)debtab))[e] != 0 &&
        ((Unk5819e0Eff **)((DebEffectView **)debtab))[e]->page == page) {
      for (i32 k = 0; k < maxdebkeys; k++) {
        if (debkeydata[k].effect_index == e) {
          i32 key = k;
          DebFreeInstantly(&key);
        }
      }
      DebFreeOrphansInstantly((debris_info_s *)((DebEffectView **)debtab)[e]);
    }
  }
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

struct PageFreeLock {
  char pad0[0x13];
  char disabled;
  char pad14[0x428 - 0x14];
};
struct PageFreeEff {
  char pad0[0x11];
  i8 page;
  char pad12[0x2a8 - 0x12];
  i32 slot;
};
struct PageFreeKey {
  char pad0[0x182];
  i16 effect_index;
  char pad184[0x330 - 0x184];
};
extern "C" i32 edpp_page_used[8];
struct debris_info_s;
extern debris_info_s **debtab;
struct debris_info_s;
extern debris_info_s *effecttypes;
struct debris_key_s;
extern debris_key_s *debkeydata;
struct debris_part_header_s;
debris_part_header_s **DmaDebTypes;

// FUNCTION: LEGOBATMAN 0x00581b20
extern "C" void edppClearPage(i8 page) {
  i32 i;
  i32 k;
  i32 key;
  ((i32 *)&g_unk00a0fa1c)[page] = 0;
  edpp_page_used[page] = 0;
  for (i = 0; i < 512; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].page == page &&
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != -1) {
      if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != 99999) {
        DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id);
      }
      g_unk00a29550--;
      ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = -1;
    }
  }
  for (i = 1; i < debinf_count; i++) {
    if (((PageFreeEff **)((DebEffectView **)debtab))[i] != 0 &&
        ((PageFreeEff **)((DebEffectView **)debtab))[i]->page == page) {
      if (((PageFreeLock *)effecttypes)[i].disabled != 0) {
        do {
          Sleep(1);
        } while (((PageFreeLock *)effecttypes)[i].disabled != 0);
      }
      ((PageFreeLock *)effecttypes)[i].disabled = 1;
      for (k = 0; k < maxdebkeys; k++) {
        if (((PageFreeKey *)debkeydata)[k].effect_index == i) {
          key = k;
          DebFreeInstantly(&key);
        }
      }
      DebFreeOrphansInstantly(
          (debris_info_s *)((PageFreeEff **)((DebEffectView **)debtab))[i]);
      if (((PageFreeEff **)((DebEffectView **)debtab))[i]->slot != 0) {
        freeDmaDebType--;
        ((i32 *)DmaDebTypes)[freeDmaDebType] =
            ((PageFreeEff **)((DebEffectView **)debtab))[i]->slot;
        ((PageFreeEff **)((DebEffectView **)debtab))[i]->slot = 0;
      }
      ((PageFreeEff **)((DebEffectView **)debtab))[i] = 0;
      edpp_types_used--;
      ((PageFreeLock *)effecttypes)[i].disabled = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00581ca0
void FUN_00581ca0(i32 a) {
  if (((EDPP_PARTICLE *)&g_unk009eaef8)[g_unk009eae90].effect_index == a) {
    g_unk009eae90 = -1;
  }
  DebFreeOrphansInstantly((debris_info_s *)((DebEffectView **)debtab)[a]);
  i32 page =
      LookupDebrisEffectPageIgnore((char *)((DebEffectView **)debtab)[a], 1, a);
  for (i32 i = 0; i < 512; i++) {
    if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index == a) {
      if (page == -1) {
        if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id != page) {
          if (((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id !=
              EDPP_SHELVED) {
            DebFreeInstantly(&((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id);
          }
          g_unk00a29550--;
          ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id = -1;
        }
      } else {
        i32 id = ((EDPP_PARTICLE *)&g_unk009eaef8)[i].instance_id;
        if (id != -1 && id != EDPP_SHELVED) {
          debkeydata[id].effect_index = (i16)page;
        }
        ((EDPP_PARTICLE *)&g_unk009eaef8)[i].effect_index = page;
      }
    }
  }
  for (i32 i = 0; i < maxdebkeys; i++) {
    if (debkeydata[i].effect_index == a) {
      if (page == -1) {
        i32 k = i;
        DebFreeInstantly(&k);
      } else {
        debkeydata[i].effect_index = (i16)page;
      }
    }
  }
  ((DebEffectView **)debtab)[a] = 0;
  edpp_types_used--;
}

// GLOBAL: LEGOBATMAN 0x00a28c8c
u32 debris_trash_space;
// GLOBAL: LEGOBATMAN 0x00a28c94
i32 debris_setup_called;
// GLOBAL: LEGOBATMAN 0x00a28c98
i32 DebrisArenaInitialized;
// GLOBAL: LEGOBATMAN 0x00a2957c
nuvec_s g_listenerLoopPosition;

extern "C" void NewTerrainScaleYMask(NUVEC *position, NUVEC *movement,
                                     u8 *hit_flags, i32 object_index,
                                     f32 radius, f32 collision_radius,
                                     f32 object_scale, i32 embedded_retry,
                                     i32 scan_flags, i32 terrain_mask);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583180
extern "C" void NewTerrainScaleY(NUVEC *position, NUVEC *movement,
                                 u8 *hit_flags, i32 object_index, f32 radius,
                                 f32 collision_radius, f32 object_scale,
                                 i32 embedded_retry, i32 scan_flags) {
  NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                       collision_radius, object_scale, embedded_retry,
                       scan_flags, 0);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x005831d0
extern "C" i32 NewRayCastScaleY(NUVEC *position, NUVEC *movement, f32 radius,
                                f32 scale_y, i32 scan_flags) {
  return NewRayCastScaleYMask(position, movement, radius, scale_y, scan_flags,
                              0);
}

struct Fse2Eff {
  char pad0[0x38];
  f32 clip_extent;
  f32 sound_range;
  f32 sound_range_override;
  char pad44[0x2f1 - 0x44];
  u8 time_group;
  char pad2f2[0x3e0 - 0x2f2];
  i32 sound_data[12];
};
struct Fse2Key {
  char pad0[0x184];
  u8 finite;
  char pad185[0x1d4 - 0x185];
  i32 finite_count;
  u16 emission_disabled;
  char pad1da[0x1e0 - 0x1da];
  f32 emission_time;
  f32 emission_end_time;
  char pad1e8[0x2f5 - 0x1e8];
  u8 process_collision_sound;
  char pad2f6[0x31c - 0x2f6];
  f32 cutoff_distance;
  f32 pad320;
  f32 emission_epoch;
  char pad328[0x330 - 0x328];
};
i32 update_debris_enabled = 1;
struct nuvec_s;
extern nuvec_s *g_unk_00a28c9c;
extern char *g_unk_00a28cc0;
// Takes the stand-in's address so it keeps the original's stack convention.
void *Unk_AddrUser_00558580(void) { return (void *)SetSfxBitOnByIndex; }
void PlaySfxByIdEx(i32 sfx, NUVEC *pos, f32 volume, f32 pitch);
f32 NuVecDist(NUVEC *v0, NUVEC *v1, NUVEC *d);
void DebrisEmitterMomentum(i32 handle, f32 x, f32 y, f32 z);
void DebrisParticleMomentum(i32 handle, f32 x, f32 y, f32 z);

#define KEY(h) (((Fse2Key *)debkeydata)[h])
#define EFF(e) (((Fse2Eff **)((DebEffectView **)debtab))[e])

// FUNCTION: LEGOBATMAN 0x00583200
void AddFiniteShotDebrisEffect2(i32 *handle, i32 effect, NUVEC *position,
                                NUVEC *emitter_momentum,
                                NUVEC *particle_momentum, i32 count) {
  i32 sound;
  f32 now;
  f32 offset;
  f32 range;
  f32 volume;
  if (!debris_suspended && update_debris_enabled) {
    f32 y;
    f32 emission_time;
    y = position->y;
    AddDebrisEffect(handle, effect, position->x, y, position->z);
    if (*handle == -1) {
      return;
    }
    KEY(*handle).finite_count = count;
    now = EFF(effect)->time_group == 4 ? panelglobaltime : globaltime;
    KEY(*handle).emission_disabled = 0;
    emission_time = KEY(*handle).emission_time;
    offset = emission_time - now;
    KEY(*handle).emission_time -= offset;
    KEY(*handle).emission_end_time -= offset;
    KEY(*handle).emission_epoch = KEY(*handle).pad320;
    KEY(*handle).finite = 1;
    KEY(*handle).cutoff_distance =
        g_unk_00a28c9c == 0
            ? 0.0f
            : NuVecDist(position, (NUVEC *)g_unk_00a28c9c, NULL);
    if (KEY(*handle).process_collision_sound != 0) {
      volume = 0.0f;
      if (EFF(effect)->sound_range_override == 0.0f) {
        if (EFF(effect)->sound_range == 0.0f) {
          range = EFF(effect)->clip_extent;
        } else {
          range = EFF(effect)->sound_range;
        }
      } else {
        range = EFF(effect)->sound_range_override;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e) {
            SetSfxBitOnByIndex(EFF(effect)->sound_data[sound * 3]);
          }
        }
        volume = (range - KEY(*handle).cutoff_distance) / range;
      }
      if (KEY(*handle).cutoff_distance < range) {
        for (sound = 0; sound < 4; ++sound) {
          if (EFF(effect)->sound_data[sound * 3] != -1 &&
              EFF(effect)->sound_data[sound * 3] != 0x270e &&
              EFF(effect)->sound_data[sound * 3 + 1] == 1) {
            PlaySfxByIdEx(EFF(effect)->sound_data[sound * 3], position, volume,
                          1.0f);
          }
        }
      }
    }
    if (emitter_momentum != NULL) {
      DebrisEmitterMomentum(*handle, emitter_momentum->x, emitter_momentum->y,
                            emitter_momentum->z);
    }
    if (particle_momentum != NULL) {
      DebrisParticleMomentum(*handle, particle_momentum->x,
                             particle_momentum->y, particle_momentum->z);
    }
  }
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x005834f0
void AddFiniteShotDebrisEffect(i32 *handle, i32 effect, NUVEC *position,
                               i32 count) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
}

// from saga legoapi/render/fx/parts.cpp
// FUNCTION: LEGOBATMAN 0x00583520
void AddScaledFiniteShotDebrisEffect(i32 *key, i32 effect, NUVEC *position,
                                     NUVEC *orientation, NUVEC *momentum,
                                     i32 count, f32 scale) {
  i32 scaled = CreateScaledEffect(effect, scale);
  if (scaled != -1) {
    AddFiniteShotDebrisEffect2(key, scaled, position, orientation, momentum,
                               count);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583560
void AddFiniteShotDebrisEffectUserData(i32 *handle, i32 effect, NUVEC *position,
                                       i32 count, void *user_data) {
  AddFiniteShotDebrisEffect2(handle, effect, position, NULL, NULL, count);
  if (*handle != -1) {
    debkeydata[*handle].user_data = user_data;
  }
}


i32 g_unk0095debc = 1;

i32 globalframes;

void FUN_0057e960(void);
void FUN_005835b0(void);

struct Unk5835b0Eff {
  char pad0[0x2a8];
  i32 slot;
  f32 age;
  char pad2b0[0x2f1 - 0x2b0];
  u8 kind;
  char pad2f2[0x424 - 0x2f2];
  i32 f424;
};
i32 g_unk00a2958c;
i32 g_unk0095e060 = 1;
extern i32 freeDmaDebType;
extern i32 debinf_count;
#define DT ((Unk5835b0Eff **)((DebEffectView **)debtab))
struct debris_part_header_s;
extern debris_part_header_s **DmaDebTypes;
void FUN_00581ca0(i32 a);

// FUNCTION: LEGOBATMAN 0x005835b0
void FUN_005835b0(void) {
  g_unk00a2958c++;
  if (g_unk00a2958c > 5) {
    i32 i = g_unk0095e060;
    if ((DT[i] != 0 ? (g_unk00a2958c = 0, 1) : (g_unk00a2958c = 0, 0)) &&
        DT[i]->slot != 0) {
      f32 lim = DT[i]->kind == 4 ? panelglobaltime : globaltime;
      if (lim > DT[i]->age + 5.0) {
        freeDmaDebType--;
        ((i32 *)DmaDebTypes)[freeDmaDebType] = DT[i]->slot;
        DT[i]->slot = 0;
        if (DT[i]->f424 != 0) {
          FUN_00581ca0(i);
          i = g_unk0095e060;
        }
      }
    }
    i++;
    g_unk0095e060 = i;
    if (i >= debinf_count) {
      g_unk0095e060 = 1;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005836a0
void FUN_005836a0(i32 a) {
  if (update_debris_enabled && g_unk0095debc && !debris_suspended) {
    panelglobaltime += g_debrisSetterF32;
    debris_render_panel_time += g_debrisSetterF32;
    DebrisProcessControlChunks(1);
    if (!a) {
      if (g_unk009e89a8) {
        FUN_00581730(0x10);
      }
      globaltime += g_debrisSetterF32;
      globalframes++;
      debris_render_global_time += g_debrisSetterF32;
      FUN_005835b0();
      DebrisProcessTriggers();
      DebrisProcessAllocation();
      FUN_0057e960();
      a = 0;
      DebrisProcessControlChunks(a);
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc gameapi/gameliball.cpp
// FUNCTION: LEGOBATMAN 0x00583760
void NewTerrain(NUVEC *position, NUVEC *movement, u8 *hit_flags,
                i32 object_index, f32 radius, f32 collision_radius,
                i32 scan_flags) {
  if (CurTerr != NULL) {
    NewTerrainScaleYMask(position, movement, hit_flags, object_index, radius,
                         collision_radius, 1.0f, 0, scan_flags, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005837b0
void Unk_005837b0(void) {}
