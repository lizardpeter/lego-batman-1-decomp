#pragma once

// The part of NVIDIA's NVAPI library (nvapi.lib, 2008) that d3dCore.cpp uses.
// Names from NVIDIA's public nvapi.h, except where nvapi.cpp says otherwise.

#include "../../nu2api/nucore/common.h"

extern "C" {
i32 NvAPI_Initialize(void);
i32 NvAPI_GetErrorMessage(i32 status, char *message);
i32 NvAPI_GetDisplayDriverVersion(void *display, void *version);
i32 NvAPI_EnumLogicalGPUs(u32 *handles, u32 *count);
i32 NvAPI_EnumPhysicalGPUs(u32 *handles, u32 *count);
i32 NvAPI_Unk694bff4d(void *device, u32 *state);
i32 NvAPI_Unkbfdc062c(void *device, i32 mode);
i32 NvAPI_Unka8f2daa6(void *device, u32 *state);
i32 NvAPI_Unk8e91d6f1(void);
}
