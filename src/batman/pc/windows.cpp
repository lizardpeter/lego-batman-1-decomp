// batman/windows.cpp: TU of unknown name, found by its header-static
// copies (the functions after them are not matched yet).

#include "windows_api.h"

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/nustring.h"
#include "../../nu2api/numath/nuinline_unk.h"
#include "../../nu2api/numath/nutrig_unk.h"
#include "windows_vars.h"
#include "../windowoptions_unk.h"
#include <float.h>
#include <stddef.h>
#include <string.h>
#include <windows.h>

#include <rpcsal.h>
#include <gameux.h>

#include "../../nu2api/nucore/nupad_gen_api.h"
#include "../pcsettings.h"

// FUNCTION: LEGOBATMAN 0x005262c0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// FUNCTION: LEGOBATMAN 0x005262e0
static void NuPrimPushCoordSystemInline(i32 cs);
// FUNCTION: LEGOBATMAN 0x005262f0
static void NuPrimPopCoordSystemInline(void);

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_005262c0(f32 *v, f32 a, i32 i) { NuVec4Set(v, a, a, a, a); }

// Keeps the header-static copies above alive.
void Unk_InlineUser_Hs_005262e0(f32 *v, i32 i) {
  NuPrimPushCoordSystemInline(i);
  NuPrimPopCoordSystemInline();
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526310
i32 PC_WINDOW_OPTIONS::GetWindowX() { return window_x; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/hardware_dispatch.cpp
// FUNCTION: LEGOBATMAN 0x00526320
i32 PC_WINDOW_OPTIONS::GetWindowY() { return window_y; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526330
i32 PC_WINDOW_OPTIONS::GetRefresh() { return refresh_rate; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nuwin32/d3dCore.cpp
// FUNCTION: LEGOBATMAN 0x00526340
i32 PC_WINDOW_OPTIONS::GetMultisample() { return multisample; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526350
void PC_WINDOW_OPTIONS::SetWindowX(i32 value) { window_x = value; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/pc_options.cpp
// FUNCTION: LEGOBATMAN 0x00526360
void PC_WINDOW_OPTIONS::SetWindowY(i32 value) { window_y = value; }

// GLOBAL: LEGOBATMAN 0x0094d3cc
STICKYKEYS PcStickyKeys = {sizeof(STICKYKEYS)};
// GLOBAL: LEGOBATMAN 0x0094d3d4
TOGGLEKEYS PcToggleKeys = {sizeof(TOGGLEKEYS)};
// GLOBAL: LEGOBATMAN 0x0094d3dc
FILTERKEYS PcFilterKeys = {sizeof(FILTERKEYS)};

struct Unk_00526370_s {
  u8 unk_00[0x484];
  i32 value; // 0x484
  void Set(i32 v);
};

// FUNCTION: LEGOBATMAN 0x00526370
void Unk_00526370_s::Set(i32 v) { value = v; }

struct Unk_00526380_s {
  u8 unk_00[0x160];
  i32 value; // 0x160
  i32 IsOne() const;
};

// FUNCTION: LEGOBATMAN 0x00526380
i32 Unk_00526380_s::IsOne() const { return value == 1; }

typedef i32(__cdecl *PcWindowCallback)(void *hwnd, u32 msg, u32 wparam,
                                       u32 lparam, i32 *handled);
extern i32 g_pcWindowCallbackCount;

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00526390
extern "C" void RegisterWindowCallback(PcWindowCallback callback) {
  ((PcWindowCallback *)&g_unk009d10e8)[g_pcWindowCallbackCount++] = callback;
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x005263b0
extern "C" void PCUnmaskFloatExceptions(u32 mask) {
  u32 control = _controlfp(0, 0);
  control &= ~mask;
  _controlfp(control, _MCW_EM);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x005263d0
extern "C" void SetAccessibility(u8 restore) {
  if (restore) {
    SystemParametersInfoA(0x3b, sizeof(PcStickyKeys), &PcStickyKeys, 0);
    SystemParametersInfoA(0x35, sizeof(PcToggleKeys), &PcToggleKeys, 0);
    SystemParametersInfoA(0x33, sizeof(PcFilterKeys), &PcFilterKeys, 0);
  } else {
    STICKYKEYS sticky = PcStickyKeys;
    if (!(sticky.dwFlags & 1)) {
      sticky.dwFlags &= ~12;
      SystemParametersInfoA(0x3b, sizeof(sticky), &sticky, 0);
    }
    TOGGLEKEYS toggle = PcToggleKeys;
    if (!(toggle.dwFlags & 1)) {
      toggle.dwFlags &= ~12;
      SystemParametersInfoA(0x35, sizeof(toggle), &toggle, 0);
    }
    FILTERKEYS filter = PcFilterKeys;
    if (!(filter.dwFlags & 1)) {
      filter.dwFlags &= ~12;
      SystemParametersInfoA(0x33, sizeof(filter), &filter, 0);
    }
  }
}

// GLOBAL: LEGOBATMAN 0x009d1374
extern u32 g_unk009d1374;
// GLOBAL: LEGOBATMAN 0x009d1378
extern u32 g_unk009d1378;
void NuRegionSet(int value);

// saga-pc PcNativeSelectLanguage; the caller (nutime_pc.cpp) declares the
// argument as i32, it is really the registry configuration name.
// FUNCTION: LEGOBATMAN 0x005264c0
i32 NuPCDetermineLanguage(const char *configuration_name) {
  char path[256];
  DWORD language;
  DWORD bytes = 4;
  HKEY key;

  NuStrCpy(path, "SOFTWARE\\");
  NuStrCat(path, (const char *)configuration_name);
  if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, path, 0, KEY_QUERY_VALUE, &key) ==
      ERROR_SUCCESS) {
    RegQueryValueExA(key, "LanguageVal", NULL, NULL, (LPBYTE)&language, &bytes);
    RegCloseKey(key);
  } else {
    language = GetUserDefaultLangID();
  }
  if (g_unk009d1374 == 0 && language == 0x409) {
    language = 0x809;
  }
  NuRegionSet(3);
  switch (language) {
  case 0x409:
    NuLanguageSet(3);
    NuRegionSet(2);
    break;
  case 0x40b:
    NuLanguageSet(0xd);
    break;
  case 0x406:
    NuLanguageSet(0xa);
    break;
  case 0x415:
    NuLanguageSet(0x10);
    break;
  case 0x419:
    NuLanguageSet(0x11);
    break;
  case 0x408:
    NuLanguageSet(0xe);
    break;
  case 0x405:
    NuLanguageSet(0xf);
    break;
  case 0x411:
    NuLanguageSet(0);
    break;
  case 0x412:
    NuLanguageSet(1);
    break;
  case 0x41d:
    NuLanguageSet(0xc);
    break;
  case 0x414:
    NuLanguageSet(0xb);
    break;
  case 0x416:
    NuLanguageSet(0x12);
    break;
  case 0x410:
  case 0x810:
    NuLanguageSet(7);
    break;
  case 0x80a:
    NuLanguageSet(6);
    NuRegionSet(2);
    break;
  case 0x413:
  case 0x813:
    NuLanguageSet(8);
    break;
  case 0x816:
    NuLanguageSet(9);
    break;
  case 0xc0c:
    NuLanguageSet(5);
    NuRegionSet(2);
    break;
  case 0x40c:
  case 0x80c:
  case 0x100c:
  case 0x140c:
  case 0x180c:
    NuLanguageSet(5);
    break;
  case 0x407:
  case 0x807:
  case 0xc07:
  case 0x1007:
  case 0x1407:
    NuLanguageSet(4);
    break;
  case 0x809:
  case 0xc09:
  case 0x1009:
  case 0x1409:
  case 0x1809:
  case 0x1c09:
  case 0x2009:
  case 0x2409:
  case 0x2809:
  case 0x2c09:
  case 0x3009:
  case 0x3409:
    NuLanguageSet(2);
    break;
  case 0x40a:
  case 0xc0a:
  case 0x100a:
  case 0x140a:
  case 0x180a:
  case 0x1c0a:
  case 0x200a:
  case 0x240a:
  case 0x280a:
  case 0x2c0a:
  case 0x300a:
  case 0x340a:
  case 0x380a:
  case 0x3c0a:
  case 0x400a:
  case 0x440a:
  case 0x480a:
  case 0x4c0a:
  case 0x500a:
    NuLanguageSet(6);
    break;
  default:
    switch (language & 0x3ff) {
    case 9:
      return 2;
    case 12:
      return 5;
    case 16:
      return 7;
    case 7:
      return 4;
    case 10:
      return 6;
    case 6:
      return 0xa;
    case 25:
      return 0x11;
    case 21:
      return 0x10;
    default:
      return 2;
    }
  }
  if (g_unk009d1378 != 0) {
    switch (GetUserGeoID((GEOCLASS)16)) {
    case 0x27:
    case 0xa6:
    case 0xf4:
      NuRegionSet(2);
      break;
    case 0xf2:
      NuRegionSet(3);
      break;
    default:
      NuRegionSet(3);
      break;
    }
  }
  return NuLanguageGet();
}

// FUNCTION: LEGOBATMAN 0x00526ad0
const char *SkipArgumentSpaces(const char *p) {
  while (*p == ' ')
    p++;
  return p;
}

// FUNCTION: LEGOBATMAN 0x00526af0
char *ParseArgumentToken(char *p, char delim, char **out) {
  int n = 0;
  if (*p == delim)
    p++;
  *out = p;
  if (*p) {
    do {
      if (*p == delim) {
        *p = 0;
        p++;
        break;
      }
      p++;
      n++;
    } while (*p);
  }
  if (!n)
    *out = 0;
  return p;
}

#include <errno.h>

// GLOBAL: LEGOBATMAN 0x0094d3f4
static i32 g_unk0094d3f4 = 1;
// GLOBAL: LEGOBATMAN 0x009d1388
char g_unk009d1388[264];
// GLOBAL: LEGOBATMAN 0x009d11a0
char *g_unk009d11a0[100];
// GLOBAL: LEGOBATMAN 0x00ad2db8
char PcExecutableFilename[1024];
// GLOBAL: LEGOBATMAN 0x009d1354
extern i32 g_nuWin32Unk009d1354;
// GLOBAL: LEGOBATMAN 0x009d1334
extern i32 g_unk009d1334;
// GLOBAL: LEGOBATMAN 0x009d1338
extern i32 g_unk009d1338;
// GLOBAL: LEGOBATMAN 0x009d133c
extern i32 g_unk009d133c;

// FUNCTION: LEGOBATMAN 0x00526b40
void NuPCProcessCommandLineArguments(char *cmd) {
  i32 i;
  char c;
  g_unk0094d3f4 = 1;
  GetModuleFileNameA(GetModuleHandleA(0), g_unk009d1388, 0x104);
  g_unk009d11a0[0] = g_unk009d1388;
  i = 0;
  do {
    c = g_unk009d1388[i];
    PcExecutableFilename[i] = c;
    i++;
  } while (c != 0);
  g_nuWin32Unk009d1354 = 0;
  g_unk009d1334 = 0;
  char *cursor = cmd;
  while (*cursor != 0) {
    cursor = (char *)SkipArgumentSpaces(cursor);
    if (*cursor == '"') {
      cursor = ParseArgumentToken(cursor, '"', &g_unk009d11a0[g_unk0094d3f4]);
    } else {
      cursor = ParseArgumentToken(cursor, ' ', &g_unk009d11a0[g_unk0094d3f4]);
    }
    if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-RelaunchMCE") == 0) {
      g_nuWin32Unk009d1354 = 1;
    } else if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-NoFocus_Pause") == 0) {
      g_unk009d1334 = 0;
    } else if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-NoFocus_Process") ==
               0) {
      g_unk009d1334 = 1;
    } else if (NuStrIStr(g_unk009d11a0[g_unk0094d3f4], "/timeout:") != 0) {
      i32 t;
      if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "/timeout:") == 0) {
        cursor = ParseArgumentToken(cursor, ' ', &g_unk009d11a0[g_unk0094d3f4]);
      } else {
        g_unk009d11a0[g_unk0094d3f4] += 9;
      }
      t = 0x5a;
      if (g_unk009d11a0[g_unk0094d3f4] != 0) {
        t = NuAToI(g_unk009d11a0[g_unk0094d3f4]);
      }
      if (errno == ERANGE || t > 0x5a || t < 0) {
        t = 0x5a;
      }
      g_PCSettings.f484 = t;
    } else if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-AllowCrashDump") !=
               0) {
      if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-Windowed") == 0) {
        g_unk009d1338 = 1;
      } else if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-Fullscreen") == 0) {
        g_unk009d133c = 1;
      } else if (NuStrICmp(g_unk009d11a0[g_unk0094d3f4], "-openautomate") ==
                 0) {
        cursor = (char *)SkipArgumentSpaces(cursor);
        if (*cursor == '"') {
          cursor =
              ParseArgumentToken(cursor, '"', &g_unk009d11a0[g_unk0094d3f4]);
        } else {
          cursor =
              ParseArgumentToken(cursor, ' ', &g_unk009d11a0[g_unk0094d3f4]);
        }
      } else if (g_unk009d11a0[g_unk0094d3f4] != 0) {
        g_unk0094d3f4++;
      }
    }
  }
}

