#pragma once

#include "../../nu2api/nucore/common.h"

struct SwScene;

struct SwInstance {
  u8 pad0[0x58];
  SwScene *scene;
  SwScene *saved_scene;
  u8 pad60[0x88 - 0x60];
  i32 pad_bits : 28;
  i32 active_stream_buffer : 1;
  u8 pad8c[0xbc - 0x8c];
  SwScene *stream_buffers[2];
};
