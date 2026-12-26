#pragma once
// What other files use of nu2api/nuwin32/d3dCalls_unk.cpp.

#include "../nucore/common.h"

struct IDirect3DTexture9;
struct IDirect3DCubeTexture9;

extern "C" void PCDeviceLoadFileLockedUnk(char *path, IDirect3DTexture9 **out);
extern "C" void PCDeviceLoadFileUnk(char *path, IDirect3DCubeTexture9 **out);
extern "C" void d3dxCreateTextureFromFileInMemory(const void *data, u32 size,
                                                  IDirect3DTexture9 **out);
extern "C" void PCDeviceUnk005313f0(const void *data, u32 size,
                                    IDirect3DCubeTexture9 **out);
extern "C" void PCDeviceCreateTextureFromMemoryEx(
    const void *data, u32 size, u32 width, u32 height, u32 levels, u32 usage,
    i32 format, i32 pool, u32 filter, u32 mip_filter, u32 colour_key,
    void *information, void *palette, void **resource);