extern HWND g_hwnd_0ad31c4;

// FUNCTION: LEGOBATMAN 0x00526e40
extern "C" BOOL PcIsWindowsVistaOrLater(void) {
  OSVERSIONINFOEXA info;
  DWORDLONG condition;
  memset(&info, 0, sizeof(info));
  info.dwOSVersionInfoSize = sizeof(info);
  info.dwMajorVersion = 6;
  info.dwMinorVersion = 0;
  condition = VerSetConditionMask(0, VER_MAJORVERSION, VER_GREATER_EQUAL);
  condition =
      VerSetConditionMask(condition, VER_MINORVERSION, VER_GREATER_EQUAL);
  return VerifyVersionInfoA(&info, VER_MAJORVERSION | VER_MINORVERSION,
                            condition);
}

// FUNCTION: LEGOBATMAN 0x00526ec0
extern "C" i32 PcPlatformPolicy(u8 report_error) {
  BOOL allowed = TRUE;
  IGameExplorer *policy = NULL;
  u8 initialized_com = CoInitialize(NULL) >= 0;
  HRESULT result =
      CoCreateInstance(__uuidof(GameExplorer), NULL, CLSCTX_INPROC_SERVER,
                       __uuidof(IGameExplorer), (void **)&policy);
  if (result >= 0 && policy != NULL) {
    WCHAR executable[260] = {0};
    MultiByteToWideChar(0, 0, PcExecutableFilename, 260, executable, 260);
    BSTR name = SysAllocString(executable);
    HRESULT check_result = policy->VerifyAccess(name, &allowed);
    if (name != NULL) {
      SysFreeString(name);
    }
    if (check_result < 0) {
      allowed = FALSE;
    }
  } else {
    allowed = TRUE;
  }
  if (policy != NULL) {
    policy->Release();
  }
  if (initialized_com) {
    CoUninitialize();
  }
  if (!allowed && report_error) {
    NuLanguageGet();
    MessageBoxA(g_hwnd_0ad31c4,
                "You do not have sufficient permissions to play this game.",
                "Insufficient Permissions", MB_ICONERROR);
  }
  return allowed == TRUE;
}

// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).


#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nulgt_unk_vars.h"
#include "../cd3dinput.h"
#include <objbase.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include <dbt.h>

#include "../../nu2api/nu3d/numtl.h"
#include "../../nu2api/nu3d/nu3d_includes_api.h"
#include "../../nu2api/nu3d/unk_006f3b70_api.h"
#include "../../nu2api/nucore/numem_unk_api.h"
#include "../../nu2api/nucore/nupad_gen_api.h"
#include "../../nu2api/nuvp_unk_api.h"
#include "../nuwin32_unk_vars.h"
#include "../pcsettings.h"
#include "../unk_004aed90_api.h"
#include "d3dCore.h"

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};

// GLOBAL: LEGOBATMAN 0x0094d3c8
i32 g_mouseCursorTid = -1; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094c320
u8 g_mouseCursorBits[0x1080] = {
    68,  68,  83,  32,  124, 0,   0,   0,   7,   16,  8, 0, 64, 0,  0, 0,
    64,  0,   0,   0,   0,   16,  0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 32, 0,  0, 0,
    4,   0,   0,   0,   68,  88,  84,  53,  0,   0,   0, 0, 0,  0,  0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  16, 0, 0,
    0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0, 0, 0,  0,  0, 0,
    10,  185, 182, 109, 219, 54,  100, 47,  255, 255, 0, 0, 0,  0,  0, 0,
    6,   121, 182, 109, 219, 128, 221, 1,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  146, 36,  64,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    18,  203, 182, 98,  171, 54,  104, 99,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 63,  163, 35,  137, 19,  80,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    243, 3,   79,  66,  255, 26,  11,  104, 255, 255, 0, 0, 0,  0,  0, 0,
    151, 0,   73,  242, 36,  245, 131, 213, 255, 255, 0, 0, 0,  0,  0, 0,
    8,   15,  182, 109, 219, 176, 157, 217, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    8,   74,  182, 98,  131, 54,  104, 99,  255, 255, 0, 0, 0,  0,  0, 0,
    244, 64,  166, 240, 14,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 221, 146, 40,  73,  20,  16,  2,   255, 255, 0, 0, 0,  0,  0, 0,
    254, 109, 163, 3,   109, 0,   4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    250, 24,  126, 178, 250, 218, 8,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    5,   183, 128, 45,  0,   156, 144, 114, 255, 255, 0, 0, 0,  0,  0, 0,
    45,  0,   73,  146, 36,  127, 130, 254, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    23,  0,   201, 145, 24,  201, 151, 156, 255, 255, 0, 0, 0,  0,  0, 0,
    162, 24,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    250, 150, 20,  96,  10,  239, 16,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 248, 144, 52,  1,   28,  16,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 251, 120, 131, 118, 0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    254, 137, 90,  15,  104, 0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    249, 44,  125, 50,  214, 144, 6,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    213, 7,   73,  226, 39,  171, 15,  173, 255, 255, 0, 0, 0,  0,  0, 0,
    76,  1,   73,  146, 36,  78,  2,   250, 255, 255, 0, 0, 0,  0,  0, 0,
    4,   0,   73,  242, 39,  127, 178, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   11,  192, 2,   136, 128, 6,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    83,  7,   247, 16,  87,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    221, 83,  166, 240, 78,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 215, 20,  80,  1,   159, 144, 10,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 248, 156, 2,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    189, 252, 237, 240, 164, 255, 255, 255, 255, 255, 0, 0, 0,  0,  0, 0,
    250, 50,  236, 163, 177, 128, 4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    223, 3,   79,  82,  63,  98,  13,  104, 255, 255, 0, 0, 0,  0,  0, 0,
    112, 0,   73,  146, 36,  125, 130, 213, 255, 255, 0, 0, 0,  0,  0, 0,
    10,  0,   73,  226, 39,  78,  130, 252, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    36,  0,   55,  113, 87,  185, 153, 187, 255, 255, 0, 0, 0,  0,  0, 0,
    162, 35,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 151, 157, 96,  74,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 251, 3,   112, 0,   31,  144, 1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 246, 128, 2,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 218, 18,  3,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    252, 95,  172, 3,   173, 0,   4,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    253, 6,   127, 66,  255, 26,  11,  105, 255, 255, 0, 0, 0,  0,  0, 0,
    150, 3,   73,  242, 36,  244, 3,   209, 255, 255, 0, 0, 0,  0,  0, 0,
    1,   25,  176, 13,  219, 182, 157, 9,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    12,  0,   57,  145, 123, 185, 153, 252, 255, 255, 0, 0, 0,  0,  0, 0,
    84,  8,   239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    222, 87,  166, 240, 14,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    213, 252, 205, 207, 252, 107, 14,  230, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    240, 254, 47,  241, 228, 79,  242, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    123, 251, 229, 144, 148, 73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 24,  126, 50,  250, 208, 8,   64,  255, 255, 0, 0, 0,  0,  0, 0,
    182, 2,   73,  242, 39,  172, 15,  209, 255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    37,  1,   55,  241, 123, 185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    165, 34,  239, 112, 83,  113, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 153, 157, 96,  10,  239, 20,  115, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 247, 0,   0,   0,   4,   16,  0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 254, 0,   0,   0,   0,   130, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 221, 0,   0,   0,   128, 6,   54,  255, 255, 0, 0, 0,  0,  0, 0,
    245, 120, 0,   0,   64,  208, 56,  250, 255, 255, 0, 0, 0,  0,  0, 0,
    212, 32,  144, 12,  201, 35,  95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    10,  0,   185, 145, 123, 137, 157, 216, 255, 255, 0, 0, 0,  0,  0, 0,
    86,  6,   239, 112, 83,  113, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    221, 68,  165, 96,  14,  47,  21,  115, 255, 255, 0, 0, 0,  0,  0, 0,
    254, 211, 3,   64,  1,   29,  16,  10,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 253, 0,   0,   0,   128, 13,  196, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 212, 0,   0,   0,   128, 6,   49,  255, 255, 0, 0, 0,  0,  0, 0,
    254, 138, 128, 4,   105, 26,  93,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    236, 60,  144, 166, 177, 172, 239, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    24,  161, 41,  199, 77,  147, 32,  0,   255, 255, 0, 0, 0,  0,  0, 0,
    59,  2,   24,  79,  59,  254, 243, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 4,   73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    40,  1,   119, 241, 119, 185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    169, 29,  238, 240, 82,  119, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    252, 154, 157, 96,  10,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 247, 2,   48,  1,   21,  16,  1,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 254, 0,   0,   0,   0,   2,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    184, 251, 127, 242, 164, 79,  151, 14,  255, 255, 0, 0, 0,  0,  0, 0,
    242, 56,  208, 166, 177, 172, 95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    145, 22,  208, 56,  214, 245, 255, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    73,  11,  16,  187, 250, 254, 243, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    28,  1,   32,  205, 250, 254, 243, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    5,   0,   232, 211, 38,  79,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    12,  0,   57,  145, 155, 249, 153, 164, 255, 255, 0, 0, 0,  0,  0, 0,
    87,  6,   239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    214, 70,  157, 96,  10,  239, 20,  83,  255, 255, 0, 0, 0,  0,  0, 0,
    254, 214, 19,  64,  1,   30,  16,  2,   255, 255, 0, 0, 0,  0,  0, 0,
    255, 255, 0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    237, 255, 73,  146, 164, 73,  152, 84,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 91,  16,  171, 213, 162, 191, 58,  255, 255, 0, 0, 0,  0,  0, 0,
    109, 17,  88,  189, 250, 244, 83,  39,  255, 255, 0, 0, 0,  0,  0, 0,
    28,  1,   24,  59,  214, 245, 239, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    13,  0,   24,  221, 250, 254, 255, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    2,   0,   112, 130, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    37,  0,   55,  145, 87,  185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    170, 34,  238, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    245, 137, 20,  208, 9,   166, 240, 78,  255, 255, 0, 0, 0,  0,  0, 0,
    255, 250, 3,   48,  0,   4,   150, 141, 255, 255, 0, 0, 0,  0,  0, 0,
    255, 178, 128, 8,   172, 16,  173, 53,  255, 255, 0, 0, 0,  0,  0, 0,
    194, 51,  88,  47,  250, 235, 67,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    47,  4,   160, 15,  250, 171, 83,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    6,   0,   152, 211, 39,  125, 226, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    2,   8,   198, 98,  139, 54,  100, 67,  255, 255, 0, 0, 0,  0,  0, 0,
    11,  97,  26,  3,   173, 144, 8,   104, 255, 255, 0, 0, 0,  0,  0, 0,
    227, 91,  166, 240, 78,  49,  149, 119, 255, 255, 0, 0, 0,  0,  0, 0,
    253, 215, 3,   64,  65,  222, 150, 214, 255, 255, 0, 0, 0,  0,  0, 0,
    232, 105, 192, 10,  209, 88,  47,  58,  255, 255, 0, 0, 0,  0,  0, 0,
    112, 19,  88,  47,  250, 235, 67,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    22,  0,   160, 175, 250, 244, 211, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   72,  146, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   0,   73,  144, 36,  73,  146, 36,  255, 255, 0, 0, 0,  0,  0, 0,
    34,  1,   49,  145, 87,  185, 153, 188, 255, 255, 0, 0, 0,  0,  0, 0,
    171, 37,  239, 112, 83,  121, 151, 155, 255, 255, 0, 0, 0,  0,  0, 0,
    217, 144, 3,   64,  105, 230, 26,  251, 255, 255, 0, 0, 0,  0,  0, 0,
    198, 43,  24,  45,  246, 171, 79,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    58,  6,   160, 191, 62,  252, 211, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    7,   0,   224, 67,  39,  125, 242, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    1,   8,   214, 98,  168, 182, 104, 91,  255, 255, 0, 0, 0,  0,  0, 0,
    90,  4,   239, 112, 83,  49,  149, 187, 255, 255, 0, 0, 0,  0,  0, 0,
    153, 49,  19,  196, 109, 220, 152, 63,  255, 255, 0, 0, 0,  0,  0, 0,
    102, 5,   88,  45,  246, 162, 95,  63,  255, 255, 0, 0, 0,  0,  0, 0,
    17,  1,   232, 67,  63,  124, 226, 39,  255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255, 0, 0, 0,  0,  0, 0,
    0,   1,   0,   0,   0,   0,   0,   0,   255, 255};
