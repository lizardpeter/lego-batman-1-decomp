// The job system's part that all platforms share. The file's name is made up.
// Built without optimization in the original, as the other files here.

#include "nustreamprocess.h"

#include "../nucore/nuthread.h"
#include <stdio.h>

#pragma optimize("", off)
#pragma inline_depth(0)
#include "../nucore/nuvuvec_consts.h"

u32 NuStreamProcessManager::m_uiNumRegisteredBinaries;
u8 NuStreamProcessManager::m_bIsInitialized;
NuStreamProcessBinary NuStreamProcessManager::m_aRegisteredBinaries[16];

// Where GetBinaryById found the last one.
// GLOBAL: LEGOBATMAN 0x00a374a0
static u32 last_found;

// FUNCTION: LEGOBATMAN 0x0058f670
u32 NuUtilNameToHash(const char *name) {
  u32 h = 0x811c9dc5;
  const u32 prime = 0x199933;
  while (*name) {
    h ^= *name;
    h *= prime;
    name++;
  }
  return h;
}

// FUNCTION: LEGOBATMAN 0x0058f6c0
void NuStreamProcessManagerInit(u32 num_threads) {
  NuStreamProcessManager::Initialize(num_threads);
}

// FUNCTION: LEGOBATMAN 0x0058f6e0
i32 NuStreamProcessManagerExit(void) {
  return NuStreamProcessManager::Shutdown();
}

