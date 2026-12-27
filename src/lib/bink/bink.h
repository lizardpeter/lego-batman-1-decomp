// The part of RAD's Bink video library that the game uses, from its calls: the
// game's makers had RAD's own bink.h. The library is in binkw32.dll.
#ifndef BINK_H
#define BINK_H

#include "../../nu2api/nucore/common.h"

// The handle, as far as the game reads it.
struct FMVBINK_s {
  u32 width;  // 0x00
  u32 height; // 0x04
  u32 frames; // 0x08
  u32 frame;  // 0x0c
  u8 pad010[0x34 - 0x10];
  struct {
    i32 x, y, w, h;
  } rects[8]; // 0x34, FrameRects
  u8 pad0b4[0xd0 - 0xb4];
  u32 num_tracks; // 0xd0
  u8 pad0d4[0x250 - 0xd4];
  u32 *track_ids; // 0x250
};

extern "C" {
__declspec(dllimport) void __stdcall BinkSetVolume(FMVBINK_s *bink, u32 track,
                                                   i32 volume);
__declspec(dllimport) void __stdcall BinkClose(FMVBINK_s *bink);
__declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(FMVBINK_s *bink,
                                                             void *buffers);
__declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(FMVBINK_s *bink,
                                                              void *buffers);
__declspec(dllimport) void __stdcall BinkPause(FMVBINK_s *bink, i32 pause);
__declspec(dllimport) void __stdcall BinkGoto(FMVBINK_s *bink, u32 frame,
                                              i32 flags);
__declspec(dllimport) i32 __stdcall BinkDoFrame(FMVBINK_s *bink);
__declspec(dllimport) i32 __stdcall BinkShouldSkip(FMVBINK_s *bink);
__declspec(dllimport) void __stdcall BinkNextFrame(FMVBINK_s *bink);
__declspec(dllimport) i32 __stdcall BinkWait(FMVBINK_s *bink);
__declspec(dllimport) u32 __stdcall BinkGetRects(FMVBINK_s *bink, u32 flags);
__declspec(dllimport) i32 __stdcall BinkCopyToBuffer(FMVBINK_s *bink,
                                                     void *dest, i32 pitch,
                                                     u32 height, u32 x, u32 y,
                                                     u32 flags);
__declspec(dllimport)
i32 __stdcall BinkCopyToBufferRect(FMVBINK_s *bink, void *dest, i32 pitch,
                                   u32 height, u32 x, u32 y, u32 src_x,
                                   u32 src_y, u32 src_w, u32 src_h, u32 flags);
}

#endif
