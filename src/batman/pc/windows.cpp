// batman/pc/windows.cpp (leaked __FILE__ ".\windows.cpp", anchor 0x00527d60).

#include "windows_api.h"

#include "../../nu2api/nucore/common.h"
#include "../cd3dinput.h"
#include <objbase.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include <dbt.h>

#include "../../nu2api/nu3d/numtl_unk_api.h"
#include "../../nu2api/nu3d/unk_006f3b70_api.h"
#include "../../nu2api/nucore/nupad_gen_api.h"
#include "../../nu2api/nuvp_unk_api.h"
#include "../unk_004aed90_api.h"
#include "../unk_005262c0_api.h"

extern "C" void *NuMemAllocFn(int size, const char *file, int line);

struct CURSORTEX_s {
  u8 pad0[0x74];
  void *bits; // 0x74
  i32 size;   // 0x78
  u8 pad7c[0x80 - 0x7c];
};

struct CURSORMTL_s {
  u8 pad0[0x40];
  u32 filter_mode : 4; // 0x40
  u32 alpha_mode : 2;
  u32 attrib6 : 2;
  u32 attrib8 : 2;
  u32 attrib10 : 2;
  u32 attrib12 : 2;
  u32 z_mode : 2;
  u32 attrib16 : 2;
  u32 attrib18 : 1;
  u32 attrib19 : 13;
  u8 pad44[0x54 - 0x44];
  f32 f54; // 0x54
  f32 f58; // 0x58
  f32 f5c; // 0x5c
  u8 pad60[0x70 - 0x60];
  f32 f70; // 0x70
  u16 tid; // 0x74
};

// GLOBAL: LEGOBATMAN 0x0094d3c8
extern i32 g_mouseCursorTid; // -1 until created
// GLOBAL: LEGOBATMAN 0x0094c320
extern u8 g_mouseCursorBits[0x1080];
// GLOBAL: LEGOBATMAN 0x009d1368
extern CURSORMTL_s *g_mouseCursorMtl;

CURSORMTL_s *NuMtlCreate(i32 count);
void NuMtlUpdate(CURSORMTL_s *mtl);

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
  g_mouseCursorMtl->f54 = 1.0f;
  g_mouseCursorMtl->f58 = 1.0f;
  g_mouseCursorMtl->f5c = 1.0f;
  g_mouseCursorMtl->attrib12 = 2;
  g_mouseCursorMtl->z_mode = 3;
  g_mouseCursorMtl->f70 = 1.0f;
  g_mouseCursorMtl->filter_mode = 1;
  g_mouseCursorMtl->attrib18 = 1;
  g_mouseCursorMtl->tid = g_mouseCursorTid;
  NuMtlUpdate(g_mouseCursorMtl);
}

extern "C" f32 PcInputMouseX(void);
extern "C" f32 PcInputMouseY(void);
f32 PcInputAspectRatio(void);
extern f32 NuTimeBarSlotWidth;
extern i32 NuPrimCSPos;
extern i32 NuPrimCoordSystemStack[];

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
  FUN_006ef3d0(NuPrimCoordSystemStack[--NuPrimCSPos]);
}

// from saga-pc nu2api/pc_window.cpp
// FUNCTION: LEGOBATMAN 0x00527ef0
extern "C" const char *GetPCStartupMessage(void) { return NULL; }

struct PcSettings {
  void FUN_00524330();
};
// GLOBAL: LEGOBATMAN 0x0094bc40
extern PcSettings g_PCSettings;
// GLOBAL: LEGOBATMAN 0x00ad31c4
extern HWND g_hwnd_0ad31c4;
// GLOBAL: LEGOBATMAN 0x009d1380
extern u32 g_pcScreenSaverEnabled;
extern STICKYKEYS PcStickyKeys;
extern TOGGLEKEYS PcToggleKeys;
extern FILTERKEYS PcFilterKeys;
void NudxFw_ReleaseThumbnailScreenshotData();
void NuRndrShutdown_00528ea0(void);
void PcDestroyPlatform(void);
void RelaunchMediaCenterIfNecessary();

