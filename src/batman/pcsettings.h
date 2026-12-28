#pragma once

// The PC version's settings, which it keeps in pcconfig.txt. Method names are
// the Mac symbols'; the fields' names follow the xRead functions, and the
// _supported ones and those named fXXX are made up.

#include "../nu2api/nucore/common.h"

struct nufpar_s;

class PCSettingsManager { // size 0x494
public:
  i32 file_version;                  // 0x000
  char path[0x400];                  // 0x004
  const char *registry_key;          // 0x404
  bool f408;                         // 0x408
  i32 screen_width;                  // 0x40c
  i32 screen_height;                 // 0x410
  i32 window_width;                  // 0x414
  i32 window_height;                 // 0x418
  i32 window_left;                   // 0x41c
  i32 window_top;                    // 0x420
  i32 screen_refresh_rate;           // 0x424
  bool vertical_sync;                // 0x428
  i32 fsaa;                          // 0x42c
  i32 widescreen;                    // 0x430
  i32 texture_quality;               // 0x434
  bool force_multithreaded_d3d;      // 0x438
  bool ignore_vendor_presets;        // 0x439
  i32 f43c;                          // 0x43c
  i32 sfx_volume;                    // 0x440
  i32 music_volume;                  // 0x444
  i32 master_volume;                 // 0x448
  bool music_enabled;                // 0x44c
  i32 mouse_sensitivity;             // 0x450
  bool invert_y;                     // 0x454
  bool vibration;                    // 0x455
  bool bloom_supported;              // 0x456
  bool bloom_enabled;                // 0x457
  bool f458;                         // 0x458
  bool dof_supported;                // 0x459
  bool dof_enabled;                  // 0x45a
  i32 shadow_method;                 // 0x45c
  i32 desired_shadow_method;         // 0x460
  bool shadows_enabled;              // 0x464
  i32 dynamic_light_quality;         // 0x468
  i32 desired_dynamic_light_quality; // 0x46c
  bool f470;                         // 0x470
  bool speed_blur_supported;         // 0x471
  bool speed_blur_enabled;           // 0x472
  bool process_colour_supported;     // 0x473
  bool process_colour_enabled;       // 0x474
  bool edge_aa_supported;            // 0x475
  bool edge_aa_enabled;              // 0x476
  bool ssao_supported;               // 0x477
  bool ssao_enabled;                 // 0x478
  bool vendor_extensions_supported;  // 0x479
  bool allow_vendor_extensions;      // 0x47a
  bool use_hires;                    // 0x47b
  bool use_hires_pending;            // 0x47c
  bool f47d;                         // 0x47d
  bool f47e;                         // 0x47e
  i32 force_shader_model;            // 0x480
  iptr f484;                          // 0x484
  bool f488;                         // 0x488
  i32 f48c;                          // 0x48c
  bool f490;                         // 0x490

  PCSettingsManager();
  void Initialise(char *registry_key, bool f47e, bool f408);
  void ApplyDefaults();
  void ValidateSettings();
  void Load();
  void Save();
  void SetWidescreen(i32 aspect);
  void SetBloomSupported(bool supported);

  static void xReadFileVersion(nufpar_s *parser);
  static void xReadScreenWidth(nufpar_s *parser);
  static void xReadScreenHeight(nufpar_s *parser);
  static void xReadWindowWidth(nufpar_s *parser);
  static void xReadWindowHeight(nufpar_s *parser);
  static void xReadWindowLeft(nufpar_s *parser);
  static void xReadWindowTop(nufpar_s *parser);
  static void xReadScreenRefreshRate(nufpar_s *parser);
  static void xReadVerticalSync(nufpar_s *parser);
  static void xReadFSAA(nufpar_s *parser);
  static void xReadWidescreen(nufpar_s *parser);
  static void xReadTextureQuality(nufpar_s *parser);
  static void xReadForceMultithreadedD3D(nufpar_s *parser);
  static void xReadIgnoreVendorPresets(nufpar_s *parser);
  static void xReadSFXVolume(nufpar_s *parser);
  static void xReadMusicVolume(nufpar_s *parser);
  static void xReadMasterVolume(nufpar_s *parser);
  static void xReadMusicEnabled(nufpar_s *parser);
  static void xReadMouseSensitivity(nufpar_s *parser);
  static void xReadInvertY(nufpar_s *parser);
  static void xReadVibration(nufpar_s *parser);
  static void xReadBloomEnabled(nufpar_s *parser);
  static void xReadDofEnabled(nufpar_s *parser);
  static void xReadDesiredShadowMethod(nufpar_s *parser);
  static void xReadShadowsEnabled(nufpar_s *parser);
  static void xReadDesiredDynamicLightQuality(nufpar_s *parser);
  static void xReadSpeedBlurEnabled(nufpar_s *parser);
  static void xReadProcessColourEnabled(nufpar_s *parser);
  static void xReadEdgeAAEnabled(nufpar_s *parser);
  static void xReadSSAOEnabled(nufpar_s *parser);
  static void xReadAllowVendorExtensions(nufpar_s *parser);
  static void xReadUseHires(nufpar_s *parser);
  static void xReadUseHiresPending(nufpar_s *parser);
  static void xReadForceShaderModel(nufpar_s *parser);
};

// GLOBAL: LEGOBATMAN 0x0094bc40
extern PCSettingsManager g_PCSettings;
