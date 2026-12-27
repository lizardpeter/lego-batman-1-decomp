#pragma once

// The post filters. Names, hierarchy and slots are from the RTTI and vtables;
// saga-pc has the generic halves in nupostfilter_generic.cpp. The original
// builds all of this as one unit (nu3d_includes.cpp), where a constructor or
// destructor can be both inlined and out of line. Here a file that inlines one
// of another file's gets it from nupostfilter_inl.h or nupostfilter_ctors.h.

#include "../nucore/common.h"
#include "../numath/numtx.h"
#include "nudataport.h"
#include "pc/effectsurface.h"

struct nueffecttex_s;
struct nuvec4_s;
struct NuFramebuffer;
struct NuProxyAttachment;
struct DeferredLight7082f0;
struct Set00739780;

struct nushaderprogram_s {
  void *vertex; // 0x00
  void *pixel;  // 0x04
};

struct NuPostFilterGen {
  NuPostFilterGen();
  virtual ~NuPostFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual void resetAll();
  virtual bool isEnabled();
  void releaseAllResources();

  bool enabled; // 0x04
};

struct NuPostFilter : NuPostFilterGen {
  NuPostFilter();
  static void copy(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                   i32 dst_level, nushaderprogram_s *program,
                   nueffecttex_s *extra);
  static void blur7x7(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);
  static void blurSM1(nueffecttex_s *src, i32 src_level, nueffecttex_s *dst,
                      i32 dst_level, i32 a, i32 b, bool c, f32 scale,
                      nushaderprogram_s *program);

  static nushaderprogram_s *blurSM1Program;
};

struct NuBloomParameters { // only the fields used
  u32 pad00;
  f32 near_angle; // 0x04
  f32 near_scale; // 0x08
  f32 far_angle;  // 0x0c
  f32 far_scale;  // 0x10
  f32 intensity;  // 0x14
  u32 pad18;
  f32 iterations;           // 0x1c
  f32 blend;                // 0x20
  f32 threshold;            // 0x24
  i32 directional;          // 0x28
  f32 direction[3];         // 0x2c
  f32 direction_near_angle; // 0x38
  f32 direction_far_scale;  // 0x3c
  f32 direction_far_angle;  // 0x40
  f32 direction_near_scale; // 0x44
  f32 direction_bias;       // 0x48
};

struct NU_POST_DOF_PARAMETERS {
  i32 enabled;       // 0x00
  f32 strength;      // 0x04
  f32 near_distance; // 0x08
  f32 far_distance;  // 0x0c
  i32 mode;          // 0x10
  i32 bias;          // 0x14
};

struct NuMainFilterGen : NuPostFilter { // size 0x134
  NuMainFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void reset();
  virtual bool isEnabled();
  void SetFilterEnabled(i32 filter, bool enable);
  void SetDofParameters(const NU_POST_DOF_PARAMETERS *parameters);
  void SetBloomParameters(NuBloomParameters *parameters);
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);
  void Unk_006fdda0(i32 a, f32 b, f32 c, i32 d);
  void preprocessBlurTextures(nueffecttex_s *color, nueffecttex_s *normal);
  void preprocessDofMotionBlur(nueffecttex_s *depth);

  nushaderprogram_s *programs[19]; // 0x08
  union {
    u16 u54; // 0x54, the two below in one store
    struct {
      bool dof_enabled;   // 0x54
      bool bloom_enabled; // 0x55
    };
  };
  bool motion_blur_enabled;          // 0x56
  u8 u57;                            // 0x57
  i32 active_filter_count;           // 0x58
  nueffecttex_s *blur_texture;       // 0x5c
  nueffecttex_s *downsample_texture; // 0x60
  nueffecttex_s *texture64;          // 0x64
  i32 texture64_size;                // 0x68
  u32 texture64_levels;              // 0x6c
  f32 blur_gain;                     // 0x70
  u32 downsample_lod;                // 0x74
  f32 blur_radius;                   // 0x78
  NuBloomParameters *bloom;          // 0x7c
  f32 dof_strength;                  // 0x80
  f32 dof_near;                      // 0x84
  f32 dof_far;                       // 0x88
  f32 dof_blur;                      // 0x8c
  i32 dof_mode;                      // 0x90
  i32 dof_bias;                      // 0x94
  NUMTX motion_previous;             // 0x98
  NUMTX motion_current;              // 0xd8
  f32 motion_scale;                  // 0x118
  f32 motion_maximum;                // 0x11c
  f32 motion_falloff;                // 0x120
  i32 unk124;                        // 0x124
  f32 unk128;                        // 0x128
  f32 unk12c;                        // 0x12c
  i32 unk130;                        // 0x130
};

