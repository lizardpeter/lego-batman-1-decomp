// nu2api/nu3d, file unknown (between nugscn_dlist.cpp and numtl_dlist.cpp):
// the PC post filters' initResources, which create their shader programs.
// Classes and slot order from RTTI (NuPostFilterGen vtable 0x89766c) and
// saga's NuPostFilterGen.h.

#include "unk_006fcad0_api.h"

#include "../nucore/common.h"

#include <stdarg.h>

#include "../../batman/pc/d3dCore.h"
#include "../../batman/pcsettings.h"
#include "../nucore/pc/nufile_pc_api.h"
#include "numainfilter_gen_unk_api.h"
#include "nupostfilter.h"

nushaderprogram_s *Unk006fc180(i32 count, va_list shaders); // creates a program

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
u8 g_unk0088fc60[] = {1, 1, 254, 255, 254, 255, 22, 0, 67, 84, 65, 66, 28, 0, 0, 0, 35, 0, 0, 0, 1, 1, 254, 255, 0, 0, 0, 0, 0, 0, 0, 0, 32, 1, 0, 32, 28, 0, 0, 0, 118, 115, 95, 49, 95, 49, 0, 77, 105, 99, 114, 111, 115, 111, 102, 116, 32, 40, 82, 41, 32, 72, 76, 83, 76, 32, 83, 104, 97, 100, 101, 114, 32, 67, 111, 109, 112, 105, 108, 101, 114, 32, 57, 46, 49, 57, 46, 57, 52, 57, 46, 49, 49, 48, 52, 0, 81, 0, 0, 0, 0, 0, 15, 160, 0, 0, 0, 63, 0, 0, 0, 191, 0, 0, 0, 0, 0, 0, 0, 0, 31, 0, 0, 0, 0, 0, 0, 128, 0, 0, 15, 144, 1, 0, 0, 0, 0, 0, 15, 192, 0, 0, 228, 144, 4, 0, 0, 0, 0, 0, 3, 224, 0, 0, 228, 144, 0, 0, 228, 160, 0, 0, 0, 160, 255, 255, 0, 0};
// GLOBAL: LEGOBATMAN 0x0088fd08
u8 g_unk0088fd08[] = {
#include "shaders/0088fd08.h"
};
// GLOBAL: LEGOBATMAN 0x008930b0
u8 g_unk008930b0[] = {
#include "shaders/008930b0.h"
};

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

// Both take a shader count and that many shader bytecode pointers.
// FUNCTION: LEGOBATMAN 0x006fc310
nushaderprogram_s *Unk006fc310(i32 count, ...) {
  va_list args;
  va_start(args, count);
  return Unk006fc180(count, args);
}

