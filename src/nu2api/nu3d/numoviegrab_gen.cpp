// nu2api/nu3d/numoviegrab_gen.cpp is named by the allocations in
// NuMovieGrabBegin. The Mac symbols place NuFileWriteBlockHeader,
// NuFileEndBlock and WriteAVIIndexEntry immediately before the public
// NuMovieGrab functions.

#include "numoviegrab_gen_api.h"

#include "numoviegrab.h"
// Keep nustring before stdio. Its declarations affect which register
// VC8 uses for the TGA frame number in NuMovieGrabFrame.
#include "../nucore/nustring.h"
#include <stdio.h>

#include "../nucore/numem_unk_api.h"
#include "../nucore/nupad_gen_api.h"
#include "pc/NuMovieGrab_PC_api.h"

// GLOBAL: LEGOBATMAN 0x029e6518
i32 g_unk029e6518;
// GLOBAL: LEGOBATMAN 0x029f18a0
i32 g_unk029f18a0[32]; // chunk stack, up to the next object at 0x029f1920

// FUNCTION: LEGOBATMAN 0x00708d00
static i32 NuFileWriteBlockHeader(i32 file, char *data, char *data2) {
  NuFileWrite(file, data, 4);
  g_unk029f18a0[g_unk029e6518] = NuFilePos(file);
  g_unk029e6518++;
  NuFileWriteInt(file, 0);
  if (data2 != 0) {
    NuFileWrite(file, data2, 4);
  }
  return g_unk029e6518 - 1;
}

// FUNCTION: LEGOBATMAN 0x00708d50
static i32 FUN_00708d50(i32 file, const char *tag, u32 size, u32 *extra) {
  char buf[12];
  *(u32 *)buf = *(const u32 *)tag;
  *(u32 *)(buf + 4) = size;
  if (extra)
    *(u32 *)(buf + 8) = *extra;
  NuFileWrite(file, buf, 4);
  NuFileWriteUnsignedInt(file, *(u32 *)(buf + 4));
  if (extra)
    NuFileWrite(file, buf + 8, 4);
  return g_unk029e6518;
}

// FUNCTION: LEGOBATMAN 0x00708dc0
static void NuFileEndBlock(i32 file) {
  g_unk029e6518--;
  i32 start = g_unk029f18a0[g_unk029e6518];
  i32 end = NuFilePos(file);
  NuFileSeek(file, start, 0);
  NuFileWriteInt(file, end - start - 4);
  NuFileSeek(file, end, 0);
}

struct Unk708e10Data {
  u32 a, b, c;
  u16 d, e;
  u32 f, g, h, i, j, k;
};

// FUNCTION: LEGOBATMAN 0x00708e10
static void Unk_WriteHeader(i32 file, Unk708e10Data *s) {
  NuFileWriteUnsignedInt(file, s->a);
  NuFileWriteUnsignedInt(file, s->b);
  NuFileWriteUnsignedInt(file, s->c);
  NuFileWriteUnsignedShort(file, s->d);
  NuFileWriteUnsignedShort(file, s->e);
  NuFileWriteUnsignedInt(file, s->f);
  NuFileWriteUnsignedInt(file, s->g);
  NuFileWriteUnsignedInt(file, s->h);
  NuFileWriteUnsignedInt(file, s->i);
  NuFileWriteUnsignedInt(file, s->j);
  NuFileWriteUnsignedInt(file, s->k);
}

// FUNCTION: LEGOBATMAN 0x00708e90
static void WriteAVIIndexEntry(i32 file, u32 *values) {
  NuFileWriteInt(file, values[0]);
  NuFileWriteInt(file, values[1]);
  NuFileWriteInt(file, values[2]);
  NuFileWriteInt(file, values[3]);
}

// Keeps a copy of WriteAVIIndexEntry: NuMovieGrabEnd inlines it.
void Unk_InlineUser_00708e90(u32 *a, u32 *b, i32 file) {
  WriteAVIIndexEntry(file, a);
  WriteAVIIndexEntry(file, b);
}

