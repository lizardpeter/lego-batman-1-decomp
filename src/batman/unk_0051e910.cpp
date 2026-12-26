#include "unk_0051e910_api.h"

#include "../nu2api/nu3d/nu3d_types.h"
#include "../nu2api/nucore/numem.h"
#include "../nu2api/nucore/nupad.h"
#include "../nu2api/nucore/nustring.h"
#include "../nu2api/numath/nufloat.h"
#include "../nu2api/numath/nuinline_unk.h"
#include "../nu2api/numath/nutrig.h"
#include "../nu2api/numath/nutrig_unk.h"
#include "batman_types.h"
#include "cd3dinput.h"
#include "inputremap.h"
#include <stddef.h>
#include <stdio.h>
#include <wchar.h>
#include <windows.h>

#include "../nu2api/nucore/numem_unk_api.h"
#include "../nu2api/nucore/nupad_gen_api.h"
#include "../nu2api/nufile/nufpar_com_unk_api.h"
#include "../nu2api/nufile/nufpar_unk_api.h"
#include "../nu2api/numath/nutrig_gen_api.h"
#include "pc/d3dCore.h"

// The C++ overload <wchar.h> defines inline.
// SYNTHETIC: LEGOBATMAN 0x0051c690 wcsstr

// FUNCTION: LEGOBATMAN 0x0051c6a0
void Unk_0051c6a0(void) {}

// FUNCTION: LEGOBATMAN 0x0051c6b0
void Unk_0051c6b0(void) {}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x0051c6c0
static f32 NuFabs(f32 f);
// FUNCTION: LEGOBATMAN 0x0051c6e0
static f32 NuSinApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c780
static f32 NuCosApprox(i32 angle);
// FUNCTION: LEGOBATMAN 0x0051c790
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);
// batman/, file unknown (between pcbatman.cpp and pcapi.cpp by link order).

#include <stddef.h>

i8 PcInputActionOrder[20];
// GLOBAL: LEGOBATMAN 0x009cff64
i32 (*PcInputCommandFilter)(i32, i32);