struct NuMainFilter : NuMainFilterGen { // size 0x168
  NuMainFilter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void resize(i32 width, i32 height); // made-up name
  void RenderBloom();                 // the shader model 1 render path

  PC_EFFECT_SURFACE attachment;      // 0x134
  nushaderprogram_s *pc_programs[2]; // 0x150
  i32 constants[4]; // 0x158, the vertex shader constants it sets
};

struct Unk0073a920Item { // a light
  i32 pad0;
  char flag4; // 0x04
  char flag5; // 0x05
};

struct NuDeferredFilterGen : NuPostFilter { // size 0x54
  NuDeferredFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  virtual void resetAll();
  virtual bool isEnabled();
  virtual void template_blurLuminanceMap();
  void FUN_007082f0(DeferredLight7082f0 *light, bool first,
                    nueffecttex_s *normal, nueffecttex_s *depth);
  void FUN_00739780(Set00739780 *set);
  int FUN_0073a920(nueffecttex_s *a, nueffecttex_s *b);
  void FUN_00708a40(nueffecttex_s *a, nueffecttex_s *b, nueffecttex_s *c);
  void FUN_00708c80(nueffecttex_s *a, nueffecttex_s *b, nueffecttex_s *c);

  i32 levels;                     // 0x08
  nueffecttex_s *tex0c;           // 0x0c
  nueffecttex_s *tex10;           // 0x10
  nueffecttex_s *tex14;           // 0x14
  nueffecttex_s *tex18;           // 0x18
  u8 b1c;                         // 0x1c
  nueffecttex_s *shadow_depth[2]; // 0x20
  nueffecttex_s *shadow_color[2]; // 0x28
  nueffecttex_s *shadow_maps[2];  // 0x30, one of the two above
  i32 i38;                        // 0x38
  union {
    i32 i3c; // 0x3c, zeroed as an int in resetAll
    f32 f3c; // and as a float in the constructor
  };
  union {
    i32 i40; // 0x40
    f32 f40;
  };
  union {
    i32 i44; // 0x44
    f32 f44;
  };
  //                       // 0x44
  Unk0073a920Item *first_light; // 0x48
  Unk0073a920Item **lights;     // 0x4c
  i32 light_count;              // 0x50
};

struct NuDeferredFilter : NuDeferredFilterGen {
  NuDeferredFilter();
  ~NuDeferredFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void template_blurLuminanceMap();
  void resize(i32 width, i32 height); // made-up name
};

struct NuMotionFilterGen : NuPostFilter { // size 0xbc
  NuMotionFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void render();
  void SetMotion(const NUMTX *previous, const NUMTX *current, f32 scale,
                 f32 maximum, f32 falloff);

  NuDataPort<NuFramebuffer *> out_framebuffer;     // 0x08
  NuDataPort<NuProxyAttachment *> color_buffer;    // 0x10
  NuDataPort<NuProxyAttachment *> velocity_buffer; // 0x18
  NuDataPort<NuProxyAttachment *> depth_buffer;    // 0x20
  nushaderprogram_s *program;                      // 0x28
  u8 pad2c[0x30 - 0x2c];
  NUMTX previous; // 0x30
  NUMTX current;  // 0x70
  f32 scale;      // 0xb0
  f32 maximum;    // 0xb4
  f32 falloff;    // 0xb8
};