// FUNCTION: LEGOBATMAN 0x00708ec0
static void FUN_00708ec0(i32 file, u32 *header) {
  NuFileWriteInt(file, header[0]);
  NuFileWriteInt(file, header[1]);
  NuFileWriteInt(file, header[2]);
  NuFileWriteInt(file, header[3]);
  NuFileWriteInt(file, header[4]);
  NuFileWriteInt(file, header[5]);
  NuFileWriteInt(file, header[6]);
  NuFileWriteInt(file, header[7]);
  NuFileWriteInt(file, header[8]);
  NuFileWriteInt(file, header[9]);
  NuFileWriteInt(file, header[10]);
  NuFileWriteInt(file, header[11]);
  NuFileWriteInt(file, header[12]);
  NuFileWriteInt(file, header[13]);
}

struct Unk708f60Data {
  i32 i[12];
  u16 left, top, right, bottom;
};
// FUNCTION: LEGOBATMAN 0x00708f60
static void Unk_WriteBody(i32 file, Unk708f60Data *d) {
  NuFileWriteInt(file, d->i[0]);
  NuFileWriteInt(file, d->i[1]);
  NuFileWriteInt(file, d->i[2]);
  NuFileWriteInt(file, d->i[3]);
  NuFileWriteInt(file, d->i[4]);
  NuFileWriteInt(file, d->i[5]);
  NuFileWriteInt(file, d->i[6]);
  NuFileWriteInt(file, d->i[7]);
  NuFileWriteInt(file, d->i[8]);
  NuFileWriteInt(file, d->i[9]);
  NuFileWriteInt(file, d->i[10]);
  NuFileWriteInt(file, d->i[11]);
  NuFileWriteShort(file, d->left);
  NuFileWriteShort(file, d->top);
  NuFileWriteShort(file, d->right);
  NuFileWriteShort(file, d->bottom);
}

// GLOBAL: LEGOBATMAN 0x029f3ea8
i32 g_unk029f3ea8;
// GLOBAL: LEGOBATMAN 0x029f3eac
i32 g_unk029f3eac;

// FUNCTION: LEGOBATMAN 0x00709010
static __declspec(noinline) void Unk_00709010(i32 file, i32 *value) {
  NuFileWriteInt(file, *value);
}

// Keeps Unk_00709010 alive and static: its callers are not known.
void Unk_InlineUser_00709010(i32 file, i32 *value) {
  Unk_00709010(file, value);
}

// GLOBAL: LEGOBATMAN 0x009a2358
i32 g_unk009a2358 = 30;
// GLOBAL: LEGOBATMAN 0x009a2360
char g_unk009a2360[256] = "moviegrab";
// GLOBAL: LEGOBATMAN 0x029f3ea0
i32 g_unk029f3ea0;
// GLOBAL: LEGOBATMAN 0x029f3ea4
i32 g_unk029f3ea4;
// GLOBAL: LEGOBATMAN 0x029f3eb0
i32 g_unk029f3eb0;

// FUNCTION: LEGOBATMAN 0x00709020
extern "C" void NuMovieGrabSetInfo(const char *name, i32 a, i32 unused1,
                                   i32 unused2, i32 b, i32 c, i32 d) {
  NuStrCpy(g_unk009a2360, name);
  g_unk009a2358 = a;
  g_unk029f3eb0 = b;
  g_unk029f3ea0 = c;
  g_unk029f3ea4 = d;
}

// FUNCTION: LEGOBATMAN 0x00709060
extern "C" void NuMovieGrabSetOutputResolution(i32 width, i32 height) {
  g_unk029f3ea8 = width;
  g_unk029f3eac = height;
}

// GLOBAL: LEGOBATMAN 0x029f1940
numoviegrabinfo_s g_unk029f1940;
// GLOBAL: LEGOBATMAN 0x029f1898
static i32 g_unk029f1898 = 0;
// GLOBAL: LEGOBATMAN 0x029f3eb4
i32 g_unk029f3eb4;
// GLOBAL: LEGOBATMAN 0x029f3eb8
i32 g_unk029f3eb8;
// GLOBAL: LEGOBATMAN 0x029f3e9c
i32 g_unk029f3e9c;
// GLOBAL: LEGOBATMAN 0x009a2350
i32 g_unk009a2350 = 720;
// GLOBAL: LEGOBATMAN 0x009a2354
i32 g_unk009a2354 = 480;
// GLOBAL: LEGOBATMAN 0x009a235c
i32 g_unk009a235c = 1;
// GLOBAL: LEGOBATMAN 0x009a234c
u32 g_unk009a234c = 1200;
// GLOBAL: LEGOBATMAN 0x029e3ad0
static i32 g_unk029e3ad0;
// GLOBAL: LEGOBATMAN 0x029df928
i32 g_unk029df928;
// GLOBAL: LEGOBATMAN 0x029df92c
i32 g_unk029df92c;
// GLOBAL: LEGOBATMAN 0x029ee86c
i32 g_unk029ee86c;
// GLOBAL: LEGOBATMAN 0x029f1a18
i32 g_unk029f1a18;
// GLOBAL: LEGOBATMAN 0x029ee7a4
u32 *g_unk029ee7a4;
// GLOBAL: LEGOBATMAN 0x029edc94
u32 *g_unk029edc94;

