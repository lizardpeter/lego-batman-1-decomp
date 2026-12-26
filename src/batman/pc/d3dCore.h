#pragma once

// CD3DCore and g_d3dCoreGrab are the Mac names. Field names are local. Several
// PC getters were previously attributed to saga-pc's PC_DEVICE_BACKEND.
#include "../../nu2api/nucore/common.h"
#include <d3d9.h>

struct PC_EFFECT_SURFACE;
struct nueffecttex_s;

struct CD3DCore {
  union {
    i32 f0;   // 0x0
    u32 f0_0; // 0x0
  };
  union {
    IDirect3D9 *d3d; // 0x4
    u32 d3d_4;       // 0x4
  };
  union {
    IDirect3DDevice9 *device; // 0x8
    u32 device_8;             // 0x8
  };
  union {
    i32 adapter;   // 0xc
    u32 thread_id; // 0xc
  };
  union {
    D3DCAPS9 caps_10; // 0x10
    u8 caps[0x130];   // 0x10
  };
  union {
    struct {
      u32 back_width; // 0x140
      u8 pad144_back_width[0x160 - 0x144];
      i32 f160; // 0x160
    };
    D3DPRESENT_PARAMETERS pp; // 0x140
    u8 parameters[0x38];      // 0x140
  };
  D3DVIEWPORT9 viewport;      // 0x178
  D3DVIEWPORT9 full_viewport; // 0x190
  u32 adapter_1a8;            // 0x1a8
  union {
    struct {
      u8 identifier_1ac_unsigned_char_1064[0x428]; // 0x1ac
      u32 vendor_id;                               // 0x5d4
      u32 device_id;                               // 0x5d8
      u8 pad5dc_identifier_1ac_unsigned_char_1064[0x5f8 - 0x5dc];
      D3DDEVTYPE device_type_5f8; // 0x5f8
    };
    struct {
      u8 identifier_1ac[0x44c]; // 0x1ac
      u32 device_type;          // 0x5f8
    };
    u8 identifier[0x450]; // 0x1ac
  };
  u32 creation_flags; // 0x5fc
  u8 force_software;  // 0x600
  u8 pad601[0x604 - 0x601];
  union {
    i32 f604;                   // 0x604
    HRESULT present_result_604; // 0x604
    u32 present_result;         // 0x604
  };
  D3DDISPLAYMODE desktop_mode; // 0x608
  union {
    i32 mode_count;     // 0x618
    u32 mode_count_618; // 0x618
  };
  union {
    D3DDISPLAYMODE *modes; // 0x61c
    void *modes_61c;       // 0x61c
  };
  union {
    i32 current_mode;     // 0x620
    u32 current_mode_620; // 0x620
  };
  union {
    i32 nominal_aspect; // 0x624
    u32 aspect_mode;    // 0x624
  };
  f32 aspect; // 0x628
  union {
    i32 nominal_aspect2; // 0x62c
    u32 aspect_mode2;    // 0x62c
  };
  f32 aspect2; // 0x630
  u8 vsync;    // 0x634
  u8 pad635[0x638 - 0x635];
  union {
    i32 multisample_index_638; // 0x638
    u32 multisample_index;     // 0x638
  };
  u8 multisample_tested; // 0x63c
  u8 pad63d[0x640 - 0x63d];
  i32 quality[5]; // 0x640
  u8 pad654[0x658 - 0x654];
  union {
    i32 render_target_flags; // 0x658
    u32 f658;                // 0x658
  };
  union {
    u8 flags65c; // 0x65c
    u32 f65c;    // 0x65c
  };
  u32 f660;              // 0x660
  u8 requested_windowed; // 0x664
  u8 pad665[0x668 - 0x665];
  union {
    i32 next_mode;     // 0x668
    u32 next_mode_668; // 0x668
  };
  u8 next_vsync; // 0x66c
  u8 pad66d[0x670 - 0x66d];
  union {
    i32 next_multisample;     // 0x670
    u32 next_multisample_670; // 0x670
  };
  u16 requested_target_count; // 0x674
  u8 saved_windowed;          // 0x676
  u8 pad677[0x678 - 0x677];
  i32 saved_mode; // 0x678
  u8 saved_vsync; // 0x67c
  u8 pad67d[0x680 - 0x67d];
  i32 saved_multisample;  // 0x680
  u16 saved_target_count; // 0x684
  u8 pad686[0x688 - 0x686];
  i32 saved_aspect; // 0x688
  union {
    struct {
      IDirect3DVertexDeclaration9 *position_uv_declaration; // 0x68c
      void *vb690;                                          // 0x690
      void *vb694;                                          // 0x694
      void *grid_vertex_buffer;                             // 0x698
      void *grid_index_buffer;                              // 0x69c
      void *vb6a0;                                          // 0x6a0
      void *ib6a4;                                          // 0x6a4
      void *vb6a8;                                          // 0x6a8
      void *ib6ac;                                          // 0x6ac
      void *vb6b0;                                          // 0x6b0
      void *ib6b4;                                          // 0x6b4
    };
    u32 buffers[12]; // 0x68c
  };
  u32 grid_rows;    // 0x6bc
  u32 grid_columns; // 0x6c0
  union {
    struct {
      u32 grid_vertex_count;                              // 0x6c4
      u32 grid_triangle_count;                            // 0x6c8
      u32 f6cc;                                           // 0x6cc
      u32 f6d0;                                           // 0x6d0
      u32 f6d4;                                           // 0x6d4
      u32 f6d8;                                           // 0x6d8
      u32 f6dc;                                           // 0x6dc
      u32 f6e0;                                           // 0x6e0
      IDirect3DVertexDeclaration9 *screen_uv_declaration; // 0x6e4
      IDirect3DSurface9 *src;                             // 0x6e8
    };
    u32 counts[10]; // 0x6c4
  };
  nueffecttex_s *render_textures[4];     // 0x6ec
  IDirect3DSurface9 *target_surfaces[4]; // 0x6fc
  i32 target_kinds[4];                   // 0x70c
  u16 target_count;                      // 0x71c
  u8 pad71e[0x720 - 0x71e];
  union {
    struct {
      IDirect3DSurface9 *current_surface;   // 0x720
      IDirect3DSurface9 *depth_surface_724; // 0x724
      nueffecttex_s *depth_texture;         // 0x728
      IDirect3DSurface9 *depth_surface_72c; // 0x72c
    };
    u32 surfaces[4]; // 0x720
  };
  union {
    struct {
      i32 f730; // 0x730
      i32 f734; // 0x734
      i32 f738; // 0x738
      i32 f73c; // 0x73c
    };
    u32 target_cache[4]; // 0x730
  };
  union {
    IDirect3DSurface9 *depth_surface_740; // 0x740
    i32 f740;                             // 0x740
  };
  union {
    i32 f744_744; // 0x744
    u32 f744;     // 0x744
  };
  i32 f748; // 0x748
  i32 f74c; // 0x74c
  u8 f750;  // 0x750
  u8 f751;  // 0x751
  u8 pad752[0x754 - 0x752];