// FUNCTION: LEGOBATMAN 0x00527f00
extern "C" __declspec(noinline) void FUN_00527f00(void) {
  g_PCSettings.FUN_00524330();
  DestroyWindow(g_hwnd_0ad31c4);
  NudxFw_ReleaseThumbnailScreenshotData();
  NuRndrShutdown_00528ea0();
  PcDestroyPlatform();
  CoUninitialize();
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_pcScreenSaverEnabled, 0,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSTICKYKEYS, sizeof(PcStickyKeys), &PcStickyKeys,
                        0);
  SystemParametersInfoA(SPI_SETTOGGLEKEYS, sizeof(PcToggleKeys), &PcToggleKeys,
                        0);
  SystemParametersInfoA(SPI_SETFILTERKEYS, sizeof(PcFilterKeys), &PcFilterKeys,
                        0);
  RelaunchMediaCenterIfNecessary();
  SetThreadExecutionState(ES_CONTINUOUS);
}

extern void *g_hinst_00ad31c0;
extern i32 g_ncmdshow_00ad31c8;
extern void *g_0094d3f4;
extern char g_009d11a0[];
extern "C" void SetAccessibility(u8 restore);
extern "C" i32 PcPlatformPolicy(u8 report_error);
extern "C" void CpuDetectFeatures(void);
extern "C" void Hub_ResetPanel(void);
extern void *(__stdcall *g_fn_02a17908)(i32);
extern void(__stdcall *g_fn_02a17904)(void *);
extern void(__stdcall *g_fn_02a17d80)(i32, i32);

// FUNCTION: LEGOBATMAN 0x00527f80
extern "C" i32 __stdcall FUN_00527f80(void *hinst, void *prev, char *cmdline,
                                      i32 ncmdshow) {
  g_hinst_00ad31c0 = hinst;
  g_ncmdshow_00ad31c8 = ncmdshow;
  SystemParametersInfoA(SPI_GETSTICKYKEYS, sizeof(PcStickyKeys), &PcStickyKeys,
                        0);
  SystemParametersInfoA(SPI_GETTOGGLEKEYS, sizeof(PcToggleKeys), &PcToggleKeys,
                        0);
  SystemParametersInfoA(SPI_GETFILTERKEYS, sizeof(PcFilterKeys), &PcFilterKeys,
                        0);
  SetAccessibility(0);
  SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_pcScreenSaverEnabled,
                        SPIF_SENDCHANGE);
  SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, 0, SPIF_SENDCHANGE);
  SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED |
                          ES_DISPLAY_REQUIRED);
  CpuDetectFeatures();
  g_fn_02a17d80(0, 2);
  NuLanguageSet(2);
  NuPCProcessCommandLineArguments(cmdline);
  if ((u8)PcPlatformPolicy(1)) {
    g_fn_02a17904(g_fn_02a17908(1));
    Batte_main((i32)g_0094d3f4, (char **)g_009d11a0);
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

typedef i32(__cdecl *PcWindowCallback)(HWND hwnd, u32 msg, u32 wparam,
                                       u32 lparam, i32 *handled);
// GLOBAL: LEGOBATMAN 0x009d10e8
extern PcWindowCallback g_pcWindowCallbacks[];
// GLOBAL: LEGOBATMAN 0x009d137c
extern i32 g_pcWindowCallbackCount;
// GLOBAL: LEGOBATMAN 0x00ad31bc
extern i32 g_unk00ad31bc;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d1360
extern i32 g_pcClientX;
// GLOBAL: LEGOBATMAN 0x009d1364
extern i32 g_pcClientY;
// GLOBAL: LEGOBATMAN 0x0094d3c0
extern u32 g_unk0094d3c0;
// GLOBAL: LEGOBATMAN 0x0094d3c4
extern u32 g_unk0094d3c4;
// GLOBAL: LEGOBATMAN 0x0094c054
extern i32 g_unk0094c054;
// GLOBAL: LEGOBATMAN 0x0094c058
extern i32 g_unk0094c058;
// GLOBAL: LEGOBATMAN 0x009d1358
extern f32 g_pcMouseX;
// GLOBAL: LEGOBATMAN 0x009d135c
extern f32 g_pcMouseY;
// GLOBAL: LEGOBATMAN 0x009d1370
extern i32 g_unk009d1370;
// GLOBAL: LEGOBATMAN 0x009d1170
extern HCURSOR g_unk009d1170;
// GLOBAL: LEGOBATMAN 0x00851120
extern f32 g_unk00851120;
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
    i32 r = g_pcWindowCallbacks[i](hwnd, msg, wparam, lparam, &handled);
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
    g_unk0094c054 = w;
    g_unk0094c058 = h;
  }
    return 0;
  case WM_DESTROY:
    g_unk00ad31bc = 1;
    PostQuitMessage(0);
    return 0;
  case WM_CLOSE:
    g_unk00ad31bc = 1;
    FUN_00527f00();
    _exit(0);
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
        SetCursor(g_unk009d1170);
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
      SetCursor(g_unk009d1170);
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
      d3dInput.ResetDetectionTimer(g_unk00851120, 3);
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
// GLOBAL: LEGOBATMAN 0x009d1154
extern WNDCLASSEXA g_pcWindowClass;
// GLOBAL: LEGOBATMAN 0x009d1184
extern MSG g_pcWindowMessage;
// GLOBAL: LEGOBATMAN 0x009d0a30
extern i32 g_unk009d0a30;
// GLOBAL: LEGOBATMAN 0x009d0ed8
extern i32 g_unk009d0ed8;
// GLOBAL: LEGOBATMAN 0x009d0edc
extern i32 g_unk009d0edc;
// GLOBAL: LEGOBATMAN 0x0094c05c
extern i32 g_unk0094c05c;
// GLOBAL: LEGOBATMAN 0x0094c060
extern i32 g_unk0094c060;
// GLOBAL: LEGOBATMAN 0x0094d3a4
extern i32 g_unk0094d3a4;

