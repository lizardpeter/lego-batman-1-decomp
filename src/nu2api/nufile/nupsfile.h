#pragma once
// Platform file layer (nufile/pc/nufile_ps_unk.cpp; Open is in
// nucore/pc/nufile_pc.cpp). C linkage: nupad_gen.cpp's callers need it.

#include "../nucore/common.h"

extern "C" i32 NuPSFileOpen(char *path, i32 mode);
extern "C" i32 NuPSFileClose(iptr fh);
extern "C" i32 NuPSFileRead(iptr fh, void *buf, i32 size);
extern "C" i32 NuPSFileWrite(iptr fh, void *buf, i32 size);
extern "C" i64 NuPSFileLSeek(iptr fh, i64 offset, i32 whence);
