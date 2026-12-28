// nu2api/nucore/pc/nutime_pc.cpp: the QueryPerformanceCounter layer under
// nutime.cpp (saga's nutime_android.c names the *PS entry points).

#include "nutime_pc_api.h"

#include "../common.h"
#include <windows.h>

#include "../../../batman/pcsettings.h"
#include "../nutime_unk_api.h"
#include "nufile_pc_vars.h"

typedef struct nutime_s {
  u32 low;
  i32 high;
} NUTIME;

// FUNCTION: LEGOBATMAN 0x006e3b30
extern "C" unsigned int NuTimeGetTime(void) {
  NUTIME t;
  NuTimeGet(&t);
  return (unsigned int)(NuTimeSeconds(&t) * 1000.0f);
}

// GLOBAL: LEGOBATMAN 0x00b05498
LARGE_INTEGER g_nuTimeStart;

// Ticks since NuTimeInitPS, wrapping past the 63-bit limit.
// FUNCTION: LEGOBATMAN 0x006e3b80
extern "C" void NuTimeGetTicksPS(u32 *low, u32 *high) {
  LARGE_INTEGER counter;
  QueryPerformanceCounter(&counter);
  if (counter.QuadPart > g_nuTimeStart.QuadPart) {
    counter.QuadPart -= g_nuTimeStart.QuadPart;
  } else {
    counter.QuadPart += 0x7fffffffffffffffLL - g_nuTimeStart.QuadPart;
  }
  *low = (u32)counter.QuadPart;
  *high = (u32)(counter.QuadPart >> 32);
}

// FUNCTION: LEGOBATMAN 0x006e3bf0
void NuTimeGetTicksPerSecondPS(u32 *low, u32 *high) {
  *low = (u32)(*(LARGE_INTEGER *)((u8 *)&g_unk00b03970 + 0x40)).QuadPart;
  *high =
      (u32)((*(LARGE_INTEGER *)((u8 *)&g_unk00b03970 + 0x40)).QuadPart >> 32);
}

// Samples the counter pinned to CPU 0, then restores the affinity.
// FUNCTION: LEGOBATMAN 0x006e3c10
void NuTimeInitPS(void) {
  DWORD_PTR process_mask = 1;
  DWORD_PTR system_mask = 1;
  if (!GetProcessAffinityMask(GetCurrentProcess(), &process_mask, &system_mask))
    process_mask = 1;
  SetProcessAffinityMask(GetCurrentProcess(), 1);
  QueryPerformanceCounter(&g_nuTimeStart);
  QueryPerformanceFrequency(&(*(LARGE_INTEGER *)((u8 *)&g_unk00b03970 + 0x40)));
  SetProcessAffinityMask(GetCurrentProcess(), process_mask);
}

// Mac order after NuTimeInitPS: NuLanguageInitPS, NuLanguageSetPS,
// NuRegionSetPS, NuLanguageConsoleSelectable.

i32 NuPCDetermineLanguage(const char *registry_key);

// FUNCTION: LEGOBATMAN 0x006e3c80
void NuLanguageInitPS(void) {
  NuPCDetermineLanguage(g_PCSettings.registry_key);
}

// FUNCTION: LEGOBATMAN 0x006e3c90
void NuLanguageSetPS(void) {}

// FUNCTION: LEGOBATMAN 0x006e3ca0
void NuRegionSetPS(void) {}

// FUNCTION: LEGOBATMAN 0x006e3cb0
extern "C" i32 NuLanguageConsoleSelectable(i32 *) { return 1; }
