// A job, from its user's side. The file's name is made up.

#include "nustreamprocess.h"

#include <string.h>

#pragma optimize("", off)
#pragma inline_depth(0)
#include "../nucore/nuvuvec_consts.h"

// FUNCTION: LEGOBATMAN 0x00590950
NuStreamProcessJob::NuStreamProcessJob() { InitializeFirst(); }

// FUNCTION: LEGOBATMAN 0x00590970
NuStreamProcessJob *NuStreamProcessJob::Create(u32 key) {
  return NuStreamProcessManager::CreateJob(key);
}

// FUNCTION: LEGOBATMAN 0x00590990
void NuStreamProcessJob::Destroy() {
  NuStreamProcessManager::RegisterAvailableJob(this);
}

// FUNCTION: LEGOBATMAN 0x005909b0
void NuStreamProcessJob::Run() {
  if (sync_first) {
    NuStreamProcessManager::SubmitSyncCommand();
  }
  NuStreamProcessManager::Submit(this);
}

// ATL's template. Its i32 body is written out below, because the compiler takes
// the optimize pragma for a template instance from the end of the file.
template <typename N> N AtlAlignUp(N n, u32 nAlign);
template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign);

// FUNCTION: LEGOBATMAN 0x005909e0
void NuStreamProcessJob::AddArgument(const void *a, u32 b, u32 c,
                                     const void *src, u32 size, bool f,
                                     bool g) {
  _NuStreamProcessArgument *block;
  i32 ident;
  NuStreamProcessPacket *chunk;
  chunk = &packets[num_arguments];
  ident = b;
  block = arguments[num_arguments];
  if (same_binary == 0) {
    chunk->header_size = AtlAlignUp<i32>(0x40, 0x10);
    block->data = 0;
    block->next_offset = 0;
    block->f34 = f;
    block->f38 = g;
    chunk->data = (char *)block + chunk->header_size;
    chunk->data_size = AtlAlignUp<i32>(size, 0x10);
    if (num_arguments != 0) {
      arguments[num_arguments - 1]->next_offset =
          (char *)block - (char *)arguments[num_arguments - 1];
    }
    arguments[num_arguments] = block;
    end = (char *)arguments[num_arguments] + chunk->header_size +
          chunk->data_size;
    if (num_arguments + 1 < NUSPJOB_MAX_ARGUMENTS) {
      arguments[num_arguments + 1] = (_NuStreamProcessArgument *)end;
    }
  }
  block->f28 = 0;
  block->f30 = c;
  block->size = ident;
  block->source = (iptr)a;
  block->local_offset = chunk->header_size;
  if (src != 0) {
    memcpy(chunk->data, src, size);
  }
  num_arguments++;
}

// FUNCTION: LEGOBATMAN 0x00590b70
template <> i32 AtlAlignUp<i32>(i32 n, u32 nAlign) {
  return (i32)((n + (nAlign - 1)) & ~(i32)(nAlign - 1));
}

// The header's, this file's copy.
// FUNCTION: LEGOBATMAN 0x00590b90
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);