// FUNCTION: LEGOBATMAN 0x00709080
extern "C" i32 NuMovieGrabBegin(void) {
  char path[0x100];
  char app_dir[0x100];
  char message[0x400];
  Unk708e10Data hdr;
  u32 avih[14];
  u32 strh[14];
  u32 dmlh;
  i32 file;

  if (g_unk029f1898 != 0)
    return 0;
  g_unk029f1940.bpp = (g_unk029f3ea0 != 0) + 3;
  g_unk029f1940.width = g_unk029f3ea8;
  g_unk029f1940.height = g_unk029f3eac;
  g_unk029f1940.flags = g_unk029f3eb8 != 0 ? 0x5a : 0;
  if (NuMovieGrabAttachFrameBuffer(&g_unk029f1940) == 0)
    return 0;
  g_unk009a2350 = g_unk029f1940.width;
  g_unk009a2354 = g_unk029f1940.height;
  g_unk009a234c =
      0x7ffff800u / (u32)(g_unk029f1940.height * g_unk029f1940.width * 3);
  g_unk029e6518 = 0;
  g_unk029e3ad0 = 0;
  g_unk029df928 = 0;
  NuFileGetAppDirectory(app_dir);
  if (g_unk029f3ea0 != 0) {
    sprintf(path, "%s_%05d.tga", g_unk009a2360, g_unk029e3ad0 + g_unk029f3ea4);
  } else {
    sprintf(path, "%s_%03d.avi", g_unk009a2360, g_unk029f3e9c);
    if (g_unk029f3eb0 == 0) {
      do {
        i32 existing = NuFileOpen(path, 0);
        if (existing == 0)
          goto opened;
        NuFileClose(existing);
        g_unk029f3e9c++;
        sprintf(path, "%s_%03d.avi", g_unk009a2360, g_unk029f3e9c);
      } while (g_unk029f3eb0 == 0);
    }
    g_unk029f3eb0 = 0;
  }
opened:
  file = NuFileOpen(path, 1);
  g_unk029f1898 = file;
  if (file != 0) {
    if (g_unk029f3ea0 != 0) {
      NuFileClose(file);
      g_unk029f1898 = 0;
      return 1;
    }
    g_unk029ee7a4 =
        (u32 *)NuMemAllocFn(0x46500,
                            "c:\\tt\\legobatman1_clean\\batman_"
                            "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
                            0x1a1);
    g_unk029edc94 =
        (u32 *)NuMemAllocFn(0x46500,
                            "c:\\tt\\legobatman1_clean\\batman_"
                            "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
                            0x1a2);
    NuFileWriteBlockHeader(file, "RIFF", "AVI ");
    NuFileWriteBlockHeader(file, "LIST", "hdrl");
    NuFileWriteBlockHeader(file, "avih", 0);
    g_unk029ee86c = NuFilePos(file);
    NuFileWrite(file, avih, 0x38);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, "LIST", "strl");
    NuFileWriteBlockHeader(file, "strh", 0);
    g_unk029f1a18 = NuFilePos(file);
    NuFileWrite(file, strh, 0x38);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, "strf", 0);
    hdr.a = 0x28;
    hdr.b = g_unk009a2350;
    hdr.c = g_unk009a2354;
    hdr.d = 1;
    hdr.e = 0x18;
    hdr.f = g_unk029f3eb8 != 0 ? 0x47504a4d : 0;
    hdr.g = g_unk009a2354 * g_unk009a2350 * 3;
    hdr.h = g_unk029f3eb8 == 0;
    hdr.i = hdr.h;
    hdr.j = 0;
    hdr.k = 0;
    Unk_WriteHeader(file, &hdr);
    NuFileEndBlock(file);
    NuFileEndBlock(file);
    if (g_unk029f3eb8 != 0) {
      NuFileWriteBlockHeader(file, "LIST", "odml");
      NuFileWriteBlockHeader(file, "dmlh", 0);
      g_unk029df92c = NuFilePos(file);
      NuFileWrite(file, &dmlh, 4);
      NuFileEndBlock(file);
      NuFileEndBlock(file);
    }
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, "JUNK", 0);
    i32 pos = NuFilePos(file);
    if (pos < 0x7f4)
      NuFileWrite(file, g_unk029ee7a4, 0x7f4 - pos);
    NuFileEndBlock(file);
    NuFileWriteBlockHeader(file, "LIST", "movi");
    return 1;
  }
  sprintf_s(message, 0x400, "Failed to write TGA to path %s!", path);
  NuMovieGrabDetachFrameBuffer(&g_unk029f1940);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00709550
