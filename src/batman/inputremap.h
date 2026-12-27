#pragma once

// After saga-pc nu2api/PCInput.h; the offsets are confirmed by the functions
// of unk_0051e910.cpp. The class and its methods have their Mac names where
// the Mac build has them; the other method names and the field names are made
// up.

#include "../nu2api/nucore/common.h"
#include "cd3dinput.h"
#include <XInput.h>

struct PC_INPUT_BINDING {
  u8 kind;       // 0x0
  u8 unknown_01; // 0x1
  i16 value;     // 0x2
};

struct CONTROLLERRESULTS {
  u8 analog[8];
  u32 buttons;
};

struct DEVICEPORT {
  i32 kind;
  IDirectInputDevice8A *device;
  GUID product;
  i16 button_count;
  i8 axis_count;
  i8 pov_count;
  u8 deadzone;
  u8 alternate_deadzone;
  u8 unknown_1e[2];
  i32 left_trigger;
  i32 right_trigger;
  u8 action_keys_active;
  u8 back_pressed;
  u8 config_dirty;
  u8 config_installed;
  u8 config_present;
  u8 capabilities_valid;
  char name[64];
  PC_INPUT_BINDING bindings[32];
  struct {
    u16 first;
    u16 second;
  } reset_pairs[32];
  u8 unknown_16e[2];
  CONTROLLERRESULTS sample;
};

// Name from the Mac symbols.
#pragma pack(push, 2)
struct KNOWNJOYPADMAPPINGS {
  char name[64];
  u32 product_id;
  union {
    struct {
      u32 guid_data2;
      u32 guid_data3;
      u8 guid_data4[8];
      i16 button_count;
      i16 pov_count;
      i16 axis_count;
      i16 unknown_5a;
    };
    u8 unknown_44[0x16];
  };
  i16 deadzone;
  i16 alternate_deadzone;
  i16 key;
  u8 unknown_60[4];
  union {
    struct {
      u8 axes[4][3];
      u8 axis_bindings[4][3];
    };
    u8 all_axes[8][3];
  };
  u8 buttons[16][2];
};
#pragma pack(pop)

struct PC_INPUT_COMMAND {
  i8 active;     // 0x0
  i8 axis;       // 0x1
  i8 button;     // 0x2
  u8 unknown_03; // 0x3
  u16 value;     // 0x4
};

struct GENJOYSTATE {
  i16 axes[32];
  u8 buttons[132];
};

struct PC_INPUT_CAPTURE {
  i8 kind[3];
  u8 unknown_03;
  i16 value[3];
};

struct GENMOUSESTATE {
  i16 current[3];
  i16 previous[3];
  f32 accumulated[3];
  f32 delta[3];
  f32 smoothed[3];
  f32 position[2];
  u8 buttons[16];
  u8 clear_end;
  u8 port_activity[14];
  u8 unknown_57;
  i32 custom_bindings_active;
};

class InputRemapClass {
public:
  KNOWNJOYPADMAPPINGS primary[64];
  KNOWNJOYPADMAPPINGS secondary[64];
  i32 pending_binding;
  u32 read_mask;
  u32 action_mask;
  u32 completed_mask;
  u8 keyboard_polled;
  u8 mouse_polled;
  u8 suppress_key_1;
  char blocked_keys[33];
  DEVICEPORT devices[14];
  GENMOUSESTATE mouse;
  PC_INPUT_BINDING auxiliary_bindings[4][32];
  i32 auxiliary_ports[4];
  i32 axis_threshold;
  i32 motion_threshold;
  f32 ramp_seconds;
  u8 capture_available;
  u8 unknown_6575;
  PC_INPUT_CAPTURE staged_capture[14];
  u8 unknown_6602[2];
  i32 preferred_key;
  i32 captured_port;
  PC_INPUT_CAPTURE captures[14];
  u8 unknown_6698[0x82];
  u8 first_mouse;
  u8 unknown_671b;
  GENJOYSTATE raw_sample;
  i8 keyboard_ui_override;
  u8 mouse_ui_override;
  u8 unknown_67e2[2];
  i32 shutdown_state;
  i32 replay_frame;
  i32 replay_length;
  PC_INPUT_COMMAND commands[32];
  u8 *keyboard_state;

