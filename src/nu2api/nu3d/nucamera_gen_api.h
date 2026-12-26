#pragma once
// What other files use of nu2api/nu3d/nucamera_gen.cpp.

#include "../nucore/common.h"

struct Cam716b20;
struct nucamera_s;
struct numtx_s;
struct nuvec_s;

extern "C" nucamera_s *NuCameraCreate(void);
struct nucamera_s;
nucamera_s *NuCameraGetAxes(void);
numtx_s *NuCameraGetAxes2(void);
numtx_s *NuCameraGetViewportMtx(void);
numtx_s *NuCameraGetScissorMtx(void);
extern "C" u8 *NuCameraGetClippingMtx(void);
extern "C" void NuCameraTransformScreenClip(nuvec_s *screen, nuvec_s *world,
                                            i32 count, numtx_s *matrix);
i32 FUN_00716930(nuvec_s *pts, i32 count, numtx_s *m);
f32 DistSqrToUnk716a80(nuvec_s *a);
void GetUnk716ae0(nuvec_s *out);
void SetCameraUnk716b20(Cam716b20 *cam);
extern "C" i32 NuCameraClipTestExtentsAxisAligned(nuvec_s *center,
                                                  nuvec_s *extent,
                                                  f32 far_clip);
extern "C" f32 NuCameraFOVToFocalLen(f32 fov);