struct numtl_s;
// GLOBAL: LEGOBATMAN 0x009d1368
numtl_s *g_mouseCursorMtl;
struct nunativetex_s;

// FUNCTION: LEGOBATMAN 0x00527d60
void PCCreateMouseCursorMaterial() {
  if (g_mouseCursorTid == -1) {
    CURSORTEX_s *tex = (CURSORTEX_s *)NuMemAllocFn(0x80, __FILE__, 0x679);
    memset(tex, 0, 0x80);
    tex->bits = g_mouseCursorBits;
    tex->size = 0x1080;
    g_mouseCursorTid = NuTexCreateNative((nunativetex_s *)tex);
  }
  g_mouseCursorMtl = NuMtlCreate(1);
  g_mouseCursorMtl->diffuse_r = 1.0f;
  g_mouseCursorMtl->diffuse_g = 1.0f;
  g_mouseCursorMtl->diffuse_b = 1.0f;
  g_mouseCursorMtl->attribs.cull_mode = 2;
  g_mouseCursorMtl->attribs.z_mode = 3;
  g_mouseCursorMtl->opacity = 1.0f;
  g_mouseCursorMtl->attribs.alpha_mode = 1;
  g_mouseCursorMtl->attribs.vertex_colour = 1;
  g_mouseCursorMtl->tex_id = g_mouseCursorTid;
  NuMtlUpdate(g_mouseCursorMtl);
}

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
extern f32 NuTimeBarSlotWidth;
extern i32 NuPrimCSPos;

