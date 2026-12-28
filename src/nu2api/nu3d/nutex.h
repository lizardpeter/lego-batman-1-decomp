#pragma once

#include "../nucore/common.h"

struct IDirect3DTexture9;
struct IDirect3DCubeTexture9;

extern IDirect3DCubeTexture9 *g_LegoEnvTexture;
extern IDirect3DCubeTexture9 *g_PhongEnvTexture;
extern IDirect3DTexture9 *g_permTexture2d;
extern IDirect3DTexture9 *g_permGradTexture;
extern IDirect3DTexture9 *g_unk029dcc1c;

// PC native texture. NuTexRead advances by 0x80 and the FMV player embeds
// three consecutive descriptors for its video planes.
typedef struct nunativetex_s {
  i32 width;         // 0x0
  i32 height;        // 0x4
  u8 checksum[16];   // 0x8
  i32 ref_count;     // 0x18
  u32 u1c;           // 0x1c
  u32 u20;           // 0x20
  u32 u24;           // 0x24
  u32 u28;           // 0x28
  u32 b2c : 5;       // 0x2c:0
  u32 b2c_rest : 27; // 0x2c:5
  u32 u30;           // 0x30
  u32 u34;           // 0x34
  u32 u38;           // 0x38
  u32 u3c;           // 0x3c
  u32 u40;           // 0x40
  u32 u44;           // 0x44
  u32 u48;           // 0x48
  u32 u4c;           // 0x4c
  u32 u50;           // 0x50
  u32 u54;           // 0x54
  u8 pad_58[0x74 - 0x58];
  void *image_data; // 0x74
  union {
    u32 size;    // 0x78
    i32 size_78; // 0x78
  };
  union {
    IDirect3DTexture9 *d3dtex; // 0x7c
    void *resource;            // 0x7c
  };
} NUNATIVETEX;

struct Unk007317d0Mtl;
struct Unk00731760Scene {
  i32 *table;            // 0x0
  i32 count;             // 0x4
  NUNATIVETEX **texs;    // 0x8
  Unk007317d0Mtl **mtls; // 0xc
  i32 count_10;          // 0x10
  u8 pad_14[0x110 - 0x14];
  i32 *p110; // 0x110
};

extern i32 g_unk029ee878;
// nu3d_pc_includes.cpp owns the 16 stages. Specifying the outer bound here
// changes the x87 load order in NuMainFilterGen::render under VC8.
extern uptr PCDeviceSamplerInvalidation[][2];

// The Mac symbols call this nueffecttex_s. The fields are local names,
// based on the PC create, resize and sampler functions. The 32 slots
// occupy 0x700 bytes. Each descriptor has a two-word sampler at 0x20.
struct IDirect3DSurface9;
struct nueffecttex_s {
  union {
    void *resource;            // 0x0
    IDirect3DTexture9 *d3dtex; // 0x0
  };
  u16 width;            // 0x4
  u16 height;           // 0x6
  u16 depth;            // 0x8
  u16 mip_count;        // 0xa
  u16 requested_levels; // 0xc
  u8 pad_e[0x10 - 0xe];
  i32 f10;    // 0x10
  i32 format; // 0x14
  i32 usage;  // 0x18
  i32 pool;   // 0x1c
  union {
    u32 sampler[2]; // 0x20
    struct {
      union {
        u32 flags;             // 0x20
        void *sampler_default; // 0x20
        struct {
          u32 low : 8;        // 0x20:0
          u32 address_u : 3;  // 0x20:8
          u32 address_v : 3;  // 0x20:11
          u32 address_w : 3;  // 0x20:14
          u32 min_filter : 3; // 0x20:17
          u32 mag_filter : 3; // 0x20:20
          u32 mip_filter : 3; // 0x20:23
        };
      };
      u32 sampler_extra; // 0x24
    };
    i32 flags_20; // 0x20
  };
  IDirect3DSurface9 *surface; // 0x28
  i32 texture_id;             // 0x2c
  i32 f30;                    // 0x30
  i32 f34;                    // 0x34
};

extern nueffecttex_s g_unk00b10ad8[32];
extern u8 g_unk0299656c[32];
extern i32 g_unk029dcbb8;
extern nueffecttex_s *g_unk029dcc08;
extern nueffecttex_s *g_unk029dcc0c;
extern i32 g_unk029dcc24;
extern nueffecttex_s *g_unk029dcc28; // active color target
extern nueffecttex_s *g_unk029dcc2c; // active depth target
extern nueffecttex_s *g_unk029f3e5c;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b38;
extern nueffecttex_s *g_nuInstSurfGeomUnk029f1b3c;

// Only the 16 textures backed by render targets have these last 0x10 bytes.
struct Unk006f6a30Item {
  NUNATIVETEX native;
  nueffecttex_s *target; // 0x80
  i32 texture_id;        // 0x84
  u8 pad88[0x90 - 0x88];
};

struct Unk006f6a30Pool {
  Unk006f6a30Item items[16];
  u8 occupied[4]; // 0x900
  i32 cursor;
  void Free(Unk006f6a30Item *p);
  Unk006f6a30Item *Alloc();
};

extern Unk006f6a30Pool g_Unk029dd080;