struct NuMotionFilter : NuMotionFilterGen {
  NuMotionFilter();
};

struct NuMotionAccumFilterGen : NuPostFilter { // size 0x2c
  NuMotionAccumFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  f32 FUN_007017a0(i32 *out);
  f32 *FUN_00701810();

  nushaderprogram_s *program;          // 0x08
  nueffecttex_s *accumulation_texture; // 0x0c
  i32 f10;                             // 0x10
  f32 blend;                           // 0x14
  f32 f18;                             // 0x18
  i32 frames;                          // 0x1c
  i32 mode;                            // 0x20
  i32 current_frame;                   // 0x24
  bool b28;                            // 0x28
  bool b29;                            // 0x29
};

struct NuMotionAccumFilter : NuMotionAccumFilterGen { // size 0xb0
  NuMotionAccumFilter();
  ~NuMotionAccumFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void render();

  u8 pad2c[0xac - 0x2c];
  nueffecttex_s *texture; // 0xac
};

struct NuSpeedBlurCam {
  u8 pad00[4];
  NUMTX view; // 0x04
  NUMTX proj; // 0x44
  u8 pad84[4];
  f32 scale; // 0x88
};

struct NuSpeedBlurFilterGen : NuPostFilter { // size 0x1c
  NuSpeedBlurFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  nuvec4_s computeBlurVec();

  nushaderprogram_s *program; // 0x08
  u8 pad0c[0x14 - 0xc];
  nueffecttex_s *texture; // 0x14
  NuSpeedBlurCam *cam;    // 0x18
};

struct NuSpeedBlurFilter : NuSpeedBlurFilterGen { // size 0x20
  NuSpeedBlurFilter();
  ~NuSpeedBlurFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void resize(i32 width, i32 height); // made-up name

  i32 constant; // 0x1c, the pixel shader constant it sets
};

struct NuProcessColourFilterGen : NuPostFilter { // size 0x18
  NuProcessColourFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  nushaderprogram_s *program; // 0x08
  const f32 *constants;       // 0x0c, two float4
  nueffecttex_s *texture;     // 0x10
  bool b14;                   // 0x14
};

struct NuProcessColourFilter : NuProcessColourFilterGen { // size 0x1c
  NuProcessColourFilter();
  ~NuProcessColourFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void resize(i32 width, i32 height); // made-up name

  i32 constant; // 0x18, the first of the two pixel shader constants it sets
};

struct NuSSAOParameters {
  f32 f00, f04, f08, f0c, f10, f14;
};

struct NuSSAOFilterGen : NuPostFilter { // size 0x14
  NuSSAOFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  nushaderprogram_s *program;  // 0x08
  nushaderprogram_s *program2; // 0x0c
  NuSSAOParameters *params;    // 0x10
};

struct NuSSAOFilter : NuSSAOFilterGen { // size 0x218
  NuSSAOFilter();
  ~NuSSAOFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void resize(i32 width, i32 height); // made-up name

  i32 sample_count; // 0x14
  struct {
    f32 x, y, z, w;
  } samples[32]; // 0x18
};

struct NuEdgeAAFilterGen : NuPostFilter { // size 0x0c
  NuEdgeAAFilterGen();
  virtual void initResources();
  virtual void destroyResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();

  nushaderprogram_s *program; // 0x08
};

struct NuEdgeAAFilter : NuEdgeAAFilterGen { // size 0x28
  NuEdgeAAFilter();
  virtual void initResources();
  virtual void initTextureResources(i32 width, i32 height);
  virtual void destroyTextureResources();
  virtual void render();
  void resize(i32 width, i32 height); // made-up name

  PC_EFFECT_SURFACE attachment; // 0x0c
};

struct NuCopyFilter : NuPostFilter { // size 0x10
  NuCopyFilter();
  virtual void initResources();
  virtual void destroyResources();
  virtual void reset();
  virtual void Unk_007012e0(i32 a);

  u8 pad08[0x10 - 0x8];
};