  u32 GetVendorId() { return vendor_id; }
  i32 GetDeviceId() { return device_id; }
  void SetForceSoftware(u8 value) { force_software = value; }
  u32 GetAspectMode();
  f32 GetActiveAspect();
  D3DDISPLAYMODE *GetDisplayMode(i32 index);
  bool SupportsMultisample(i32 type);
  u8 SupportsAnyMultisample();
  u32 GetMultisampleType();
  i32 GetMultisampleQuality();
  void FUN_006e44f0();

  int SaveBackBufferAsBMPInMemory(int width, int height, void **bitmap);
  void FUN_0052b470(f32 *mtx, f32 fov, f32 width, f32 depth, f32 farDepth,
                    char flag);
  void FUN_0052b200();
  void DrawGrid();
  void FUN_0052b2f0(char flag);
  void FUN_0052b3f0(char flag);
  i32 FindNearestMode(unsigned int width, unsigned int height,
                      unsigned int depth) const;
  void SetNextDisplayMode(unsigned int width, unsigned int height,
                          unsigned int depth);
  i32 DetermineNominalAspectRatio(unsigned int width,
                                  unsigned int height) const;
  void PreInitialize();
  void FUN_0052c160();
  void FUN_0052c230();
  void FUN_0052d030();
  void FUN_0052d440();
  void FUN_0052ac00();
  void FUN_0052ada0();
  void FUN_0052af60();
  i32 FUN_0052afb0();
  void SetDepthSurfaceFrom(PC_EFFECT_SURFACE *holder);
  i32 FUN_0052b020();
  i32 FUN_0052b050();
  void FUN_0052b070(char flag);
  void FUN_0052b0e0(char flag);
  void FUN_0052b1c0();
  void FUN_0052b370(char flag);
  void FUN_0052bb00(char a, char b, i32 mode);
  void SetViewport(const D3DVIEWPORT9 *vp);
  void ApplyAspectMode(i32 mode);
  void CopySurfaceTarget(char *target, D3DTEXTUREFILTERTYPE filter);
  i32 FUN_0052bac0();
  void FUN_0052b150(char *target, D3DTEXTUREFILTERTYPE filter);
  void FUN_0052ab90();
  void FUN_0052a870(i32 mode);
  void FUN_0052a890();
  void FUN_0052a9a0();
  void FUN_0052aab0();
  void FUN_0052ab20();
  i32 FUN_0052bae0();
  void FUN_0052d040();
  void FUN_0052b7b0();
  void FUN_0052b8b0();
  void FUN_0052d130(PC_EFFECT_SURFACE *rt, i32 index);
  void FUN_0052bb90(i32 index, IDirect3DSurface9 *surface);
  bool HaveVideoChangesPending();
  u32 FUN_0052bec0();
  bool FUN_0052d3f0();
  void FUN_0052ddc0(char skip);
  void FUN_0052df40(u32 color);
  void FUN_0052e2d0();
  void FUN_0052e160();
  void BuildDeviceFromResolution(i32 reposition);
  CD3DCore();
  void FUN_0052e230();
  void SaveSettings();
  void FUN_0052d240(struct nueffecttex_s *texture);
  void FUN_0052e170(const RECT *a, const RECT *b, HWND c, const RGNDATA *d);
  void FUN_0052d320(struct nueffecttex_s *texture);
};

extern CD3DCore g_d3dCoreGrab;
extern i32 PCDeviceLastResult;