// FUNCTION: LEGOBATMAN 0x00527e40
extern "C" void PCRenderMouseCursor(f32 size) {
  f32 x = PcInputMouseX();
  f32 y = PcInputMouseY();
  f32 width;
  size = (f32)(size * (f64)0.025f);
  width = size / PcInputAspectRatio();
  ++NuPrimCSPos;
  FUN_006ef3d0(2);
  NuRndrRectUV2dNoScale(x, y, 0.0f, width, size, 0.0f, 0.0f, 1.0f, 1.0f, -1,
                        g_mouseCursorMtl);
  FUN_006ef3d0(g_unk00b0bab8[--NuPrimCSPos]);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00527ef0
extern "C" const char *GetPCStartupMessage(void) { return NULL; }

// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009d1380
extern u32 g_pcScreenSaverEnabled;
struct PC_STICKYKEYS {
  u32 cbSize;
  u32 dwFlags;
};
struct PC_FILTERKEYS {
  u32 cbSize;
  u32 dwFlags;
  u32 iWaitMSec;
  u32 iDelayMSec;
  u32 iRepeatMSec;
  u32 iBounceMSec;
};
struct tagSTICKYKEYS;
extern tagSTICKYKEYS PcStickyKeys;
struct tagTOGGLEKEYS;
extern tagTOGGLEKEYS PcToggleKeys;
struct tagFILTERKEYS;
extern tagFILTERKEYS PcFilterKeys;
void NudxFw_ReleaseThumbnailScreenshotData();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();

// FUNCTION: LEGOBATMAN 0x00527f00
extern "C" __declspec(noinline) void FUN_00527f00(void) {
  g_PCSettings.Save();
  DestroyWindow(g_hwnd_0ad31c4);
  NudxFw_ReleaseThumbnailScreenshotData();
  NuRndrShutdown_00528ea0();
  PcDestroyPlatform();
  CoUninitialize();
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_pcScreenSaverEnabled, 0,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSTICKYKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcStickyKeys)),
                        (PC_STICKYKEYS *)&PcStickyKeys, 0);
  SystemParametersInfoA(SPI_SETTOGGLEKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcToggleKeys)),
                        (PC_STICKYKEYS *)&PcToggleKeys, 0);
  SystemParametersInfoA(SPI_SETFILTERKEYS,
                        sizeof((*(PC_FILTERKEYS *)&PcFilterKeys)),
                        (PC_FILTERKEYS *)&PcFilterKeys, 0);
  RelaunchMediaCenterIfNecessary();
  SetThreadExecutionState(ES_CONTINUOUS);
}

