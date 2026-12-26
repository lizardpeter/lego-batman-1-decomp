// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// the PC post filters' initResources, which create their shader programs.
// Classes and slot order from RTTI (NuPostFilterGen vtable 0x89766c) and
// saga's NuPostFilterGen.h.

#include "unk_006fcad0_api.h"

#include "../nucore/common.h"

#include <stdarg.h>

#include "../../batman/pc/d3dCore.h"
#include "../nucore/pc/nufile_pc_api.h"
#include "numainfilter_gen_unk_api.h"

i32 Unk006fc180(i32 count, va_list shaders); // creates a program

// GLOBAL: LEGOBATMAN 0x009d10c4
extern i32 PCDeviceHardwareVertexProcessingPC; // pixel shader model

// Shader bytecode blobs.
// GLOBAL: LEGOBATMAN 0x008731b8
u8 g_unk008731b8[] = {
#include "shaders/008731b8.h"
}; // shared fullscreen vertex shader
// GLOBAL: LEGOBATMAN 0x0088eee0
u8 g_unk0088eee0[] = {
#include "shaders/0088eee0.h"
};
// GLOBAL: LEGOBATMAN 0x0088f030
u8 g_unk0088f030[] = {
#include "shaders/0088f030.h"
};
// GLOBAL: LEGOBATMAN 0x0088f2f0
u8 g_unk0088f2f0[] = {
#include "shaders/0088f2f0.h"
};
// GLOBAL: LEGOBATMAN 0x0088f500
u8 g_unk0088f500[] = {
#include "shaders/0088f500.h"
};
// GLOBAL: LEGOBATMAN 0x0088f7b8
u8 g_unk0088f7b8[] = {
#include "shaders/0088f7b8.h"
};
// GLOBAL: LEGOBATMAN 0x0088f948
u8 g_unk0088f948[] = {
#include "shaders/0088f948.h"
};
// GLOBAL: LEGOBATMAN 0x0088f9e0
u8 g_unk0088f9e0[] = {
#include "shaders/0088f9e0.h"
};
// GLOBAL: LEGOBATMAN 0x0088fc60
extern u8 g_unk0088fc60[];
// GLOBAL: LEGOBATMAN 0x0088fd08
u8 g_unk0088fd08[] = {
#include "shaders/0088fd08.h"
};
// GLOBAL: LEGOBATMAN 0x008930b0
u8 g_unk008930b0[] = {
#include "shaders/008930b0.h"
};

struct NuPostFilterGen {
  virtual ~NuPostFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();

  bool enabled; // 0x04
  i32 program;  // 0x08
};

struct NuMotionAccumFilterGen : NuPostFilterGen {
  virtual void initResources();
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen {
  virtual void initResources();
};

struct NuSpeedBlurFilterGen : NuPostFilterGen {
  virtual void initResources();

  u8 pad0c[0x1c - 0xc];
  i32 i1c; // 0x1c
};

struct NuSpeedBlurFilter : NuSpeedBlurFilterGen {
  virtual void initResources();
};

struct NuProcessColourFilterGen : NuPostFilterGen {
  virtual void initResources();

  u8 pad0c[0x18 - 0xc];
  i32 i18; // 0x18
};

struct NuProcessColourFilter : NuProcessColourFilterGen {
  virtual void initResources();
};

struct NuSSAOFilterGen : NuPostFilterGen {
  virtual void initResources();