extern "C" void NuMovieGrabEnd(void) {
  u32 avih[14];
  Unk708f60Data strh;
  i32 file;
  i32 i;
  u32 entry[4];

  if (g_unk029f1898 == 0)
    return;
  NuMovieGrabDetachFrameBuffer(&g_unk029f1940);
  NuFileEndBlock(g_unk029f1898);
  file = g_unk029f1898;
  if (g_unk029f3eb8 != 0) {
    NuFileWriteBlockHeader(file, "idx1", 0);
    for (i = 0; i < g_unk029e3ad0; i++) {
      entry[0] = 0x62643030;
      entry[1] = 0x10;
      entry[2] = g_unk029ee7a4[i];
      entry[3] = g_unk029edc94[i];
      WriteAVIIndexEntry(g_unk029f1898, entry);
    }
    NuFileEndBlock(g_unk029f1898);
  } else {
    entry[0] = 0x62643030;
    entry[1] = 0x10;
    entry[3] = g_unk009a2350 * g_unk009a2354 * 3;
    NuFileWriteBlockHeader(file, "idx1", 0);
    for (i = 0; i < g_unk029e3ad0; i++) {
      entry[2] = g_unk029ee7a4[i];
      WriteAVIIndexEntry(g_unk029f1898, entry);
    }
    NuFileEndBlock(g_unk029f1898);
  }
  NuFileEndBlock(g_unk029f1898);
  NuFileSeek(g_unk029f1898, g_unk029ee86c, 0);
  avih[0] = g_unk009a235c * 1000000 / g_unk009a2358;
  avih[1] = g_unk009a2358 * g_unk009a2354 * g_unk009a2350 * 3 / g_unk009a235c;
  avih[2] = 0;
  avih[3] = g_unk029f3eb8 != 0 ? 0x1f : 0x810;
  avih[4] = g_unk029e3ad0;
  avih[5] = 0;
  avih[6] = 1;
  avih[7] = g_unk029f3eb8 != 0 ? 0 : g_unk009a2354 * g_unk009a2350 * 4;
  avih[8] = g_unk009a2350;
  avih[9] = g_unk009a2354;
  avih[10] = 0;
  avih[11] = 0;
  avih[12] = 0;
  avih[13] = 0;
  FUN_00708ec0(g_unk029f1898, avih);
  NuFileSeek(g_unk029f1898, g_unk029f1a18, 0);
  strh.i[0] = 0x73646976;
  strh.i[1] = g_unk029f3eb8 != 0 ? 0x67706a6d : 0x20424944;
  strh.i[2] = 0;
  strh.i[3] = 0;
  strh.i[4] = 0;
  strh.i[5] = g_unk009a235c;
  strh.i[6] = g_unk009a2358;
  strh.i[7] = 0;
  strh.i[8] = g_unk029e3ad0;
  strh.i[9] = g_unk009a2354 * g_unk009a2350 * 4;
  strh.i[10] = 1;
  strh.i[11] = 0;
  strh.left = 0;
  strh.top = 0;
  strh.right = g_unk009a2350;
  strh.bottom = g_unk009a2354;
  Unk_WriteBody(g_unk029f1898, &strh);
  if (g_unk029f3eb8 != 0) {
    NuFileSeek(g_unk029f1898, g_unk029df92c, 0);
    NuFileWriteInt(g_unk029f1898, g_unk029e3ad0);
  }
  NuMemFreeFn(g_unk029ee7a4,
              "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
              0x24d);
  NuMemFreeFn(g_unk029edc94,
              "c:\\tt\\legobatman1_clean\\batman_"
              "resub2\\nu2api\\nu3d\\numoviegrab_gen.cpp",
              0x24e);
  NuFileClose(g_unk029f1898);
  g_unk029f1898 = 0;
  g_unk029f3eb8 = 0;
}