// from saga-pc nu2api/pc_window.cpp (CreateGameWindow)
// FUNCTION: LEGOBATMAN 0x00528460
i32 NuPCCreateWindow(HINSTANCE instance, i32 show, i32 icon_resource) {
  HICON icon = LoadIconA(instance, MAKEINTRESOURCEA(icon_resource));
  memset(&g_pcWindowMessage, 0, sizeof(g_pcWindowMessage));
  g_pcWindowClass.cbSize = sizeof(g_pcWindowClass);
  g_pcWindowClass.style = CS_HREDRAW | CS_VREDRAW;
  g_pcWindowClass.lpfnWndProc = FUN_00528060;
  g_pcWindowClass.cbClsExtra = 0;
  g_pcWindowClass.cbWndExtra = 0;
  g_pcWindowClass.hInstance = instance;
  g_pcWindowClass.hIcon = icon;
  g_pcWindowClass.hIconSm = icon;
  g_pcWindowClass.hCursor = LoadCursorA(0, (const char *)IDC_ARROW);
  g_pcWindowClass.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
  g_pcWindowClass.lpszMenuName = 0;
  g_pcWindowClass.lpszClassName = "TTalesWindow";
  if (!RegisterClassExA(&g_pcWindowClass)) {
    MessageBoxA(0, "Window Registration Failed!", "Error!", MB_ICONWARNING);
    return 0;
  }
  u32 style = g_unk009d0a30 == 1 ? WS_OVERLAPPEDWINDOW : WS_POPUP | WS_VISIBLE;
  RECT rect;
  rect.left = g_unk0094c05c;
  rect.top = g_unk0094c060;
  i32 width = g_unk0094c054;
  i32 height = g_unk0094c058;
  if (rect.left < 0) {
    rect.left = (u32)(g_unk009d0ed8 - width) >> 1;
  }
  if (rect.top < 0) {
    rect.top = (u32)(g_unk009d0edc - height) >> 1;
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