struct HINSTANCE__;
HINSTANCE__ *g_unk00ad31c0;
i32 g_unk00ad31c8;
extern char *g_unk009d11a0[];
extern "C" void SetAccessibility(u8 restore);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern "C" void Hub_ResetPanel(void);

// FUNCTION: LEGOBATMAN 0x00527f80
int WINAPI WinMain(HINSTANCE hinst, HINSTANCE prev, LPSTR cmdline,
                   int ncmdshow) {
  g_unk00ad31c0 = hinst;
  g_unk00ad31c8 = ncmdshow;
  SystemParametersInfoA(SPI_GETSTICKYKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcStickyKeys)),
                        (PC_STICKYKEYS *)&PcStickyKeys, 0);
  SystemParametersInfoA(SPI_GETTOGGLEKEYS,
                        sizeof((*(PC_STICKYKEYS *)&PcToggleKeys)),
                        (PC_STICKYKEYS *)&PcToggleKeys, 0);
  SystemParametersInfoA(SPI_GETFILTERKEYS,
                        sizeof((*(PC_FILTERKEYS *)&PcFilterKeys)),
                        (PC_FILTERKEYS *)&PcFilterKeys, 0);
  SetAccessibility(0);
  SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_pcScreenSaverEnabled,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, 0, SPIF_SENDCHANGE);
  SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED |
                          ES_DISPLAY_REQUIRED);
  CpuDetectFeatures();
  CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
  NuLanguageSet(2);
  NuPCProcessCommandLineArguments(cmdline);
  if ((u8)PcPlatformPolicy(1)) {
    SetThreadAffinityMask(GetCurrentThread(), 1);
    Batte_main(g_unk0094d3f4, g_unk009d11a0);
  }
  FUN_00527f00();
  return 0;
}