// FUNCTION: LEGOBATMAN 0x0058f6f0
NuStreamProcessBinary *NuStreamProcessManager::GetBinaryById(u32 id) {
  for (u32 i = 0; i < m_uiNumRegisteredBinaries; i++) {
    u32 idx = (last_found + i) % m_uiNumRegisteredBinaries;
    if (id == m_aRegisteredBinaries[idx].id) {
      last_found = idx;
      return &m_aRegisteredBinaries[idx];
    }
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058f760
NuStreamProcessBinary *NuStreamProcessManager::GetBinary(u32 index) {
  do {
  } while (0);
  return &m_aRegisteredBinaries[index];
}

// FUNCTION: LEGOBATMAN 0x0058f780
void NuStreamProcessManager::RegisterAvailableJob(NuStreamProcessJob *job) {
  if (m_oSingleton.first_available == 0) {
    m_oSingleton.last_available = job;
    m_oSingleton.first_available = m_oSingleton.last_available;
  } else {
    m_oSingleton.last_available->next = job;
    m_oSingleton.last_available = job;
  }
  job->SetStatus(NUSPJOB_AVAILABLE);
  job->next = 0;
}

// FUNCTION: LEGOBATMAN 0x0058f7e0
void NuStreamProcessJob::SetStatus(i32 status) {
  *(i32 *)GetStatusAddress() = status;
}

// FUNCTION: LEGOBATMAN 0x0058f800
char *NuStreamProcessJob::GetStatusAddress() { return &status; }

// FUNCTION: LEGOBATMAN 0x0058f820
void NuStreamProcessManager::InitializeJobsPool() {
  first_available = 0;
  last_available = 0;
  for (u32 i = 0; i < NUSPMANAGER_NUM_JOBS; i++) {
    jobs[i].Initialize();
    RegisterAvailableJob(&jobs[i]);
  }
}

// FUNCTION: LEGOBATMAN 0x0058f8a0
void NuStreamProcessManager::DebugPrintJobStatuses() {
  // /Od assigns stack slots by name: keep these names.
  i32 a, n, active, b, idle;
  a = 0;
  b = 0;
  active = 0;
  idle = 0;
  n = 0;
  for (u32 index = 0; index < NUSPMANAGER_NUM_JOBS; index++) {
    a += Get()->commands[index].NumJobsWithStatus(NUSPJOB_NOT_SUBMITTED, false);
    b += Get()->commands[index].NumJobsWithStatus(NUSPJOB_WAITING, false);
    active += Get()->commands[index].NumJobsWithStatus(NUSPJOB_RUNNING, false);
    idle += Get()->commands[index].NumJobsWithStatus(NUSPJOB_FINISHED, false);
  }
  n = a + b + active + idle + n;
  Get();
  printf("[%u] Jobs: not submitted [%u] waiting [%u] running [%u] finished "
         "[%u] total [%u] (%u wait-cycles)\n",
         GetNumJobsSubmitted(), a, b, active, idle, n,
         (i32)m_oSingleton.num_waits);
}

// FUNCTION: LEGOBATMAN 0x0058f9a0
i32 NuStreamProcessManager::GetNumJobsSubmitted() {
  return m_oSingleton.num_submitted;
}

// FUNCTION: LEGOBATMAN 0x0058f9b0
NuStreamProcessManager *NuStreamProcessManager::Get() { return &m_oSingleton; }

// FUNCTION: LEGOBATMAN 0x0058f9c0
i32 NuStreamProcessManager::NumJobsWithStatus(_NuStreamProcessJobStatus value,
                                              bool invert) {
  i32 sum = 0;
  for (u32 i = 0; i < NUSPMANAGER_NUM_JOBS; i++) {
    sum += Get()->commands[i].NumJobsWithStatus(value, invert);
  }
  return sum;
}

// FUNCTION: LEGOBATMAN 0x0058fa10
NuStreamProcessJob *NuStreamProcessManager::CreateJob() {
  NuStreamProcessJob *o = 0;
  NuThreadCriticalSectionBegin(m_oSingleton.critical_section);
  o = m_oSingleton.first_available;
  m_oSingleton.first_available = o->next;
  o->InitializeFirst();
  return o;
}

// FUNCTION: LEGOBATMAN 0x0058fa50
NuStreamProcessJob *NuStreamProcessManager::CreateJob(u32 key) {
  NuStreamProcessJob *o = CreateJob();
  o->SetBinary(key);
  return o;
}

// FUNCTION: LEGOBATMAN 0x0058fa70
void NuStreamProcessCommandInfo::Set(CommandType a, NuStreamProcessJob *b) {
  if (job) {
    job->Destroy();
  }
  type = a;
  job = b;
}

// FUNCTION: LEGOBATMAN 0x0058fab0
i32 NuStreamProcessCommandInfo::NumJobsWithStatus(
    _NuStreamProcessJobStatus value, bool invert) const {
  i32 result = 0;
  if (job == 0) {
    return 0;
  }
  bool equal = job->GetStatus() == value;
  if (invert) {
    equal = !equal;
  }
  result = equal;
  return result;
}

// FUNCTION: LEGOBATMAN 0x0058fb10
i32 NuStreamProcessJob::GetStatus() { return *(i32 *)GetStatusAddress(); }

// FUNCTION: LEGOBATMAN 0x0058fb30
void NuStreamProcessManager::WaitForJob(u32 id) {
  NuStreamProcessJob *obj = 0;
  for (u32 i = 0; i < NUSPMANAGER_NUM_JOBS; i++) {
    NuStreamProcessCommandInfo *entry = &Get()->commands[i];
    obj = entry->GetJob();
    if (obj && obj->id == id) {
      break;
    }
    obj = 0;
  }
  WaitForJob(obj);
}

// FUNCTION: LEGOBATMAN 0x0058fba0
NuStreamProcessJob *NuStreamProcessCommandInfo::GetJob() { return job; }

// FUNCTION: LEGOBATMAN 0x0058fbc0
void NuStreamProcessManager::WaitForJob(const NuStreamProcessJob *obj) {
  while (obj && ((NuStreamProcessJob *)obj)->IsUnfinished()) {
    WaitForJobFinishedEvent(1);
    m_oSingleton.num_waits++;
  }
}

// FUNCTION: LEGOBATMAN 0x0058fc00
i32 NuStreamProcessJob::IsUnfinished() {
  return GetStatus() != NUSPJOB_FINISHED;
}

// FUNCTION: LEGOBATMAN 0x0058fc20
void NuStreamProcessManager::WaitForJobs() {
  NuStreamProcessJob *obj;
  NuStreamProcessCommandInfo *entry;
  u32 i;
  for (i = 0; i < NUSPMANAGER_NUM_JOBS; i++) {
    entry = &Get()->commands[i];
    obj = entry->GetJob();
    WaitForJob(obj);
  }
}

// FUNCTION: LEGOBATMAN 0x0058fc70
void NuStreamProcessManager::WaitForJobs(u32 id) {
  NuStreamProcessJob *obj;
  NuStreamProcessCommandInfo *entry;
  u32 i;
  for (i = 0; i < NUSPMANAGER_NUM_JOBS; i++) {
    entry = &Get()->commands[i];
    obj = entry->GetJob();
    if (obj && obj->GetBinary()->id == id && obj->IsUnfinished()) {
      WaitForJob(obj);
    }
  }
}

// FUNCTION: LEGOBATMAN 0x0058fce0
NuStreamProcessBinary *NuStreamProcessJob::GetBinary() const { return binary; }

// The header's, this file's copy.
// FUNCTION: LEGOBATMAN 0x0058fd00
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);