struct Unk_0051c7b0_s {
  u8 unk_00[0x408];
  u8 value; // 0x408
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x0051c7b0
u8 Unk_0051c7b0_s::Get() { return value; }

// FUNCTION: LEGOBATMAN 0x0051c7c0
IDirectInput8A *CD3DInput::GetFactory() { return factory; }

// FUNCTION: LEGOBATMAN 0x0051c7d0
void InputRemapClass::FUN_0051c7d0(u8 v) { suppress_key_1 = v; }

// FUNCTION: LEGOBATMAN 0x0051c7e0
void InputRemapClass::SetActionKeysActive(i32 port, u8 active) {
  devices[port].action_keys_active = active;
}

// FUNCTION: LEGOBATMAN 0x0051c800
void InputRemapClass::FUN_0051c800(i32 v) { captured_port = v; }

// FUNCTION: LEGOBATMAN 0x0051c810
i32 InputRemapClass::FUN_0051c810() { return captured_port; }

// FUNCTION: LEGOBATMAN 0x0051c820
InputRemapClass::~InputRemapClass() { shutdown_state = 0; }

// FUNCTION: LEGOBATMAN 0x0051c830
void InputRemapClass::SetTolerences(f32 threshold, i32 motion, f32 ramp) {
  if (threshold >= 0.0f && threshold <= 1.0f) {
    axis_threshold = (i32)(threshold * 32767.0);
  }
  if (motion > 0) {
    motion_threshold = motion;
  }
  if (ramp >= 0.0f) {
    ramp_seconds = ramp;
  }
}

// GLOBAL: LEGOBATMAN 0x009cfaec
u8 PcMouseAxisModes[8];

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051c890
void InputRemapClass::SetMouseReadModes(u8 x_mode, u8 y_mode, u8 wheel_mode) {
  memset(PcMouseAxisModes, 0, sizeof(PcMouseAxisModes));
  PcMouseAxisModes[0] = x_mode;
  PcMouseAxisModes[1] = y_mode;
  PcMouseAxisModes[2] = wheel_mode;
}

// static in saga-pc too; also used by the PCSettingsManager code further down
// GLOBAL: LEGOBATMAN 0x009cfaf4
static InputRemapClass *g_inputRemap = 0;

// FUNCTION: LEGOBATMAN 0x0051c8c0
InputRemapClass *PcInputGetRuntime(void) { return g_inputRemap; }

// FUNCTION: LEGOBATMAN 0x0051c8d0
void InputRemapClass::ClearOutAnalogueSystem() {
  for (i32 port = 0; port < 14; ++port) {
    for (i32 action = 0; action < 32; ++action) {
      devices[port].reset_pairs[action].first = 0;
      devices[port].reset_pairs[action].second = 0;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051c910
void InputRemapClass::GetDeviceCaps(i32 port, i32 *buttons, i32 *axes,
                                    i32 *povs) {
  *buttons = devices[port].button_count;
  *axes = devices[port].axis_count;
  *povs = devices[port].pov_count;
}

// FUNCTION: LEGOBATMAN 0x0051c950
i32 InputRemapClass::FindMappingInList(KNOWNJOYPADMAPPINGS *records, i32 count,
                                       KNOWNJOYPADMAPPINGS *config) {
  for (i32 index = 0; index < count; ++index) {
    if (config->product_id == records[index].product_id &&
        config->key == records[index].key) {
      return index;
    }
  }
  return -1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051c9a0
i32 InputRemapClass::CRCThisVal(i32 previous, i32 value) {
  if (previous & 0x80000000) {
    return (previous * 2 + 1) ^ value ^ 0x12345678;
  }
  return (previous * 2) ^ value ^ 0x12345678;
}

// FUNCTION: LEGOBATMAN 0x0051c9d0
i32 InputRemapClass::CalcTempBufferCRC() {
  i32 hash = 0;
  for (i32 bank = 0; bank < 4; ++bank) {
    for (i32 action = 0; action < 32; ++action) {
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].value ^ 0x12345678;
      hash = ((hash & 0x80000000) ? hash * 2 + 1 : hash * 2) ^
             auxiliary_bindings[bank][action].kind ^ 0x12345678;
    }
  }
  return hash;
}

// FUNCTION: LEGOBATMAN 0x0051cab0
i32 InputRemapClass::FindGlobalMapping(KNOWNJOYPADMAPPINGS *config) {
  for (i32 index = 0; index < 64; ++index) {
    if (config->product_id == primary[index].product_id &&
        config->key == primary[index].key) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051caf0
void InputRemapClass::UpdateMappingInList(KNOWNJOYPADMAPPINGS *arr, i32 count,
                                          KNOWNJOYPADMAPPINGS *entry) {
  i32 i = 0;
  for (; i < count; i++) {
    if (entry->product_id == arr[i].product_id && entry->key == arr[i].key) {
      break;
    }
  }
  if (i == count) {
    i = count - 1;
  }
  if (i > 0) {
    NuMemCpy(&arr[1], arr, i * 0x9c);
  }
  NuMemCpy(arr, entry, 0x9c);
}

// FUNCTION: LEGOBATMAN 0x0051cb70
void InputRemapClass::UpdateGlobalMapping(KNOWNJOYPADMAPPINGS *config) {
  UpdateMappingInList((KNOWNJOYPADMAPPINGS *)this, 64, config);
}

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_product);
extern "C" int sprintf(char *buf, const char *fmt, ...);
extern "C" void *FUN_0073cb80(void *p, int v, u32 n);

extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix, int a,
                                    const char *mode);
extern "C" size_t FUN_0073dae0(void *, size_t, size_t, void *);
extern char g_unk00851479[];
extern u8 g_unk0094c048;

// FUNCTION: LEGOBATMAN 0x0051cb80
void InputRemapClass::UpdateLocalMapping(KNOWNJOYPADMAPPINGS *) {}

// FUNCTION: LEGOBATMAN 0x0051cb90
void InputRemapClass::LoadKnownMappings(void *dest, const char *path) {
  char name[0x400];
  int magic;
  int version = 0;
  if (g_unk0094c048 == 0) {
    NuStrCpy(name, path);
    NuStrCat(name, "Mappings.dat");
    FUN_0073cb80(dest, 0, 0x2700);
    FILE *f = (FILE *)PcOpenPlatformFile(name, g_unk00851479, 0, "rb");
    if (f != NULL) {
      int size;
      fseek(f, 0, 2);
      size = ftell(f);
      fseek(f, 0, 0);
      FUN_0073dae0(&magic, 4, 1, f);
      if (magic == 0x4d415056) {
        FUN_0073dae0(&version, 4, 1, f);
        size -= 8;
      } else {
        fseek(f, 0, 0);
      }
      if (version == 0x13) {
        FUN_0073dae0(dest, size, 1, f);
      }
      fclose(f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051ccb0
void InputRemapClass::LoadGlobalKnownMappings() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  FUN_0073cb80(this, 0, 0x2700);
  LoadKnownMappings(this, buf);
}

// FUNCTION: LEGOBATMAN 0x0051cd20
void InputRemapClass::LoadLocalKnownMappings(i32) {}

// FUNCTION: LEGOBATMAN 0x0051cd30
void InputRemapClass::SaveLocalKnownMappings() {}

// FUNCTION: LEGOBATMAN 0x0051cd40
void InputRemapClass::MakeControllerName(const char *src, char *dst) {
  char *out;
  char *in;
  NuMemCpy(dst, src, 0x3f);
  dst[0x3f] = 0;
  out = dst;
  for (in = dst; *in != 0; in++) {
    char c = *in;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_') {
      *out++ = c;
    }
  }
  *out = 0;
}

// FUNCTION: LEGOBATMAN 0x0051d7f0
void InputRemapClass::SetEnumeratorVariation(i32 v) { preferred_key = v; }

// FUNCTION: LEGOBATMAN 0x0051d9a0
i32 InputRemapClass::GametoKnownMapping(i32) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051d9b0
void InputRemapClass::GetUCComponentCounts(XINPUT_CAPABILITIES *caps,
                                           DEVICEPORT *record) {
  record->pov_count = 0;
  record->button_count = 0;
  record->axis_count = 5;
  if (record->product.Data1 == 0x028e045e ||
      record->product.Data1 == 0x0719045e) {
    record->button_count = 10;
    record->pov_count = 1;
    record->left_trigger = 0xffff;
    record->right_trigger = 0xffff;
  } else {
    record->left_trigger = caps->Vibration.wLeftMotorSpeed;
    record->right_trigger = caps->Vibration.wRightMotorSpeed;
    for (i32 bit = 0; bit < 32; ++bit) {
      if (caps->Gamepad.wButtons & (1 << bit)) {
        ++record->button_count;
      }
    }
    if ((caps->Gamepad.wButtons & 15) == 15) {
      record->button_count -= 4;
      record->pov_count = 1;
    }
  }
}

i32 FUN_0073c990(f32 v);

static inline void PadAbs2(f32 a, f32 b, f32 &abs_a, f32 &abs_b) {
  abs_b = NuFabs(b);
  abs_a = NuFabs(a);
}

// FUNCTION: LEGOBATMAN 0x0051da90
void InputRemapClass::UCStretchToCorners(i16 *x, i16 *y) {
  f32 vx = (f32)*x;
  f32 vy = (f32)*y;
  f32 ay;
  f32 ax;
  PadAbs2(vy, vx, ay, ax);
  f32 square = ay * ay + ax * ax;
  f32 magnitude = NuFsqrt(square);
  f32 ratio;
  if (ay > ax) {
    ratio = (f32)(32767.0 / ay);
  } else if (ax != 0.0f) {
    ratio = (f32)(32767.0 / ax);
  } else {
    ratio = 1.0f;
  }
  f32 scale = ratio * magnitude;
  ratio = (f32)(scale * 0.000030517578125);
  vx = ratio * vx;
  vy = ratio * vy;
  if (vx < -32767.0) {
    vx = -32767.0f;
  }
  if (vx > 32767.0) {
    vx = 32767.0f;
  }
  if (vy < -32767.0) {
    vy = -32767.0f;
  }
  if (vy > 32767.0) {
    vy = 32767.0f;
  }
  *x = (i16)(i32)vx;
  *y = (i16)(i32)vy;
}

struct Unk0051dc90Device {
  PC_INPUT_BINDING bindings[4];
  char pad10[0x17c - 0x10];
};

// FUNCTION: LEGOBATMAN 0x0051dc00
i32 InputRemapClass::ButtonConfigured(i32 button) {
  for (i32 index = 0; index < shutdown_state; ++index) {
    if (commands[index].active == 3 && commands[index].button == button) {
      return index;
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051dc40
i32 InputRemapClass::AnalogueConfigured(i32 axis, i32 active) {
  for (i32 index = 0; index < shutdown_state; ++index) {
    if (commands[index].active == active && commands[index].axis == axis) {
      return index;
    }
  }
  return -1;
}

// Clears the pad direction bits that the first four bindings map to joystick
// buttons 0x80-0x83.
// FUNCTION: LEGOBATMAN 0x0051dc90
u32 InputRemapClass::ClearPovifRemapedToAnalogue(i32 port, u32 buttons) {
  PC_INPUT_BINDING *binding = devices[port].bindings;
  for (i32 i = 0; i < 4; ++i) {
    i32 value = binding[i].value;
    if (binding[i].kind == 1) {
      if (value == 0x80) {
        buttons &= ~0x1000;
      }
      if (value == 0x82) {
        buttons &= ~0x4000;
      }
      if (value == 0x83) {
        buttons &= ~0x8000;
      }
      if (value == 0x81) {
        buttons &= ~0x2000;
      }
    }
  }
  return buttons;
}

// FUNCTION: LEGOBATMAN 0x0051ddb0
void InputRemapClass::CopyCTRLMap(i32 idx, i32 flag, i32 slot) {
  if (idx >= 0) {
    if (flag != 0) {
      auxiliary_ports[slot] = idx;
      NuMemCpy(auxiliary_bindings[slot], devices[idx].bindings,
               sizeof(auxiliary_bindings[slot]));
    } else {
      NuMemCpy(devices[idx].bindings, auxiliary_bindings[slot],
               sizeof(auxiliary_bindings[slot]));
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0051de20
void InputRemapClass::CopyResetScannedPorts() {
  for (i32 port = 0; port < 14; ++port) {
    staged_capture[port] = captures[port];
    captures[port].kind[2] = 0;
    captures[port].kind[0] = 0;
    captures[port].kind[1] = 0;
    if (mouse.port_activity[port]) {
      --mouse.port_activity[port];
      if (staged_capture[port].kind[2] || staged_capture[port].kind[0] ||
          staged_capture[port].kind[1]) {
        mouse.port_activity[port] = 5;
      }
    }
  }
  completed_mask = 0;
}

// GLOBAL: LEGOBATMAN 0x009cf6e8
static const char *PcKeyboardLayoutNames[256] = {0};
// GLOBAL: LEGOBATMAN 0x009cfd50
static char PcKeyboardLayoutText[512] = {0};

// FUNCTION: LEGOBATMAN 0x0051dea0
void InputRemapClass::GenerateAsciiKeyTable(i32 layout_id) {
  char *text = PcKeyboardLayoutText;
  char name[16];
  sprintf(name, "%08.8i32x", layout_id);
  HKL layout = LoadKeyboardLayoutA(name, 1);
  for (i32 key = 0; key < 255; ++key) {
    PcKeyboardLayoutNames[key] = "?";
    u32 character = MapVirtualKeyExA(key, 3, layout);
    if (character >= 0x20 && character <= 0x5a) {
      PcKeyboardLayoutNames[key] = text;
      text[0] = character;
      text[1] = 0;
      text += 2;
    }
  }
}

i32 g_unk009cff60;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051df30
void InputRemapClass::SetMenuMapping(i32 value) {
  if (value != keyboard_ui_override) {
    keyboard_ui_override = value;
    g_unk009cff60 = 6;
  } else {
    keyboard_ui_override = value;
  }
}

void (*g_unk009cff88)(i32 code, char *text);

// FUNCTION: LEGOBATMAN 0x0051df60
void InputRemapClass::ReadPlayerInput() {}

// FUNCTION: LEGOBATMAN 0x0051df70
void InputRemapClass::ResetMousePos() {
  mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0051dfd0
extern "C" i32 PcInput_SetValue_0051dfd0(i32 value) {
  (*(i32 *)&g_unk009cff88) = value;
  return value;
}

// FUNCTION: LEGOBATMAN 0x0051dfe0
i32 InputRemapClass::InputIsSet(i32 port, i32 action, i32 auxiliary, i32 bank) {
  if (auxiliary) {
    return auxiliary_bindings[bank][action].kind != 0;
  }
  return devices[port].bindings[action].kind != 0;
}

// FUNCTION: LEGOBATMAN 0x0051e020
void InputRemapClass::SetDontForceKeyStrings(i32 v) {
  mouse.custom_bindings_active = v;
}

// FUNCTION: LEGOBATMAN 0x0051e030
i32 InputRemapClass::GetNumGameOutputs() { return shutdown_state; }

// FUNCTION: LEGOBATMAN 0x0051e040
i32 InputRemapClass::GetGameStringTable() { return replay_frame; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e050
i32 InputRemapClass::GetAPIStringTable() { return replay_length; }

// FUNCTION: LEGOBATMAN 0x0051e060
// from saga-pc nu2api/PCInput.cpp
void InputRemapClass::SetGameInput(i32 index, i32 unknown_00, i32 field_01,
                                   i32 unknown_02, u16 unknown_04) {
  if ((u32)index > 31) {
    return;
  }
  for (i32 i = 0; i < 32; ++i) {
    if (unknown_00 == commands[i].active) {
      if (field_01 >= 0 && field_01 == commands[i].axis) {
        return;
      }
      if (unknown_02 >= 0 && unknown_02 == commands[i].button) {
        return;
      }
    }
  }
  commands[index].active = (i8)unknown_00;
  commands[index].axis = (i8)field_01;
  commands[index].button = (i8)unknown_02;
  commands[index].value = unknown_04;
}

// FUNCTION: LEGOBATMAN 0x0051e0f0
// from saga-pc nu2api/PCInput.cpp
i32 InputRemapClass::GetGameInputInfo(i32 action, i32 *active, i32 *axis,
                                      i32 *button, i32 *value) {
  if (action < 0 || action >= 32) {
    return 0;
  }
  if (active != NULL) {
    *active = commands[action].active;
  }
  if (axis != NULL) {
    *axis = commands[action].axis;
  }
  if (button != NULL) {
    *button = commands[action].button;
  }
  if (value != NULL) {
    *value = commands[action].value;
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x0051e160
// from saga-pc nu2api/PCInput.cpp
i32 InputRemapClass::FindGameInputIndex(i32 active, i32 code) {
  i32 button;
  i32 axis;
  i32 mode;
  for (i32 action = 0; action < 32; ++action) {
    GetGameInputInfo(action, &mode, &axis, &button, NULL);
    if (active == mode) {
      if (active == 3) {
        if (button == code) {
          return action;
        }
      } else if (active == 1) {
        if (axis == code) {
          return action;
        }
      } else if (active == 2) {
        if (axis == code) {
          return action;
        }
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051e240
extern "C" i32 PcInput_GetFirstKeyboardPort(void) { return 10; }

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e250
extern "C" void PcInputSetActionOrder(const i8 *order) {
  i8 *destination;
  i32 value;
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    destination = PcInputActionOrder;
    do {
      value = *order++;
      *destination++ = value;
    } while (value >= 0);
  }
}

struct IWbemClassObject {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall Get(const WCHAR *name, long flags, VARIANT *value,
                             long *type, long *flavor);
};
struct IEnumWbemClassObject {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall Next(long timeout, unsigned long count,
                              IWbemClassObject **objects,
                              unsigned long *returned);
};
struct IWbemServices {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall v3();
  virtual long __stdcall v4();
  virtual long __stdcall v5();
  virtual long __stdcall v6();
  virtual long __stdcall v7();
  virtual long __stdcall v8();
  virtual long __stdcall v9();
  virtual long __stdcall v10();
  virtual long __stdcall v11();
  virtual long __stdcall v12();
  virtual long __stdcall v13();
  virtual long __stdcall v14();
  virtual long __stdcall v15();
  virtual long __stdcall v16();
  virtual long __stdcall v17();
  virtual long __stdcall CreateInstanceEnum(BSTR cls, long flags, void *ctx,
                                            IEnumWbemClassObject **out);
};
struct IWbemLocator {
  virtual long __stdcall v0(const GUID &, void **);
  virtual unsigned long __stdcall v1();
  virtual unsigned long __stdcall Release();
  virtual long __stdcall ConnectServer(BSTR ns, BSTR user, BSTR pass,
                                       BSTR locale, long flags, BSTR authority,
                                       void *ctx, IWbemServices **out);
};
extern const GUID PcWbemClassId = {
    0x4590f811, 7482, 4560, {137, 31, 0, 170, 0, 75, 46, 36}};
extern const GUID PcWbemInterfaceId;

// FUNCTION: LEGOBATMAN 0x0051e280
// from saga-pc nu2api/PCInput.cpp
extern "C" BOOL IsXInputProduct(const GUID *product) {
  IWbemLocator *locator = NULL;
  IEnumWbemClassObject *enumerator = NULL;
  IWbemClassObject *devices[20] = {NULL};
  IWbemServices *services = NULL;
  BSTR namespace_name = NULL;
  BSTR device_id = NULL;
  BSTR class_name = NULL;
  DWORD returned = 0;
  bool is_xinput = false;
  UINT index = 0;
  VARIANT value;
  HRESULT hr;

  hr = CoInitialize(NULL);
  bool cleanup_com = SUCCEEDED(hr);

  hr = CoCreateInstance(PcWbemClassId, NULL, CLSCTX_INPROC_SERVER,
                        PcWbemInterfaceId, (LPVOID *)&locator);
  if (FAILED(hr) || locator == NULL) {
    goto cleanup;
  }

  namespace_name = SysAllocString(L"\\\\.\\root\\cimv2");
  if (namespace_name == NULL) {
    goto cleanup;
  }
  class_name = SysAllocString(L"Win32_PNPEntity");
  if (class_name == NULL) {
    goto cleanup;
  }
  device_id = SysAllocString(L"DeviceID");
  if (device_id == NULL) {
    goto cleanup;
  }

  hr = locator->ConnectServer(namespace_name, NULL, NULL, 0L, 0L, NULL, NULL,
                              &services);
  if (FAILED(hr) || services == NULL) {
    goto cleanup;
  }

  CoSetProxyBlanket((IUnknown *)services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE,
                    NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE,
                    NULL, EOAC_NONE);

  hr = services->CreateInstanceEnum(class_name, 0, NULL, &enumerator);
  if (FAILED(hr) || enumerator == NULL) {
    goto cleanup;
  }

  for (;;) {
    hr = enumerator->Next(10000, 20, devices, &returned);
    if (FAILED(hr)) {
      goto cleanup;
    }
    if (returned == 0) {
      break;
    }

    for (index = 0; index < returned; index++) {
      hr = devices[index]->Get(device_id, 0L, &value, NULL, NULL);
      if (SUCCEEDED(hr) && value.vt == VT_BSTR && value.bstrVal != NULL) {
        if (wcsstr(value.bstrVal, L"IG_")) {
          DWORD pid = 0;
          DWORD vid = 0;
          WCHAR *vid_text = wcsstr(value.bstrVal, L"VID_");
          if (vid_text && swscanf(vid_text, L"VID_%4X", &vid) != 1) {
            vid = 0;
          }
          WCHAR *pid_text = wcsstr(value.bstrVal, L"PID_");
          if (pid_text && swscanf(pid_text, L"PID_%4X", &pid) != 1) {
            pid = 0;
          }

          DWORD vid_pid = MAKELONG(vid, pid);
          if (vid_pid == product->Data1) {
            is_xinput = true;
            goto cleanup;
          }
        }
      }
      if (devices[index]) {
        devices[index]->Release();
        devices[index] = NULL;
      }
    }
  }

cleanup:
  if (namespace_name) {
    SysFreeString(namespace_name);
  }
  if (device_id) {
    SysFreeString(device_id);
  }
  if (class_name) {
    SysFreeString(class_name);
  }
  for (index = 0; index < sizeof(devices) / sizeof(devices[0]); index++) {
    if (devices[index]) {
      devices[index]->Release();
      devices[index] = NULL;
    }
  }
  if (enumerator) {
    enumerator->Release();
    enumerator = NULL;
  }
  if (locator) {
    locator->Release();
    locator = NULL;
  }
  if (services) {
    services->Release();
    services = NULL;
  }

  if (cleanup_com) {
    CoUninitialize();
  }

  return is_xinput;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e590
extern "C" void ConfigureJoystickRanges(IDirectInputDevice8A *device) {
  if (device == NULL) {
    return;
  }
  DIPROPRANGE range;
  range.diph.dwSize = sizeof(range);
  range.diph.dwHeaderSize = sizeof(range.diph);
  range.diph.dwHow = DIPH_BYOFFSET;
  range.lMin = -32768;
  range.lMax = 32767;
  range.diph.dwObj = DIJOFS_X;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = DIJOFS_Y;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = DIJOFS_Z;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 12;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 16;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 20;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 24;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 28;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 176;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 180;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 184;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 188;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 192;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 196;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 200;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 204;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 208;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 212;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 216;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 220;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 224;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 228;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 232;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 236;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 240;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 244;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 248;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = 252;
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, lFRy);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, lFRz);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, rglFSlider[0]);
  device->SetProperty(DIPROP_RANGE, &range.diph);
  range.diph.dwObj = FIELD_OFFSET(DIJOYSTATE2, rglFSlider[1]);
  device->SetProperty(DIPROP_RANGE, &range.diph);
}

// GLOBAL: LEGOBATMAN 0x009cfb50
static u8 g_nuKeyboardPages[0x200] = {0};
// GLOBAL: LEGOBATMAN 0x009cff51
static i8 g_nuKeyboardPageIndex = 0;

// FUNCTION: LEGOBATMAN 0x0051e8b0
CD3DInput::CD3DInput() {
  rescan_interval = 0.0f;
  rescan_timer = 0.0f;
  mouse_enabled = true;
  rescan_count = 0;
  device_count = 0;
  mouse_cooperative = 1;
  poll_status = 0;
  keyboard = NULL;
  g_nuKeyboardPageIndex = 0;
  memset(g_nuKeyboardPages, 0, 0x100);
  memset(g_nuKeyboardPages + 0x100, 0, 0x100);
}

// FUNCTION: LEGOBATMAN 0x0051e910
CD3DInput::~CD3DInput() {
  rescan_interval = 0.0f;
  rescan_count = 0;
  rescan_timer = 0.0f;
  device_count = 0;
}

// GLOBAL: LEGOBATMAN 0x009d02a9
signed char g_pcInputUnk009d02a9;

// from saga-pc nu2api/PCInput.cpp; mouse.position[0] at 0x62fc+0x30 (PCInput.h)

extern HWND g_hwnd_0ad31c4;

// FUNCTION: LEGOBATMAN 0x0051e920
i32 CD3DInput::GetMouseCaps(i32 *axes, i32 *buttons) {
  if (mouse_axes != 0 && mouse_buttons != 0) {
    *axes = mouse_axes;
    *buttons = mouse_buttons;
    return 1;
  }
  *axes = 0;
  *buttons = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051e960
i32 CD3DInput::SetMouseExclusive(i32 value) {
  i32 previous = mouse_cooperative;
  if (previous == value) {
    return value;
  }
  mouse_cooperative = value;
  if (mouse != 0) {
    mouse->Unacquire();
    if (value) {
      mouse->SetCooperativeLevel(g_hwnd_0ad31c4,
                                 DISCL_EXCLUSIVE | DISCL_FOREGROUND);
    } else {
      mouse->SetCooperativeLevel(g_hwnd_0ad31c4,
                                 DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
    }
    mouse->Acquire();
  }
  return previous;
}

// GLOBAL: LEGOBATMAN 0x009cff58
u8 nu_keyboard_device_flags;
i8 PcMouseSampleIndex;
extern DIMOUSESTATE2 PcMouseSamples[2];

// FUNCTION: LEGOBATMAN 0x0051e9c0
void CD3DInput::SetMouseEnabled(bool enabled) { mouse_enabled = enabled; }

// FUNCTION: LEGOBATMAN 0x0051e9d0
DIMOUSESTATE2 *CD3DInput::ReadMouse() {
  if ((nu_keyboard_device_flags & 1) || mouse == 0 || !mouse_enabled) {
    return 0;
  }
  if (mouse->Poll() < 0) {
    mouse->Acquire();
    i32 old = mouse_cooperative;
    mouse_cooperative = old == 0;
    SetMouseExclusive(old);
    return 0;
  }
  PcMouseSampleIndex ^= 1;
  mouse->GetDeviceState(20, &PcMouseSamples[PcMouseSampleIndex]);
  return &PcMouseSamples[PcMouseSampleIndex];
}

// FUNCTION: LEGOBATMAN 0x0051ea60
void Unk_0051ea60(void) {}

// GLOBAL: LEGOBATMAN 0x0094aab8
i32 g_unk0094aab8 = 20;

// FUNCTION: LEGOBATMAN 0x0051ea70
i32 Unk_0051ea70(void) { return g_unk0094aab8; }

// FUNCTION: LEGOBATMAN 0x0051ea80
i32 Unk_0051ea80(void) { return g_unk0094aab8; }

// FUNCTION: LEGOBATMAN 0x0051ea90
void Unk_0051ea90(void) {}

// FUNCTION: LEGOBATMAN 0x0051eaa0
extern "C" void NuMouseRead(void) {}

// GLOBAL: LEGOBATMAN 0x009cfb20
static u32 mbuttons = 0;
// GLOBAL: LEGOBATMAN 0x009cfb4c
static u32 PcMousePressedMask = 0;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eab0
u32 NuMouseReadButtons(void) { return mbuttons; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eac0
extern "C" u32 PcMouseGetPressedMask(void) { return PcMousePressedMask; }

// FUNCTION: LEGOBATMAN 0x0051ead0
u32 FUN_0051ead0(i32 button) {
  if (button >= 0 && button < 4u) {
    return mbuttons & (1 << button);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051eaf0
u32 FUN_0051eaf0(i32 button) {
  if (button >= 0 && button < 4u) {
    return PcMousePressedMask & (1 << button);
  }
  return 0;
}

// SYNTHETIC: LEGOBATMAN 0x0051eb10 InputRemapClass::`scalar deleting destructor'

// FUNCTION: LEGOBATMAN 0x0051eb40
void CD3DInput::ReInitialize() {}

// FUNCTION: LEGOBATMAN 0x0051eb50
void CD3DInput::ResetDetectionTimer(f32 interval, i32 count) {
  rescan_interval = interval;
  rescan_count = count;
  rescan_timer = interval;
}

static u8 g_unk009cff58;
// GLOBAL: LEGOBATMAN 0x009cff5c
i32 nu_keyboard_key_index;
extern i32 g_unk009cff60;
// GLOBAL: LEGOBATMAN 0x009cff90
i32 g_unk009cff90;
i32 nu_keyboard_no_key_state;

// FUNCTION: LEGOBATMAN 0x0051eb70
i32 CD3DInput::MouseExist() { return mouse != NULL; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051eb80
i32 CD3DInput::KeyboardExist() { return keyboard != NULL; }

// FUNCTION: LEGOBATMAN 0x0051eb90
u8 *CD3DInput::ReadKey() {
  i8 page_index;
  i32 i;
  i32 next_key_index;
  i32 pressed;

  poll_status = 0;
  if ((g_unk009cff58 & 2) == 0 && keyboard != 0) {
    poll_status = 1;
    if (keyboard->Poll() < 0) {
      if (keyboard->Acquire() < 0) {
        memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
               nu_keyboard_owner.key_count);
        return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
      }
      keyboard->Poll();
    }

    g_nuKeyboardPageIndex ^= 1;
    if (keyboard->GetDeviceState(
            0x100, g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100) != 0) {
      memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
             nu_keyboard_owner.key_count);
      return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
    }
    page_index = g_nuKeyboardPageIndex;
    g_unk009cff90 = nu_keyboard_key_index;
    next_key_index = 0;
    pressed = 0;
    for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
      if (g_nuKeyboardPages[page_index * 0x100 + i] != 0 &&
          nu_keyboard_key_index != i) {
        next_key_index = i;
        break;
      }
    }

    if (g_unk009cff60 != 0) {
      --g_unk009cff60;
      if (next_key_index != 0) {
        g_unk009cff60 = 6;
      }
      memset(g_nuKeyboardPages + page_index * 0x100, 0,
             nu_keyboard_owner.key_count);
    } else if (next_key_index != 0) {
      nu_keyboard_key_index = next_key_index;
      pressed = 1;
    }
    if (!pressed && nu_keyboard_key_index != 0 &&
        g_nuKeyboardPages[page_index * 0x100 + nu_keyboard_key_index] == 0) {
      nu_keyboard_key_index = 0;
    }
    if (nu_keyboard_key_index == 0) {
      nu_keyboard_no_key_state = 0;
    }
    return g_nuKeyboardPages + page_index * 0x100;
  }

  memset(g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100, 0,
         nu_keyboard_owner.key_count);
  return g_nuKeyboardPages + g_nuKeyboardPageIndex * 0x100;
}

// FUNCTION: LEGOBATMAN 0x0051ed00
extern "C" f32 PcMouseGetAccumulatedX(void) {
  return g_inputRemap->mouse.accumulated[0];
}

// FUNCTION: LEGOBATMAN 0x0051ed10
extern "C" f32 PcMouseGetAccumulatedY(void) {
  return g_inputRemap->mouse.accumulated[1];
}

// FUNCTION: LEGOBATMAN 0x0051ed20
extern "C" f32 PcMouseGetAccumulatedZ(void) {
  return g_inputRemap->mouse.accumulated[2];
}

// FUNCTION: LEGOBATMAN 0x0051ed30
extern "C" f32 NuMouseSmoothAxis(i32 axis) {
  InputRemapClass *m = g_inputRemap;
  f32 value = m->mouse.delta[axis] - m->mouse.smoothed[axis];
  value = value * 0.125 + m->mouse.smoothed[axis];
  m->mouse.smoothed[axis] = value;
  value = value * 4.0;
  if (NuFabs(value) < 0.01f) {
    value = 0.0f;
  }
  return value;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edb0
extern "C" f32 NuMouseReadXRel(void) { return NuMouseSmoothAxis(0); }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edc0
extern "C" f32 NuMouseReadYRel(void) { return NuMouseSmoothAxis(1); }

// FUNCTION: LEGOBATMAN 0x0051edd0
extern "C" f32 NuMouseReadZRel(void) {
  return (f32)(g_inputRemap->mouse.delta[2] * -4.0);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051edf0
extern "C" f32 NuMouseReadXVel(void) {
  return (f32)(g_inputRemap->mouse.delta[0] * -4.0);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ee10
extern "C" f32 NuMouseReadYVel(void) {
  return (f32)(g_inputRemap->mouse.delta[1] * -4.0);
}

// FUNCTION: LEGOBATMAN 0x0051ee30
extern "C" f32 NuMouseReadZVel(void) {
  return (f32)(g_inputRemap->mouse.delta[2] * -4.0);
}

// FUNCTION: LEGOBATMAN 0x0051ee50
extern "C" f32 PcInputMouseX(void) { return g_inputRemap->mouse.position[0]; }

// FUNCTION: LEGOBATMAN 0x0051ee60
extern "C" f32 PcInputMouseY(void) { return g_inputRemap->mouse.position[1]; }

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ee70
extern "C" void PcInputSetThresholds(f32 threshold, i32 motion, f32 ramp) {
  g_inputRemap->SetTolerences(threshold, motion, ramp);
}

// FUNCTION: LEGOBATMAN 0x0051eea0
extern "C" i32 PcInputBindingKind(i32 device, i32 binding, i32 auxiliary,
                                  i32 auxiliary_port) {
  if (auxiliary != 0) {
    return g_inputRemap->auxiliary_bindings[auxiliary_port][binding].kind;
  }
  return g_inputRemap->devices[device].bindings[binding].kind;
}

// FUNCTION: LEGOBATMAN 0x0051eee0
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputClearBindings(i32 device, i32 auxiliary,
                                     i32 auxiliary_port) {
  PC_INPUT_BINDING *bindings;
  if (auxiliary != 0) {
    bindings = g_inputRemap->auxiliary_bindings[auxiliary_port];
  } else {
    if (device < 0) {
      return;
    }
    bindings = g_inputRemap->devices[device].bindings;
  }
  for (i32 i = 0; i < 32; ++i) {
    bindings[i].kind = 0;
    bindings[i].value = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x0051ef40
i32 Unk_0051ef40(i32 port, i32 kind, i32 value) {
  return g_inputRemap->PadInputUsed(port, kind, value);
}

// FUNCTION: LEGOBATMAN 0x0051ef60
extern "C" i32 PcInputDevicePresent(i32 device) {
  if (device >= 0) {
    return g_inputRemap->devices[device].kind != 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051ef90
void PcInputCopyCapture(i32 idx, i32 flag, i32 slot) {
  g_inputRemap->CopyCTRLMap(idx, flag, slot);
}

// FUNCTION: LEGOBATMAN 0x0051efb0
extern "C" void PcInputResetMouseMotion(void) {
  InputRemapClass *runtime = g_inputRemap;
  runtime->mouse.accumulated[2] = 0.0f;
  runtime->mouse.accumulated[1] = 0.0f;
  runtime->mouse.accumulated[0] = 0.0f;
}

// FUNCTION: LEGOBATMAN 0x0051efd0
extern "C" i32 FUN_0051efd0(i32 player) {
  i32 port = NuPadGetPort(player);
  if (port == 10 || port == 12) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051eff0
extern "C" i32 FUN_0051eff0(i32 player) {
  i32 port = NuPadGetPort(player);
  if (port == 10 || port == 12) {
    return 1;
  }
  return 0;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f010
extern "C" i32 PcInputPlayerOnKeyboardPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 10 && port <= 13;
}

// GLOBAL: LEGOBATMAN 0x0094aac0
extern KNOWNJOYPADMAPPINGS PcStaticInputConfigs[24];

// FUNCTION: LEGOBATMAN 0x0051d5f0
KNOWNJOYPADMAPPINGS *
InputRemapClass::FindKnownCTRLMappingsVariation(u8 mask, i32 port, i32 key) {
  if (port < 0) {
    return NULL;
  }
  if (mask & 4) {
    for (i32 i = 0; i < 64; ++i) {
      if (secondary[i].product_id == devices[port].product.Data1 &&
          (key < 0 || secondary[i].key == key)) {
        return &secondary[i];
      }
    }
  }
  if (mask & 2) {
    for (i32 i = 0; i < 64; ++i) {
      if (primary[i].product_id == devices[port].product.Data1 &&
          (key < 0 || primary[i].key == key)) {
        return &primary[i];
      }
    }
  }
  if (mask & 1) {
    for (u32 i = 0;
         i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
         ++i) {
      if (PcStaticInputConfigs[i].product_id == devices[port].product.Data1 &&
          (key < 0 || PcStaticInputConfigs[i].key == key)) {
        return &PcStaticInputConfigs[i];
      }
    }
  }
  return NULL;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051d710
KNOWNJOYPADMAPPINGS *InputRemapClass::FindNamedCTRLMappings(u8 mask,
                                                            const char *name) {
  if (mask & 4) {
    for (i32 i = 0; i < 64; ++i) {
      if (NuStrICmp(secondary[i].name, name) == 0) {
        return &secondary[i];
      }
    }
  }
  if (mask & 2) {
    for (i32 i = 0; i < 64; ++i) {
      if (NuStrICmp(primary[i].name, name) == 0) {
        return &primary[i];
      }
    }
  }
  if (mask & 1) {
    for (u32 i = 0;
         i < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
         ++i) {
      if (NuStrICmp(PcStaticInputConfigs[i].name, name) == 0) {
        return &PcStaticInputConfigs[i];
      }
    }
  }
  return NULL;
}

// GLOBAL: LEGOBATMAN 0x009cff54
void (*g_unk009cff54)(void *);

// FUNCTION: LEGOBATMAN 0x0051f030
void PcInputSetRuntimeCallback(void (*callback)(void *)) {
  g_unk009cff54 = callback;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f040
extern "C" void PcInputAuxiliaryMasks(u32 *buttons, u32 *axes, i32 bank) {
  InputRemapClass *runtime = g_inputRemap;
  u32 button_mask = 0;
  u32 axis_mask = 0;
  for (i32 action = 0; action < 32; ++action) {
    i32 active;
    i32 axis;
    i32 button;
    if (((InputRemapClass *)runtime)
            ->GetGameInputInfo(action, &active, &axis, &button, NULL) &&
        active != 0 && runtime->auxiliary_bindings[bank][action].kind != 0) {
      if (button >= 0) {
        button_mask |= 1 << button;
      }
      if (axis >= 0) {
        axis_mask |= 1 << axis;
      }
    }
  }
  *buttons = button_mask;
  *axes = axis_mask;
}

// FUNCTION: LEGOBATMAN 0x0051f0d0
extern "C" u32 PcInputAuxiliaryActionMask(i32 bank) {
  InputRemapClass *runtime = g_inputRemap;
  u32 mask = 0;
  for (i32 action = 0; action < 32; ++action) {
    i32 active;
    if (((InputRemapClass *)runtime)
            ->GetGameInputInfo(action, &active, 0, 0, 0) &&
        active != 0 && runtime->auxiliary_bindings[bank][action].kind != 0) {
      mask |= 1 << action;
    }
  }
  return mask;
}

// FUNCTION: LEGOBATMAN 0x0051f120
extern "C" i32 PcInputFindActionForMasks(u32 buttons, u32 axes) {
  i32 action;
  i32 active;
  i32 axis;
  i32 button;
  i32 value;
  if (buttons == 0 && axes == 0) {
    return -2;
  }
  if (buttons != 0 && axes != 0) {
    return -3;
  }
  if (buttons != 0) {
    for (action = 0; action < 32; ++action) {
      if (g_inputRemap->GetGameInputInfo(action, &active, &axis, &button,
                                         &value) &&
          button >= 0 && (buttons & (1 << button))) {
        if (buttons & ~(1 << button)) {
          return -4;
        }
        return action;
      }
    }
  } else {
    for (action = 0; action < 32; ++action) {
      i32 a = -1;
      if ((u32)action <= 0x1f) {
        a = g_inputRemap->commands[action].axis;
      }
      if (a >= 0 && (axes & (1 << a))) {
        if (axes & ~(1 << a)) {
          return -5;
        }
        return action;
      }
    }
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x0051f220
i32 GamePadReadBackend(nupad_s *pad, i32 ignored) { return NuPadRead(pad); }

// FUNCTION: LEGOBATMAN 0x0051f230
void Unk_0051f230(void) {}

// FUNCTION: LEGOBATMAN 0x0051f240
i32 Unk_0051f240(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051f250
i32 Unk_0051f250(void) { return 0; }

// FUNCTION: LEGOBATMAN 0x0051f2e0
extern "C" void NuPadInitPS(NuPad *) {}

// FUNCTION: LEGOBATMAN 0x0051f2f0
extern "C" i32 PcInputKeyboardDeadzone(void) {
  return g_inputRemap->devices[10].alternate_deadzone;
}

// FUNCTION: LEGOBATMAN 0x0051f3a0
extern "C" void SetPadDescriptor(i32 product_id, const u16 *descriptor) {
  if (descriptor == 0) {
    return;
  }
  KNOWNJOYPADMAPPINGS *config = 0;
  /* Scans 24 table slots although the static table holds 15 configs. */
  for (u32 index = 0;
       index < sizeof(PcStaticInputConfigs) / sizeof(PcStaticInputConfigs[0]);
       ++index) {
    if (PcStaticInputConfigs[index].product_id == (u32)product_id) {
      config = &PcStaticInputConfigs[index];
      break;
    }
  }
  if (config == 0) {
    return;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axes[index][0] = 10;
    config->axes[index][1] = (u8)descriptor[0];
    config->axes[index][2] = (u8)descriptor[1];
    descriptor += 2;
  }
  for (i32 index = 0; index < 4; ++index) {
    config->axis_bindings[index][0] = 0;
    config->axis_bindings[index][1] = 0;
    config->axis_bindings[index][2] = 0;
  }
  for (i32 index = 0; index < 16; ++index) {
    if ((i16)*descriptor != -1) {
      config->buttons[index][0] = 7;
      config->buttons[index][1] = (u8)*descriptor;
    } else {
      config->buttons[index][0] = 0;
      config->buttons[index][1] = 0;
    }
    ++descriptor;
  }
  while ((i16)*descriptor != -1) {
    config->buttons[(i16)descriptor[0]][0] = (u8)descriptor[1];
    config->buttons[(i16)descriptor[0]][1] = (u8)descriptor[2];
    descriptor += 3;
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f490
extern "C" void InitPadDescriptors(const u16 *first, const u16 *second,
                                   const u16 *third, const u16 *fourth,
                                   const i8 *order) {
  SetPadDescriptor(3, first);
  SetPadDescriptor(1, second);
  SetPadDescriptor(4, third);
  SetPadDescriptor(2, fourth);
  PcInputActionOrder[0] = -1;
  if (order != NULL) {
    i32 index = 0;
    i32 value;
    do {
      value = *order++;
      PcInputActionOrder[index++] = value;
    } while (value >= 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f4f0
extern "C" char *PcInputDeviceName(i32 port) {
  return g_inputRemap->devices[port].name;
}

// FUNCTION: LEGOBATMAN 0x0051f510
extern "C" void PcInputSuppressKeyOne(u8 key) {
  g_inputRemap->FUN_0051c7d0(key);
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f260
extern "C" DIMOUSESTATE2 *PcMouseCurrentSample(void) {
  return &PcMouseSamples[PcMouseSampleIndex];
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f280
extern "C" DIMOUSESTATE2 *PcMousePreviousSample(void) {
  return &PcMouseSamples[PcMouseSampleIndex ^ 1];
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2a0
extern "C" i32 NuPad_Interface_GetMaxDevices(void) { return 14; }

// TCS layout, from saga-pc gameapi/edtools/edui.h

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2b0
extern "C" void NuPadOpenPS(nupad_s *pad) { pad->flags |= 4; }

// FUNCTION: LEGOBATMAN 0x0051f2c0
void Unk_0051f2c0(void) {}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f2d0
extern "C" void NuPadClosePS(nupad_s *pad) { pad->flags &= ~4; }

// FUNCTION: LEGOBATMAN 0x0051f530
void PcInput_SetCtrlStringPlayer(signed char v) { g_pcInputUnk009d02a9 = v; }

// FUNCTION: LEGOBATMAN 0x0051f540
int PcInput_GetCtrlStringPlayer() { return g_pcInputUnk009d02a9; }

// FUNCTION: LEGOBATMAN 0x0051f550
extern "C" f32 PcInputRampCurve(f32 period, f32 time) {
  time /= period;
  return 1.0f - 1.0f / NuPowCached(2.0f, time);
}

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_unk_0051e910(f32 *v, f32 a, i32 i) {
  v[2] = NuFabs(a);
  v[0] = NuSinApprox(i);
  v[1] = NuCosApprox(i);
  NuVec4Set(v, a, a, a, a);
}

#include <stddef.h>

volatile u8 PcKeyQueueModifiers[256];

volatile u8 PcKeyQueueScanCodes[256];

volatile u8 PcKeyQueueHead;

volatile u8 PcKeyQueueTail;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f590
extern "C" void PcInputSeekInt(i32 *value, i32 target, f32 rate) {
  i32 current = *value;
  f32 step = (target - current) * rate;
  step += current;
  *value = step;
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f5d0
extern "C" void PcInputSeekFloat(f32 *value, f32 target, f32 rate) {
  target -= *value;
  target *= rate;
  *value += target;
}
// GLOBAL: LEGOBATMAN 0x009d02ac
static f32 PcMouseInterpolation;
f32 NuTimeGetFrameTime(void);

// FUNCTION: LEGOBATMAN 0x0051f600
void PcMouseUpdateInterpolation(void) {
  f32 elapsed = NuTimeGetFrameTime();
  PcMouseInterpolation = 1.0f - 1.0f / NuPowCached(2.0f, (f32)(elapsed * 4.0));
}

// FUNCTION: LEGOBATMAN 0x0051f8b0
extern "C" void PcInputSetMouseField(i32 value) {
  g_inputRemap->SetDontForceKeyStrings(value);
}

// FUNCTION: LEGOBATMAN 0x0051f8d0
extern "C" void PcInputSetCapturedPort(i32 port) {
  g_inputRemap->FUN_0051c800(port);
}

// from saga-pc nu2api/PCInput.cpp; captured_port at runtime offset 0x6608
// (PCInput.h)
// FUNCTION: LEGOBATMAN 0x0051f8f0
extern "C" i32 PcInputCapturedPort(void) {
  return g_inputRemap->FUN_0051c810();
}

// FUNCTION: LEGOBATMAN 0x0051f980
extern "C" i32 PcInput_PortIsKeyboard(i32 port) {
  return port >= 10 && port <= 13;
}

// FUNCTION: LEGOBATMAN 0x0051f9a0
extern "C" i32 PcInputIsMouseDevice(i32 port) {
  return port == 10 || port == 12;
}

// FUNCTION: LEGOBATMAN 0x0051f9c0
extern "C" i32 PcInputIsJoystickDevice(i32 port) { return (u32)port <= 9; }

// FUNCTION: LEGOBATMAN 0x0051f9d0
extern "C" i32 PcInput_PortIsUC(i32 port) { return (u32)port <= 3; }

// FUNCTION: LEGOBATMAN 0x0051f9e0
i32 PcInput_HashAuxiliaryBindings() {
  return g_inputRemap->CalcTempBufferCRC();
}

// FUNCTION: LEGOBATMAN 0x0051fa20
extern "C" void PcInputInstallConfig(void *config, i32 port, i32 key,
                                     i32 auxiliary, i32 bank) {
  g_inputRemap->InitCTRLMappingsVariationWithMapping(
      (KNOWNJOYPADMAPPINGS *)config, port, key, auxiliary, bank);
}

// FUNCTION: LEGOBATMAN 0x0051fa50
extern "C" void PcInputStageAuxiliaryConfig(i32 port, i32 bank, i32 key) {
  g_inputRemap->Stage(port, bank, key);
}

// FUNCTION: LEGOBATMAN 0x0051fac0
extern "C" i32 PcInputBindingPresent(i32 port, i32 action, i32 auxiliary,
                                     i32 bank) {
  if (auxiliary) {
    if (g_inputRemap->auxiliary_bindings[bank][action].kind)
      return 1;
    return 0;
  }
  if (g_inputRemap->devices[port].bindings[action].kind)
    return 1;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051fb00
extern "C" KNOWNJOYPADMAPPINGS *PcInput_FindConfig(u8 mask, i32 port, i32 key) {
  return g_inputRemap->FindKnownCTRLMappingsVariation(mask, port, key);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb20
extern "C" i32 NuKeyGet(u32 *modifiers) {
  i32 scan_code;
  if (PcKeyQueueTail != PcKeyQueueHead) {
    scan_code = PcKeyQueueScanCodes[PcKeyQueueHead];
    if (modifiers != NULL) {
      *modifiers = PcKeyQueueModifiers[PcKeyQueueHead];
    }
    PcKeyQueueHead = PcKeyQueueHead + 1;
    return scan_code;
  }
  return -1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb80
extern "C" void NuKeyFlush(void) { PcKeyQueueHead = PcKeyQueueTail; }

// GLOBAL: LEGOBATMAN 0x009cfb50
extern u8 g_nuKeyboardPages[0x200];
// GLOBAL: LEGOBATMAN 0x009cff51
extern i8 g_nuKeyboardPageIndex;

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fb90
extern "C" i32 QueueKeyPress(i32 scan_code, i32 modifiers) {
  if ((u8)(PcKeyQueueTail + 1) != PcKeyQueueHead) {
    PcKeyQueueScanCodes[PcKeyQueueTail] = (u8)scan_code;
    PcKeyQueueModifiers[PcKeyQueueTail] = (u8)modifiers;
    PcKeyQueueTail = PcKeyQueueTail + 1;
    return 1;
  }
  return 0;
}

f32 FmvOverlayTimer;
f32 NuTimeGetFrameTime(void);

// The window procedure writes these key states; retail reads each one into a
// register, as a volatile array does.
volatile u8 PcPressedScanCodes[256];

// FUNCTION: LEGOBATMAN 0x0051fbf0
extern "C" void PcKeyDown(i32 scan_code) {
  PcPressedScanCodes[scan_code] = 1;
  i32 modifiers = 0;
  if (PcPressedScanCodes[42] || PcPressedScanCodes[54]) {
    modifiers = 1;
  }
  if (PcPressedScanCodes[29] || PcPressedScanCodes[157]) {
    modifiers |= 2;
  }
  if (PcPressedScanCodes[184]) {
    modifiers |= 4;
  }
  switch (scan_code) {
  case 0x1d:
  case 0x2a:
  case 0x36:
  case 0x38:
  case 0x9d:
  case 0xb8:
    return;
  }
  QueueKeyPress(scan_code, modifiers);
}

// FUNCTION: LEGOBATMAN 0x0051fd10
extern "C" void NudxInput_SetMenuInput(i32) {}

// FUNCTION: LEGOBATMAN 0x0051fd20
extern "C" void NudxInput_Clearflags(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd30
void Unk_0051fd30(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd40
void Unk_0051fd40(void) {}

// FUNCTION: LEGOBATMAN 0x0051fd50
// from saga-pc nu2api/PCInput.cpp
extern "C" i32 PcKeyboardKeyAutoRepeat(i32 key) {
  if (nu_keyboard_key_index == 0 || key != nu_keyboard_key_index) {
    return 0;
  }
  if (nu_keyboard_no_key_state == 0) {
    FmvOverlayTimer = 0.5f;
    nu_keyboard_no_key_state = 1;
    return 1;
  }
  FmvOverlayTimer = FmvOverlayTimer - NuTimeGetFrameTime();
  if (FmvOverlayTimer <= 0.0f) {
    FmvOverlayTimer += 0.125;
    if (FmvOverlayTimer <= 0.0f) {
      FmvOverlayTimer = 0.0f;
    }
    return 1;
  }
  return 0;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe00
extern "C" i32 NuKeyboard(i32 key) {
  return (i8)g_nuKeyboardPages[g_nuKeyboardPageIndex * 0x100 + key];
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe20
i32 NuKeyboard_db(i32 key) {
  i32 page = g_nuKeyboardPageIndex;
  u8 current = g_nuKeyboardPages[(page << 8) + key];
  if (current != 0 &&
      (current ^ g_nuKeyboardPages[((page ^ 1) << 8) + key]) != 0) {
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051fe60
i32 NuKeyboardGetPreviousKeyIndex(void) { return g_unk009cff90; }

// FUNCTION: LEGOBATMAN 0x0051fe70
i32 NuKeyboardGetKeyIndex(void) { return nu_keyboard_key_index; }

// GLOBAL: LEGOBATMAN 0x009d02b0
static i32 PcKeyboardPressedKey = 0;
// GLOBAL: LEGOBATMAN 0x009d02b4
static i32 PcKeyboardPreviousKey = 0;
// GLOBAL: LEGOBATMAN 0x009d02b8
static i32 PcKeyboardHeldKey = 0;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051fe80
void PcKeyboardReadKey(i32 *key, i32 *pressed, i32 *shift, i32 *repeat) {
  i8 page = g_nuKeyboardPageIndex;
  i32 i;
  PcKeyboardPreviousKey = PcKeyboardHeldKey;
  if (g_nuKeyboardPages[page * 0x100 + PcKeyboardHeldKey] == 0) {
    PcKeyboardHeldKey = 0;
  }
  for (i = 0; i < nu_keyboard_owner.key_count; ++i) {
    if (i != 0x2a && i != 0x36 && g_nuKeyboardPages[page * 0x100 + i] != 0 &&
        i != PcKeyboardPreviousKey) {
      PcKeyboardHeldKey = i;
      break;
    }
  }
  PcKeyboardPressedKey =
      PcKeyboardPreviousKey != PcKeyboardHeldKey ? PcKeyboardHeldKey : 0;
  if (shift != NULL) {
    *shift = g_nuKeyboardPages[page * 0x100 + 0x2a] != 0 ||
             g_nuKeyboardPages[page * 0x100 + 0x36] != 0;
  }
  if (key != NULL) {
    *key = PcKeyboardHeldKey;
  }
  if (pressed != NULL) {
    *pressed = PcKeyboardPressedKey;
  }
  *repeat = PcKeyboardKeyAutoRepeat(PcKeyboardHeldKey) ? PcKeyboardHeldKey : 0;
}

// GLOBAL: LEGOBATMAN 0x009d01a8
extern volatile u8 PcPressedScanCodes[256];
//  from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ff50
extern "C" void PcKeyUp(i32 scan_code) { PcPressedScanCodes[scan_code] = 0; }

extern char **g_unk0094aa98;
// FUNCTION: LEGOBATMAN 0x0051ff60
extern "C" i32 PcInput_GetValue_0051ff60() { return ((i32)g_unk0094aa98); }

extern i32 (*PcInputCommandFilter)(i32, i32);

// FUNCTION: LEGOBATMAN 0x0051ff70
void PcInput_SetValue_0051ff70(i32 v) { (*(i32 *)&PcInputCommandFilter) = v; }

// FUNCTION: LEGOBATMAN 0x0051ff80
extern "C" i32 PcInput_GetValue_0051ff80() {
  return (*(i32 *)&PcInputCommandFilter);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051ff90
i32 InputRemapClass::KeyboardPortFor(i32 port, i32 index) {
  if (port >= 10 && port <= 13) {
    if (index != captured_port) {
      ++port;
    }
    if (index >= 0) {
      port += index * 2;
    }
  }
  return port;
}

extern "C" int sprintf(char *, const char *, ...);
extern "C" void *PcOpenPlatformFile(const char *name, const char *prefix,
                                    i32 use_user_folder, const char *mode);

// FUNCTION: LEGOBATMAN 0x0051ffc0
void InputRemapClass::DebugSaveMappingAsText(char *dir,
                                             KNOWNJOYPADMAPPINGS *m) {
  char name[0x40];
  char path[0x400];
  char text[0x800];
  if (m->name[0] != 0) {
    FILE *f;
    MakeControllerName(m->name, name);
    sprintf(path, "%s%s_v%d.txt", dir, name, m->key);
    f = (FILE *)PcOpenPlatformFile(path, "", 0, "w");
    if (f != 0) {
      DebugGenMappingText(text, m);
      i32 len = NuStrLen(text);
      fwrite(text, len, 1, f);
      fclose(f);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00520090
void InputRemapClass::ReGenMapping(i32 port, KNOWNJOYPADMAPPINGS *config) {
  ReGenMappingStorage(port, config, 0, 0, 0);
}

// FUNCTION: LEGOBATMAN 0x005200b0
KNOWNJOYPADMAPPINGS *InputRemapClass::FindKnownCTRLMappings(u8 mask, i32 port) {
  return FindKnownCTRLMappingsVariation(mask, port, 0);
}

// FUNCTION: LEGOBATMAN 0x005200d0
void InputRemapClass::InitCTRLMappingsVariation(u8 mask, i32 port, i32 key,
                                                i32 auxiliary,
                                                i32 auxiliary_port,
                                                i32 fallback) {
  KNOWNJOYPADMAPPINGS *config = FindKnownCTRLMappingsVariation(mask, port, key);
  if (config == 0) {
    if (!fallback) {
      return;
    }
    config = FindKnownCTRLMappingsVariation(mask, port, -1);
    if (config == 0) {
      return;
    }
  }
  InitCTRLMappingsVariationWithMapping(config, port, config->key, auxiliary,
                                       auxiliary_port);
}

// FUNCTION: LEGOBATMAN 0x00520120
i32 InputRemapClass::InputCanBeSet(i32 bank, i32 bank_count, i32 kind,
                                   i32 value) {
  i32 port;
  const char *key;
  i32 blocked;
  const i8 *order;
  PC_INPUT_BINDING *bindings;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (!PcInput_PortIsKeyboard(port)) {
    return 1;
  }
  if (kind == 7) {
    key = blocked_keys;
    while ((blocked = *key++) != 0) {
      if (value == blocked) {
        return 0;
      }
    }
  }
  for (other = 0; other < bank_count; ++other) {
    port = auxiliary_ports[other];
    if (other != bank) {
      if (port != -1 && port >= 10 && port <= 13) {
        bindings = auxiliary_bindings[other];
        if (PcInputActionOrder[0] >= 0) {
          order = PcInputActionOrder;
          while ((action = *order++) >= 0) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        } else {
          for (action = 0; action < 32; ++action) {
            if (value == bindings[action].value &&
                kind == bindings[action].kind) {
              return 0;
            }
          }
        }
      }
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520480
i32 InputRemapClass::SafeGetMapping(i32 port, i32 key, i32 auxiliary_index) {
  KNOWNJOYPADMAPPINGS *config = NULL;
  i32 search_key = key;
  for (i32 attempt = 0; attempt < 3; ++attempt) {
    config = FindKnownCTRLMappingsVariation(3, port, search_key);
    if (config != NULL) {
      break;
    }
    if (++search_key == 3) {
      search_key = 0;
    }
  }
  InitCTRLMappingsVariationWithMapping(config, port, key, auxiliary_index >= 0,
                                       auxiliary_index);
  if (auxiliary_index >= 0 && (u32)(port - 10) <= 3) {
    i32 ports[4];
    for (i32 device = 0; device < 3; ++device) {
      ports[device] = NuPadGetPort(device);
    }
    if (ClearInputsIfUsedInOtherVariations(auxiliary_index, 4)) {
      config = NULL;
    }
  }
  return config != NULL;
}

// FUNCTION: LEGOBATMAN 0x00520530
u8 InputRemapClass::MappingIsGood(i32 port, i32 player_index) {
  i32 ports[4];
  for (i32 bank = 0; bank < 3; ++bank) {
    if (bank == player_index) {
      continue;
    }
    i32 linked_port = ports[bank] = NuPadGetPort(bank);
    if (linked_port < 0) {
      continue;
    }
    auxiliary_ports[bank] = linked_port;
    NuMemCpy(auxiliary_bindings[bank], devices[linked_port].bindings,
             sizeof(auxiliary_bindings[bank]));
  }
  KNOWNJOYPADMAPPINGS *config = NULL;
  ports[player_index] = port;
  i32 search_key = player_index;
  for (i32 attempt = 0; attempt < 3; ++attempt) {
    config = FindKnownCTRLMappingsVariation(3, port, search_key);
    if (config != NULL) {
      break;
    }
    if (++search_key == 3) {
      search_key = 0;
    }
  }
  if (config == NULL) {
    return 0;
  }
  InitCTRLMappingsVariationWithMapping(config, port, player_index, 1,
                                       player_index);
  return ClearInputsIfUsedInOtherVariations(player_index, 3) ? 0 : 1;
}

// FUNCTION: LEGOBATMAN 0x005205f0
i32 InputRemapClass::AreAllInputsAvailable(i32 key, i32 port) {
  return SafeGetMapping(port, key, key);
}

// FUNCTION: LEGOBATMAN 0x00520610
void InputRemapClass::ClearInputsInOtherVariations(i32 bank, i32 bank_count) {
  PC_INPUT_BINDING *source;
  PC_INPUT_BINDING *target;
  i32 port;
  i32 other;
  i32 action;

  port = auxiliary_ports[bank];
  if (port < 10 || port > 13) {
    return;
  }
  source = auxiliary_bindings[bank];
  for (other = 0; other < bank_count; ++other) {
    if (other != bank) {
      port = auxiliary_ports[other];
      if (port >= 10 && port <= 13) {
        target = auxiliary_bindings[other];
        for (action = 0; action < 32; ++action) {
          if (source[action].value == target[action].value &&
              source[action].kind == target[action].kind) {
            target[action].value = 0;
            target[action].kind = 0;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00520b40
i32 InputRemapClass::ReadKeyBoard() {
  if (!keyboard_polled) {
    keyboard_polled = 1;
    keyboard_state = nu_keyboard_owner.ReadKey();
  }
  return 1;
}

// After saga-pc nu2api/PCInput.h; LB1 offsets confirmed
// against the disassembly of the members below.

#define PC_BINDING_NONE 0
#define PC_BINDING_JOYSTICK_BUTTON 1
#define PC_BINDING_JOYSTICK_AXIS 2
#define PC_BINDING_JOYSTICK_AXIS_REVERSED 3
#define PC_BINDING_MOUSE_BUTTON 4
#define PC_BINDING_MOUSE_AXIS 5
#define PC_BINDING_MOUSE_AXIS_REVERSED 6
#define PC_BINDING_KEY 7
#define PC_INPUT_DEVICE_NONE 0
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE1 1
#define PC_INPUT_DEVICE_KEYBOARD_MOUSE2 2
#define PC_INPUT_DEVICE_KEYBOARD1 3
#define PC_INPUT_DEVICE_KEYBOARD2 4
#define PC_INPUT_DEVICE_DIRECTINPUT 5
#define PC_INPUT_DEVICE_XINPUT 6

f32 PcInputAspectRatio(void);
// GLOBAL: LEGOBATMAN 0x0094ba00
const char *PcInputBindingKindNames[14] = {
    "NOTSET",        "PADDIGITAL",    "PADANALOGUEPOS",  "PADANALOGUENEG",
    "MOUSEDIGITAL",  "MOUSEMOVEPOS",  "MOUSEMOVENEG",    "KEYDIGITAL",
    "KEYDIGITALPOS", "KEYDIGITALNEG", "KEYANALOGUEPAIR", "PADANALOGUEPAIR",
    "FORCEDMOUSEX",  "FORCEDMOUSEY"};
// GLOBAL: LEGOBATMAN 0x0094ba38
char PcInputPovBits[8] = {1, 3, 2, 6, 4, 12, 8, 9};

// GLOBAL: LEGOBATMAN 0x009cff68
f32 PcMouseAxisIdle[3];
// GLOBAL: LEGOBATMAN 0x009cff9c
static i32 PcMouseCurrentAngle;
// GLOBAL: LEGOBATMAN 0x009cffa0
static i32 PcMouseTargetAngle;
// GLOBAL: LEGOBATMAN 0x009cffa4
static f32 PcMouseRadius;
// FUNCTION: LEGOBATMAN 0x00520b70
i32 InputRemapClass::ReadMouse() {
  if (!(nu_keyboard_device_flags & 1) && !mouse_polled) {
    i32 button_count =
        nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons
            ? nu_keyboard_owner.mouse_buttons
            : 0;
    mouse_polled = 1;
    const DIMOUSESTATE2 *state = nu_keyboard_owner.ReadMouse();
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
    if (state != NULL) {
      f32 multiplier = (f32)devices[10].alternate_deadzone * 2.0f;
      multiplier *= multiplier;
      mouse.current[0] = state->lX;
      mouse.current[1] = state->lY;
      mouse.current[2] = state->lZ;
      if (first_mouse) {
        first_mouse = 0;
        mouse.accumulated[0] = 0;
        mouse.previous[0] = mouse.current[0];
        mouse.accumulated[1] = 0;
        mouse.previous[1] = mouse.current[1];
        mouse.accumulated[2] = 0;
        mouse.previous[2] = mouse.current[2];
        mouse.position[0] = 0.5f;
        mouse.position[1] = 0.5f;
      }
      f32 change = mouse.current[0] - mouse.previous[0];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[0] = multiplier * change;
      change = mouse.current[1] - mouse.previous[1];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[1] = multiplier * change;
      change = mouse.current[2] - mouse.previous[2];
      if (change > 32767.0) {
        change -= 65536.0;
      }
      if (change < -32768.0f) {
        change += 65536.0;
      }
      mouse.delta[2] = change;
      mouse.accumulated[0] += mouse.delta[0] * 0.00390625;
      mouse.accumulated[1] += mouse.delta[1] * 0.00390625;
      mouse.accumulated[2] += mouse.delta[2];
      f32 reciprocal = 1.0f / PcInputAspectRatio();
      mouse.position[0] += mouse.delta[0] * reciprocal * 7.62939453125e-6;
      mouse.position[1] += mouse.delta[1] * 7.62939453125e-6;
      if (mouse.position[0] < 0.0f) {
        mouse.position[0] = 0.0f;
      } else if (mouse.position[0] > 1.0f) {
        mouse.position[0] = 1.0f;
      }
      if (mouse.position[1] < 0.0f) {
        mouse.position[1] = 0.0f;
      } else if (mouse.position[1] > 1.0f) {
        mouse.position[1] = 1.0f;
      }
      u32 previous = mbuttons;
      mbuttons = 0;
      for (i32 button = 0; button < button_count; ++button) {
        if (mouse.buttons[button]) {
          mbuttons |= 1u << button;
        }
      }
      PcMousePressedMask = (mbuttons ^ previous) & mbuttons;
      memset(mouse.buttons, 0, 8);
      NuMemCpy(mouse.buttons, (void *)state->rgbButtons, button_count);
      return 1;
    }
    memset(mouse.buttons, 0, sizeof(mouse.buttons));
    mouse.accumulated[0] = mouse.accumulated[1] = mouse.accumulated[2] =
        mouse.delta[0] = mouse.delta[1] = mouse.delta[2] = 0.0f;
    mouse.previous[0] = mouse.current[0];
    mouse.previous[1] = mouse.current[1];
    mouse.previous[2] = mouse.current[2];
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00521550
u32 InputRemapClass::GetMenuKeys(i32 port, u32 buttons) {
  if (PcInput_PortIsKeyboard(port)) {
    buttons = 0;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x1c]) {
    buttons |= 0x40;
  }
  if (mouse.buttons[0]) {
    buttons |= 0x40;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x9c]) {
    buttons |= 0x40;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x39]) {
    buttons |= 0x40;
  }
  if (mouse.buttons[2]) {
    buttons |= 0x40;
  }
  if (!suppress_key_1) {
    if (PcInput_PortIsKeyboard(port)) {
      buttons &= ~0x800;
    }
    if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 1]) {
      buttons |= 0x20;
    }
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xe]) {
    buttons |= 0x20;
  }
  if (mouse.buttons[1]) {
    buttons |= 0x20;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3b]) {
    buttons |= 0x80;
  }
  u32 result = buttons;
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0x3c]) {
    result |= 0x10;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcd]) {
    result |= 0x2000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xcb]) {
    result |= 0x8000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xd0]) {
    result |= 0x4000;
  }
  if (mouse.delta[2] < 0.0f) {
    result |= 0x4000;
  }
  if (g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + 0xc8]) {
    result |= 0x1000;
  }
  if (mouse.delta[2] > 0.0f) {
    result |= 0x1000;
  }
  return result;
}

// FUNCTION: LEGOBATMAN 0x00521940
void InputRemapClass::ScanRemainingPorts() {
  if (action_mask == 0) {
    return;
  }
  if (!keyboard_polled) {
    keyboard_polled = 1;
    keyboard_state = nu_keyboard_owner.ReadKey();
  }
  ReadMouse();
  for (i32 port = 0; port < 14; ++port) {
    if (!(action_mask & (1u << port))) {
      u32 mask = 1u << port;
      read_mask |= mask;
      action_mask &= ~mask;
      i32 valid = ReadJoyPad(port, &raw_sample);
      if (valid || (u32)(port - 10) <= 3) {
        ScanPort(port);
      }
    }
  }
}

// saga-pc InputRemapClass (nu2api/PCInput.h) view: only what AssignBinding
// touches.
struct AssignBindingDevice {
  char pad0[0x6e];
  PC_INPUT_BINDING bindings[32];
  char pad0ee[0x17c - 0x6e - 0x80];
};

struct TextLabels005219d0 {
  char *indexed_names[4];      // 0x00
  char *button_prefix;         // 0x10
  char *axis_negative;         // 0x14
  char *axis_positive;         // 0x18
  char *axis_format;           // 0x1c
  char *axis_names[29];        // 0x20
  char *direction_positive[3]; // 0x94
  char *direction_negative[3]; // 0xa0
  char *hat_names[3];          // 0xac
  char *hat_format;            // 0xb8
  char *unknown_name;          // 0xbc
};
// GLOBAL: LEGOBATMAN 0x009cff88
extern void (*g_unk009cff88)(i32 code, char *text);
TextLabels005219d0 *g_unk009cfb1c;
TextLabels005219d0 *g_unk009cfae8;
// GLOBAL: LEGOBATMAN 0x0094aaa0
u8 g_unk0094aaa0[24] = {0,   0,   0,   0,   0,  0, 0,  0,
                        200, 205, 208, 203, 60, 1, 28, 59};
// GLOBAL: LEGOBATMAN 0x0094ba50
i8 g_unk0094ba50[16] = {24, 23, 25, 22, 26, 27, 33, 32, 30, 31};
// GLOBAL: LEGOBATMAN 0x0094ba40
i8 g_unk0094ba40[16] = {14, 15, 16, 17, 0,  0,  18, 19,
                        20, 21, 0,  0,  28, 28, 29, 29};
extern char **g_unk0094aa98;
extern const char g_str00851479[];
extern "C" int sprintf(char *, const char *, ...);

// FUNCTION: LEGOBATMAN 0x005219d0
i32 InputRemapClass::MakeCtrlStringEx(i32 device, i32 button, char *destination,
                                      i32 custom, i32 custom_index,
                                      i32 use_callback, i32 alternate_labels,
                                      char *delimiters) {
  i32 open = 0;
  i32 close = 0;
  char name[16];
  if (button >= 256) {
    if (g_unk009cff88 != NULL) {
      g_unk009cff88(button, destination);
    } else {
      NuStrCpy(destination, "GFX?");
    }
    return 1;
  }
  TextLabels005219d0 *labels =
      alternate_labels == 0 ? g_unk009cfb1c : g_unk009cfae8;
  i32 simple = device < 4;
  if (delimiters != NULL && delimiters[0] != 0 && delimiters[1] != 0) {
    open = delimiters[0];
    close = delimiters[1];
    if (open != 0) {
      *destination++ = (char)open;
    }
  }
  i32 type;
  i32 value;
  if (custom != 0) {
    type = auxiliary_bindings[custom_index][button].kind;
    value = auxiliary_bindings[custom_index][button].value;
  } else {
    simple = device < 4;
    type = devices[device].bindings[button].kind;
    value = devices[device].bindings[button].value;
  }
  if (keyboard_ui_override != 0 && mouse.custom_bindings_active == 0 &&
      ((u32)(device - 10) <= 3 || device < 0) && g_unk0094aaa0[button] > 0) {
    type = PC_BINDING_KEY;
    value = g_unk0094aaa0[button];
  }
  i32 expected = 2;
  switch (type) {
  case PC_BINDING_JOYSTICK_BUTTON: {
    *destination = 0;
    if (simple != 0) {
      if (g_unk009cff88 != NULL && use_callback != 0) {
        g_unk009cff88(value, name);
        if (name[0] != 0) {
          if (open != 0) {
            --destination;
          }
          NuStrCpy(destination, name);
          return 1;
        }
      }
      if (value <= 10) {
        NuStrCpy(destination, labels->indexed_names[g_unk0094ba50[value]]);
        break;
      }
    }
    if ((u32)(value - 128) <= 3) {
      NuStrCpy(destination, labels->indexed_names[value - 128]);
    } else {
      sprintf(destination, "%s %d", labels->button_prefix, value + 1);
    }
    break;
  }
  case PC_BINDING_JOYSTICK_AXIS_REVERSED:
    expected = 1;
  case PC_BINDING_JOYSTICK_AXIS: {
    if (value < 0) {
      break;
    }
    PC_INPUT_COMMAND *command = &commands[button];
    if (command->active == 3 && type == PC_BINDING_JOYSTICK_AXIS) {
      expected = 3;
    }
    if (simple != 0 && value < 8) {
      char text[5] = {g_str00851479[0]};
      value *= 2;
      if (command->active == expected) {
        ++value;
      }
      void (*callback)(i32, char *) = g_unk009cff88;
      *destination = 0;
      if (callback != NULL) {
        if (value == 13 || value == 14) {
          callback(11, text);
        } else if (value == 15 || value == 12) {
          callback(10, text);
        }
        if (text[0] != 0) {
          if (open != 0) {
            --destination;
          }
          NuStrCpy(destination, text);
          return 1;
        }
      }
      NuStrCpy(destination, labels->indexed_names[g_unk0094ba40[value]]);
    } else if (value < 6) {
      if (command->active == expected) {
        sprintf(destination, "%s %s", labels->axis_names[value],
                labels->axis_positive);
      } else {
        sprintf(destination, "%s %s", labels->axis_names[value],
                labels->axis_negative);
      }
    } else {
      i32 reversed = NuLanguageGet() == 0x10;
      if (command->active == expected) {
        if (reversed == 0) {
          sprintf(destination, labels->axis_format, value,
                  labels->axis_positive);
        } else {
          sprintf(destination, labels->axis_format, labels->axis_positive,
                  value);
        }
      } else {
        if (reversed == 0) {
          sprintf(destination, labels->axis_format, value,
                  labels->axis_negative);
        } else {
          sprintf(destination, labels->axis_format, labels->axis_negative,
                  value);
        }
      }
    }
    break;
  }
  case 12:
    if (commands[button].active == 1) {
      NuStrCpy(destination, labels->direction_positive[0]);
    } else {
      NuStrCpy(destination, labels->direction_negative[0]);
    }
    break;
  case 13:
    if (commands[button].active == 1) {
      NuStrCpy(destination, labels->direction_positive[1]);
    } else {
      NuStrCpy(destination, labels->direction_negative[1]);
    }
    break;
  case PC_BINDING_MOUSE_BUTTON:
    if ((u32)value <= 2) {
      NuStrCpy(destination, labels->hat_names[value]);
    } else {
      sprintf(destination, labels->hat_format, value + 1);
    }
    break;
  case PC_BINDING_MOUSE_AXIS_REVERSED:
    if ((u32)value <= 2) {
      if (commands[button].active == 2 || commands[button].active == 3) {
        NuStrCpy(destination, labels->direction_positive[value]);
      } else {
        NuStrCpy(destination, labels->direction_negative[value]);
      }
    }
    break;
  case PC_BINDING_MOUSE_AXIS:
    if ((u32)value <= 2) {
      if (commands[button].active == 2 || commands[button].active == 3) {
        NuStrCpy(destination, labels->direction_negative[value]);
      } else {
        NuStrCpy(destination, labels->direction_positive[value]);
      }
    }
    break;
  case PC_BINDING_KEY:
  case 8:
  case 9:
    if (value >= 1) {
      NuStrCpy(destination, g_unk0094aa98[value]);
    }
    break;
  default:
    NuStrCpy(destination, labels->unknown_name);
    break;
  }
  if (close != 0) {
    i32 length = NuStrLen(destination);
    destination[length] = (char)close;
    destination[length + 1] = 0;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00521f00
void InputRemapClass::AddGameInput(i32 a, i32 b, i32 c, u16 d) {
  if (shutdown_state < 32) {
    SetGameInput(shutdown_state, a, b, c, d);
    shutdown_state++;
  }
}

// FUNCTION: LEGOBATMAN 0x00521f40
void InputRemapClass::PadSetInput(i32 action, i32 port, i32 kind, i32 value,
                                  i32 unused, i32 auxiliary, i32 bank,
                                  u32 excluded) {
  PC_INPUT_BINDING *bindings;
  i32 simple;
  if (auxiliary) {
    simple = (u32)port <= 3;
    bindings = auxiliary_bindings[bank];
  } else {
    simple = (u32)port <= 3;
    bindings = devices[port].bindings;
  }
  i32 active = commands[action].active;
  i32 positive;
  i32 negative;
  if (kind == 5 || kind == 6) {
    positive = 5;
    negative = 6;
  } else {
    positive = 2;
    negative = 3;
  }
  // GLOBAL: LEGOBATMAN 0x009d02bc
  static u8 axis_remap[16] = {
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      0,
      (u8)positive,
      (u8)positive,
      (u8)negative,
      (u8)negative,
      0,
      0,
  };
  if (kind != positive && kind != negative) {
    for (i32 i = 0; i < 32; ++i) {
      if (bindings[i].kind == kind && bindings[i].value == value &&
          !(excluded & (1u << i))) {
        bindings[i].kind = 0;
        bindings[i].value = 0;
      }
    }
    bindings[action].value = (u16)value;
    bindings[action].kind = (u8)kind;
    return;
  }
  if (active == 3) {
    bindings[action].kind = (u8)kind;
    bindings[action].value = (u16)value;
    for (i32 i = 0; i < 32; ++i) {
      if (i != action &&
          (bindings[i].kind == positive || bindings[i].kind == negative) &&
          bindings[i].value == value) {
        i32 index = 0;
        if (kind == positive) {
          index = 4;
        }
        if (bindings[i].kind == positive) {
          index += 2;
        }
        // Exact, but this spelling is a guess: the tests inside the first arm
        // never pass; their blocks keep the commands[i] pointer in memory.
        if (commands[i].active == 2) {
          ++index;
          if (commands[i].active >= 3) {
            if (commands[i].active == 3) {
              index += 8;
            }
          }
        } else if (commands[i].active == 3) {
          index += 8;
        }
        bindings[i].kind = axis_remap[index];
        if (bindings[i].kind != 0) {
          bindings[i].value = (u16)value;
        } else {
          bindings[i].value = 0;
        }
      }
    }
    return;
  }
  if ((kind == positive && active == 2) || (kind == negative && active == 1)) {
    kind = positive;
  } else {
    kind = negative;
  }
  for (i32 i = 0; i < 32; ++i) {
    if ((bindings[i].kind == positive || bindings[i].kind == negative) &&
        bindings[i].value == value && !(excluded & (1u << i))) {
      bindings[i].kind = 0;
      bindings[i].value = 0;
    }
  }
  i32 axis = commands[action].axis;
  if (axis < 0) {
    return;
  }
  // Exact, but this spelling is a guess: the test of active stands in both
  // arms and is merged again; the extra reads give active the lower slot.
  if (simple) {
    if (value == 6 || value == 7) {
      bindings[action].value = (u16)value;
      bindings[action].kind = (u8)kind;
      return;
    }
    if (active != 2 && active != 1) {
      return;
    }
  } else if (active != 2 && active != 1) {
    return;
  }
  for (i32 i = 0; i < 32; ++i) {
    if ((commands[i].active == 2 || commands[i].active == 1) &&
        commands[i].axis == axis) {
      bindings[i].kind = (u8)kind;
      bindings[i].value = (u16)value;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522220
void CD3DInput::Release() {
  if (g_inputRemap == NULL) {
    return;
  }
  DEVICEPORT *devices = g_inputRemap->devices;
  if (keyboard != NULL) {
    keyboard->Unacquire();
    if (keyboard != NULL) {
      keyboard->Release();
      keyboard = NULL;
    }
  }
  for (u16 index = 10; index < 14; ++index) {
    devices[index].device = NULL;
  }
  for (i32 index = 4; index < 14; ++index) {
    if (devices[index].device != NULL) {
      devices[index].device->Unacquire();
      if (devices[index].device != NULL) {
        devices[index].device->Release();
        devices[index].device = NULL;
      }
    }
    devices[index].kind = 0;
    devices[index].capabilities_valid = 0;
  }
  if (mouse != NULL) {
    mouse->Unacquire();
    mouse->Release();
    mouse = NULL;
  }
  if (factory != NULL) {
    factory->Release();
    factory = NULL;
  }
  delete g_inputRemap;
}

// FUNCTION: LEGOBATMAN 0x00522300
extern "C" i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind,
                                       i32 *value, i32 skip_active) {
  InputRemapClass *runtime = g_inputRemap;
  runtime->action_mask = (u32)-1;
  i32 selected_kind = 0;
  i32 selected_value;
  i32 port;
  for (port = 0; port < 14; ++port) {
    if ((skip_active && runtime->mouse.port_activity[port]) ||
        (excluded & (1u << port))) {
      continue;
    }
    if ((u32)(port - 10) <= 3) {
      if ((kinds & 16) && runtime->staged_capture[port].kind[0]) {
        selected_kind = runtime->staged_capture[port].kind[0];
        selected_value = runtime->staged_capture[port].value[0];
        break;
      }
      if ((kinds & 8) && runtime->staged_capture[port].kind[1]) {
        selected_kind = runtime->staged_capture[port].kind[1];
        selected_value = runtime->staged_capture[port].value[1];
        break;
      }
      if ((kinds & 4) && runtime->staged_capture[port].kind[2]) {
        selected_kind = runtime->staged_capture[port].kind[2];
        selected_value = runtime->staged_capture[port].value[2];
        break;
      }
    } else {
      if ((kinds & 2) && runtime->staged_capture[port].kind[0]) {
        selected_kind = runtime->staged_capture[port].kind[0];
        selected_value = runtime->staged_capture[port].value[0];
        break;
      }
      if ((kinds & 1) && runtime->staged_capture[port].kind[2]) {
        selected_kind = runtime->staged_capture[port].kind[2];
        selected_value = runtime->staged_capture[port].value[2];
        break;
      }
    }
  }
  if (selected_kind) {
    if (kind != NULL) {
      *kind = selected_kind;
    }
    if (value != NULL) {
      *value = selected_value;
    }
    return port;
  }
  return -1;
}

// FUNCTION: LEGOBATMAN 0x005223f0
void PcInputForward521f40(i32 a, i32 b, i32 c, i32 d, i32 e, i32 f, i32 g,
                          i32 h) {
  g_inputRemap->PadSetInput(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522430
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputAssignButtonBinding(i32 button, i32 port, i32 kind,
                                           i32 value, i32 unused, i32 auxiliary,
                                           i32 bank, u32 excluded) {
  InputRemapClass *runtime = g_inputRemap;
  i32 command_button;
  for (i32 action = 0; action < 32; ++action) {
    runtime->GetGameInputInfo(action, NULL, NULL, &command_button, NULL);
    if (command_button == button) {
      ((InputRemapClass *)runtime)
          ->PadSetInput(action, port, kind, value, unused, auxiliary, bank,
                        excluded);
      return;
    }
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x005224a0
extern "C" void PcInputAssignAxisBinding(i32 axis, i32 active, i32 port,
                                         i32 kind, i32 value, i32 unused,
                                         i32 auxiliary, i32 bank,
                                         u32 excluded) {
  InputRemapClass *runtime = g_inputRemap;
  i32 command_active;
  i32 command_axis;
  for (i32 action = 0; action < 32; ++action) {
    runtime->GetGameInputInfo(action, &command_active, &command_axis, NULL,
                              NULL);
    if (command_axis == axis && command_active == active) {
      ((InputRemapClass *)runtime)
          ->PadSetInput(action, port, kind, value, unused, auxiliary, bank,
                        excluded);
      return;
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522520
extern "C" void NuKeyboardRead(void) { g_inputRemap->ReadKeyBoard(); }

// FUNCTION: LEGOBATMAN 0x00522550
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port) {
  if ((u32)(port - 10) <= 3) {
    return 0;
  }
  return g_inputRemap->devices[port].deadzone;
}

// FUNCTION: LEGOBATMAN 0x00522610
extern "C" void NuPadSetMotorsPS(i32 port, i32 motor0, i32 motor1) {
  DEVICEPORT *device = &g_inputRemap->devices[port];
  if (port >= 0 && port < 4) {
    XINPUT_VIBRATION vibration;
    vibration.wLeftMotorSpeed = device->left_trigger * motor1 / 256;
    if (motor0 != 0) {
      motor0 = 1;
    }
    vibration.wRightMotorSpeed = device->right_trigger * motor0;
    XInputSetState(port, &vibration);
  }
}

// name is a pairing hint (saga-pc-guess): verify
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x00522670
extern "C" i32 PcInputPlayerOnPadPort(i32 player) {
  i32 port = NuPadGetPort(player);
  return port >= 0 && port <= 3;
}

// FUNCTION: LEGOBATMAN 0x0051f900
extern "C" void PcInput_DisableAllKeyboards(void) {
  for (i32 port = 10; port < 14; ++port) {
    g_inputRemap->SetActionKeysActive(port, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051f920
extern "C" void PcInputSetBlockedKeys(const char *keys) {
  g_inputRemap->SetReservedKeyList(keys);
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f940
extern "C" i32 PcInputXInputBackPressed(void) {
  InputRemapClass *state = g_inputRemap;
  for (i32 i = 0; i <= 3; ++i) {
    if (state->devices[i].kind == PC_INPUT_DEVICE_XINPUT &&
        state->devices[i].back_pressed != 0) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051f9f0
extern "C" i32 PcInputMixConfigurationHash(i32 a, i32 b) {
  return ((a & 0x80000000 ? a * 2 + 1 : a * 2) ^ b) ^ 0x12345678;
}

// FUNCTION: LEGOBATMAN 0x00522580
extern "C" i32 PcInputAlternateDeadzone(i32 port) {
  if ((u32)(port - 10) > 3) {
    return 0;
  }
  return g_inputRemap->devices[port].alternate_deadzone;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f300
extern "C" void PcInputSetKeyboardDeadzone(i32 value) {
  if (value < 1) {
    value = 1;
  } else if (value > 10) {
    value = 10;
  }
  g_inputRemap->devices[10].alternate_deadzone = value;
}

// The flags are a dword in the original (these setters store 4 bytes); the u8
// declaration is shared with the PCSettingsManager code below.
// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f340
extern "C" void NuKeyboardEnableAllDevices(void) {
  *(i32 *)&nu_keyboard_device_flags = 7;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051f350
extern "C" void NuKeyboardEnableKeyboardMouse(void) {
  *(i32 *)&nu_keyboard_device_flags = 3;
}

// FUNCTION: LEGOBATMAN 0x0051f360
void Unk_0051f360(void) { *(i32 *)&nu_keyboard_device_flags = 0; }

// GLOBAL: LEGOBATMAN 0x009cff60
extern i32 g_unk009cff60;

// FUNCTION: LEGOBATMAN 0x0051f370
extern "C" void TextInputSetKeyboardOverride(i32 value) {
  g_inputRemap->SetMenuMapping(value);
}

// FUNCTION: LEGOBATMAN 0x00522690
extern "C" i32 PcInputPadButtonName(i32 player, i32 button, char *destination,
                                    i32, i32, i32 use_callback,
                                    i32 alternate_labels, char *delimiters) {
  InputRemapClass *manager = g_inputRemap;
  i32 port = NuPadGetPort(player);
  return manager->MakeCtrlStringEx(port, button, destination, 0, 0,
                                   use_callback, alternate_labels, delimiters);
}

// FUNCTION: LEGOBATMAN 0x005226d0
extern "C" void FUN_005226d0(i32 bank, i32 bank_count) {
  g_inputRemap->ClearInputsInOtherVariations(bank, bank_count);
}

// FUNCTION: LEGOBATMAN 0x005226f0
extern "C" i32 PcInput_RemapVirtualKeyboard(i32 port, i32 slot) {
  if (port < 10) {
    return port;
  }
  if (port >= 14) {
    return port;
  }
  if (slot != g_inputRemap->FUN_0051c810()) {
    port++;
  }
  if (slot >= 0) {
    port += slot * 2;
  }
  return port;
}

static inline DEVICEPORT *PcInputDevice(i32 port) {
  return &g_inputRemap->devices[port];
}

// FUNCTION: LEGOBATMAN 0x005225b0
extern "C" void PcInputSetDeadzone(i32 port, i32 value) {
  DEVICEPORT *device = PcInputDevice(port);
  if ((u32)(port - 10) > 3) {
    device->deadzone = value;
  } else {
    device->deadzone = 0;
  }
}

// FUNCTION: LEGOBATMAN 0x005225e0
extern "C" void PcInputSetAlternateDeadzone(i32 port, i32 value) {
  DEVICEPORT *device = PcInputDevice(port);
  if ((u32)(port - 10) <= 3) {
    device->alternate_deadzone = value;
  } else {
    device->alternate_deadzone = 0;
  }
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x0051e1c0
void InputRemapClass::SetReservedKeyList(const char *keys) {
  blocked_keys[0] = 0;
  if (keys != NULL) {
    NuStrCpy(blocked_keys, keys);
  }
}

// FUNCTION: LEGOBATMAN 0x0051e1e0
i32 InputRemapClass::PadInputUsed(i32 port, i32 kind, i32 value) {
  for (i32 action = 0; action < 32; ++action) {
    if (devices[port].bindings[action].kind == kind &&
        devices[port].bindings[action].value == value) {
      return 1;
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0051df90
void InputRemapClass::ClearGameInputs() {
  for (i32 i = 0; i < 32; i++) {
    commands[i].active = 0;
    commands[i].button = -1;
    commands[i].axis = -1;
    commands[i].value = 0;
  }
  shutdown_state = 0;
}

// FUNCTION: LEGOBATMAN 0x00522720
extern "C" void PcInput_EnableKeyboards(const i16 *keys, i32 count) {
  InputRemapClass *state;
  i32 i;
  i32 recognized;

  state = g_inputRemap;
  recognized = 0;
  for (i = 0; i < count; ++i) {
    i32 key;
    key = keys[i];
    if ((u32)(key - 10) <= 3) {
      recognized = 1;
      state->devices[key].action_keys_active = 1;
    }
  }
  if (!recognized) {
    i32 key = 10;
    if (state->captured_port != 0) {
      key = 11;
    }
    state->devices[key].action_keys_active = 1;
  }
}

BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *);
// GLOBAL: LEGOBATMAN 0x009cff8c
static i32 PcXInputDeviceCount = 0;

// FUNCTION: LEGOBATMAN 0x005227b0
void PcInput_Call520530(i32 a, i32 b) { g_inputRemap->MappingIsGood(a, b); }

// FUNCTION: LEGOBATMAN 0x00522790
char PcInput_SelectConfiguration(i32 a, i32 b, i32 c) {
  return g_inputRemap->SafeGetMapping(a, b, c);
}

// FUNCTION: LEGOBATMAN 0x005227d0
i32 PcInput_BindingAvailable(i32 bank, i32 bank_count, i32 kind, i32 value) {
  return g_inputRemap->InputCanBeSet(bank, bank_count, kind, value);
}

// FUNCTION: LEGOBATMAN 0x005227f0
extern "C" void PcInputEndFrame(void) { g_inputRemap->EndFrame(); }

// FUNCTION: LEGOBATMAN 0x00522830
void PcInput_Call520220(i32 a, i32 b) {
  g_inputRemap->ClearInputsIfUsedInOtherVariations(a, b);
}

// FUNCTION: LEGOBATMAN 0x00522850
i32 PcInputForward5219d0(i32 a, i32 b, char *c, i32 d, i32 e, i32 f, i32 g,
                         char *h) {
  return g_inputRemap->MakeCtrlStringEx(a, b, c, d, e, f, g, h);
}

// FUNCTION: LEGOBATMAN 0x00522890
void InputRemapClass::SetDefaultGameInputs() {
  ClearGameInputs();
  AddGameInput(1, 0, -1, 0);
  AddGameInput(2, 0, -1, 0);
  AddGameInput(1, 1, -1, 0);
  AddGameInput(2, 1, -1, 0);
  AddGameInput(1, 2, -1, 0);
  AddGameInput(2, 2, -1, 0);
  AddGameInput(1, 3, -1, 0);
  AddGameInput(2, 3, -1, 0);
  AddGameInput(3, -1, 12, 0);
  AddGameInput(3, -1, 13, 0);
  AddGameInput(3, -1, 14, 0);
  AddGameInput(3, -1, 15, 0);
  AddGameInput(3, -1, 4, 0);
  AddGameInput(3, -1, 5, 0);
  AddGameInput(3, -1, 6, 0);
  AddGameInput(3, -1, 7, 0);
  AddGameInput(2, 4, 2, 0);
  AddGameInput(2, 5, 0, 0);
  AddGameInput(2, 6, 3, 0);
  AddGameInput(2, 7, 1, 0);
  AddGameInput(3, -1, 9, 0);
  AddGameInput(3, -1, 10, 0);
  AddGameInput(3, -1, 8, 0);
  AddGameInput(3, -1, 11, 0);
}

// FUNCTION: LEGOBATMAN 0x00522bc0
i32 InputRemapClass::DeviceIsKnown(i32 port, u8 mask) {
  return FindKnownCTRLMappingsVariation(mask, port, 0) != 0;
}

extern "C" char *PcGetUserFolder(const char *unused_company,
                                 const char *unused_game);
extern i32 g_unk0094d3a8;
extern i32 g_unk0094d3ac;
extern "C" int sprintf(char *, const char *, ...);

extern u8 g_unk0094c048;
u8 g_unk009cff50;

// FUNCTION: LEGOBATMAN 0x00522be0
void InputRemapClass::SaveKnownMappings(KNOWNJOYPADMAPPINGS *records, i32 count,
                                        char *directory) {
  if (!g_unk0094c048) {
    char path[1024];
    i32 i;
    NuStrCpy(path, directory);
    NuStrCat(path, "Mappings.dat");
    FILE *file = (FILE *)PcOpenPlatformFile(path, "", 0, "wb");
    if (file != 0) {
      i = 0x4d415056;
      fwrite(&i, 4, 1, file);
      i = 19;
      fwrite(&i, 4, 1, file);
      fwrite(records, count * sizeof(*records), 1, file);
      fclose(file);
    }
    for (i = 0; i < count; ++i) {
      if (records[i].name[0] && g_unk009cff50) {
        DebugSaveMappingAsText(directory, &records[i]);
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522d00
void InputRemapClass::SaveGlobalKnownMappings() {
  char buf[0x400];
  sprintf(buf, "%s\\%s\\%s\\",
          PcGetUserFolder((char *)g_unk0094d3a8, (char *)g_unk0094d3ac));
  SaveKnownMappings((KNOWNJOYPADMAPPINGS *)this, 0x40, buf);
}

// FUNCTION: LEGOBATMAN 0x00522d70
void InputRemapClass::InitCTRLMappings(i32 mask, i32 port) {
  KNOWNJOYPADMAPPINGS *config =
      FindKnownCTRLMappingsVariation((u8)mask, port, preferred_key);
  if (!config) {
    config = FindKnownCTRLMappingsVariation((u8)mask, port, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, port, config->key, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x005233f0
void CD3DInput::RescanDevices() {
  DEVICEPORT *devices = g_inputRemap->devices;
  InputRemapClass *runtime = g_inputRemap;
  device_count = 0;
  PcXInputDeviceCount = 0;
  for (i32 port = 0; port < 4; ++port) {
    XINPUT_CAPABILITIES caps;
    DEVICEPORT *record = &devices[port];
    if (XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &caps) == 0) {
      record->capabilities_valid = 1;
      runtime->GetUCComponentCounts(&caps, record);
      record->config_dirty = 1;
      ++device_count;
    } else {
      record->kind = 0;
      record->capabilities_valid = 0;
      record->device = NULL;
    }
  }
  for (i32 port = 4; port < 10; ++port) {
    DEVICEPORT *record = &devices[port];
    if (record->device != NULL) {
      record->device->Unacquire();
      if (record->device != NULL) {
        record->device->Release();
        record->device = NULL;
      }
    }
    record->kind = 0;
    record->capabilities_valid = 0;
  }
  if (nu_keyboard_owner.keyboard != NULL) {
    nu_keyboard_owner.keyboard->Unacquire();
    if (nu_keyboard_owner.keyboard != NULL) {
      nu_keyboard_owner.keyboard->Release();
      nu_keyboard_owner.keyboard = NULL;
    }
    for (i32 port = 10; port < 14; ++port) {
      devices[port].device = NULL;
      devices[port].kind = 0;
      devices[port].capabilities_valid = 0;
    }
  }
  IDirectInput8A *f = factory;
  device_count = 0;
  PcXInputDeviceCount = 0;
  f->EnumDevices(DI8DEVCLASS_KEYBOARD, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  f = factory;
  f->EnumDevices(DI8DEVCLASS_POINTER, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  f = factory;
  f->EnumDevices(DI8DEVCLASS_GAMECTRL, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
}

// FUNCTION: LEGOBATMAN 0x005206c0
i32 InputRemapClass::ReadJoyPad(i32 port, GENJOYSTATE *sample) {
  memset(sample->axes, 0, sizeof(sample->axes));
  memset(sample->buttons, 0, sizeof(sample->buttons));
  if (port < 0) {
    return 0;
  }
  if ((u32)(port - 10) <= 3) {
    if (nu_keyboard_owner.poll_status == 0) {
      return 0;
    }
    return (i8)devices[port].action_keys_active;
  }
  if (port < 4) {
    devices[port].back_pressed = 0;
    if (devices[port].kind != PC_INPUT_DEVICE_XINPUT) {
      return 0;
    }
    XINPUT_STATE state;
    if (XInputGetState(port, &state) != 0) {
      return 0;
    }
    if (!devices[port].capabilities_valid) {
      XINPUT_CAPABILITIES caps;
      devices[port].capabilities_valid =
          XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &caps) == 0;
      if (devices[port].capabilities_valid) {
        GetUCComponentCounts(&caps, &devices[port]);
      }
    }
    sample->buttons[7] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_START) != 0;
    sample->buttons[6] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_BACK) != 0;
    devices[port].back_pressed = sample->buttons[6];
    sample->buttons[128] =
        (u8)(state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP);
    sample->buttons[130] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
    sample->buttons[131] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
    sample->buttons[129] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;
    sample->buttons[3] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_Y) != 0;
    sample->buttons[1] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_B) != 0;
    sample->buttons[0] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_A) != 0;
    sample->buttons[2] = (state.Gamepad.wButtons & XINPUT_GAMEPAD_X) != 0;
    sample->buttons[4] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
    sample->buttons[5] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
    sample->buttons[8] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB) != 0;
    sample->buttons[9] =
        (state.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
    sample->axes[0] = state.Gamepad.sThumbLX;
    if (state.Gamepad.sThumbLY == -32768) {
      state.Gamepad.sThumbLY = -32767;
    }
    sample->axes[1] = (i16)-state.Gamepad.sThumbLY;
    sample->axes[3] = state.Gamepad.sThumbRX;
    if (state.Gamepad.sThumbRY == -32768) {
      state.Gamepad.sThumbRY = -32767;
    }
    sample->axes[4] = (i16)-state.Gamepad.sThumbRY;
    sample->axes[6] = (i16)((u16)state.Gamepad.bLeftTrigger << 7);
    sample->axes[7] = (i16)((u16)state.Gamepad.bRightTrigger << 7);
    UCStretchToCorners(&sample->axes[0], &sample->axes[1]);
    UCStretchToCorners(&sample->axes[3], &sample->axes[4]);
  } else {
    IDirectInputDevice8A *device = devices[port].device;
    if (device == NULL) {
      return 0;
    }
    if (device->Poll() < 0) {
      device->Acquire();
      return 0;
    }
    DIJOYSTATE2 state;
    if (device->GetDeviceState(0x110, &state) != 0) {
      return 0;
    }
    sample->axes[0] = state.lX;
    sample->axes[1] = state.lY;
    sample->axes[2] = state.lZ;
    sample->axes[3] = state.lRx;
    sample->axes[4] = state.lRy;
    sample->axes[5] = state.lRz;
    sample->axes[6] = state.rglSlider[0];
    sample->axes[7] = state.rglSlider[1];
    sample->axes[8] = state.lVX;
    sample->axes[9] = state.lVY;
    sample->axes[10] = state.lVZ;
    sample->axes[11] = state.lVRx;
    sample->axes[12] = state.lVRy;
    sample->axes[13] = state.lVRz;
    sample->axes[14] = state.rglVSlider[0];
    sample->axes[15] = state.rglVSlider[1];
    sample->axes[16] = state.lAX;
    sample->axes[17] = state.lAY;
    sample->axes[18] = state.lAZ;
    sample->axes[19] = state.lARx;
    sample->axes[20] = state.lARy;
    sample->axes[21] = state.lARz;
    sample->axes[22] = state.rglASlider[0];
    sample->axes[23] = state.rglASlider[1];
    sample->axes[24] = state.lFX;
    sample->axes[25] = state.lFY;
    sample->axes[26] = state.lFZ;
    sample->axes[27] = state.lFRx;
    sample->axes[28] = state.lFRy;
    sample->axes[29] = state.lFRz;
    sample->axes[30] = state.rglFSlider[0];
    sample->axes[31] = state.rglFSlider[1];
    NuMemCpy(sample->buttons, state.rgbButtons, devices[port].button_count);
    if ((i32)state.rgdwPOV[0] >= 0) {
      i32 direction = (i32)state.rgdwPOV[0] / 4500;
      sample->buttons[128] = PcInputPovBits[direction] & 1;
      sample->buttons[129] = (PcInputPovBits[direction] & 2) != 0;
      sample->buttons[130] = (PcInputPovBits[direction] & 4) != 0;
      sample->buttons[131] = (PcInputPovBits[direction] & 8) != 0;
    } else {
      sample->buttons[131] = 0;
      sample->buttons[130] = 0;
      sample->buttons[129] = 0;
      sample->buttons[128] = 0;
    }
  }
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520f60
i32 InputRemapClass::RemapInputs(i32 port, CONTROLLERRESULTS *out, i32 valid,
                                 GENJOYSTATE *raw, GENMOUSESTATE *motion,
                                 u8 **keys) {
  u8 *key_state = *keys;
  u32 buttons = 0;
  i32 step;
  if (ramp_seconds == 0.0f) {
    step = 32768;
  } else {
    step = (i32)(NuTimeGetFrameTime() * (32768.0 / ramp_seconds));
    if (step == 0) {
      step = 1;
    }
  }
  i32 device = port;
  if (device >= 10 && device < 14 && keyboard_ui_override) {
    step = 32768;
  }
  i16 sums[8];
  memset(sums, 0, sizeof(sums));
  for (i32 n = 0; n < shutdown_state; ++n) {
    PC_INPUT_BINDING *binding = &devices[port].bindings[n];
    PC_INPUT_COMMAND *command = &commands[n];
    i16 *retained = (i16 *)&devices[port].reset_pairs[n].first;
    i32 index = binding->value;
    u8 digital = 1;
    u8 pressed = 0;
    if (index >= 0) {
      i32 value;
      switch (binding->kind) {
      case PC_BINDING_MOUSE_BUTTON:
        pressed = motion->buttons[index];
        break;
      case PC_BINDING_MOUSE_AXIS:
      case PC_BINDING_MOUSE_AXIS_REVERSED:
        if (valid) {
          if (PcMouseAxisModes[index] == 0) {
            value = (i32)motion->delta[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            pressed = value > 0;
            value *= 8;
            if (value > 32767) {
              value = 32767;
            }
            if (value < -32767) {
              value = -32767;
            }
          } else {
            if (PcMouseAxisModes[index] == 2) {
              if (motion->accumulated[index] > 256.0f) {
                motion->accumulated[index] = 256.0f;
              }
              if (motion->accumulated[index] < -256.0f) {
                motion->accumulated[index] = -256.0f;
              }
              i32 moved = (i32)motion->delta[index];
              if (abs(moved) < 5) {
                PcMouseAxisIdle[index] += NuTimeGetFrameTime();
              } else {
                PcMouseAxisIdle[index] = 0.0f;
              }
              if (PcMouseAxisIdle[index] > 0.5f) {
                f32 accumulated = motion->accumulated[index];
                if (accumulated != 0.0f) {
                  if (accumulated > 0.0f && accumulated < 128.0f) {
                    accumulated -= 1.0f;
                  } else if (accumulated < 0.0f && accumulated > -128.0f) {
                    accumulated += 1.0f;
                  } else {
                    accumulated = (f32)(accumulated - accumulated * 0.0078125);
                  }
                  motion->accumulated[index] = accumulated;
                }
              }
            }
            value = (i32)motion->accumulated[index];
            if (binding->kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
              value = -value;
            }
            if (value >= 32) {
              value = ((value - 31) * 32512) / 96;
            } else if (value < -32) {
              value = ((value + 32) * 32512) / 96;
            } else {
              value = 0;
            }
            if (value > 32767) {
              value = 32767;
            }
            if (value < -32767) {
              value = -32767;
            }
          }
          if (command->active == 2 || command->active == 3) {
            *retained = (i16)(value > 0 ? value : 0);
          } else {
            *retained = (i16)(value < 0 ? value : 0);
          }
          digital = 0;
        }
        break;
      case PC_BINDING_KEY:
        if (!suppress_key_1 || index != 1) {
          pressed = key_state[index];
        }
        break;
      case PC_BINDING_JOYSTICK_BUTTON:
        if (valid) {
          pressed = raw->buttons[index];
        }
        break;
      case PC_BINDING_JOYSTICK_AXIS:
      case PC_BINDING_JOYSTICK_AXIS_REVERSED:
        if (valid) {
          value = raw->axes[index];
          if (binding->kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
            value = -value;
          }
          if (value > 32767) {
            value = 32767;
          }
          if (command->active == 2 || command->active == 3) {
            *retained = (i16)(value > 0 ? value : 0);
          } else {
            *retained = (i16)(value < 0 ? value : 0);
          }
          i32 magnitude = abs(*retained);
          pressed = magnitude > axis_threshold;
          digital = 0;
        }
        break;
      }
      i8 button = command->button;
      if (button >= 0) {
        if (pressed) {
          buttons |= 1u << button;
        } else if (!digital) {
          if (*retained > axis_threshold) {
            buttons |= 1u << button;
          }
          if (*retained < -axis_threshold) {
            buttons |= 1u << button;
          }
        }
      }
    }
    if (command->axis >= 0) {
      if (digital) {
        i32 value;
        if (pressed) {
          if (command->active == 2 || command->active == 3) {
            value = *retained + step;
            if (value > 32767) {
              value = 32767;
            }
          } else {
            value = *retained - step;
            if (value < -32768) {
              value = -32768;
            }
          }
        } else {
          value = *retained;
          if (value < 0) {
            value += step;
            if (value > 0) {
              value = 0;
            }
          } else {
            value -= step;
            if (value < 0) {
              value = 0;
            }
          }
        }
        *retained = (i16)value;
      }
      sums[command->axis] = (i16)((u16)sums[command->axis] + (u16)*retained);
    }
  }
  out->analog[0] = (u8)((sums[0] + 32768) >> 8);
  out->analog[1] = (u8)((sums[1] + 32768) >> 8);
  out->analog[2] = (u8)((sums[2] + 32768) >> 8);
  out->analog[3] = (u8)((sums[3] + 32768) >> 8);
  out->analog[4] = (u8)(sums[4] >> 7);
  out->analog[5] = (u8)(sums[5] >> 7);
  out->analog[6] = (u8)(sums[6] >> 7);
  out->analog[7] = (u8)(sums[7] >> 7);
  out->buttons = buttons;
  return 1;
}

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x005214b0
u32 InputRemapClass::KeySafeToMenuMap(i32 port, u32 buttons, i32 key,
                                      i32 mouse_button, i32 axis, i32 direction,
                                      u32 bit) {
  if (key >= 0 && g_nuKeyboardPages[g_nuKeyboardPageIndex * 256 + key]) {
    buttons |= bit;
  }
  if (mouse_button >= 0 && mouse.buttons[mouse_button]) {
    buttons |= bit;
  }
  if (axis >= 0) {
    if ((direction > 0 && mouse.delta[axis] > 0.0f) ||
        (direction < 0 && mouse.delta[axis] < 0.0f)) {
      buttons |= bit;
    }
  }
  return buttons;
}

// FUNCTION: LEGOBATMAN 0x0051f650
void InputRemapClass::MapMouseToAnalogue(CONTROLLERRESULTS *sample) {
  (void)NuTimeGetFrameTime();
  f32 goal = 0.0f;
  InputRemapClass *runtime = g_inputRemap;
  f32 x = (f32)(runtime->mouse.delta[0] * -4.0);
  f32 y = (f32)(runtime->mouse.delta[1] * -4.0);
  f32 square = x * x + y * y;
  if (square > 100000.0f) {
    PcMouseTargetAngle = NuAtan2D(x, y);
    i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
    if (difference > 32768) {
      PcMouseCurrentAngle += 65536;
    } else if (difference < -32768) {
      PcMouseCurrentAngle -= 65536;
    }
  }
  f32 frame_time = NuTimeGetFrameTime();
  PcMouseInterpolation = 1.0f - 1.0f / NuPowCached(2.0f, frame_time * 4.0);
  i32 difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  f32 movement = PcMouseInterpolation * (f32)difference;
  f32 angle = movement + (f32)PcMouseCurrentAngle;
  PcMouseCurrentAngle = (i32)angle;
  difference = PcMouseTargetAngle - PcMouseCurrentAngle;
  if (difference > 32768) {
    difference -= 65536;
  } else if (difference < -32768) {
    difference += 65536;
  }
  if (abs(difference) > 100) {
    goal = 0.3f;
  }
  if (sample->analog[1] < 112) {
    goal = 0.7f;
  }
  if (sample->analog[1] > 144) {
    goal = 1.0f;
  }
  f32 radius_delta = goal - PcMouseRadius;
  radius_delta *= PcMouseInterpolation;
  PcMouseRadius += radius_delta;
  i32 cosine_angle = PcMouseCurrentAngle + 16384;
  i32 sine_angle = PcMouseCurrentAngle;
  f32 fx = -NuSinApprox(cosine_angle) * PcMouseRadius;
  fx += 1.0;
  f32 scaled_x;
  f32 *px = &scaled_x;
  *px = (f32)(fx * 127.5);
  f32 fy = -NuSinApprox(sine_angle) * PcMouseRadius;
  fy += 1.0;
  f32 scaled_y = (f32)(fy * 127.5);
  sample->analog[0] = (u8)(i32)scaled_y;
  sample->analog[1] = (u8)(i32)scaled_x;
}

// FUNCTION: LEGOBATMAN 0x00521670
void InputRemapClass::ScanPort(i32 port) {
  u32 mask = 1u << port;
  if (!(action_mask & mask) || (completed_mask & mask)) {
    return;
  }
  completed_mask |= mask;
  action_mask &= ~mask;
  if ((u32)(port - 10) <= 3) {
    if (capture_available) {
      captures[port] = captures[10];
      return;
    }
    capture_available = 1;
    port = 10;
    i32 groups = (nu_keyboard_owner.key_count + 3) / 4;
    for (i32 group = 0; group < groups; ++group) {
      if (((const u32 *)keyboard_state)[group] != 0) {
        i32 key = group * 4;
        for (i32 lane = 0; lane < 4; ++lane, ++key) {
          if (key >= nu_keyboard_owner.key_count) {
            break;
          }
          if (keyboard_state[key]) {
            captures[port].kind[0] = PC_BINDING_KEY;
            captures[port].value[0] = (i16)key;
            break;
          }
        }
        break;
      }
    }
    if (nu_keyboard_owner.mouse_axes && nu_keyboard_owner.mouse_buttons &&
        nu_keyboard_owner.mouse_axes >= 2 &&
        nu_keyboard_owner.mouse_buttons >= 2) {
      for (i32 button = 0; button < 8; ++button) {
        if (mouse.buttons[button]) {
          captures[port].kind[1] = PC_BINDING_MOUSE_BUTTON;
          captures[port].value[1] = (i16)button;
          break;
        }
      }
      i32 x = (i32)mouse.accumulated[0];
      i32 y = (i32)mouse.accumulated[1];
      i32 z = (i32)mouse.accumulated[2];
      if (abs(x) > abs(y)) {
        if (abs(x) > motion_threshold) {
          if (x > 0) {
            captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
          } else {
            captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
          }
          captures[port].value[2] = 0;
        }
      } else if (abs(y) > motion_threshold) {
        if (y > 0) {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
        } else {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
        }
        captures[port].value[2] = 1;
      }
      if (z) {
        if (z > 0) {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS;
        } else {
          captures[port].kind[2] = PC_BINDING_MOUSE_AXIS_REVERSED;
        }
        captures[port].value[2] = 2;
      }
    }
    return;
  }
  for (i32 axis = 0; axis < 32; ++axis) {
    if (raw_sample.axes[axis] > 16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS;
      captures[port].value[2] = (i16)axis;
      break;
    }
    if (raw_sample.axes[axis] < -16384) {
      captures[port].kind[2] = PC_BINDING_JOYSTICK_AXIS_REVERSED;
      captures[port].value[2] = (i16)axis;
      break;
    }
  }
  for (i32 button = 0; button < devices[port].button_count; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
  for (i32 button = 128; button <= 131; ++button) {
    if (raw_sample.buttons[button]) {
      captures[port].kind[0] = PC_BINDING_JOYSTICK_BUTTON;
      captures[port].value[0] = (i16)button;
      break;
    }
  }
}

// The axis half of ExportConfig: one binding written as the config's axis
// entry.
static __forceinline void ExportAxisBinding(KNOWNJOYPADMAPPINGS *config,
                                            i32 axis, i32 active, i32 kind,
                                            const PC_INPUT_BINDING *binding) {
  if (kind == 12 || kind == 13) {
    config->all_axes[axis][0] = (u8)kind;
    u8 value = (u8)binding->value;
    config->all_axes[axis][1] = value;
    config->all_axes[axis][2] = value;
    return;
  }
  if (kind == PC_BINDING_JOYSTICK_AXIS ||
      kind == PC_BINDING_JOYSTICK_AXIS_REVERSED) {
    config->all_axes[axis][1] = (u8)binding->value;
    config->all_axes[axis][2] = (u8)binding->value;
    if (active == 3) {
      config->all_axes[axis][0] = kind == PC_BINDING_JOYSTICK_AXIS ? 2 : 3;
    } else if ((active == 2 && kind == PC_BINDING_JOYSTICK_AXIS) ||
               (active == 1 && kind == PC_BINDING_JOYSTICK_AXIS_REVERSED)) {
      config->all_axes[axis][0] = 2;
    } else {
      config->all_axes[axis][0] = 3;
    }
    return;
  }
  if (kind == PC_BINDING_MOUSE_AXIS || kind == PC_BINDING_MOUSE_AXIS_REVERSED) {
    config->all_axes[axis][1] = (u8)binding->value;
    config->all_axes[axis][2] = (u8)binding->value;
    if (active == 3) {
      config->all_axes[axis][0] = kind == PC_BINDING_MOUSE_AXIS ? 5 : 6;
    } else if ((active == 2 && kind == PC_BINDING_MOUSE_AXIS) ||
               (active == 1 && kind == PC_BINDING_MOUSE_AXIS_REVERSED)) {
      config->all_axes[axis][0] = 5;
    } else {
      config->all_axes[axis][0] = 6;
    }
    return;
  }
  if (kind == PC_BINDING_JOYSTICK_BUTTON) {
    config->all_axes[axis][0] = 11;
    if (active == 2 || active == 3) {
      config->all_axes[axis][2] = (u8)binding->value;
      return;
    }
    config->all_axes[axis][1] = (u8)binding->value;
    return;
  }
  if (kind == PC_BINDING_KEY) {
    config->all_axes[axis][0] = 10;
    if (active == 2 || active == 3) {
      config->all_axes[axis][2] = (u8)binding->value;
      return;
    }
    config->all_axes[axis][1] = (u8)binding->value;
  }
}

// FUNCTION: LEGOBATMAN 0x0051d280
void InputRemapClass::ReGenMappingStorage(i32 port, KNOWNJOYPADMAPPINGS *config,
                                          i32 auxiliary, i32 bank, i32 key) {
  PC_INPUT_BINDING *bindings =
      auxiliary ? auxiliary_bindings[bank] : devices[port].bindings;
  for (i32 i = 0; i < 8; ++i) {
    config->all_axes[i][0] = 0;
    config->all_axes[i][1] = 255;
    config->all_axes[i][2] = 255;
  }
  for (i32 i = 0; i < 16; ++i) {
    config->buttons[i][0] = 0;
    config->buttons[i][1] = 0;
  }
  for (i32 action = 0; action < shutdown_state; ++action) {
    i32 active = commands[action].active;
    i32 axis = commands[action].axis;
    i32 button = commands[action].button;
    i32 kind = bindings[action].kind;
    if (!kind) {
      continue;
    }
    if (axis >= 0) {
      ExportAxisBinding(config, axis, active, kind, &bindings[action]);
    }

    if (button >= 0 &&
        (kind == PC_BINDING_JOYSTICK_AXIS ||
         kind == PC_BINDING_JOYSTICK_AXIS_REVERSED ||
         kind == PC_BINDING_JOYSTICK_BUTTON || kind == PC_BINDING_KEY ||
         kind == 4 || kind == PC_BINDING_MOUSE_AXIS ||
         kind == PC_BINDING_MOUSE_AXIS_REVERSED || kind == 12 || kind == 13)) {
      config->buttons[button][0] = (u8)kind;
      config->buttons[button][1] = (u8)bindings[action].value;
    }
  }
  for (i32 i = 0; i < 8; ++i) {
    if (config->all_axes[i][1] == 255 || config->all_axes[i][2] == 255) {
      config->all_axes[i][0] = 0;
      config->all_axes[i][2] = 0;
      config->all_axes[i][1] = 0;
    }
  }
  memset(config->name, 0, sizeof(config->name));
  NuMemCpy(config->name, devices[port].name, NuStrLen(devices[port].name));
  config->product_id = devices[port].product.Data1;
  config->guid_data2 = devices[port].product.Data2;
  config->guid_data3 = devices[port].product.Data3;
  for (i32 i = 0; i < 8; ++i) {
    config->guid_data4[i] = devices[port].product.Data4[i];
  }
  config->button_count = devices[port].button_count;
  config->pov_count = devices[port].pov_count;
  config->axis_count = devices[port].axis_count;
  u16 deadzone = devices[port].deadzone;
  i16 saved_key = (i16)key;
  config->deadzone = deadzone;
  config->alternate_deadzone = devices[port].alternate_deadzone;
  config->key = saved_key;
}

// FUNCTION: LEGOBATMAN 0x0051d800
void InputRemapClass::InitCTRLMappingsVariationWithMapping(
    KNOWNJOYPADMAPPINGS *config, i32 port, i32 key, i32 auxiliary,
    i32 auxiliary_port) {
  PC_INPUT_BINDING *bindings;
  if (auxiliary) {
    auxiliary_ports[auxiliary_port] = port;
    bindings = auxiliary_bindings[auxiliary_port];
  } else {
    bindings = devices[port].bindings;
  }
  devices[port].config_present = config != NULL;
  devices[port].config_dirty = 0;
  for (i32 i = 0; i < 32; ++i) {
    bindings[i].kind = PC_BINDING_NONE;
    bindings[i].value = 0;
  }
  if (config != NULL) {
    devices[port].config_installed = 1;
    if (!auxiliary) {
      devices[port].deadzone = config->deadzone;
      devices[port].alternate_deadzone = config->alternate_deadzone;
    }
    PC_INPUT_BINDING *binding = bindings;
    for (i32 i = 0; i < 32; ++i, ++binding) {
      if (commands[i].active) {
        i32 axis = commands[i].axis;
        i32 button = commands[i].button;
        if (axis >= 0) {
          i32 kind = config->axes[axis][0];
          i32 primary = config->axes[axis][1];
          i32 secondary = config->axes[axis][2];
          switch (kind) {
          case 10:
            binding->kind = PC_BINDING_KEY;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case 11:
            binding->kind = PC_BINDING_JOYSTICK_BUTTON;
            if (commands[i].active == 2) {
              binding->value = secondary;
            } else {
              binding->value = primary;
            }
            break;
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case 12:
          case 13:
            binding->kind = kind;
            binding->value = secondary;
            break;
          }
        }
        if ((u32)button <= 15 && binding->kind == PC_BINDING_NONE) {
          i32 kind = config->buttons[button][0];
          i32 value = config->buttons[button][1];
          switch (kind) {
          case PC_BINDING_JOYSTICK_BUTTON:
          case PC_BINDING_JOYSTICK_AXIS:
          case PC_BINDING_JOYSTICK_AXIS_REVERSED:
            binding->value = value;
            binding->kind = kind;
            break;
          case PC_BINDING_MOUSE_BUTTON:
          case PC_BINDING_MOUSE_AXIS:
          case PC_BINDING_MOUSE_AXIS_REVERSED:
          case PC_BINDING_KEY:
            binding->value = value;
            binding->kind = kind;
            break;
          }
        }
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x00522dc0
void InputRemapClass::SetCtrlProfileDefaults() {
  KNOWNJOYPADMAPPINGS *config;
  NuStrCpy(devices[10].name, "KeyboardMouse1");
  devices[10].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE1;
  devices[10].product.Data1 = 1;
  devices[10].config_dirty = 1;
  devices[10].capabilities_valid = 1;
  devices[10].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 10,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 10, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 10, config->key, 0, 0);
  }
  devices[11].device = nu_keyboard_owner.keyboard;
  NuStrCpy(devices[11].name, "Keyboard1");
  devices[11].kind = PC_INPUT_DEVICE_KEYBOARD1;
  devices[11].product.Data1 = 3;
  devices[11].config_dirty = 1;
  devices[11].capabilities_valid = 1;
  devices[11].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 11,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 11, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 11, config->key, 0, 0);
  }
  NuStrCpy(devices[12].name, "KeyboardMouse2");
  devices[12].kind = PC_INPUT_DEVICE_KEYBOARD_MOUSE2;
  devices[12].product.Data1 = 2;
  devices[12].config_dirty = 1;
  devices[12].capabilities_valid = 1;
  devices[12].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 12,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 12, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 12, config->key, 0, 0);
  }
  devices[13].device = nu_keyboard_owner.keyboard;
  NuStrCpy(devices[13].name, "Keyboard2");
  devices[13].kind = PC_INPUT_DEVICE_KEYBOARD2;
  devices[13].product.Data1 = 4;
  devices[13].config_dirty = 1;
  devices[13].capabilities_valid = 1;
  devices[13].button_count = 255;
  config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 13,
                                                                 preferred_key);
  if (!config) {
    config = (KNOWNJOYPADMAPPINGS *)FindKnownCTRLMappingsVariation(3, 13, -1);
  }
  if (config) {
    InitCTRLMappingsVariationWithMapping(config, 13, config->key, 0, 0);
  }
}

// FUNCTION: LEGOBATMAN 0x0051cda0
void InputRemapClass::DebugGenMappingText(char *destination,
                                          KNOWNJOYPADMAPPINGS *config) {
  char text[256];
  char part[256];
  char character[2];
  sprintf(text, "\t\"%s\",\t0x%x,%d,%d, {", config->name, config->product_id,
          config->guid_data2, config->guid_data3);
  for (i32 i = 0; i < 8; ++i) {
    i32 c = config->guid_data4[i];
    if (c < 32) {
      sprintf(part, "%d", c);
      strcat(text, part);
    } else {
      character[0] = (char)c;
      character[1] = 0;
      sprintf(part, "'%s'", character);
      strcat(text, part);
    }
    if (i < 7) {
      strcat(text, ",");
    } else {
      strcat(text, "}, //Guid stuff\n");
    }
  }
  NuStrCpy(destination, text);
  sprintf(text, "\t%d,%d,%d,%d,%d,%d,0,0,\t//NumButtons etc.\n",
          config->button_count, config->pov_count, config->axis_count,
          config->deadzone, config->alternate_deadzone, config->key);
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ", PcInputBindingKindNames[config->axes[i][0]],
            config->axes[i][1], config->axes[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue thumb sticks\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d,%d, ",
            PcInputBindingKindNames[config->axis_bindings[i][0]],
            config->axis_bindings[i][1], config->axis_bindings[i][2]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//analogue shoulder buttons\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 0; i < 4; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//l2,r2,l1,r1\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 4; i < 8; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//rup,rright,rdown,rleft\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 8; i < 12; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//select,l3,r3,start\n");
  NuStrCat(destination, text);
  NuStrCpy(text, "\t");
  for (i32 i = 12; i < 16; ++i) {
    sprintf(part, "%s,%d, ", PcInputBindingKindNames[config->buttons[i][0]],
            config->buttons[i][1]);
    NuStrCat(text, part);
  }
  NuStrCat(text, "//lup,lright,ldown,lleft\n");
  NuStrCat(destination, text);
}

// GLOBAL: LEGOBATMAN 0x0094aa9c
static i32 PcInputSelectedPort = -1;
// GLOBAL: LEGOBATMAN 0x009d02d0
DIDEVCAPS PcKeyboardCapabilities;
// GLOBAL: LEGOBATMAN 0x00909eb4
extern "C" const DIDATAFORMAT c_dfDIJoystick2;
// GLOBAL: LEGOBATMAN 0x00909cac
extern "C" const DIDATAFORMAT PcKeyboardDataFormat;
// GLOBAL: LEGOBATMAN 0x008a6f64
extern "C" const GUID GUID_SysKeyboard;

// from saga-pc nu2api/PCInput.cpp
// FUNCTION: LEGOBATMAN 0x00522fb0
i32 InputRemapClass::MakeCtrlString(i32 device, i32 button, char *destination,
                                    i32 custom, i32 custom_index) {
  return MakeCtrlStringEx(device, button, destination, custom, custom_index, 1,
                          1, "()");
}

// FUNCTION: LEGOBATMAN 0x00522fe0
BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *) {
  InputRemapClass *state = g_inputRemap;
  DEVICEPORT *devices = state->devices;
  IDirectInputDevice8A *device;
  if (IsXInputProduct(&instance->guidProduct)) {
    PcInputSelectedPort = PcXInputDeviceCount;
    i32 port = PcInputSelectedPort;
    devices[port].product = instance->guidProduct;
    i32 length = (i32)strlen(instance->tszProductName);
    if (length > 63) {
      length = 63;
    }
    memset(devices[port].name, 0, 63);
    NuMemCpy(devices[port].name, instance->tszProductName, length);
    devices[port].kind = PC_INPUT_DEVICE_XINPUT;
    devices[port].capabilities_valid = 0;
    devices[port].deadzone = 64;
    XINPUT_CAPABILITIES capabilities;
    if (XInputGetCapabilities(port, XINPUT_FLAG_GAMEPAD, &capabilities) == 0) {
      state->GetUCComponentCounts(&capabilities, &devices[port]);
      if (devices[port].button_count == 10 && devices[port].axis_count == 5 &&
          devices[port].pov_count == 1) {
        devices[port].product.Data1 = 0x028e045e;
      }
    }
    KNOWNJOYPADMAPPINGS *config =
        state->FindKnownCTRLMappingsVariation(7, port, state->preferred_key);
    if (!config) {
      config = state->FindKnownCTRLMappingsVariation(7, port, -1);
    }
    if (config) {
      state->InitCTRLMappingsVariationWithMapping(config, port, config->key, 0,
                                                  0);
    }
    ++PcXInputDeviceCount;
    return 1;
  }
  u32 type = (u8)instance->dwDevType;
  IDirectInput8A *factory = nu_keyboard_owner.factory;
  if (type != DI8DEVTYPE_KEYBOARD) {
    if (type < DI8DEVTYPE_JOYSTICK || type > DI8DEVTYPE_GAMEPAD) {
      return 1;
    }
    if (factory->CreateDevice(instance->guidInstance, &device, NULL) < 0) {
      return 1;
    }
    i32 port;
    for (port = 4; port < 10; ++port) {
      if (devices[port].kind == PC_INPUT_DEVICE_NONE) {
        if (PcInputSelectedPort == -1) {
          PcInputSelectedPort = port;
        }
        DIDEVCAPS caps;
        caps.dwSize = sizeof(caps);
        devices[port].capabilities_valid = device->GetCapabilities(&caps) == 0;
        devices[port].button_count = (i8)caps.dwButtons;
        devices[port].pov_count = (u8)caps.dwPOVs;
        devices[port].axis_count = (u8)caps.dwAxes;
        devices[port].device = device;
        devices[port].deadzone = 32;
        devices[port].kind = PC_INPUT_DEVICE_DIRECTINPUT;
        devices[port].config_dirty = 1;
        devices[port].product = instance->guidProduct;
        i32 length = (i32)strlen(instance->tszProductName);
        if (length > 63) {
          length = 63;
        }
        memset(devices[port].name, 0, 63);
        NuMemCpy(devices[port].name, instance->tszProductName, length);
        if (NuStrIStr((char *)instance->tszProductName, "Saitek") != NULL &&
            (NuStrIStr((char *)instance->tszProductName, "P2600") != NULL ||
             NuStrIStr((char *)instance->tszProductName, "P2900") != NULL)) {
          devices[port].button_count -= 2;
        }
        device->SetDataFormat(&c_dfDIJoystick2);
        device->SetCooperativeLevel(g_hwnd_0ad31c4,
                                    DISCL_EXCLUSIVE | DISCL_BACKGROUND);
        device->Acquire();
        ConfigureJoystickRanges(device);
        state->InitCTRLMappings(7, port);
        ++nu_keyboard_owner.device_count;
        break;
      }
    }
    return 1;
  }
  if (factory->CreateDevice(GUID_SysKeyboard, &nu_keyboard_owner.keyboard,
                            NULL) != 0) {
    return 1;
  }
  PcKeyboardCapabilities.dwSize = sizeof(PcKeyboardCapabilities);
  nu_keyboard_owner.keyboard->SetCooperativeLevel(
      g_hwnd_0ad31c4, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND | DISCL_NOWINKEY);
  nu_keyboard_owner.keyboard->SetDataFormat(&PcKeyboardDataFormat);
  nu_keyboard_owner.keyboard->Acquire();
  nu_keyboard_owner.keyboard->GetCapabilities(&PcKeyboardCapabilities);
  state->SetCtrlProfileDefaults();
  devices[10].device = nu_keyboard_owner.keyboard;
  devices[10].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[12].device = nu_keyboard_owner.keyboard;
  devices[12].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[11].device = nu_keyboard_owner.keyboard;
  devices[11].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  devices[13].device = nu_keyboard_owner.keyboard;
  devices[13].button_count = (i16)PcKeyboardCapabilities.dwButtons;
  nu_keyboard_owner.key_count = 256;
  return 1;
}

// FUNCTION: LEGOBATMAN 0x00520220
i32 InputRemapClass::ClearInputsIfUsedInOtherVariations(i32 auxiliary_index,
                                                        i32 bank_count) {
  i32 missing = 0;
  if (!PcInput_PortIsKeyboard(auxiliary_ports[auxiliary_index])) {
    return 0;
  }
  PC_INPUT_BINDING *bindings = auxiliary_bindings[auxiliary_index];
  for (i32 bank = 0; bank < bank_count; ++bank) {
    if (bank == auxiliary_index ||
        !PcInput_PortIsKeyboard(auxiliary_ports[bank])) {
      continue;
    }
    PC_INPUT_BINDING *peer_bindings = auxiliary_bindings[bank];
    if (PcInputActionOrder[0] >= 0) {
      i8 *first_order = PcInputActionOrder;
      i32 first;
      while ((first = *first_order++) >= 0) {
        if (!bindings[first].kind) {
          continue;
        }
        i8 *second_order = PcInputActionOrder;
        i32 second;
        while ((second = *second_order++) >= 0) {
          if (bindings[second].kind && bindings[second].value != 255 &&
              bindings[first].value == peer_bindings[second].value &&
              bindings[first].kind == peer_bindings[second].kind) {
            bindings[first].value = 0;
            bindings[first].kind = PC_BINDING_NONE;
          }
        }
      }
    } else {
      for (i32 first = 0; first < 32; ++first) {
        if (!bindings[first].kind) {
          continue;
        }
        for (i32 second = 0; second < 32; ++second) {
          if (bindings[second].kind &&
              bindings[first].value == peer_bindings[second].value &&
              bindings[first].kind == peer_bindings[second].kind) {
            bindings[first].value = 0;
            bindings[first].kind = PC_BINDING_NONE;
          }
        }
      }
    }
  }
  i8 *order = PcInputActionOrder;
  i32 command;
  while ((command = *order++) >= 0) {
    i32 allowed = 1;
    if (PcInputCommandFilter != NULL) {
      allowed = PcInputCommandFilter(auxiliary_ports[auxiliary_index], command);
    }
    if (allowed && bindings[command].kind == PC_BINDING_NONE) {
      missing = 1;
      break;
    }
  }
  return missing;
}

// FUNCTION: LEGOBATMAN 0x00523550
// from saga-pc nu2api/PCInput.cpp
extern "C" void PcInputSavePlayerConfig(i32 player) {
  InputRemapClass *state = g_inputRemap;
  KNOWNJOYPADMAPPINGS config;
  i32 port = NuPadGetPort(player);
  state->ReGenMappingStorage(port, &config, 0, 0, 0);
  state->UpdateMappingInList((KNOWNJOYPADMAPPINGS *)state, 64,
                             (KNOWNJOYPADMAPPINGS *)&config);
  state->SaveGlobalKnownMappings();
}
// From here: PCSettingsManager (Mac symbols); between pcbatman.cpp and
// pcapi.cpp by link order, file name unproven.

struct PadAutoCfgDevice {
  char pad0[0x4e34];
};

// FUNCTION: LEGOBATMAN 0x00523b60
void InputRemapClass::AutoPickControllers(i32 count) {
  i32 device = 0;
  for (i32 pad = 0; pad < count; ++pad) {
    i32 linked = NuPadGetPort(pad);
    for (; device < 14; ++device) {
      if (devices[device].kind != 0 &&
          (device < 10 || device > 13 || devices[device].action_keys_active)) {
        if (device != linked) {
          NuPadMapPlayerToPort(pad, device);
          NuPadSetConnected(device, 1);
          KNOWNJOYPADMAPPINGS *config =
              FindKnownCTRLMappingsVariation(7, device, preferred_key);
          if (!config) {
            config = FindKnownCTRLMappingsVariation(7, device, -1);
          }
          if (config) {
            InitCTRLMappingsVariationWithMapping(config, device, config->key, 0,
                                                 0);
          }
        }
        ++device;
        break;
      }
    }
  }
}

// FUNCTION: LEGOBATMAN 0x005240c0
extern "C" void NuPadAutoConfigure(i32 count) {
  g_inputRemap->AutoPickControllers(count);
}

// Header statics: this TU's copies (bodies in nuinline_unk.h/nutrig_unk.h).
// FUNCTION: LEGOBATMAN 0x005240e0
static void NuVec4Set(f32 *v, f32 x, f32 y, f32 z, f32 w);

typedef struct nufpar_s NUFPAR;

// 0x006dd150; the legacy keys point straight at it. Name by Mac order
// (NuFParGetInt, NuFParGetOptionalInt, NuFParGetIntRDP).
i32 NuFParGetIntRDP(NUFPAR *parser);

// Settings the xRead* keyword parsers fill. The base is inferred: FileVersion
// is read first and the rest follow from +0x40c.
struct PCSettingsManager {
  i32 file_version; // 0x0
  u8 pad4[0x40c - 0x4];
  i32 screen_width;        // 0x40c
  i32 screen_height;       // 0x410
  i32 window_width;        // 0x414
  i32 window_height;       // 0x418
  i32 window_left;         // 0x41c
  i32 window_top;          // 0x420
  i32 screen_refresh_rate; // 0x424
  bool vertical_sync;      // 0x428
  u8 pad429[0x42c - 0x429];
  i32 fsaa;                      // 0x42c
  i32 widescreen;                // 0x430
  i32 texture_quality;           // 0x434
  bool force_multithreaded_d3_d; // 0x438
  bool ignore_vendor_presets;    // 0x439
  u8 pad43a[0x440 - 0x43a];
  i32 sfxvolume;      // 0x440
  i32 music_volume;   // 0x444
  i32 master_volume;  // 0x448
  bool music_enabled; // 0x44c
  u8 pad44d[0x450 - 0x44d];
  i32 mouse_sensitivity; // 0x450
  bool invert_y;         // 0x454
  bool vibration;        // 0x455
  u8 pad456[0x457 - 0x456];
  bool bloom_enabled; // 0x457
  u8 pad458[0x45a - 0x458];
  bool dof_enabled; // 0x45a
  u8 pad45b[0x460 - 0x45b];
  i32 desired_shadow_method; // 0x460
  bool shadows_enabled;      // 0x464
  u8 pad465[0x46c - 0x465];
  i32 desired_dynamic_light_quality; // 0x46c
  u8 pad470[0x472 - 0x470];
  bool speed_blur_enabled; // 0x472
  u8 pad473[0x474 - 0x473];
  bool process_colour_enabled; // 0x474
  u8 pad475[0x476 - 0x475];
  bool edge_aaenabled; // 0x476
  u8 pad477[0x478 - 0x477];
  bool ssaoenabled; // 0x478
  u8 pad479[0x47a - 0x479];
  bool allow_vendor_extensions; // 0x47a
  bool use_hires;               // 0x47b
  bool use_hires_pending;       // 0x47c
  u8 pad47d[0x480 - 0x47d];
  i32 force_shader_model; // 0x480

  static void xReadFileVersion(NUFPAR *parser);
  static void xReadScreenWidth(NUFPAR *parser);
  static void xReadScreenHeight(NUFPAR *parser);
  static void xReadWindowWidth(NUFPAR *parser);
  static void xReadWindowHeight(NUFPAR *parser);
  static void xReadWindowLeft(NUFPAR *parser);
  static void xReadWindowTop(NUFPAR *parser);
  static void xReadScreenRefreshRate(NUFPAR *parser);
  static void xReadVerticalSync(NUFPAR *parser);
  static void xReadFSAA(NUFPAR *parser);
  static void xReadWidescreen(NUFPAR *parser);
  static void xReadTextureQuality(NUFPAR *parser);
  static void xReadForceMultithreadedD3D(NUFPAR *parser);
  static void xReadIgnoreVendorPresets(NUFPAR *parser);
  static void xReadSFXVolume(NUFPAR *parser);
  static void xReadMusicVolume(NUFPAR *parser);
  static void xReadMasterVolume(NUFPAR *parser);
  static void xReadMusicEnabled(NUFPAR *parser);
  static void xReadMouseSensitivity(NUFPAR *parser);
  static void xReadInvertY(NUFPAR *parser);
  static void xReadVibration(NUFPAR *parser);
  static void xReadBloomEnabled(NUFPAR *parser);
  static void xReadDofEnabled(NUFPAR *parser);
  static void xReadDesiredShadowMethod(NUFPAR *parser);
  static void xReadShadowsEnabled(NUFPAR *parser);
  static void xReadDesiredDynamicLightQuality(NUFPAR *parser);
  static void xReadSpeedBlurEnabled(NUFPAR *parser);
  static void xReadProcessColourEnabled(NUFPAR *parser);
  static void xReadEdgeAAEnabled(NUFPAR *parser);
  static void xReadSSAOEnabled(NUFPAR *parser);
  static void xReadAllowVendorExtensions(NUFPAR *parser);
  static void xReadUseHires(NUFPAR *parser);
  static void xReadUseHiresPending(NUFPAR *parser);
  static void xReadForceShaderModel(NUFPAR *parser);
};

// GLOBAL: LEGOBATMAN 0x0094bc40
extern PCSettingsManager g_PCSettings;

// GLOBAL: LEGOBATMAN 0x009d0300
char g_pcInputName[128];
// FUNCTION: LEGOBATMAN 0x00523740
void PcInputSaveConfiguration(void) { g_inputRemap->SaveGlobalKnownMappings(); }
// GLOBAL: LEGOBATMAN 0x009cff54
extern void (*g_unk009cff54)(void *);
extern char g_unk00945f80[];
extern char g_unk00946060[];
extern char g_unk00946140[];
extern char g_unk00946220[];
extern char g_unk00946300[];
extern char g_unk009463e0[];
extern char g_unk009464c0[];
extern char g_unk009465a0[];
extern char g_unk00946680[];
extern char g_unk00946760[];
extern char g_unk00946840[];
extern char g_unk00946920[];
extern char g_unk00946a00[];
char g_unk00946ae0[224] = {
    120,  28, -122, 0, 104,  28, -122, 0, 92,   28, -122, 0, 80,   28, -122, 0,
    64,   28, -122, 0, 48,   28, -122, 0, 32,   28, -122, 0, 0,    28, -122, 0,
    -12,  27, -122, 0, -24,  27, -122, 0, -36,  27, -122, 0, -60,  27, -122, 0,
    -84,  27, -122, 0, -108, 27, -122, 0, 104,  27, -122, 0, 60,   27, -122, 0,
    16,   27, -122, 0, -24,  26, -122, 0, -68,  26, -122, 0, -116, 26, -122, 0,
    96,   26, -122, 0, 52,   26, -122, 0, 36,   26, -122, 0, 20,   26, -122, 0,
    4,    26, -122, 0, -12,  25, -122, 0, -40,  25, -122, 0, -68,  25, -122, 0,
    -92,  25, -122, 0, -116, 25, -122, 0, 112,  25, -122, 0, 80,   25, -122, 0,
    68,   25, -122, 0, 56,   25, -122, 0, 36,   25, -122, 0, 16,   25, -122, 0,
    -4,   24, -122, 0, -24,  24, -122, 0, -44,  24, -122, 0, -76,  24, -122, 0,
    -100, 24, -122, 0, -120, 24, -122, 0, 100,  24, -122, 0, 64,   24, -122, 0,
    28,   24, -122, 0, -12,  23, -122, 0, -36,  23, -122, 0, -76,  23, -122, 0,
    124,  23, -122, 0, 84,   23, -122, 0, 24,   23, -122, 0, -36,  22, -122, 0,
    -60,  22, -122, 0, -84,  22, -122, 0, -104, 22, -122, 0, -128, 22, -122};
extern char g_unk00946bc0[];
extern char g_unk00946ca0[];
extern char g_unk00947058[];
extern char g_unk00947410[];
extern char g_unk009477c8[];
extern char g_unk00947b80[];
extern char g_unk00947ef8[];
extern char g_unk00948270[];
extern char g_unk009485e8[];
extern char g_unk00948960[];
extern char g_unk00948cd8[];
extern char g_unk00949090[];
extern char g_unk00949448[];
extern char g_unk00949800[];
extern char g_unk00949bb8[];
extern char g_unk00949f70[];
extern char g_unk0094a328[];
extern char g_unk0094a6e0[];

#define SET_TEXT_INPUT_TABLES(names, labels)                                   \
  g_unk009cfae8 = (TextLabels005219d0 *)names;                                 \
  g_unk009cfb1c = (TextLabels005219d0 *)names;                                 \
  g_unk0094aa98 = (char **)labels;                                             \
  break

// FUNCTION: LEGOBATMAN 0x00523750
InputRemapClass::InputRemapClass() {
  memset(devices, 0, sizeof(devices));
  memset(primary, 0, sizeof(primary));
  memset(secondary, 0, sizeof(secondary));
  memset(&mouse, 0, 0x48);
  keyboard_state = NULL;
  memset(&raw_sample, 0, sizeof(raw_sample));
  {
    i32 n = 0;
    do {
      ((u8 *)auxiliary_bindings)[n] = 0;
    } while (++n < 512);
  }
  for (i32 i = 0; i < 32; ++i) {
    commands[i].active = 0;
    commands[i].button = -1;
    commands[i].axis = -1;
    commands[i].value = 0;
  }
  shutdown_state = 0;
  LoadGlobalKnownMappings();
  pending_binding = -1;
  first_mouse = 1;
  action_mask = 0;
  completed_mask = 0;
  for (i32 j = 0; j < 14; ++j) {
    mouse.port_activity[j] = 0;
    captures[j].kind[2] = 0;
    captures[j].kind[0] = 0;
    captures[j].kind[1] = 0;
    staged_capture[j].kind[2] = 0;
    staged_capture[j].kind[0] = 0;
    staged_capture[j].kind[1] = 0;
  }
  captured_port = -1;
  keyboard_ui_override = 0;
  preferred_key = 0;
  mouse.custom_bindings_active = 0;
  suppress_key_1 = 0;
  blocked_keys[0] = '\xff';
  for (i32 k = 0; k < 14; ++k) {
    for (i32 m = 0; m < 32; ++m) {
      devices[k].reset_pairs[m].first = 0;
      devices[k].reset_pairs[m].second = 0;
    }
  }
  ramp_seconds = 0.1f;
  axis_threshold = 0x1fff;
  motion_threshold = 32;
  read_mask = 0;
  keyboard_polled = 0;
  mouse_polled = 0;
  mouse_ui_override = 0;
  SetDefaultGameInputs();
  if (g_unk009cff54) {
    g_unk009cff54(this);
  }
  SetCtrlProfileDefaults();
  switch (NuLanguageGet()) {
  case 2:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00946ca0);
  case 0:
    SET_TEXT_INPUT_TABLES(g_unk00946060, g_unk00947410);
  case 5:
    SET_TEXT_INPUT_TABLES(g_unk009465a0, g_unk00947b80);
  case 7:
    SET_TEXT_INPUT_TABLES(g_unk00946680, g_unk00947ef8);
  case 4:
    SET_TEXT_INPUT_TABLES(g_unk00946760, g_unk00948270);
  case 6:
    SET_TEXT_INPUT_TABLES(g_unk00946840, g_unk009485e8);
  case 10:
    SET_TEXT_INPUT_TABLES(g_unk00946920, g_unk00948960);
  case 17:
    SET_TEXT_INPUT_TABLES(g_unk00946ae0, g_unk00949448);
  case 16:
    SET_TEXT_INPUT_TABLES(g_unk00946a00, g_unk00949090);
  case 15:
    SET_TEXT_INPUT_TABLES(g_unk00946bc0, g_unk009477c8);
  case 8:
    SET_TEXT_INPUT_TABLES(g_unk00946140, g_unk00948cd8);
  case 9:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949bb8);
  case 18:
    SET_TEXT_INPUT_TABLES(g_unk009464c0, g_unk00949800);
  case 11:
    SET_TEXT_INPUT_TABLES(g_unk00946220, g_unk00949f70);
  case 12:
    SET_TEXT_INPUT_TABLES(g_unk00946300, g_unk0094a328);
  case 13:
    SET_TEXT_INPUT_TABLES(g_unk009463e0, g_unk0094a6e0);
  default:
    SET_TEXT_INPUT_TABLES(g_unk00945f80, g_unk00947058);
  }
}

#undef SET_TEXT_INPUT_TABLES

// GLOBAL: LEGOBATMAN 0x009cff58
extern u8 nu_keyboard_device_flags;
// GLOBAL: LEGOBATMAN 0x0094d3a0
extern i32 g_unk0094d3a0;
// GLOBAL: LEGOBATMAN 0x009d02a9
extern signed char g_pcInputUnk009d02a9;
// GLOBAL: LEGOBATMAN 0x0094aa9c
extern i32 PcInputSelectedPort;
// GLOBAL: LEGOBATMAN 0x008a70d4
extern "C" const GUID IID_IDirectInput8A;
// GLOBAL: LEGOBATMAN 0x008a6f74
extern "C" const GUID GUID_SysMouse;
// GLOBAL: LEGOBATMAN 0x0090a0bc
extern "C" const DIDATAFORMAT c_dfDIMouse2;

BOOL CALLBACK DIEnumDevicesCallback(const DIDEVICEINSTANCEA *instance, void *);
f32 NuTimeGetFrameTime(void);

static inline i32 PcInput_OutputEnabled() {
  return !(nu_keyboard_device_flags & 4) && g_unk0094d3a0;
}

static inline i32 PcInput_IsKeyboardPort(i32 port) {
  return port >= 10 && port < 14;
}

// __restrict: the original tests nu_keyboard_device_flags before the *buttons
// store, so it knew the store cannot reach that global.
// FUNCTION: LEGOBATMAN 0x00523c30
i32 InputRemapClass::NuPadReadPS(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                 u8 *l1, u8 *l2, u8 *r1, u8 *r2,
                                 u32 *__restrict buttons, u8 *unknown,
                                 i32 *flags) {
  InputRemapClass *runtime = this;
  i32 valid = 0;
  if (PcInput_IsKeyboardPort(port) &&
      !runtime->devices[port].action_keys_active) {
    return 0;
  }
  if (!runtime->keyboard_polled) {
    if (nu_keyboard_owner.rescan_count > 0) {
      nu_keyboard_owner.rescan_timer =
          (f32)((f64)nu_keyboard_owner.rescan_timer - NuTimeGetFrameTime());
      if (nu_keyboard_owner.rescan_timer <= 0.0f) {
        nu_keyboard_owner.rescan_timer += nu_keyboard_owner.rescan_interval;
        --nu_keyboard_owner.rescan_count;
        nu_keyboard_owner.RescanDevices();
      }
    }
    if (!runtime->keyboard_polled) {
      runtime->keyboard_polled = 1;
      runtime->keyboard_state = nu_keyboard_owner.ReadKey();
    }
  }
  runtime->ReadMouse();
  CONTROLLERRESULTS *sample = &runtime->devices[port].sample;
  if (!(runtime->read_mask & (1u << port))) {
    runtime->read_mask |= 1u << port;
    valid = runtime->ReadJoyPad(port, &runtime->raw_sample);
    if ((runtime->action_mask & (1u << port)) && valid) {
      runtime->ScanPort(port);
    }
    runtime->RemapInputs(port, sample, valid, &runtime->raw_sample,
                         &runtime->mouse, &runtime->keyboard_state);
    if ((port == 10 || port == 12) && !runtime->keyboard_ui_override) {
      runtime->MapMouseToAnalogue(sample);
    }
    if (runtime->keyboard_ui_override && valid) {
      if (PcInput_IsKeyboardPort(port)) {
        sample->buttons = 0;
      }
      int player = g_pcInputUnk009d02a9;
      i32 linked = NuPadGetPort(player);
      if (port == linked || (linked == -1 && PcInput_IsKeyboardPort(port))) {
        sample->buttons = runtime->GetMenuKeys(port, sample->buttons);
      }
    }
  }
  *buttons = sample->buttons;
  if (PcInput_OutputEnabled()) {
    *lx = sample->analog[0];
    *ly = sample->analog[1];
    *rx = sample->analog[2];
    *ry = sample->analog[3];
    *l1 = sample->analog[4];
    *l2 = sample->analog[5];
    *r1 = sample->analog[6];
    *r2 = sample->analog[7];
  } else {
    *lx = 0x80;
    *ly = 0x80;
    *rx = 0x80;
    *ry = 0x80;
    *l1 = 0x80;
    *l2 = 0x80;
    *r1 = 0x80;
    *r2 = 0x80;
    *buttons = 0;
  }
  *unknown = 0;
  *flags = 0;
  return valid;
}

// FUNCTION: LEGOBATMAN 0x00523ea0
void CD3DInput::Initialize(HWND window, HINSTANCE instance) {
  DirectInput8Create(instance, DIRECTINPUT_VERSION, IID_IDirectInput8A,
                     (void **)&factory, NULL);
  factory->CreateDevice(GUID_SysMouse, &mouse, NULL);
  {
    DIDEVCAPS capabilities;
    capabilities.dwSize = sizeof(capabilities);
    mouse->GetCapabilities(&capabilities);
    if (capabilities.dwFlags & DIDC_ATTACHED) {
      mouse_axes = capabilities.dwAxes;
      mouse_buttons = capabilities.dwButtons;
      mouse->SetCooperativeLevel(window, DISCL_EXCLUSIVE | DISCL_FOREGROUND);
      mouse->SetDataFormat(&c_dfDIMouse2);
      DIPROPDWORD property;
      property.diph.dwHeaderSize = sizeof(property.diph);
      property.diph.dwSize = sizeof(property);
      property.diph.dwHow = DIPH_DEVICE;
      property.diph.dwObj = 0;
      property.dwData = DIPROPAXISMODE_ABS;
      mouse->SetProperty(DIPROP_AXISMODE, &property.diph);
      property.diph.dwSize = sizeof(property);
      property.diph.dwHeaderSize = sizeof(property.diph);
      property.diph.dwObj = 0;
      property.diph.dwHow = DIPH_DEVICE;
      property.dwData = 16;
      mouse->SetProperty(DIPROP_BUFFERSIZE, &property.diph);
      mouse->Acquire();
    } else {
      mouse_axes = 0;
      mouse_buttons = 0;
    }
  }
  g_inputRemap = new InputRemapClass;
  PcInput_EnableKeyboards(NULL, 0);
  IDirectInput8A *f = factory;
  PcXInputDeviceCount = 0;
  device_count = 0;
  f->EnumDevices(DI8DEVCLASS_KEYBOARD, DIEnumDevicesCallback, NULL,
                 DIEDFL_ATTACHEDONLY);
  factory->EnumDevices(DI8DEVCLASS_POINTER, DIEnumDevicesCallback, NULL,
                       DIEDFL_ATTACHEDONLY);
  factory->EnumDevices(DI8DEVCLASS_GAMECTRL, DIEnumDevicesCallback, NULL,
                       DIEDFL_ATTACHEDONLY);
  nu_keyboard_owner.rescan_interval = 0.2f;
  nu_keyboard_owner.rescan_timer = 0.2f;
  PcInputSelectedPort = -1;
  nu_keyboard_owner.rescan_count = 3;
}

// FUNCTION: LEGOBATMAN 0x00524070
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons,
                                u8 *unknown, i32 *flags) {
  if (g_inputRemap != 0) {
    return g_inputRemap->NuPadReadPS(port, lx, ly, rx, ry, l1, l2, r1, r2,
                                     buttons, unknown, flags);
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x005235c0
extern "C" char *PcInput_GetInputName(int pad, int ctrl, int a3, int a4) {
  g_inputRemap->MakeCtrlStringEx(pad, ctrl, g_pcInputName, a3, a4, 1, 1, "()");
  return g_pcInputName;
}

// FUNCTION: LEGOBATMAN 0x00523600
extern "C" i32 PcInput_GetCtrlInputString(int pad, int ctrl, char *out) {
  InputRemapClass *remap = g_inputRemap;
  if (pad < 0)
    pad = 0;
  pad = NuPadGetPort(pad);
  if (ctrl >= 0)
    return remap->MakeCtrlStringEx(pad, ctrl, out, 0, 0, 1, 1, "()");
  *out = 0;
  return 0;
}

struct PcLoadDevice {
  i32 kind;
  u8 unknown_004[0x178];
};

// FUNCTION: LEGOBATMAN 0x00523650
extern "C" void PcInputLoadPlayerConfigs(i32 player) {
  InputRemapClass *runtime = g_inputRemap;
  KNOWNJOYPADMAPPINGS config;
  for (i32 port = 0; port < 14; ++port) {
    i32 owner = NuPadGetPlayer(port);
    if (runtime->devices[port].kind != 0 && (owner == -1 || owner == player)) {
      KNOWNJOYPADMAPPINGS *found =
          runtime->FindKnownCTRLMappingsVariation(3, port, player);
      if (found == NULL) {
        found = runtime->FindKnownCTRLMappingsVariation(3, port, -1);
        if (found == NULL) {
          continue;
        }
        runtime->InitCTRLMappingsVariationWithMapping(found, port, player, 1,
                                                      player);
        runtime->ReGenMappingStorage(port, &config, 1, player, player);
        runtime->UpdateMappingInList((KNOWNJOYPADMAPPINGS *)runtime->primary,
                                     64, &config);
        runtime->SaveGlobalKnownMappings();
        runtime->InitCTRLMappingsVariationWithMapping(&config, port, player, 0,
                                                      -1);
      }
      NuPadMapPlayerToPort(player, port);
      NuPadSetConnected(port, 1);
      return;
    }
  }
}

struct PCSettingsView {
  char pad0[0x456];
  bool flag456;
  char pad457;
  bool flag458;
  void SetFlag(bool v);
};

struct PcSettings {
  i32 f0;           // 0x0
  char path[0x400]; // 0x4
  union {
    const char *p404; // 0x404
    void *p404_404;   // 0x404
  };
  u8 f408; // 0x408
  u8 pad409[0x40c - 0x409];
  i32 f40c; // 0x40c
  i32 f410; // 0x410
  i32 f414; // 0x414
  i32 f418; // 0x418
  i32 f41c; // 0x41c
  i32 f420; // 0x420
  i32 f424; // 0x424
  u8 f428;  // 0x428
  u8 pad429[0x42c - 0x429];
  i32 f42c; // 0x42c
  i32 f430; // 0x430
  i32 f434; // 0x434
  u8 f438;  // 0x438
  u8 f439;  // 0x439
  u8 pad43a[0x43c - 0x43a];
  i32 f43c; // 0x43c
  i32 f440; // 0x440
  i32 f444; // 0x444
  i32 f448; // 0x448
  u8 f44c;  // 0x44c
  u8 pad44d[0x450 - 0x44d];
  i32 f450; // 0x450
  u8 f454;  // 0x454
  u8 f455;  // 0x455
  u8 f456;  // 0x456
  u8 f457;  // 0x457
  u8 f458;  // 0x458
  u8 f459;  // 0x459
  u8 f45a;  // 0x45a
  u8 pad45b[0x45c - 0x45b];
  i32 f45c; // 0x45c
  i32 f460; // 0x460
  u8 f464;  // 0x464
  u8 pad465[0x468 - 0x465];
  i32 f468; // 0x468
  i32 f46c; // 0x46c
  u8 f470;  // 0x470
  u8 f471;  // 0x471
  u8 f472;  // 0x472
  u8 f473;  // 0x473
  u8 f474;  // 0x474
  u8 f475;  // 0x475
  u8 f476;  // 0x476
  u8 f477;  // 0x477
  u8 f478;  // 0x478
  u8 f479;  // 0x479
  u8 f47a;  // 0x47a
  u8 f47b;  // 0x47b
  u8 f47c;  // 0x47c
  u8 f47d;  // 0x47d
  u8 f47e;  // 0x47e
  u8 pad47f[0x480 - 0x47f];
  i32 f480; // 0x480
  i32 f484; // 0x484
  u8 f488;  // 0x488
  u8 pad489[0x48c - 0x489];
  i32 f48c; // 0x48c
  u8 f490;  // 0x490
  u8 pad491[0x494 - 0x491];
  void SetV(i32 v);
  void Validate();
  void FUN_00524140();
  void FUN_00524330();
  void FUN_00524df0();
  PcSettings();
  void FUN_00524d80(void *a, bool b, u8 c);
};
extern i32 pc_aspect_mode;
extern i32 g_unk00adf658;

struct Unk_00524100_s {
  u8 unk_00[0x47b];
  u8 value; // 0x47b
  u8 Get();
};

// FUNCTION: LEGOBATMAN 0x00524100
u8 Unk_00524100_s::Get() { return value; }

struct Unk_00524110_s {
  u8 unk_00[0x608];
  i32 value; // 0x608
  i32 *Get();
};

// FUNCTION: LEGOBATMAN 0x00524110
i32 *Unk_00524110_s::Get() { return &value; }

struct Unk_00524120_s {
  u8 unk_00[0x470];
  u8 value; // 0x470
  u8 Get(i32 mode);
};

// FUNCTION: LEGOBATMAN 0x00524120
u8 Unk_00524120_s::Get(i32 mode) {
  u8 result = 1;
  if (mode == 2)
    result = value;
  return result;
}

// FUNCTION: LEGOBATMAN 0x005246d0
void PcSettings::SetV(i32 v) {
  f430 = v;
  i32 t = pc_aspect_mode;
  if (t == 3)
    t = g_d3dCoreGrab.nominal_aspect2;
  g_unk00adf658 = t;
}

// FUNCTION: LEGOBATMAN 0x00524700
void PCSettingsView::SetFlag(bool v) {
  flag456 = v;
  if (!v)
    flag458 = v;
}

// FUNCTION: LEGOBATMAN 0x00524720
void PCSettingsManager::xReadFileVersion(NUFPAR *parser) {
  g_PCSettings.file_version = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524740
void PCSettingsManager::xReadScreenWidth(NUFPAR *parser) {
  g_PCSettings.screen_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524760
void PCSettingsManager::xReadScreenHeight(NUFPAR *parser) {
  g_PCSettings.screen_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524780
void PCSettingsManager::xReadWindowWidth(NUFPAR *parser) {
  g_PCSettings.window_width = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247a0
void PCSettingsManager::xReadWindowHeight(NUFPAR *parser) {
  g_PCSettings.window_height = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247c0
void PCSettingsManager::xReadWindowLeft(NUFPAR *parser) {
  g_PCSettings.window_left = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005247e0
void PCSettingsManager::xReadWindowTop(NUFPAR *parser) {
  g_PCSettings.window_top = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524800
void PCSettingsManager::xReadScreenRefreshRate(NUFPAR *parser) {
  g_PCSettings.screen_refresh_rate = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524820
void PCSettingsManager::xReadVerticalSync(NUFPAR *parser) {
  g_PCSettings.vertical_sync = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524840
void PCSettingsManager::xReadFSAA(NUFPAR *parser) {
  g_PCSettings.fsaa = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524860
void PCSettingsManager::xReadWidescreen(NUFPAR *parser) {
  g_PCSettings.widescreen = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524880
void PCSettingsManager::xReadTextureQuality(NUFPAR *parser) {
  g_PCSettings.texture_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x005248a0
void PCSettingsManager::xReadForceMultithreadedD3D(NUFPAR *parser) {
  g_PCSettings.force_multithreaded_d3_d = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248c0
void PCSettingsManager::xReadIgnoreVendorPresets(NUFPAR *parser) {
  g_PCSettings.ignore_vendor_presets = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005248e0
void PCSettingsManager::xReadSFXVolume(NUFPAR *parser) {
  g_PCSettings.sfxvolume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524900
void PCSettingsManager::xReadMusicVolume(NUFPAR *parser) {
  g_PCSettings.music_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524920
void PCSettingsManager::xReadMasterVolume(NUFPAR *parser) {
  g_PCSettings.master_volume = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524940
void PCSettingsManager::xReadMusicEnabled(NUFPAR *parser) {
  g_PCSettings.music_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524960
void PCSettingsManager::xReadMouseSensitivity(NUFPAR *parser) {
  g_PCSettings.mouse_sensitivity = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524980
void PCSettingsManager::xReadInvertY(NUFPAR *parser) {
  g_PCSettings.invert_y = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249a0
void PCSettingsManager::xReadVibration(NUFPAR *parser) {
  g_PCSettings.vibration = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249c0
void PCSettingsManager::xReadBloomEnabled(NUFPAR *parser) {
  g_PCSettings.bloom_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x005249e0
void PCSettingsManager::xReadDofEnabled(NUFPAR *parser) {
  g_PCSettings.dof_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a00
void PCSettingsManager::xReadDesiredShadowMethod(NUFPAR *parser) {
  g_PCSettings.desired_shadow_method = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a20
void PCSettingsManager::xReadShadowsEnabled(NUFPAR *parser) {
  g_PCSettings.shadows_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a40
void PCSettingsManager::xReadDesiredDynamicLightQuality(NUFPAR *parser) {
  g_PCSettings.desired_dynamic_light_quality = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524a60
void PCSettingsManager::xReadSpeedBlurEnabled(NUFPAR *parser) {
  g_PCSettings.speed_blur_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524a80
void PCSettingsManager::xReadProcessColourEnabled(NUFPAR *parser) {
  g_PCSettings.process_colour_enabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524aa0
void PCSettingsManager::xReadEdgeAAEnabled(NUFPAR *parser) {
  g_PCSettings.edge_aaenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ac0
void PCSettingsManager::xReadSSAOEnabled(NUFPAR *parser) {
  g_PCSettings.ssaoenabled = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524ae0
void PCSettingsManager::xReadAllowVendorExtensions(NUFPAR *parser) {
  g_PCSettings.allow_vendor_extensions = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b00
void PCSettingsManager::xReadUseHires(NUFPAR *parser) {
  g_PCSettings.use_hires = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b20
void PCSettingsManager::xReadUseHiresPending(NUFPAR *parser) {
  g_PCSettings.use_hires_pending = NuFParGetIntRDP(parser) > 0;
}

// FUNCTION: LEGOBATMAN 0x00524b40
void PCSettingsManager::xReadForceShaderModel(NUFPAR *parser) {
  g_PCSettings.force_shader_model = NuFParGetIntRDP(parser);
}

// FUNCTION: LEGOBATMAN 0x00524b60
i32 Unk_00524b60(NUFPAR *parser) { return NuFParGetIntRDP(parser); }

// Keeps the header-static copies above alive until their real callers are
// matched.
void Unk_InlineUser_pcsettingsmanager_unk(f32 *v, f32 a, i32 i) {
  NuVec4Set(v, a, a, a, a);
}

extern u8 g_unk0094c0bb;

// FUNCTION: LEGOBATMAN 0x00524b70
void PcSettings::Validate() {
  if (f40c <= 0)
    f40c = g_d3dCoreGrab.desktop_mode.Width;
  if (f410 <= 0)
    f410 = g_d3dCoreGrab.desktop_mode.Height;
  if (f414 <= 0)
    f414 = f40c;
  if (f418 <= 0)
    f418 = f410;
  if (f424 < 0)
    f424 = g_d3dCoreGrab.desktop_mode.RefreshRate;
  if (f42c < 0 || f42c >= 5)
    f42c = 0;
  if (f430 < 0 || f430 > 3)
    f430 = 3;
  if (f434 < 0 || f434 >= 2)
    f434 = 1;
  if (f440 < 0 || f440 > 10)
    f440 = 10;
  if (f444 < 0 || f444 > 10)
    f444 = 10;
  if (f448 < 0 || f448 > 10)
    f448 = 10;
  if (f45c < 0 || f45c >= 3)
    f45c = 2;
  if (f460 < 0 || f460 >= 3)
    f460 = 2;
  if (f468 < 0 || f468 >= 3)
    f468 = 2;
  if (f46c < 0 || f46c >= 3)
    f46c = 2;
  if (f480 < 0 || f480 > 3)
    f480 = 0;
}

// FUNCTION: LEGOBATMAN 0x00524ce0
void FUN_00524ce0(void) { ((PcSettings *)&g_PCSettings)->FUN_00524330(); }

// FUNCTION: LEGOBATMAN 0x00524cf0
extern "C" i32 PCSettingsUseHires(void) { return g_unk0094c0bb != 0; }

#include <string.h>

void PcCreateUserFolder(char *path);

// FUNCTION: LEGOBATMAN 0x00524d00
PcSettings::PcSettings() {
  f0 = -1;
  f43c = 1;
  f408 = 0;
  f475 = 0;
  f477 = 0;
  f479 = 0;
  f488 = 0;
  f48c = 0;
  f490 = 0;
  f456 = 1;
  f458 = 1;
  f459 = 1;
  f470 = 1;
  f471 = 1;
  f473 = 1;
  f47d = 1;
  f484 = 0x5a;
  FUN_00524140();
}

// FUNCTION: LEGOBATMAN 0x00524d80
void PcSettings::FUN_00524d80(void *a, bool b, u8 c) {
  f408 = c;
  if (!c) {
    PcCreateUserFolder(path);
    strcat(path, "pcconfig.txt");
  }
  p404_404 = a;
  f47e = b;
  FUN_00524140();
}

#include "../nu2api/nucore/nustring.h"
#include "../nu2api/nufile/nufpar.h"

// GLOBAL: LEGOBATMAN 0x0094ba60
extern char g_pcConfigKeywords[];

// GLOBAL: LEGOBATMAN 0x0094bb90
i32 g_unk0094bb90 = 2; // config file version

// Writes the settings back to the config file (and the Hires registry value).
// FUNCTION: LEGOBATMAN 0x00524330
void PcSettings::FUN_00524330() {
  char buf[0x100];
  HKEY key;
  i32 value;
  FILE *fp;
  if (f408 != 0)
    return;
  fp = fopen(path, "w");
  if (fp == 0)
    return;
  fprintf(fp, "FileVersion                 %d\n", g_unk0094bb90);
  fprintf(fp, "ScreenWidth                 %d\n", f40c);
  fprintf(fp, "ScreenHeight                %d\n", f410);
  fprintf(fp, "WindowWidth                 %d\n", f414);
  fprintf(fp, "WindowHeight                %d\n", f418);
  fprintf(fp, "WindowLeft                  %d\n", f41c);
  fprintf(fp, "WindowTop                   %d\n", f420);
  fprintf(fp, "ScreenRefreshRate           %d\n", f424);
  fprintf(fp, "VerticalSync                %d\n", f428);
  fprintf(fp, "FSAA                        %d\n", f42c);
  fprintf(fp, "Widescreen                  %d\n", f430);
  fprintf(fp, "TextureQuality              %d\n", f434);
  fprintf(fp, "ForceMultithreadedD3D       %d\n", f438);
  fprintf(fp, "IgnoreVendorPresets         %d\n", f439);
  fprintf(fp, "SFXVolume                   %d\n", f440);
  fprintf(fp, "MusicVolume                 %d\n", f444);
  fprintf(fp, "MasterVolume                %d\n", f448);
  fprintf(fp, "MusicEnabled                %d\n", f44c != 0);
  fprintf(fp, "MouseSensitivity            %d\n", f450);
  fprintf(fp, "InvertY                     %d\n", f454);
  fprintf(fp, "Vibration                   %d\n", f455);
  fprintf(fp, "BloomEnabled                %d\n", f457 != 0);
  fprintf(fp, "DofEnabled                  %d\n", f45a != 0);
  fprintf(fp, "DesiredShadowMethod         %d\n", f460);
  fprintf(fp, "ShadowsEnabled              %d\n", f464 != 0);
  fprintf(fp, "DesiredDynamicLightQuality  %d\n", f46c);
  fprintf(fp, "SpeedBlurEnabled            %d\n", f472 != 0);
  fprintf(fp, "ProcessColourEnabled        %d\n", f474 != 0);
  fprintf(fp, "EdgeAAEnabled               %d\n", f476 != 0);
  fprintf(fp, "SSAOEnabled                 %d\n", f478 != 0);
  fprintf(fp, "AllowVendorExtensions       %d\n", f47a != 0);
  fprintf(fp, "UseHires                    %d\n", f47b != 0);
  fprintf(fp, "UseHiresPending             %d\n", f47c != 0);
  fprintf(fp, "ForceShaderModel            %d\n", f480);
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 2, &key) == 0) {
      value = f47c != 0;
      RegSetValueExA(key, "Hires", 0, 4, (const unsigned char *)&value, 4);
      RegCloseKey(key);
    }
  }
  fclose(fp);
}

// FUNCTION: LEGOBATMAN 0x00524df0
void PcSettings::FUN_00524df0() {
  char buf[0x104];
  HKEY key;
  unsigned long size;
  u32 value;
  NUFPAR *fp;
  if (f408 != 0)
    return;
  fp = NuFParCreate(path);
  if (fp == 0) {
    NuFileGetAppDirectory(buf);
    strcat(buf, "pcconfig.txt");
    fp = NuFParCreate(buf);
    if (fp == 0) {
      FUN_00524140();
      FUN_00524330();
      return;
    }
  }
  NuFParPushCom(fp, (nufpcomjmp_s *)g_pcConfigKeywords);
  NuFParGetLine(fp);
  while (*fp->line_buf != 0) {
    NuFParGetWord(fp);
    NuFParInterpretWord(fp);
    NuFParGetLine(fp);
  }
  NuFParDestroy((NuPadUnk006dd5b0 *)fp);
  if (f47c != f47b)
    f47b = f47c;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  Validate();
}

// FUNCTION: LEGOBATMAN 0x00524140
void PcSettings::FUN_00524140() {
  char buf[0x100];
  HKEY key;
  unsigned long size;
  i32 value;
#ifdef LB1_GOG // GOG's defaults stop at 1024x768
  f40c = (u32)g_d3dCoreGrab.desktop_mode.Width > 1024
             ? 1024
             : g_d3dCoreGrab.desktop_mode.Width;
  f410 = (u32)g_d3dCoreGrab.desktop_mode.Width > 1024
             ? 768
             : g_d3dCoreGrab.desktop_mode.Height;
  f414 = 1024;
  f418 = 768;
#else
  struct Res {
    i32 w, h;
  };
  f40c = g_d3dCoreGrab.desktop_mode.Width;
  f410 = g_d3dCoreGrab.desktop_mode.Height;
  *(Res *)&f414 = *(Res *)&f40c;
#endif
  f41c = 0;
  f420 = 0;
  f424 = g_d3dCoreGrab.desktop_mode.RefreshRate;
  f428 = 0;
  f42c = 0;
  f430 = g_d3dCoreGrab.DetermineNominalAspectRatio(
      g_d3dCoreGrab.desktop_mode.Width, g_d3dCoreGrab.desktop_mode.Height);
  f440 = 10;
  f448 = 10;
  f450 = 10;
  f434 = 1;
  f438 = 0;
  f439 = 0;
  f43c = 1;
  f444 = 8;
  f44c = 1;
  f454 = 0;
  f455 = 0;
  f457 = 1;
  f45a = 1;
  f45c = 2;
  f460 = 2;
  f464 = 1;
  f468 = 2;
  f46c = 2;
  f472 = 1;
  f474 = 1;
  f476 = 0;
  f478 = 0;
  f47a = 1;
  f47b = 1;
  f47c = 1;
  if (p404 != 0 && f47e != 0) {
    NuStrCpy(buf, "SOFTWARE\\");
    NuStrCat(buf, p404);
    if (RegOpenKeyExA((HKEY)0x80000001, buf, 0, 1, &key) == 0) {
      size = 4;
      if (RegQueryValueExA(key, "Hires", 0, 0, (unsigned char *)&value,
                           &size) == 0) {
        f47b = value == 1;
        f47c = value == 1;
      }
      RegCloseKey(key);
    }
  }
  f480 = 0;
}

// FUNCTION: LEGOBATMAN 0x00524fc0
static __declspec(noinline) void FUN_00524fc0(f32 *out, f32 x, f32 y, f32 z,
                                              f32 w) {
  out[0] = x;
  out[1] = y;
  out[2] = z;
  out[3] = w;
}

// Keeps FUN_00524fc0 alive and static until its caller is in this file.
void Unk_InlineUser_00524fc0(f32 *out, const f32 *v) {
  FUN_00524fc0(out, v[0], v[1], v[2], v[3]);
}

// FUNCTION: LEGOBATMAN 0x00524fe0
void Unk_00524fe0(void) {}

// GLOBAL: LEGOBATMAN 0x0094aa98
char **g_unk0094aa98 = (char **)&g_unk00946ca0;