  i32 program2; // 0x0c
};

struct NuSSAOFilter : NuSSAOFilterGen {
  virtual void initResources();
};

// GLOBAL: LEGOBATMAN 0x0094c0b7
extern u8 g_unk0094c0b7; // SSAO available
// GLOBAL: LEGOBATMAN 0x0094c0ba
extern u8 g_unk0094c0ba;
// GLOBAL: LEGOBATMAN 0x0094c0bb
extern u8 g_unk0094c0bb;
// GLOBAL: LEGOBATMAN 0x0088fe58
u8 g_unk0088fe58[] = {
#include "shaders/0088fe58.h"
};
// GLOBAL: LEGOBATMAN 0x0088ff68
u8 g_unk0088ff68[] = {
#include "shaders/0088ff68.h"
};
// GLOBAL: LEGOBATMAN 0x00891028
u8 g_unk00891028[] = {
#include "shaders/00891028.h"
};
// GLOBAL: LEGOBATMAN 0x00891f08
u8 g_unk00891f08[] = {
#include "shaders/00891f08.h"
};
// GLOBAL: LEGOBATMAN 0x00892fc8
u8 g_unk00892fc8[] = {
#include "shaders/00892fc8.h"
};

struct NuEdgeAAFilterGen : NuPostFilterGen {
  virtual void initResources();
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen {
  virtual void initResources();
};

// Both take a shader count and that many shader bytecode pointers.
// FUNCTION: LEGOBATMAN 0x006fc310
i32 Unk006fc310(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

// FUNCTION: LEGOBATMAN 0x006fc330
i32 Unk006fc330(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

u8 g_unk00873120[] = {
#include "shaders/00873120.h"
};
u8 g_unk00873268[] = {
#include "shaders/00873268.h"
};
u8 g_unk008733b0[] = {
#include "shaders/008733b0.h"
};
u8 g_unk00873458[] = {
#include "shaders/00873458.h"
};
u8 g_unk00873598[] = {
#include "shaders/00873598.h"
};
u8 g_unk00873640[] = {
#include "shaders/00873640.h"
};
u8 g_unk008736f0[] = {
#include "shaders/008736f0.h"
};
u8 g_unk00873930[] = {
#include "shaders/00873930.h"
};
u8 g_unk00873b28[] = {
#include "shaders/00873b28.h"
};
u8 g_unk00873bf8[] = {
#include "shaders/00873bf8.h"
};
u8 g_unk00873ca8[] = {
#include "shaders/00873ca8.h"
};
u8 g_unk00873d78[] = {
#include "shaders/00873d78.h"
};
u8 g_unk00873ef8[] = {
#include "shaders/00873ef8.h"
};
u8 g_unk00874100[] = {
#include "shaders/00874100.h"
};
u8 g_unk00874260[] = {
#include "shaders/00874260.h"
};
extern i32 PCDeviceHardwareVertexProcessingPC;
struct nushaderprogram_s;
extern nushaderprogram_s *g_unk029f3e2c;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e38;
extern i32 g_unk029f3e3c;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e44;
struct nushaderprogram_s;
extern nushaderprogram_s *g_unk029f3e48;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e4c;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e50;
extern void *g_unk029f3e54;
struct nushaderprogram_s;
extern nushaderprogram_s *blurSM1Program;
extern void **g_unk029dcbfc;
extern i32 g_unk029dcc00;
extern i32 g_unk029dcc04;

// FUNCTION: LEGOBATMAN 0x006fc350
void InitPostFilterPrograms(u32 *, i32, u32, u32) {
  Unk_006ffb40();
  (*(i32 *)&g_unk029f3e2c) = Unk006fc310(2, g_unk00873120, g_unk00873640);
  g_unk029f3e3c = 0;
  (*(i32 *)&g_unk029f3e44) = 0;
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    (*(i32 *)&g_unk029f3e48) = Unk006fc310(2, g_unk008736f0, g_unk00873930);
    (*(i32 *)&g_unk029f3e4c) = Unk006fc310(2, g_unk00873b28, g_unk00873bf8);
  }
  (*(i32 *)&g_unk029f3e38) = 0;
  (*(i32 *)&g_unk029f3e54) = Unk006fc310(2, g_unk00873120, g_unk00873598);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    (*(i32 *)&g_unk029f3e50) = Unk006fc310(2, g_unk00873268, g_unk008733b0);
  } else {
    (*(i32 *)&g_unk029f3e50) = Unk006fc310(2, g_unk00873458, g_unk00873598);
  }
  (*(i32 *)&blurSM1Program) = Unk006fc310(2, g_unk00873d78, g_unk00873ef8);
  (*(i32 *)&g_unk029dcbfc) = Unk006fc310(2, g_unk00873ca8, g_unk00873bf8);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029dcc00 = Unk006fc310(2, g_unk008731b8, g_unk00874100);
    g_unk029dcc04 = Unk006fc310(2, g_unk008731b8, g_unk00874260);
  }
}

u8 g_unk00874418[] = {
#include "shaders/00874418.h"
};
u8 g_unk008746b8[] = {
#include "shaders/008746b8.h"
};
u8 g_unk00874890[] = {
#include "shaders/00874890.h"
};
u8 g_unk008749b0[] = {
#include "shaders/008749b0.h"
};
u8 g_unk00874dc8[] = {
#include "shaders/00874dc8.h"
};
u8 g_unk00874ea8[] = {
#include "shaders/00874ea8.h"
};
u8 g_unk00875000[] = {
#include "shaders/00875000.h"
};
u8 g_unk00875118[] = {
#include "shaders/00875118.h"
};
u8 g_unk008753c8[] = {
#include "shaders/008753c8.h"
};
u8 g_unk008754f0[] = {
#include "shaders/008754f0.h"
};
u8 g_unk008755e0[] = {
#include "shaders/008755e0.h"
};
u8 g_unk00875a00[] = {
#include "shaders/00875a00.h"
};
u8 g_unk00875af8[] = {
#include "shaders/00875af8.h"
};
u8 g_unk00875cb8[] = {
#include "shaders/00875cb8.h"
};
u8 g_unk00875f60[] = {
#include "shaders/00875f60.h"
};
u8 g_unk00876120[] = {
#include "shaders/00876120.h"
};
u8 g_unk008763c8[] = {
#include "shaders/008763c8.h"
};
u8 g_unk00876548[] = {
#include "shaders/00876548.h"
};
u8 g_unk008767a0[] = {
#include "shaders/008767a0.h"
};
u8 g_unk00876920[] = {
#include "shaders/00876920.h"
};
u8 g_unk00876b78[] = {
#include "shaders/00876b78.h"
};
u8 g_unk00876d38[] = {
#include "shaders/00876d38.h"
};
u8 g_unk00876fe0[] = {
#include "shaders/00876fe0.h"
};
u8 g_unk008771a0[] = {
#include "shaders/008771a0.h"
};
u8 g_unk00877448[] = {
#include "shaders/00877448.h"
};
u8 g_unk00877540[] = {
#include "shaders/00877540.h"
};
u8 g_unk00877810[] = {
#include "shaders/00877810.h"
};
u8 g_unk00877c08[] = {
#include "shaders/00877c08.h"
};
u8 g_unk00877e30[] = {
#include "shaders/00877e30.h"
};
u8 g_unk00878138[] = {
#include "shaders/00878138.h"
};
u8 g_unk00878360[] = {
#include "shaders/00878360.h"
};
u8 g_unk00878668[] = {
#include "shaders/00878668.h"
};
u8 g_unk00878890[] = {
#include "shaders/00878890.h"
};
u8 g_unk00878b98[] = {
#include "shaders/00878b98.h"
};
u8 g_unk00878e58[] = {
#include "shaders/00878e58.h"
};
u8 g_unk00878fc0[] = {
#include "shaders/00878fc0.h"
};
u8 g_unk00879248[] = {
#include "shaders/00879248.h"
};
u8 g_unk008794d8[] = {
#include "shaders/008794d8.h"
};
u8 g_unk00879d60[] = {
#include "shaders/00879d60.h"
};
u8 g_unk0087a738[] = {
#include "shaders/0087a738.h"
};
u8 g_unk0087b2b8[] = {
#include "shaders/0087b2b8.h"
};
u8 g_unk0087bf80[] = {
#include "shaders/0087bf80.h"
};
u8 g_unk0087c6c0[] = {
#include "shaders/0087c6c0.h"
};
u8 g_unk0087cf50[] = {
#include "shaders/0087cf50.h"
};
u8 g_unk0087da20[] = {
#include "shaders/0087da20.h"
};
u8 g_unk0087e640[] = {
#include "shaders/0087e640.h"
};
u8 g_unk0087eeb8[] = {
#include "shaders/0087eeb8.h"
};
u8 g_unk0087f880[] = {
#include "shaders/0087f880.h"
};
u8 g_unk00880400[] = {
#include "shaders/00880400.h"
};
u8 g_unk008810c8[] = {
#include "shaders/008810c8.h"
};
u8 g_unk00881908[] = {
#include "shaders/00881908.h"
};
u8 g_unk00882298[] = {
#include "shaders/00882298.h"
};
u8 g_unk00882e18[] = {
#include "shaders/00882e18.h"
};
u8 g_unk00883ae0[] = {
#include "shaders/00883ae0.h"
};
u8 g_unk00884538[] = {
#include "shaders/00884538.h"
};
u8 g_unk00884e48[] = {
#include "shaders/00884e48.h"
};
u8 g_unk00885890[] = {
#include "shaders/00885890.h"
};
u8 g_unk008862a0[] = {
#include "shaders/008862a0.h"
};
u8 g_unk00886e20[] = {
#include "shaders/00886e20.h"
};
u8 g_unk00887858[] = {
#include "shaders/00887858.h"
};
u8 g_unk008883c8[] = {
#include "shaders/008883c8.h"
};
u8 g_unk00888f00[] = {
#include "shaders/00888f00.h"
};
u8 g_unk00889ac8[] = {
#include "shaders/00889ac8.h"
};
u8 g_unk0088a558[] = {
#include "shaders/0088a558.h"
};
u8 g_unk0088b120[] = {
#include "shaders/0088b120.h"
};
u8 g_unk0088bca0[] = {
#include "shaders/0088bca0.h"
};
u8 g_unk0088c990[] = {
#include "shaders/0088c990.h"
};
u8 g_unk0088d548[] = {
#include "shaders/0088d548.h"
};
u8 g_unk0088e238[] = {
#include "shaders/0088e238.h"
};
extern i32 g_unk029dcc14;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e70;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e74;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e78;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e7c;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e80;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e84;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e88;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e90;
struct Unk006fe540Shaders;
extern Unk006fe540Shaders *g_unk029f3e94;

struct NuMainFilterGen : NuPostFilterGen {
  virtual void initResources();

