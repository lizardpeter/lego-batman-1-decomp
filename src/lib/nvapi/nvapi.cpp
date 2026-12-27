// NVIDIA's nvapi.lib (0x00532494..0x005328bc), written again in C++: the
// original is hand-written assembly, so nothing here is compared with it. It
// asks nvapi.dll for each function by its id. The library has 134 functions;
// these are the ones the game calls.
//
// The names with an id in them are made up: NVIDIA never published those
// functions.

#include "nvapi.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

// Statuses from NVIDIA's nvapi_lite_common.h.
enum {
  NVAPI_OK = 0,
  NVAPI_ERROR = -1,
  NVAPI_LIBRARY_NOT_FOUND = -2,
  NVAPI_NO_IMPLEMENTATION = -3,
  NVAPI_API_NOT_INITIALIZED = -4
};

enum NvFunction {
  NV_GET_ERROR_MESSAGE,
  NV_GET_DISPLAY_DRIVER_VERSION,
  NV_ENUM_PHYSICAL_GPUS,
  NV_ENUM_LOGICAL_GPUS,
  NV_694BFF4D,
  NV_BFDC062C,
  NV_A8F2DAA6,
  NV_8E91D6F1,
  NV_FUNCTION_COUNT
};

typedef void *(__cdecl *NvQueryInterface)(u32 id);

static i32 nv_state = NVAPI_OK;
// What a function that the driver doesn't have returns.
static i32 nv_missing_status = NVAPI_API_NOT_INITIALIZED;

static i32 __cdecl Missing(void) { return nv_missing_status; }

static struct {
  void *function;
  u32 id;
} nv_functions[NV_FUNCTION_COUNT] = {
    {Missing, 0x6c2d048c}, {Missing, 0xf951a4d1}, {Missing, 0xe5ac921f},
    {Missing, 0x48b3ea59}, {Missing, 0x694bff4d}, {Missing, 0xbfdc062c},
    {Missing, 0xa8f2daa6}, {Missing, 0x8e91d6f1},
};

extern "C" i32 NvAPI_Initialize(void) {
  HMODULE library = LoadLibraryA("nvapi.dll");
  nv_state = NVAPI_LIBRARY_NOT_FOUND;
  if (library == NULL) {
    return nv_state;
  }
  nv_state = NVAPI_ERROR;
  NvQueryInterface query =
      (NvQueryInterface)GetProcAddress(library, "nvapi_QueryInterface");
  if (query == NULL) {
    return nv_state;
  }
  typedef i32(__cdecl * Initialize)(void);
  Initialize initialize = (Initialize)query(0x0150e828);
  if (initialize == NULL || initialize() < 0) {
    return nv_state;
  }
  nv_state = NVAPI_OK;
  nv_missing_status = NVAPI_NO_IMPLEMENTATION;
  for (i32 i = 0; i < NV_FUNCTION_COUNT; ++i) {
    void *function = query(nv_functions[i].id);
    if (function != NULL) {
      nv_functions[i].function = function;
    }
  }
  return nv_state;
}

#define NV_CALL(index, types, arguments)                                       \
  return ((i32(__cdecl *) types)nv_functions[index].function) arguments

extern "C" i32 NvAPI_GetErrorMessage(i32 status, char *message) {
  NV_CALL(NV_GET_ERROR_MESSAGE, (i32, char *), (status, message));
}
extern "C" i32 NvAPI_GetDisplayDriverVersion(void *display, void *version) {
  NV_CALL(NV_GET_DISPLAY_DRIVER_VERSION, (void *, void *), (display, version));
}
extern "C" i32 NvAPI_EnumPhysicalGPUs(u32 *handles, u32 *count) {
  NV_CALL(NV_ENUM_PHYSICAL_GPUS, (u32 *, u32 *), (handles, count));
}
extern "C" i32 NvAPI_EnumLogicalGPUs(u32 *handles, u32 *count) {
  NV_CALL(NV_ENUM_LOGICAL_GPUS, (u32 *, u32 *), (handles, count));
}
extern "C" i32 NvAPI_Unk694bff4d(void *device, u32 *state) {
  NV_CALL(NV_694BFF4D, (void *, u32 *), (device, state));
}
extern "C" i32 NvAPI_Unkbfdc062c(void *device, i32 mode) {
  NV_CALL(NV_BFDC062C, (void *, i32), (device, mode));
}
extern "C" i32 NvAPI_Unka8f2daa6(void *device, u32 *state) {
  NV_CALL(NV_A8F2DAA6, (void *, u32 *), (device, state));
}
extern "C" i32 NvAPI_Unk8e91d6f1(void) { NV_CALL(NV_8E91D6F1, (void), ()); }
