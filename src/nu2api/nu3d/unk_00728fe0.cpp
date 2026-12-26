// nu2api/nu3d, file unknown: NuMotionFilterGen::destroyResources (RTTI
// vtable 0x89842c slot 2; Mac releases four shader handles).

#include "../numath/nuvec_api.h"
#include <stdlib.h>

#include "../nucore/common.h"
#include "../numath/nuvec4.h"
#include "nu3d_types.h"

#include "../../batman/cnuconsole_unk_api.h"
#include "../../batman/pc/d3dCore.h"
#include "../numath/nutrig_gen_api.h"
#include "numainfilter_gen_unk_api.h"
#include "nupostfilter_ctors.h"
#include "nutex.h"
#include "pc/effectsurface.h"
#include "pc/nutex_pc_api.h"
#include "unk_006f3b70_api.h"

extern "C" void PCDeviceSetVertexShaderConstantsF(u32 reg, const f32 *data,
                                                  u32 count);
extern "C" void PCDeviceSetVertexShader(void *shader);
extern "C" void PCDeviceSetPixelShader(void *shader);
void FUN_006f49e0(i32 mode);
void FUN_006e84b0();
void FUN_006e84a0();
void FUN_006ea620();
struct nuvec_s;
i32 Unk_006e5eb0();
extern "C" void PCDeviceSetPixelShaderConstantsF(u32 reg, const f32 *data,
                                                 u32 count);
extern void *g_nutex_029dcbec;
extern void *g_nutex_029dcbf0;

// GLOBAL: LEGOBATMAN 0x009a22e0
f32 g_unk009a22e0 = 100000.0f;
// GLOBAL: LEGOBATMAN 0x009a779c
f32 g_unk009a779c = 1.0f;
// GLOBAL: LEGOBATMAN 0x029f3e2c
extern nushaderprogram_s *g_unk029f3e2c;

// Stand-in for 0x006fe540 (lives in numainfilter_gen_unk.cpp): gives the
// renders their register convention.
static void Nu3dSetShaders(nushaderprogram_s *shaders) {
  if (shaders != 0) {
    if (g_nutex_029dcbec != shaders->vertex) {
      PCDeviceSetVertexShader(shaders->vertex);
      g_nutex_029dcbec = shaders->vertex;
    }
    if (g_nutex_029dcbf0 != shaders->pixel) {
      PCDeviceSetPixelShader(shaders->pixel);
      g_nutex_029dcbf0 = shaders->pixel;
    }
  } else {
    PCDeviceSetVertexShader(0);
    PCDeviceSetPixelShader(0);
    g_nutex_029dcbec = 0;
    g_nutex_029dcbf0 = 0;
  }
}

static __forceinline void BindEffectTexture(nueffecttex_s *texture, u32 stage) {
  if (texture != 0) {
    u32 *s = PCGraphicsEffectTextureSampler(texture);
    if (PCDeviceSamplerInvalidation[stage][0] != s[0] ||
        PCDeviceSamplerInvalidation[stage][1] != s[1]) {
      PCGraphicsSetSamplerTuple(stage, PCGraphicsEffectTextureSampler(texture));
    }
  }
  PCGraphicsBindEffectTexture(texture, stage);
}

struct NuFramebuffer;
struct NuProxyAttachment;

// 12-byte port entry; only the reference count is evidenced.

// Entries first.

struct NuProxyAttachment {
  nueffecttex_s *texture; // 0x00
  i32 kind;               // 0x04
  bool enabled;           // 0x08
  bool resolved;          // 0x09
};

// GLOBAL: LEGOBATMAN 0x009a77a0
f32 g_unk009a77a0 = 0.5f;

// FUNCTION: LEGOBATMAN 0x00728920
NuMainFilterGen::NuMainFilterGen() {
  dof_strength = 1.0f;
  dof_near = 1.0f;
  dof_far = 1.0f;
  dof_bias = 0;
  dof_blur = 3.0f;
  dof_mode = 3;
  bloom = 0;
  blur_radius = 5.0f;
  downsample_lod = 0;
  blur_gain = 2.1f;
  motion_scale = 0.0f;
  motion_maximum = 0.0f;
  motion_falloff = 1.0f;
}

