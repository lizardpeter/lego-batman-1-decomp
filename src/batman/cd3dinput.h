#pragma once

// The owner of the DirectInput objects. The class, its methods and the object
// have their Mac names; the field names are made up.

#include "../nu2api/nucore/common.h"
#include <windows.h>

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <dinput.h>

class CD3DInput {
public:
  f32 rescan_interval;            // 0x00
  i32 rescan_count;               // 0x04
  f32 rescan_timer;               // 0x08
  i32 device_count;               // 0x0c
  u8 device_present[16];          // 0x10
  IDirectInputDevice8A *mouse;    // 0x20
  IDirectInputDevice8A *keyboard; // 0x24
  i32 poll_status;                // 0x28
  i32 key_count;                  // 0x2c
  IDirectInput8A *factory;        // 0x30
  i32 mouse_axes;                 // 0x34
  i32 mouse_buttons;              // 0x38
  i32 mouse_cooperative;          // 0x3c
  bool mouse_enabled;             // 0x40

  CD3DInput();
  ~CD3DInput();
  void ResetDetectionTimer(f32 interval, i32 count);
  i32 GetMouseCaps(i32 *axes, i32 *buttons);
  i32 SetMouseExclusive(i32 value);
  DIMOUSESTATE2 *ReadMouse();
  void SetMouseEnabled(bool enabled);
  void ReInitialize();
  i32 MouseExist();
  i32 KeyboardExist();
  u8 *ReadKey();
  void Release();
  void RescanDevices();
  IDirectInput8A *GetFactory();
  void Initialize(HWND window, HINSTANCE instance);
};

// GLOBAL: LEGOBATMAN 0x009d0888
extern CD3DInput nu_keyboard_owner;
