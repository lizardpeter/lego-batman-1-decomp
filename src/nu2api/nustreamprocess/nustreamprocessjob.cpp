// A job, from the job system's side. The file's name is made up.

#include "nustreamprocess.h"

#pragma optimize("", off)
#pragma inline_depth(0)
#include "../nucore/nuvuvec_consts.h"

// FUNCTION: LEGOBATMAN 0x00590610
void NuStreamProcessJob::Initialize() {
  InitializeFirst();
  binary = 0;
  same_binary = 0;
  arguments[0] = (_NuStreamProcessArgument *)argument_data;
}

// FUNCTION: LEGOBATMAN 0x00590650
void NuStreamProcessJob::InitializeFirst() {
  is_control = 0;
  sync_first = 0;
  num_arguments = 0;
  fac = 0;
}

// FUNCTION: LEGOBATMAN 0x00590680
void NuStreamProcessJob::SetToControlJob() {
  is_control = 1;
  SetBinary(NuStreamProcessManager::GetBinary(0)->id);
}

// FUNCTION: LEGOBATMAN 0x005906b0
void NuStreamProcessJob::SetBinary(u32 key) {
  same_binary = (binary && binary->id == key) ? 1 : 0;
  if (!same_binary) {
    binary = NuStreamProcessManager::GetBinaryById(key);
    do {
    } while (0);
  }
  fa8 = 0;
  fb0 = 0;
  local_store_size = 0x40000;
}

// FUNCTION: LEGOBATMAN 0x00590750
u32 GetJobArguments(_NuStreamProcessArgument **&dst,
                    const NuStreamProcessJob *obj) {
  dst = (_NuStreamProcessArgument **)obj->GetArguments();
  u32 n = obj->GetNumArguments();
  for (u32 i = 0; i < n; i++) {
    dst[i]->data = (i32)dst[i]->source;
    if (dst[i]->local_offset) {
      dst[i]->local_offset = dst[i]->local_offset + (iptr)dst[i];
    }
  }
  return n;
}

// FUNCTION: LEGOBATMAN 0x005907f0
_NuStreamProcessArgument *const *NuStreamProcessJob::GetArguments() const {
  return &arguments[0];
}

// FUNCTION: LEGOBATMAN 0x00590810
u32 NuStreamProcessJob::GetNumArguments() const { return num_arguments; }

// FUNCTION: LEGOBATMAN 0x00590830
void NuStreamProcessJob::ResolvePacketInfo() {
  i32 unused = 0;
  for (u32 i = 0; i < GetNumArguments(); i++) {
    _NuStreamProcessArgument *item = arguments[i];
    item->address = item->size;
    item->address_2 = item->address;
    item->f2c = 1;
    item->index = i;
  }
}

// FUNCTION: LEGOBATMAN 0x005908a0
void NuStreamProcessJob::ExecuteHere(i32 destroy) {
  _NuStreamProcessArgument **p[1];
  if (!is_control) {
    ResolvePacketInfo();
  }
  u32 n = GetJobArguments(p[0], this);
  SetStatus(NUSPJOB_RUNNING);
  GetBinary()->run(p[0], n);
  SetStatus(NUSPJOB_FINISHED);
  NuStreamProcessManager::NotifyJobFinished();
  if (destroy) {
    Destroy();
  }
}

// The header's, this file's copy.
// FUNCTION: LEGOBATMAN 0x00590920
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);