// FUNCTION: LEGOBATMAN 0x00709970
extern "C" i32 NuMovieGrabFrame(void) {
  char path[0x100];
  char app_dir[0x100];
  i32 zero; // every zero TGA header field is written from here
  u8 image_type;
  u8 bits_per_pixel;
  i32 file;

  if (g_unk029f3ea0 != 0) {
    if (g_unk029f3eb4 != 0) {
      if (g_unk029f3ea0 == 1) {
        if (NuMovieGrabBegin() == 0) {
          g_unk029f3eb4 = 0;
          return 0;
        }
        g_unk029f3ea0 = 2;
      }
      NuMovieGrabGetFrame(&g_unk029f1940);
      NuFileGetAppDirectory(app_dir);
      sprintf(path, "%s_%05d.tga", g_unk009a2360,
              g_unk029e3ad0 + g_unk029f3ea4);
      file = NuFileOpen(path, 1);
      if (file == 0)
        return 0;
      zero = 0;
      image_type = 2;
      bits_per_pixel = 0x20;
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &image_type, 1);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &zero, 2);
      NuFileWrite(file, &g_unk009a2350, 2);
      NuFileWrite(file, &g_unk009a2354, 2);
      NuFileWrite(file, &bits_per_pixel, 1);
      NuFileWrite(file, &zero, 1);
      NuFileWrite(file, g_unk029f1940.buffer,
                  g_unk029f1940.bpp * g_unk009a2354 * g_unk009a2350);
      NuFileClose(file);
      g_unk029e3ad0++;
      return 1;
    }
    if (g_unk029f3ea0 == 2)
      g_unk029f3ea0 = 1;
    return 1;
  }
  if (g_unk029f1898 == 0 && g_unk029f3eb4 != 0)
    NuMovieGrabBegin();
  if (g_unk029f1898 != 0) {
    if (g_unk029f3eb4 == 0) {
      NuMovieGrabEnd();
      return 0;
    }
    if ((u32)g_unk029e3ad0 >= g_unk009a234c) {
      NuMovieGrabEnd();
      NuMovieGrabBegin();
    }
    if (g_unk029f3eb8 != 0) {
      NuMovieGrabGetFrame(&g_unk029f1940);
      if (g_unk029f1940.size % 2 != 0)
        g_unk029f1940.size++;
      g_unk029ee7a4[g_unk029e3ad0] =
          NuFilePos(g_unk029f1898) - g_unk029f18a0[g_unk029e6518 - 1] - 4;
      g_unk029edc94[g_unk029e3ad0] = g_unk029f1940.size;
      FUN_00708d50(g_unk029f1898, "00dc", g_unk029f1940.size, 0);
      NuFileWrite(g_unk029f1898,
                  (char *)g_unk029f1940.buffer +
                      g_unk029f1940.width * g_unk029f1940.height * 3,
                  g_unk029f1940.size);
      g_unk029e3ad0++;
      return 1;
    }
    g_unk029ee7a4[g_unk029e3ad0] =
        NuFilePos(g_unk029f1898) - g_unk029f18a0[g_unk029e6518 - 1] - 4;
    NuMovieGrabGetFrame(&g_unk029f1940);
    u32 size = g_unk009a2354 * g_unk009a2350 * 3;
    FUN_00708d50(g_unk029f1898, "00db", size, 0);
    NuFileWrite(g_unk029f1898, g_unk029f1940.buffer,
                g_unk009a2354 * g_unk009a2350 * 3);
    g_unk029e3ad0++;
    return 1;
  }
  if (g_unk029f3eb4 != 0)
    NuMovieGrabBegin();
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00709d30
extern "C" void NuMovieGrabActivate(i32 value) { g_unk029f3eb4 = value; }

// FUNCTION: LEGOBATMAN 0x00709d40
extern "C" void NuMovieGrabMjpegActivate(i32 value) {
  g_unk029f3eb4 = value;
  if (value != 0)
    g_unk029f3eb8 = 1;
}