  i32 f0c;
  i32 f10;
  i32 f14;
  i32 f18;
  i32 f1c;
  i32 f20;
  i32 f24;
  i32 f28;
  i32 f2c;
  i32 f30[5];
  i32 f44;
  i32 f48;
  i32 f4c;
  i32 f50;
  i32 f54[63];
  i32 f150;
  i32 f154;
  i32 f158;
  i32 f15c;
  i32 f160;
  i32 f164;
};

struct NuMainFilter : NuMainFilterGen {
  virtual void initResources();
};

struct NuDeferredFilterGen : NuPostFilterGen {
  virtual void initResources();
};

struct NuDeferredFilter : NuDeferredFilterGen {
  virtual void initResources();
};

// FUNCTION: LEGOBATMAN 0x006fc470
void NuMainFilter::initResources() {
  NuMainFilterGen::initResources();
  if (g_unk0094c0bb) {
    if (g_d3dCoreGrab.depth_texture != 0) {
      if (!g_d3dCoreGrab.f751) {
        f1c = Unk006fc310(2, g_unk00877448, g_unk00878668);
        f24 = Unk006fc310(2, g_unk00877540, g_unk00878890);
        f2c = Unk006fc310(2, g_unk00877810, g_unk00878890);
        program = Unk006fc310(2, g_unk00875a00, g_unk00876b78);
        f10 = Unk006fc310(2, g_unk00875a00, g_unk00876d38);
        f14 = Unk006fc310(2, g_unk00875a00, g_unk00876fe0);
        f18 = Unk006fc310(2, g_unk00875a00, g_unk008771a0);
      } else {
        f1c = Unk006fc310(2, g_unk00877448, g_unk00878138);
        f24 = Unk006fc310(2, g_unk00877540, g_unk00878360);
        f2c = Unk006fc310(2, g_unk00877810, g_unk00878360);
        program = Unk006fc310(2, g_unk00875a00, g_unk008763c8);
        f10 = Unk006fc310(2, g_unk00875a00, g_unk00876548);
        f14 = Unk006fc310(2, g_unk00875a00, g_unk008767a0);
        f18 = Unk006fc310(2, g_unk00875a00, g_unk00876920);
      }
    } else if (!g_unk0094c0ba || !g_d3dCoreGrab.f751) {
      f1c = Unk006fc310(2, g_unk00877448, g_unk00877c08);
      f24 = Unk006fc310(2, g_unk00877540, g_unk00877e30);
      f2c = Unk006fc310(2, g_unk00877810, g_unk00877e30);
      program = Unk006fc310(2, g_unk00875a00, g_unk00875af8);
      f10 = Unk006fc310(2, g_unk00875a00, g_unk00875cb8);
      f14 = Unk006fc310(2, g_unk00875a00, g_unk00875f60);
      f18 = Unk006fc310(2, g_unk00875a00, g_unk00876120);
    } else {
      Unk_006e40d0();
    }
    f44 = Unk006fc310(2, g_unk008736f0, g_unk00878b98);
    if (g_unk0094c0bb) {
      f20 = Unk006fc310(2, g_unk00874418, g_unk008746b8);
      f28 = Unk006fc310(2, g_unk008749b0, g_unk008746b8);
      f150 = Unk006fc310(2, g_unk00874418, g_unk00874890);
      f154 = Unk006fc310(2, g_unk008749b0, g_unk00874890);
      f50 = Unk006fc310(2, g_unk00874dc8, g_unk00874ea8);
      f48 = Unk006fc310(2, g_unk00873120, g_unk00875000);
      f158 = 0x82;
      f15c = 0x88;
      f160 = 0x89;
      f164 = 0x8a;
      return;
    }
  }
  f20 = Unk006fc310(2, g_unk00875118, g_unk008753c8);
  f28 = Unk006fc310(2, g_unk008755e0, g_unk008753c8);
  f150 = Unk006fc310(2, g_unk00875118, g_unk008754f0);
  f154 = Unk006fc310(2, g_unk008755e0, g_unk008754f0);
  f158 = 0;
  f15c = 1;
  f160 = 2;
  f164 = 3;
}

// FUNCTION: LEGOBATMAN 0x006fc7b0
void NuDeferredFilter::initResources() {
  NuDeferredFilterGen::initResources();
  (*(i32 *)&g_unk029f3e88) = g_unk029dcc14 =
      Unk006fc310(2, g_unk008731b8, g_unk00878fc0);
  if (g_d3dCoreGrab.depth_texture != 0) {
    if (!g_d3dCoreGrab.f750) {
      if (!g_d3dCoreGrab.f751) {
        (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk0087e640);
        (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00884e48);
        (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk0088a558);
        (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk0087eeb8);
        (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk00887858);
        (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088d548);
        (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087f880);
        (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk00880400);
      } else {
        (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk0087bf80);
        (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00884538);
        (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk00889ac8);
        (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk0087c6c0);
        (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk00886e20);
        (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088c990);
        (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087cf50);
        (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk0087da20);
      }
      return;
    }
  } else if (!g_d3dCoreGrab.f750 && !g_d3dCoreGrab.f751) {
    (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk008810c8);
    (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00885890);
    (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk0088b120);
    (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk00881908);
    (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk008883c8);
    (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088e238);
    (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk00882298);
    (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk00882e18);
    return;
  }
  if (g_unk0094c0ba && (g_d3dCoreGrab.depth_texture != 0 ||
                        !g_d3dCoreGrab.f750 || g_d3dCoreGrab.f751)) {
    Unk_006e40d0();
    return;
  }
  (*(i32 *)&g_unk029f3e70) = Unk006fc310(2, g_unk00878e58, g_unk008794d8);
  (*(i32 *)&g_unk029f3e74) = Unk006fc310(2, g_unk00879248, g_unk00883ae0);
  (*(i32 *)&g_unk029f3e78) = Unk006fc310(2, g_unk00879248, g_unk00888f00);
  (*(i32 *)&g_unk029f3e7c) = Unk006fc310(2, g_unk00878e58, g_unk00879d60);
  (*(i32 *)&g_unk029f3e80) = Unk006fc310(2, g_unk00879248, g_unk008862a0);
  (*(i32 *)&g_unk029f3e84) = Unk006fc310(2, g_unk00879248, g_unk0088bca0);
  (*(i32 *)&g_unk029f3e90) = Unk006fc310(2, g_unk00879248, g_unk0087a738);
  (*(i32 *)&g_unk029f3e94) = Unk006fc310(2, g_unk00879248, g_unk0087b2b8);
}

// FUNCTION: LEGOBATMAN 0x006fcad0
void NuMotionAccumFilter::initResources() {
  NuMotionAccumFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk0088eee0);
}