  InputRemapClass();
  ~InputRemapClass();
  i32 ReadMouse();
  i32 ClearInputsIfUsedInOtherVariations(i32 auxiliary_index, i32 bank_count);
  void DebugGenMappingText(char *destination, KNOWNJOYPADMAPPINGS *config);
  void SetCtrlProfileDefaults();
  void InitCTRLMappingsVariationWithMapping(KNOWNJOYPADMAPPINGS *config,
                                            i32 port, i32 key, i32 auxiliary,
                                            i32 auxiliary_port);
  void ReGenMappingStorage(i32 port, KNOWNJOYPADMAPPINGS *config, i32 auxiliary,
                           i32 bank, i32 key);
  void ScanPort(i32 port);
  void MapMouseToAnalogue(CONTROLLERRESULTS *sample);
  i32 MakeCtrlStringEx(i32 device, i32 button, char *destination, i32 custom,
                       i32 custom_index, i32 use_callback, i32 alternate_labels,
                       char *delimiters);
  i32 MakeCtrlString(i32 device, i32 button, char *destination, i32 custom,
                     i32 custom_index);
  i32 RemapInputs(i32 port, CONTROLLERRESULTS *out, i32 valid, GENJOYSTATE *raw,
                  GENMOUSESTATE *motion, u8 **keys);
  i32 ReadJoyPad(i32 port, GENJOYSTATE *sample);
  u32 KeySafeToMenuMap(i32 port, u32 buttons, i32 key, i32 mouse_button,
                       i32 axis, i32 direction, u32 bit);
  void SaveGlobalKnownMappings();
  i32 NuPadReadPS(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry, u8 *l1, u8 *l2,
                  u8 *r1, u8 *r2, u32 *buttons, u8 *unknown, i32 *flags);
  void DebugSaveMappingAsText(char *dir, KNOWNJOYPADMAPPINGS *m);
  i32 CalcTempBufferCRC();
  void SetTolerences(f32 threshold, i32 motion, f32 ramp);
  void FUN_0051c7d0(u8 v);
  void SetActionKeysActive(i32 port, u8 active);
  void FUN_0051c800(i32 v);
  i32 FUN_0051c810();
  void SetMouseReadModes(u8 x_mode, u8 y_mode, u8 wheel_mode);
  void SetReservedKeyList(const char *keys);
  void SetMenuMapping(i32 value);
  i32 KeyboardPortFor(i32 port, i32 index);
  i32 CRCThisVal(i32 previous, i32 value);
  i32 GetAPIStringTable();
  void GetDeviceCaps(i32 port, i32 *buttons, i32 *axes, i32 *povs);
  i32 InputIsSet(i32 port, i32 action, i32 auxiliary, i32 bank);
  void ClearGameInputs();
  void AddGameInput(i32 a, i32 b, i32 c, u16 d);
  void SetDefaultGameInputs();
  i32 PadInputUsed(i32 port, i32 kind, i32 value);
  void ClearOutAnalogueSystem();
  i32 FindMappingInList(KNOWNJOYPADMAPPINGS *records, i32 count,
                        KNOWNJOYPADMAPPINGS *config);
  void UpdateGlobalMapping(KNOWNJOYPADMAPPINGS *config);
  i32 AreAllInputsAvailable(i32 key, i32 port);
  KNOWNJOYPADMAPPINGS *FindKnownCTRLMappings(u8 mask, i32 port);
  void ResetMousePos();
  void ReGenMapping(i32 port, KNOWNJOYPADMAPPINGS *config);
  i32 DeviceIsKnown(i32 port, u8 mask);
  void GetUCComponentCounts(XINPUT_CAPABILITIES *caps, DEVICEPORT *record);
  void UCStretchToCorners(i16 *x, i16 *y);
  i32 ButtonConfigured(i32 button);
  i32 AnalogueConfigured(i32 axis, i32 active);
  i32 GetGameInputInfo(i32 action, i32 *active, i32 *axis, i32 *button,
                       i32 *value);
  i32 FindGameInputIndex(i32 active, i32 code);
  void SetGameInput(i32 index, i32 unknown_00, i32 field_01, i32 unknown_02,
                    u16 unknown_04);
  i32 FindGlobalMapping(KNOWNJOYPADMAPPINGS *config);
  void UpdateMappingInList(KNOWNJOYPADMAPPINGS *arr, i32 count,
                           KNOWNJOYPADMAPPINGS *entry);
  void LoadKnownMappings(void *dest, const char *path);
  void LoadGlobalKnownMappings();
  void UpdateLocalMapping(KNOWNJOYPADMAPPINGS *config);
  void LoadLocalKnownMappings(i32 port);
  void SaveLocalKnownMappings();
  void MakeControllerName(const char *src, char *dst);
  i32 GametoKnownMapping(i32 a);
  void ReadPlayerInput();
  void SetEnumeratorVariation(i32 v);
  void CopyResetScannedPorts();
  void CopyCTRLMap(i32 idx, i32 flag, i32 slot);
  u32 ClearPovifRemapedToAnalogue(i32 port, u32 buttons);
  void GenerateAsciiKeyTable(i32 layout_id);
  void SetDontForceKeyStrings(i32 v);
  i32 GetNumGameOutputs();
  i32 GetGameStringTable();
  KNOWNJOYPADMAPPINGS *FindKnownCTRLMappingsVariation(u8 mask, i32 port,
                                                      i32 key);
  KNOWNJOYPADMAPPINGS *FindNamedCTRLMappings(u8 mask, const char *name);
  void InitCTRLMappingsVariation(u8 mask, i32 port, i32 key, i32 auxiliary,
                                 i32 auxiliary_port, i32 fallback);
  __forceinline void Stage(i32 port, i32 bank, i32 key) {
    KNOWNJOYPADMAPPINGS config;
    ReGenMappingStorage(port, &config, 1, bank, key);
    UpdateMappingInList(primary, 64, &config);
  }
  i32 InputCanBeSet(i32 bank, i32 bank_count, i32 kind, i32 value);
  void ClearInputsInOtherVariations(i32 bank, i32 bank_count);
  i32 SafeGetMapping(i32 port, i32 key, i32 auxiliary_index);
  u8 MappingIsGood(i32 port, i32 player_index);
  u32 GetMenuKeys(i32 a, u32 b);
  i32 ReadKeyBoard();
  void ScanRemainingPorts();
  void PadSetInput(i32 action, i32 port, i32 kind, i32 value, i32 unused,
                   i32 auxiliary, i32 bank, u32 excluded);
  void EndFrame() {
    ScanRemainingPorts();
    CopyResetScannedPorts();
    read_mask = 0;
    keyboard_polled = 0;
    mouse_polled = 0;
    capture_available = 0;
  }
  void InitCTRLMappings(i32 mask, i32 port);
  void SaveKnownMappings(KNOWNJOYPADMAPPINGS *records, i32 count,
                         char *directory);
  void AutoPickControllers(i32 count);
};