// SYNTHETIC: LEGOBATMAN 0x00728990 NuMainFilterGen::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x007289b0
void NuMainFilterGen::initResources() {
  u54 = 0;
  motion_blur_enabled = false;
  active_filter_count = 0;
}

// FUNCTION: LEGOBATMAN 0x007289c0
void NuMainFilterGen::destroyResources() {}

// Inlined in the original: the normalise leaves w at 1.
static inline void NuVec4Normalise(NUVEC4 *out, NUVEC4 *v) {
  NuVecNorm((nuvec_s *)out, (nuvec_s *)v);
  out->w = 1.0f;
}

// from saga-pc nu2api/nu3d_includes.cpp (NuMainFilterGen::render)
// FUNCTION: LEGOBATMAN 0x007289d0
void NuMainFilterGen::render() {
  i32 mode = g_unk029dcc24;
  nueffecttex_s *color = g_d3dCoreGrab.render_textures[0];
  nueffecttex_s *normal = g_d3dCoreGrab.render_textures[1];
  nueffecttex_s *depth = g_d3dCoreGrab.depth_texture != 0
                             ? g_d3dCoreGrab.depth_texture
                             : g_d3dCoreGrab.render_textures[3];
  if (bloom_enabled || dof_enabled) {
    preprocessBlurTextures(color, normal);
  }
  if (dof_enabled || motion_blur_enabled) {
    preprocessDofMotionBlur(depth);
  }
  nushaderprogram_s *program = 0;
  i32 selection = (bloom_enabled && bloom->directional ? 1 : 0) |
                  (bloom_enabled && !bloom->directional ? 2 : 0) |
                  (dof_enabled ? 4 : 0);
  switch (selection) {
  case 1:
    program = programs[8];
    break;
  case 2:
    program = programs[6];
    break;
  case 4:
    program = programs[5];
    break;
  case 5:
    program = programs[9];
    break;
  case 6:
    program = programs[7];
    break;
  case 9:
    program = programs[13];
    break;
  case 10:
    program = programs[11];
    break;
  case 12:
    program = programs[10];
    break;
  case 13:
    program = programs[14];
    break;
  case 14:
    program = programs[12];
    break;
  default:
    Unk_006fceb0();
    break;
  }
  Nu3dSetShaders(program);
  if (dof_enabled) {
    f32 params[4] = {dof_blur, g_unk009a779c, 0.0f, 0.0f};
    f32 jitter[4] = {(f32)(rand() / 32767.0), (f32)(rand() / 32767.0), 0.0f,
                     0.0f};
    PCDeviceSetVertexShaderConstantsF(0x80, params, 1);
    PCDeviceSetVertexShaderConstantsF(0x81, jitter, 1);
    PCGraphicsEffectTextureSetFilterFields(blur_texture, 2, 2, 2);
    PCGraphicsEffectTextureSetWrapFields(blur_texture, 2, 2);
    PCGraphicsEffectTextureSetLowNibbles(blur_texture, 0, 13);
    BindEffectTexture(blur_texture, 1);
  }
  if (bloom_enabled) {
    f32 blend = bloom->blend / 10.0;
    f32 params[4] = {bloom->intensity * blur_gain, blend, 0.0f, 0.0f};
    PCDeviceSetVertexShaderConstantsF(0x82, params, 1);
    f32 scale_range = (bloom->far_scale - bloom->near_scale) * bloom->intensity;
    f32 angle_start = bloom->near_angle / 180.0;
    f32 angle_range = 180.0 / (bloom->far_angle - bloom->near_angle);
    f32 angle[4] = {bloom->near_scale * bloom->intensity, scale_range,
                    angle_start, angle_range};
    PCDeviceSetVertexShaderConstantsF(0x88, angle, 1);
    if (bloom->directional) {
      f32 direction_scale_range =
          (bloom->direction_far_scale - bloom->direction_near_scale) *
          bloom->intensity;
      f32 direction_angle_start =
          bloom->direction_near_angle * 3.1415927410125732 / 180.0;
      f32 direction_angle_range =
          180.0 / ((bloom->direction_far_angle - bloom->direction_near_angle) *
                   3.1415927410125732);
      f32 directional[4] = {bloom->direction_near_scale * bloom->intensity,
                            direction_scale_range, direction_angle_start,
                            direction_angle_range};
      PCDeviceSetVertexShaderConstantsF(0x89, directional, 1);
      const f32 *source = bloom->direction;
      f32 direction_y = source[1];
      f32 direction_z = source[2];
      __declspec(align(16)) NUVEC4 direction = {source[0], direction_y,
                                                direction_z, 1.0f};
      NuVec4Normalise(&direction, &direction);
      direction.w = bloom->direction_bias;
      PCDeviceSetVertexShaderConstantsF(0x8a, &direction.x, 1);
    }
    PCGraphicsEffectTextureSetFilterFields(downsample_texture, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields(downsample_texture, 2, 2);
    BindEffectTexture(downsample_texture, 3);
  }
  PCGraphicsEffectTextureSetFilterFields(color, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields(color, 2, 2);
  BindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields(texture64, 2, 2, 2);
  PCGraphicsEffectTextureSetWrapFields(texture64, 2, 2);
  PCGraphicsEffectTextureSetLowNibbles(texture64, 0, texture64_levels);
  BindEffectTexture(texture64, 4);
  if (normal != 0) {
    PCGraphicsEffectTextureSetFilterFields(normal, 2, 2, 0);
    PCGraphicsEffectTextureSetWrapFields(normal, 2, 2);
    BindEffectTexture(g_unk029dcc0c, 5);
  }
  if (depth != 0) {
    PCGraphicsEffectTextureSetFilterFields(depth, 1, 1, 0);
    BindEffectTexture(depth, 2);
  }
  if (mode != 3) {
    FUN_006ea620();
  }
  FUN_006f49e0(mode);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  FUN_006e84b0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
  PCGraphicsBindEffectTexture(0, 2);
  PCGraphicsBindEffectTexture(0, 3);
  PCGraphicsBindEffectTexture(0, 4);
  PCGraphicsBindEffectTexture(0, 5);
}

// FUNCTION: LEGOBATMAN 0x00728fe0
void NuMotionFilterGen::destroyResources() {
  out_framebuffer.unregister();
  color_buffer.unregister();
  velocity_buffer.unregister();
  depth_buffer.unregister();
}

// from saga-pc nu2api/nu3d_includes.cpp (NuMotionFilterGen::render)
// FUNCTION: LEGOBATMAN 0x00729030
void NuMotionFilterGen::render() {
  NuFramebuffer *output =
      (NuFramebuffer *)out_framebuffer.manager->ports[out_framebuffer.index]
          .value;
  NuProxyAttachment *color =
      (NuProxyAttachment *)color_buffer.manager->ports[color_buffer.index]
          .value;
  NuProxyAttachment *velocity =
      (NuProxyAttachment *)velocity_buffer.manager->ports[velocity_buffer.index]
          .value;
  if (!color->resolved) {
    ((void (*)(i32, i32))Unk_006e5f60)(color->kind, color->enabled);
    color->resolved = true;
  }
  if (!velocity->resolved) {
    ((void (*)(i32, i32))Unk_006e5f60)(velocity->kind, velocity->enabled);
    velocity->resolved = true;
  }
  nueffecttex_s *color_texture = color->texture;
  nueffecttex_s *velocity_texture = velocity->texture;
  nueffecttex_s *destination =
      ((nueffecttex_s * (*)(NuFramebuffer *, i32, i32, i32))
           Unk_006e5eb0)(output, 0, 0, 0);
  Nu3dSetShaders(program);
  f32 ratio = maximum / scale;
  f32 params[4];
  __declspec(align(16)) f32 weights[7][4];
  for (i32 i = 0; i < 7; ++i) {
    f32 *weight = weights[i];
    weight[0] = (NuPowCached((f32)((i + 1.0) / 7.0), falloff) - 0.5) * ratio;
    weight[1] = weight[0];
    weight[3] = weight[2] = 0.0f;
  }
  params[0] = ratio;
  params[1] = g_unk009a77a0;
  params[3] = params[2] = 0.0f;
  PCDeviceSetPixelShaderConstantsF(0x8a, params, 1);
  PCDeviceSetPixelShaderConstantsF(0x8b, &weights[0][0], 7);
  PCGraphicsEffectTextureSetFilterFields(color_texture, 2, 2, 2);
  PCGraphicsEffectTextureSetWrapFields(color_texture, 2, 2);
  BindEffectTexture(color_texture, 0);
  PCGraphicsEffectTextureSetFilterFields(velocity_texture, 2, 2, 0);
  PCGraphicsEffectTextureSetWrapFields(velocity_texture, 2, 2);
  BindEffectTexture(velocity_texture, 2);
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  ((void (*)(NuFramebuffer *))Unk_006e5fc0)(output);
  FUN_006e84a0();
  color->texture = destination;
  color->kind = 4;
  color->enabled = true;
  color->resolved = false;
  color_buffer.manager->ports[color_buffer.index].value = color;
}

// The platform filters derived from the *Gen classes, constructed here with
// their Gen constructors inlined.

#include "../numath/nuplane.h"

#include "nuspecial.h"

#include "../numath/nuvec.h"

// TCS layout, from saga-pc nu2api/nudynamiclight_gen.h
typedef struct pc_frustum_group_s { // size 0x380
  u8 unknown_0000[0x1a0];           // 0x000
  NUPLANE planes[12];               // 0x1a0
  i32 plane_count;                  // 0x260
  u8 unknown_0264[0x11c];           // 0x264
} PC_FRUSTUM_GROUP;

// TCS layout, from saga-pc nu2api/nu3d/nu3d_includes.h
class PCFrustumClipSet { // size 0x714
public:
  PC_FRUSTUM_GROUP first_group; // 0x000
  u8 unknown_0380[0x390];       // 0x380
  i32 active_render_set_count;  // 0x710
  i32 TestBoxes(const NUVEC *, const NUVEC *);
  bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);
  i32 TestSpecial(nuhspecial_s *special, NUMTX *matrix);
  bool TestCenterExtent(const NUVEC *center, const NUVEC *extent,
                        i32 group_index);
  i32 TestCenterExtentBoxes(const NUVEC *center, const NUVEC *extent);
  bool Unk_00729310(const NUVEC *center, const NUVEC *extent);
};

bool TestBox(const NUVEC *minimum, const NUVEC *maximum, i32 group_index);

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/nu3d_includes.cpp
// FUNCTION: LEGOBATMAN 0x007292b0
bool PCFrustumClipSet::TestCenterExtent(const NUVEC *center,
                                        const NUVEC *extent, i32 group_index) {
  __declspec(align(16)) NUVEC maximum;
  __declspec(align(16)) NUVEC minimum;
  minimum.x = center->x - extent->x;
  minimum.y = center->y - extent->y;
  minimum.z = center->z - extent->z;
  maximum.x = center->x + extent->x;
  maximum.y = center->y + extent->y;
  maximum.z = center->z + extent->z;
  return TestBox(&minimum, &maximum, group_index);
}

// FUNCTION: LEGOBATMAN 0x00729310
bool PCFrustumClipSet::Unk_00729310(const NUVEC *center, const NUVEC *extent) {
  return TestCenterExtent(center, extent, *(i32 *)((u8 *)this + 0x12e8));
}

// FUNCTION: LEGOBATMAN 0x00729330
NuMotionAccumFilter::NuMotionAccumFilter() {}

// FUNCTION: LEGOBATMAN 0x00729360
NuMotionAccumFilter::~NuMotionAccumFilter() {}

// FUNCTION: LEGOBATMAN 0x00729370
NuSpeedBlurFilter::NuSpeedBlurFilter() {}

// FUNCTION: LEGOBATMAN 0x00729380
NuSpeedBlurFilter::~NuSpeedBlurFilter() {}

// SYNTHETIC: LEGOBATMAN 0x007293f0 NuEdgeAAFilter::~NuEdgeAAFilter

// FUNCTION: LEGOBATMAN 0x00729390
NuEdgeAAFilter::NuEdgeAAFilter() {}

// FUNCTION: LEGOBATMAN 0x00729440
NuDeferredFilter::NuDeferredFilter() {}

// FUNCTION: LEGOBATMAN 0x00729460
NuDeferredFilter::~NuDeferredFilter() {}

// SYNTHETIC: LEGOBATMAN 0x00729470 NuMotionAccumFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x00729490 NuSpeedBlurFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294b0 NuEdgeAAFilter::`scalar deleting destructor'
// SYNTHETIC: LEGOBATMAN 0x007294d0 NuDeferredFilter::`scalar deleting destructor'

inline NuCopyFilter::NuCopyFilter() {}

// Keeps the header-inline destructor below alive: the filter is built in
// unk_00734e80.cpp, but the exe has the destructor here.
NuPostFilterGen *Unk_InlineUser_007294f0() { return new NuCopyFilter; }

// SYNTHETIC: LEGOBATMAN 0x007294f0 NuCopyFilter::`scalar deleting destructor'

extern NuPostFilterGen *g_unk029f3e04;
extern NuPostFilterGen *g_unk029f3e08;
extern NuPostFilterGen *g_unk029f3e0c;
extern NuPostFilterGen *motionAccumFilter;
extern NuPostFilterGen *g_unk029f3e14;
extern NuPostFilterGen *g_unk029f3e18;
extern NuPostFilterGen *g_unk029f3e1c;
extern NuPostFilterGen *g_unk029f3e20;
NuPostFilterGen *g_unk029f3e24;
extern u32 g_unk029f464c;
// GLOBAL: LEGOBATMAN 0x029f4654
extern u32 g_unk029f4654;
void FUN_006e8480();

static __forceinline void ShutdownPostFilter(NuPostFilterGen *filter) {
  filter->destroyTextureResources();
  filter->destroyResources();
}

#define DESTROY_POST_FILTER(filter)                                            \
  if (filter != 0) {                                                           \
    ShutdownPostFilter(filter);                                                \
    filter = 0;                                                                \
  }

// FUNCTION: LEGOBATMAN 0x00729510
void FUN_00729510() {
  DESTROY_POST_FILTER(g_unk029f3e04);
  DESTROY_POST_FILTER(g_unk029f3e0c);
  DESTROY_POST_FILTER(motionAccumFilter);
  DESTROY_POST_FILTER(g_unk029f3e14);
  DESTROY_POST_FILTER(g_unk029f3e18);
  DESTROY_POST_FILTER(g_unk029f3e1c);
  DESTROY_POST_FILTER(g_unk029f3e20);
  DESTROY_POST_FILTER(g_unk029f3e08);
  DESTROY_POST_FILTER(g_unk029f3e24);
  FUN_006e8480();
  g_unk029f464c = g_unk029f4654;
}

extern NuPostFilterGen *motionAccumFilter;
extern i32 motionBlurAccumActiveThisFrame;
// FUNCTION: LEGOBATMAN 0x00729660
i32 NuMotionAccum_Process() {
  if (((NuMotionAccumFilterGen *)motionAccumFilter) != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    return (i32)((NuMotionAccumFilterGen *)motionAccumFilter)->FUN_00701810();
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00729680
extern NuPostFilterGen *motionAccumFilter;
extern i32 motionBlurAccumActiveThisFrame;
f32 NuPostEffectTiming(i32 *last_frame) {
  if (((NuMotionAccumFilterGen *)motionAccumFilter) != 0 &&
      motionBlurAccumActiveThisFrame != 0) {
    motionBlurAccumActiveThisFrame = 0;
    return ((NuMotionAccumFilterGen *)motionAccumFilter)
        ->FUN_007017a0(last_frame);
  }
  *last_frame = 1;
  return 0.0f;
}

extern "C" void PostGaussianKernel(i32 width, i32 height, f32 *taps, f32 scale);
void NuTexSetViewport(int x, int y, int w, int h);

// GLOBAL: LEGOBATMAN 0x029f3e44
extern nushaderprogram_s *g_unk029f3e44;
// GLOBAL: LEGOBATMAN 0x02a10c60
f32 g_unk02a10c60;

// from saga-pc nu2api/nu3d_includes.cpp (PostBlurGaussianChain)
// FUNCTION: LEGOBATMAN 0x007296c0
extern "C" void PostBlurGaussianChain(nueffecttex_s *source, i32 source_lod,
                                      nueffecttex_s *textures, i32 first_lod,
                                      i32 iterations, i32 levels,
                                      bool mip_chain) {
  Nu3dSetShaders(g_unk029f3e44);
  for (i32 lod = 0; lod < levels; ++lod) {
    nueffecttex_s *input;
    i32 input_lod;
    if (lod == 0) {
      input = source;
      input_lod = source_lod;
    } else {
      input = mip_chain ? textures : &textures[first_lod + lod - 1];
      input_lod = mip_chain ? first_lod + lod - 1 : 0;
    }
    nueffecttex_s *output = mip_chain ? textures : &textures[first_lod + lod];
    i32 output_lod = mip_chain ? first_lod + lod : 0;
    for (i32 pass = 0; pass < iterations; ++pass) {
      i32 width;
      i32 height;
      i32 output_width;
      i32 output_height;
      __declspec(align(16)) NUVEC4 taps[13];
      PCGraphicsEffectTextureDimensions(input, input_lod, &width, &height);
      PCGraphicsEffectTextureDimensions(output, output_lod, &output_width,
                                        &output_height);
      PostGaussianKernel(width, height, &taps[0].x, 1.0f);
      f32 bias[4] = {1.0f, 1.0f, g_unk02a10c60 / (f32)width,
                     g_unk02a10c60 / (f32)height};
      FUN_006f4a80(output, 0, output_lod);
      NuTexSetViewport(0, 0, output_width, output_height);
      PCGraphicsEffectTextureSetWrapFields(input, 2, 2);
      if (width <= output_width && height <= output_height) {
        PCGraphicsEffectTextureSetFilterFields(input, 1, 1, 1);
      } else {
        PCGraphicsEffectTextureSetFilterFields(input, 2, 2, 1);
      }
      PCGraphicsEffectTextureSetLowNibbles(input, input_lod, input_lod);
      BindEffectTexture(input, 0);
      PCDeviceSetVertexShaderConstantsF(0xa0, &taps[0].x, 13);
      PCDeviceSetVertexShaderConstantsF(0xad, bias, 1);
      FUN_006e84a0();
      ((void (*)(i32, i32))Unk_006e5f60)(0, 1);
      input = output;
      input_lod = output_lod;
    }
  }
  PCGraphicsBindEffectTexture(0, 0);
}

struct __declspec(align(16)) NuSpeedBlurConstants {
  NuSpeedBlurConstants(NuSpeedBlurFilterGen *filter)
      : zero(0.0f), scale(filter->cam->scale * g_unk009a22e0),
        blur(filter->computeBlurVec()) {}
  f32 zero;
  f32 scale;
  f32 pad[2];
  NUVEC4 blur;
};

// from saga-pc nu2api/nu3d_includes.cpp (NuSpeedBlurFilterGen::render)
// FUNCTION: LEGOBATMAN 0x007298d0
void NuSpeedBlurFilterGen::render() {
  i32 mode = g_unk029dcc24;
  nueffecttex_s *color = g_d3dCoreGrab.render_textures[0];
  nueffecttex_s *depth = g_d3dCoreGrab.depth_texture != 0
                             ? g_d3dCoreGrab.depth_texture
                             : g_d3dCoreGrab.render_textures[3];
  NuSpeedBlurConstants values(this);
  if (texture != 0) {
    NuPostFilter::copy(texture, 0, color, 0, g_unk029f3e2c, 0);
  }
  nushaderprogram_s *shaders = program;
  PCDeviceSetRenderState(0x16, 1);
  PCDeviceSetRenderState(0xf, 0);
  PCDeviceSetRenderState(0x1b, 0);
  PCDeviceSetRenderState(7, 0);
  PCDeviceSetRenderState(0x34, 0);
  Nu3dSetShaders(shaders);
  PCDeviceSetVertexShaderConstantsF(0x80, &values.zero, 2);
  PCGraphicsEffectTextureSetFilterFields(color, 2, 2, 1);
  PCGraphicsEffectTextureSetLowNibbles(color, 0, 2);
  PCGraphicsEffectTextureSetWrapFields(color, 2, 2);
  BindEffectTexture(color, 0);
  PCGraphicsEffectTextureSetFilterFields(depth, 2, 2, 1);
  PCGraphicsEffectTextureSetWrapFields(depth, 2, 2);
  BindEffectTexture(depth, 4);
  BindEffectTexture(texture != 0 ? texture : color, 9);
  FUN_006f49e0(mode);
  FUN_006e84b0();
  PCGraphicsBindEffectTexture(0, 0);
  PCGraphicsBindEffectTexture(0, 1);
  PCGraphicsBindEffectTexture(0, 4);
  PCGraphicsBindEffectTexture(0, 9);
}