// FUNCTION: LEGOBATMAN 0x006fcb00
void NuSpeedBlurFilter::initResources() {
  NuSpeedBlurFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f030, g_unk0088f2f0);
    i1c = 0x80;
  } else {
    program = Unk006fc310(2, g_unk0088f500, g_unk0088f7b8);
    i1c = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcb60
void NuProcessColourFilter::initResources() {
  NuProcessColourFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f948, g_unk0088f9e0);
    i18 = 0x1e;
  } else {
    program = Unk006fc310(2, g_unk0088fc60, g_unk0088fd08);
    i18 = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcbc0
void NuSSAOFilter::initResources() {
  NuSSAOFilterGen::initResources();
  if (g_unk0094c0bb) {
    if (g_d3dCoreGrab.depth_texture) {
      if (!g_d3dCoreGrab.f751)
        program = Unk006fc310(2, g_unk0088fe58, g_unk0088ff68);
      else
        program = Unk006fc310(2, g_unk0088fe58, g_unk00891028);
    } else if (g_unk0094c0ba && g_d3dCoreGrab.f751) {
      Unk_006e40d0();
    } else {
      program = Unk006fc310(2, g_unk0088fe58, g_unk00891f08);
    }
    program2 = Unk006fc310(2, g_unk008731b8, g_unk00892fc8);
  }
  if (program == 0)
    g_unk0094c0b7 = 0;
}

// FUNCTION: LEGOBATMAN 0x006fcc50
void NuEdgeAAFilter::initResources() {
  NuEdgeAAFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk008930b0);
}