// FUNCTION: LEGOBATMAN 0x006fc330
nushaderprogram_s *Unk006fc330(i32 count, ...) {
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
extern nushaderprogram_s *g_unk029f3e2c;
extern nushaderprogram_s *g_unk029f3e38;
extern i32 g_unk029f3e3c;
extern nushaderprogram_s *g_unk029f3e44;
extern nushaderprogram_s *g_unk029f3e48;
extern nushaderprogram_s *g_unk029f3e4c;
extern nushaderprogram_s *g_unk029f3e50;
extern nushaderprogram_s *g_unk029f3e54;
extern nushaderprogram_s *blurSM1Program;
extern nushaderprogram_s *g_unk029dcbfc;
extern nushaderprogram_s *g_unk029dcc00;
extern nushaderprogram_s *g_unk029dcc04;

// FUNCTION: LEGOBATMAN 0x006fc350
void InitPostFilterPrograms(u32 *, i32, u32, u32) {
  Unk_006ffb40();
  g_unk029f3e2c = Unk006fc310(2, g_unk00873120, g_unk00873640);
  g_unk029f3e3c = 0;
  (*(i32 *)&g_unk029f3e44) = 0;
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    g_unk029f3e48 = Unk006fc310(2, g_unk008736f0, g_unk00873930);
    g_unk029f3e4c = Unk006fc310(2, g_unk00873b28, g_unk00873bf8);
  }
  (*(i32 *)&g_unk029f3e38) = 0;
  g_unk029f3e54 = Unk006fc310(2, g_unk00873120, g_unk00873598);
  if (PCDeviceHardwareVertexProcessingPC >= 4) {
    g_unk029f3e50 = Unk006fc310(2, g_unk00873268, g_unk008733b0);
  } else {
    g_unk029f3e50 = Unk006fc310(2, g_unk00873458, g_unk00873598);
  }
  blurSM1Program = Unk006fc310(2, g_unk00873d78, g_unk00873ef8);
  g_unk029dcbfc = Unk006fc310(2, g_unk00873ca8, g_unk00873bf8);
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
extern nushaderprogram_s *g_unk029dcc14;
extern nushaderprogram_s *g_unk029f3e70;
extern nushaderprogram_s *g_unk029f3e74;
extern nushaderprogram_s *g_unk029f3e78;
extern nushaderprogram_s *g_unk029f3e7c;
extern nushaderprogram_s *g_unk029f3e80;
extern nushaderprogram_s *g_unk029f3e84;
extern nushaderprogram_s *g_unk029f3e88;
extern nushaderprogram_s *g_unk029f3e90;
extern nushaderprogram_s *g_unk029f3e94;

// FUNCTION: LEGOBATMAN 0x006fc470
void NuMainFilter::initResources() {
  NuMainFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (d3dCore.depth_texture != 0) {
      if (!d3dCore.f751) {
        programs[5] = Unk006fc310(2, g_unk00877448, g_unk00878668);
        programs[7] = Unk006fc310(2, g_unk00877540, g_unk00878890);
        programs[9] = Unk006fc310(2, g_unk00877810, g_unk00878890);
        programs[0] = Unk006fc310(2, g_unk00875a00, g_unk00876b78);
        programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00876d38);
        programs[3] = Unk006fc310(2, g_unk00875a00, g_unk00876fe0);
        programs[4] = Unk006fc310(2, g_unk00875a00, g_unk008771a0);
      } else {
        programs[5] = Unk006fc310(2, g_unk00877448, g_unk00878138);
        programs[7] = Unk006fc310(2, g_unk00877540, g_unk00878360);
        programs[9] = Unk006fc310(2, g_unk00877810, g_unk00878360);
        programs[0] = Unk006fc310(2, g_unk00875a00, g_unk008763c8);
        programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00876548);
        programs[3] = Unk006fc310(2, g_unk00875a00, g_unk008767a0);
        programs[4] = Unk006fc310(2, g_unk00875a00, g_unk00876920);
      }
    } else if (!g_PCSettings.allow_vendor_extensions || !d3dCore.f751) {
      programs[5] = Unk006fc310(2, g_unk00877448, g_unk00877c08);
      programs[7] = Unk006fc310(2, g_unk00877540, g_unk00877e30);
      programs[9] = Unk006fc310(2, g_unk00877810, g_unk00877e30);
      programs[0] = Unk006fc310(2, g_unk00875a00, g_unk00875af8);
      programs[2] = Unk006fc310(2, g_unk00875a00, g_unk00875cb8);
      programs[3] = Unk006fc310(2, g_unk00875a00, g_unk00875f60);
      programs[4] = Unk006fc310(2, g_unk00875a00, g_unk00876120);
    } else {
      Unk_006e40d0();
    }
    programs[15] = Unk006fc310(2, g_unk008736f0, g_unk00878b98);
    if (g_PCSettings.use_hires) {
      programs[6] = Unk006fc310(2, g_unk00874418, g_unk008746b8);
      programs[8] = Unk006fc310(2, g_unk008749b0, g_unk008746b8);
      pc_programs[0] = Unk006fc310(2, g_unk00874418, g_unk00874890);
      pc_programs[1] = Unk006fc310(2, g_unk008749b0, g_unk00874890);
      programs[18] = Unk006fc310(2, g_unk00874dc8, g_unk00874ea8);
      programs[16] = Unk006fc310(2, g_unk00873120, g_unk00875000);
      constants[0] = 0x82;
      constants[1] = 0x88;
      constants[2] = 0x89;
      constants[3] = 0x8a;
      return;
    }
  }
  programs[6] = Unk006fc310(2, g_unk00875118, g_unk008753c8);
  programs[8] = Unk006fc310(2, g_unk008755e0, g_unk008753c8);
  pc_programs[0] = Unk006fc310(2, g_unk00875118, g_unk008754f0);
  pc_programs[1] = Unk006fc310(2, g_unk008755e0, g_unk008754f0);
  constants[0] = 0;
  constants[1] = 1;
  constants[2] = 2;
  constants[3] = 3;
}