extern "C" void FUN_00527f00(void);
// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00528050
extern "C" void PcQuitToWindows(void) {
  FUN_00527f00();
  exit(0);
}

// GLOBAL: LEGOBATMAN 0x009d10e8
Unk_009d10e8_s g_unk009d10e8;
// GLOBAL: LEGOBATMAN 0x009d137c
extern i32 g_pcWindowCallbackCount;
// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x0094d3a0
i32 g_unk0094d3a0 = 1;
// GLOBAL: LEGOBATMAN 0x0094d3b0
i32 g_unk0094d3b0 = 1;
// GLOBAL: LEGOBATMAN 0x009d1360
extern i32 g_pcClientX;
// GLOBAL: LEGOBATMAN 0x009d1364
extern i32 g_pcClientY;
// GLOBAL: LEGOBATMAN 0x0094d3c0
u32 g_unk0094d3c0 = 800;
// GLOBAL: LEGOBATMAN 0x0094d3c4
u32 g_unk0094d3c4 = 600;
// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_pcMouseX;
// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_pcMouseY;
// GLOBAL: LEGOBATMAN 0x009d1370
extern i32 g_unk009d1370;
// GLOBAL: LEGOBATMAN 0x00850fe4
extern f32 g_unk00850fe4;
i32 FUN_0052fee0();
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" void PcKeyUp(i32 scan_code);
extern "C" void PcKeyDown(i32 scan_code);

