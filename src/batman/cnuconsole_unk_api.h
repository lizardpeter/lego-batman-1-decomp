#pragma once
// What other files use of batman/cnuconsole_unk.cpp.

#include "../nu2api/nucore/common.h"

struct IDirect3DBaseTexture9;
struct IDirect3DIndexBuffer9;
struct IDirect3DPixelShader9;
struct IDirect3DSurface9;
struct IDirect3DVertexDeclaration9;
struct IDirect3DVertexShader9;
struct Unk_VtObj2;
struct _D3DGAMMARAMP;
struct _D3DMATRIX;
struct _D3DVERTEXELEMENT9;
struct tagRECT;
#ifdef _MSC_VER
enum _D3DPRIMITIVETYPE;
enum _D3DTEXTUREFILTERTYPE;
enum _D3DTEXTURESTAGESTATETYPE;
enum _D3DTRANSFORMSTATETYPE;
#else // C++ has no forward declaration of these
#include <windows.h>
#include <d3d9types.h>
#endif

extern "C" void PCDeviceClear(u32 count, const tagRECT *rectangles, u32 flags,
                              u32 colour, f32 depth, u32 stencil);
extern "C" void PCDeviceCreateDepthSurface(u32 width, u32 height, i32 format,
                                           i32 multisample, u32 quality,
                                           i32 discard, void **surface,
                                           void **shared_handle);
extern "C" void PCDeviceCreateIndexBuffer(u32 size, u32 usage, i32 format,
                                          i32 pool, void **resource,
                                          void **shared_handle);
extern "C" void PCDeviceCreateTexture(u32 width, u32 height, u32 levels,
                                      u32 usage, i32 format, i32 pool,
                                      void **texture);
extern "C" void PCDeviceCreateVertexBuffer(u32 size, u32 usage,
                                           u32 vertex_format, i32 pool,
                                           void **resource);
extern "C" void PCDeviceDrawIndexedPrimitive(i32 type, i32 base_vertex,
                                             u32 minimum_vertex,
                                             u32 vertex_count, u32 start_index,
                                             u32 primitive_count);
extern "C" void PCDeviceDrawPrimitiveUPPc(i32 type, u32 count,
                                          const void *vertices, u32 stride);
extern "C" void PCDeviceEvictManagedResources();
extern "C" void PCDeviceSetRenderState(i32 state, u32 value);
extern "C" void PCDeviceSetSamplerState(u32 stage, i32 state, u32 value);
extern "C" void PCDeviceSetStreamSource(u32 stream, void *buffer, u32 offset,
                                        u32 stride);
extern "C" void PCDeviceSetTexture(u32 stage, void *texture);
extern "C" i32 PCDeviceShowCursor(i32 show);
extern "C" i32 PCDeviceTestCooperativeLevel();
extern "C" void PCDeviceSetGammaRamp(const _D3DGAMMARAMP *ramp);
extern "C" void PCDeviceSetPixelShader(IDirect3DPixelShader9 *shader);
extern "C" void PCDeviceSetSoftwareVertexProcessing(i32 software);
extern "C" void PCDeviceSetVertexShader(IDirect3DVertexShader9 *shader);
extern "C" void PCDeviceReleaseTexture(IDirect3DBaseTexture9 **texture);
extern "C" i32 PCDeviceSetCursorPosition(i32 x, i32 y);
extern "C" void PCDeviceCreatePixelShader(const unsigned long *function,
                                          IDirect3DPixelShader9 **shader);
extern "C" void
PCDeviceCreateVertexDeclaration(const _D3DVERTEXELEMENT9 *elements,
                                IDirect3DVertexDeclaration9 **decl);
extern "C" void PCDeviceCreateVertexShader(const unsigned long *function,
                                           IDirect3DVertexShader9 **shader);
extern "C" void PCDeviceSetStreamSourceFreq(u32 stream, u32 setting);
extern "C" void PCDeviceSetTransform(_D3DTRANSFORMSTATETYPE state,
                                     const _D3DMATRIX *matrix);
extern "C" void PCDeviceSetFVFPc(unsigned long fvf);
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern "C" void PCDeviceSetTextureStageState(unsigned long stage,
                                             _D3DTEXTURESTAGESTATETYPE type,
                                             unsigned long value);
extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceDrawPrimitive(_D3DPRIMITIVETYPE type, u32 start,
                                      u32 count);
extern "C" void PCDeviceStretchRect(IDirect3DSurface9 *src,
                                    const tagRECT *src_rect,
                                    IDirect3DSurface9 *dst,
                                    const tagRECT *dst_rect,
                                    _D3DTEXTUREFILTERTYPE filter);
extern "C" void PCDeviceSetIndices(IDirect3DIndexBuffer9 *indices);
extern "C" void PCDeviceSetVertexDeclaration(IDirect3DVertexDeclaration9 *decl);

i32 GetUnk009d08d0(void);
extern "C" void NuVpSubmit(const void *viewport);
void FUN_005314f0(i32 a, i32 b, iptr c, i32 d, Unk_VtObj2 *o);