// FUNCTION: LEGOBATMAN 0x006fc7b0
void NuDeferredFilter::initResources() {
  NuDeferredFilterGen::initResources();
  g_unk029f3e88 = g_unk029dcc14 = Unk006fc310(2, g_unk008731b8, g_unk00878fc0);
  if (d3dCore.depth_texture != 0) {
    if (!d3dCore.f750) {
      if (!d3dCore.f751) {
        g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk0087e640);
        g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00884e48);
        g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk0088a558);
        g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk0087eeb8);
        g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk00887858);
        g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088d548);
        g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087f880);
        g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk00880400);
      } else {
        g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk0087bf80);
        g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00884538);
        g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk00889ac8);
        g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk0087c6c0);
        g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk00886e20);
        g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088c990);
        g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087cf50);
        g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk0087da20);
      }
      return;
    }
  } else if (!d3dCore.f750 && !d3dCore.f751) {
    g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk008810c8);
    g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00885890);
    g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk0088b120);
    g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk00881908);
    g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk008883c8);
    g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088e238);
    g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk00882298);
    g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk00882e18);
    return;
  }
  if (g_PCSettings.allow_vendor_extensions &&
      (d3dCore.depth_texture != 0 || !d3dCore.f750 || d3dCore.f751)) {
    Unk_006e40d0();
    return;
  }
  g_unk029f3e70 = Unk006fc310(2, g_unk00878e58, g_unk008794d8);
  g_unk029f3e74 = Unk006fc310(2, g_unk00879248, g_unk00883ae0);
  g_unk029f3e78 = Unk006fc310(2, g_unk00879248, g_unk00888f00);
  g_unk029f3e7c = Unk006fc310(2, g_unk00878e58, g_unk00879d60);
  g_unk029f3e80 = Unk006fc310(2, g_unk00879248, g_unk008862a0);
  g_unk029f3e84 = Unk006fc310(2, g_unk00879248, g_unk0088bca0);
  g_unk029f3e90 = Unk006fc310(2, g_unk00879248, g_unk0087a738);
  g_unk029f3e94 = Unk006fc310(2, g_unk00879248, g_unk0087b2b8);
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
    constant = 0x80;
  } else {
    program = Unk006fc310(2, g_unk0088f500, g_unk0088f7b8);
    constant = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcb60
void NuProcessColourFilter::initResources() {
  NuProcessColourFilterGen::initResources();
  if (PCDeviceHardwareVertexProcessingPC > 1) {
    program = Unk006fc310(2, g_unk0088f948, g_unk0088f9e0);
    constant = 0x1e;
  } else {
    program = Unk006fc310(2, g_unk0088fc60, g_unk0088fd08);
    constant = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x006fcbc0
void NuSSAOFilter::initResources() {
  NuSSAOFilterGen::initResources();
  if (g_PCSettings.use_hires) {
    if (d3dCore.depth_texture) {
      if (!d3dCore.f751)
        program = Unk006fc310(2, g_unk0088fe58, g_unk0088ff68);
      else
        program = Unk006fc310(2, g_unk0088fe58, g_unk00891028);
    } else if (g_PCSettings.allow_vendor_extensions && d3dCore.f751) {
      Unk_006e40d0();
    } else {
      program = Unk006fc310(2, g_unk0088fe58, g_unk00891f08);
    }
    program2 = Unk006fc310(2, g_unk008731b8, g_unk00892fc8);
  }
  if (program == 0)
    g_PCSettings.ssao_supported = 0;
}

// FUNCTION: LEGOBATMAN 0x006fcc50
void NuEdgeAAFilter::initResources() {
  NuEdgeAAFilterGen::initResources();
  program = Unk006fc310(2, g_unk008731b8, g_unk008930b0);
}