// FUNCTION: LEGOBATMAN 0x00528060
LRESULT CALLBACK FUN_00528060(HWND hwnd, UINT msg, WPARAM wparam,
                              LPARAM lparam) {
  for (i32 i = 0; i < g_pcWindowCallbackCount; i++) {
    i32 handled = 0;
    i32 r = ((PcWindowCallback *)&g_unk009d10e8)[i](hwnd, msg, wparam, lparam, &handled);
    if (handled != 0) {
      return r;
    }
  }
  switch (msg) {
  case WM_KILLFOCUS:
    g_unk0094d3a0 = 0;
    return 0;
  case WM_MOVE: {
    u32 w = (u16)lparam;
    u32 h = (u32)lparam >> 16;
    g_pcClientX = w;
    g_pcClientY = h;
  }
    return 0;
  case WM_SIZE: {
    u32 w = (u16)lparam;
    u32 h = (u32)lparam >> 16;
    g_unk0094d3c0 = w;
    g_unk0094d3c4 = h;
    g_PCSettings.window_width = w;
    g_PCSettings.window_height = h;
  }
    return 0;
  case WM_DESTROY:
    g_unk00ad31bc = 1;
    PostQuitMessage(0);
    return 0;
  case WM_CLOSE:
    g_unk00ad31bc = 1;
    FUN_00527f00();
    exit(0);
  case WM_ACTIVATEAPP:
    if (wparam == 0) {
      wparam = 0;
    } else {
      wparam = 1;
    }
  case WM_ACTIVATE:
    if ((u16)wparam != 0) {
      g_unk0094d3a0 = 1;
      if (FUN_0052fee0()) {
        return 0;
      }
      if (g_unk009d1370 == 1) {
        SetCursor((*(HCURSOR *)&g_pcWindowClass.f_1c));
        PCDeviceShowCursor(1);
        return 0;
      }
      SetCursor(0);
      PCDeviceShowCursor(0);
      return 0;
    }
    g_unk0094d3a0 = 0;
    return 0;
  case WM_SETCURSOR:
    if (FUN_0052fee0()) {
      return 0;
    }
    if (g_unk009d1370 == 1) {
      SetCursor((*(HCURSOR *)&g_pcWindowClass.f_1c));
      PCDeviceShowCursor(1);
      return 0;
    }
    SetCursor(0);
    PCDeviceShowCursor(0);
    return 0;
  case WM_KEYUP:
    PcKeyUp((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  case WM_KEYDOWN:
    PcKeyDown((i32)(((i32)lparam >> 1 & 0xff80ffff) | lparam) >> 16 & 0xff);
    return 0;
  default:
    return DefWindowProcA(hwnd, msg, wparam, lparam);
  case WM_IME_SETCONTEXT:
    return DefWindowProcA(hwnd, WM_IME_SETCONTEXT, wparam, 0);
  case WM_DEVICECHANGE:
    if (wparam == DBT_DEVNODES_CHANGED || wparam == DBT_DEVICEARRIVAL) {
      nu_keyboard_owner.ResetDetectionTimer(2.0f, 3);
    }
  case WM_SYSKEYDOWN:
    return 1;
  case WM_MOUSEMOVE:
    g_pcMouseX = (f32)(u16)lparam / (f32)g_unk0094d3c0;
    g_pcMouseY = (f32)(u16)((u32)lparam >> 16) / (f32)g_unk0094d3c4;
    return 0;
  }
}

i32 NuPCCreateWindowFromHWnd(HWND hwnd, i32 show);
// GLOBAL: LEGOBATMAN 0x009d1184
extern MSG g_pcWindowMessage;
// GLOBAL: LEGOBATMAN 0x0094d3a4
i32 g_unk0094d3a4 = (i32) "TitleNotSet";

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
// FUNCTION: LEGOBATMAN 0x00528460
i32 NuPCCreateWindow(HINSTANCE instance, i32 show, i32 icon_resource) {
  HICON icon = LoadIconA(instance, MAKEINTRESOURCEA(icon_resource));
  memset(&g_pcWindowMessage, 0, sizeof(g_pcWindowMessage));
  (*(WNDCLASSEXA *)&g_pcWindowClass).cbSize = sizeof((*(WNDCLASSEXA *)&g_pcWindowClass));
  (*(WNDCLASSEXA *)&g_pcWindowClass).style = CS_HREDRAW | CS_VREDRAW;
  (*(WNDCLASSEXA *)&g_pcWindowClass).lpfnWndProc = FUN_00528060;
  (*(WNDCLASSEXA *)&g_pcWindowClass).cbClsExtra = 0;
  (*(WNDCLASSEXA *)&g_pcWindowClass).cbWndExtra = 0;
  (*(WNDCLASSEXA *)&g_pcWindowClass).hInstance = instance;
  (*(WNDCLASSEXA *)&g_pcWindowClass).hIcon = icon;
  (*(WNDCLASSEXA *)&g_pcWindowClass).hIconSm = icon;
  (*(WNDCLASSEXA *)&g_pcWindowClass).hCursor = LoadCursorA(0, (const char *)IDC_ARROW);
  (*(WNDCLASSEXA *)&g_pcWindowClass).hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  (*(WNDCLASSEXA *)&g_pcWindowClass).lpszMenuName = 0;
  (*(WNDCLASSEXA *)&g_pcWindowClass).lpszClassName = "TTalesWindow";
  if (!RegisterClassExA(&(*(WNDCLASSEXA *)&g_pcWindowClass))) {
    MessageBoxA(0, "Window Registration Failed!", "Error!", MB_ICONWARNING);
    return 0;
  }
  u32 style =
      d3dCore.pp.Windowed == 1 ? WS_OVERLAPPEDWINDOW : WS_POPUP | WS_VISIBLE;
  RECT rect;
  rect.left = g_PCSettings.window_left;
  rect.top = g_PCSettings.window_top;
  i32 width = g_PCSettings.window_width;
  i32 height = g_PCSettings.window_height;
  if (rect.left < 0) {
    rect.left = (u32)(d3dCore.desktop_mode.Width - width) >> 1;
  }
  if (rect.top < 0) {
    rect.top = (u32)(d3dCore.desktop_mode.Height - height) >> 1;
  }
  rect.right = rect.left + width;
  rect.bottom = rect.top + height;
  AdjustWindowRect(&rect, style, 0);
  rect.right -= rect.left;
  rect.bottom -= rect.top;
  HWND window = CreateWindowExA(0, "TTalesWindow", (const char *)g_unk0094d3a4,
                                style, rect.left, rect.top, rect.right,
                                rect.bottom, 0, 0, instance, 0);
  if (!window) {
    MessageBoxA(window, "Window Creation Failed!", "Error!", MB_ICONWARNING);
    return 0;
  }
  i32 result = NuPCCreateWindowFromHWnd(window, show);
  if (result == 1) {
    ShowWindow(window, show);
    UpdateWindow(window);
  }
  SendMessageA(window, WM_SETICON, ICON_BIG, (LPARAM)icon);
  SendMessageA(window, WM_SETICON, ICON_SMALL, (LPARAM)icon);
  return result;
}

// FUNCTION: LEGOBATMAN 0x00528660
void Unk_00528660(void) {}

// FUNCTION: LEGOBATMAN 0x00528670
void Unk_00528670(void) {}

// FUNCTION: LEGOBATMAN 0x00528680
void Unk_00528680(void) {}
