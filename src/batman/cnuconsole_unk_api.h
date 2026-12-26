#pragma once
// What other files use of batman/cnuconsole_unk.cpp.

#include "../nu2api/nucore/common.h"

struct Unk_VtObj2;
struct _D3DGAMMARAMP;
struct IDirect3DSurface9;
struct tagRECT;
enum _D3DTEXTUREFILTERTYPE;

extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src,
                                    const tagRECT *src_rect,
                                    IDirect3DSurface9 *dst,
                                    const tagRECT *dst_rect,
                                    _D3DTEXTUREFILTERTYPE filter);

i32 GetUnk009d08d0(void);
extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels,
                                      u32 usage, i32 format, i32 pool,
                                      void **texture);
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void NuVpSubmit(const void *viewport);
void FUN_005314f0(i32 a, i32 b, i32 c, i32 d, Unk_VtObj2 *o);
extern "C" void PCDeviceSetGammaRamp(const _D3DGAMMARAMP *ramp);
