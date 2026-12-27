// The job system's part for the PC: threads take the jobs from a list. The
// file's name is made up.

#include "nustreamprocess.h"

#include "../nucore/nuthread.h"
#include <stdio.h>
#include <string.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

i32 NuThreadCreate(unsigned long(__stdcall *func)(void *), void *param,
                   i32 priority);
void NuThreadSignalRecieveTimeout(i32 thread, i32 timeout);

#pragma optimize("", off)
#pragma inline_depth(0)
#include "../nucore/nuvuvec_consts.h"

NuStreamProcessManager NuStreamProcessManager::m_oSingleton;

// FUNCTION: LEGOBATMAN 0x0058fd30
void NuStreamProcessClientFn(void *arg) {
  i32 thread = *(i32 *)arg;
  NuStreamProcessJob *job = 0;
  while (NuStreamProcessManager::IsInitialized()) {
    job = 0;
    while (NuStreamProcessManager::IsInitialized() &&
           !NuStreamProcessManager::GetNextPendingJob(job)) {
      NuThreadSignalRecieveTimeout(thread, 1);
    }
    if (job == 0) {
      continue;
    }
    job->ExecuteHere(0);
  }
}

// FUNCTION: LEGOBATMAN 0x0058fda0
u32 NuStreamProcessManager::IsInitialized() { return m_bIsInitialized; }

// FUNCTION: LEGOBATMAN 0x0058fdb0
i32 NuStreamProcessManager::RegisterBinary(
    const char *name, void (*run)(_NuStreamProcessArgument **, u32)) {
  do {
  } while (0);
  m_aRegisteredBinaries[m_uiNumRegisteredBinaries].id = NuUtilNameToHash(name);
  m_aRegisteredBinaries[m_uiNumRegisteredBinaries].run = run;
  m_uiNumRegisteredBinaries++;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058fe00
i32 NuStreamProcessManager::Initialize(u32 count) {
  do {
  } while (0);
  do {
  } while (0);
  if (m_bIsInitialized) {
    return 0;
  }
  m_oSingleton.InitializeCommandList();
  m_oSingleton.InitializeJobsPool();
  m_bIsInitialized = 1;
  m_oSingleton.num_threads = count;
  for (u32 i = 0; i < count; i++) {
    m_oSingleton.threads[i] = NuThreadCreate(
        (unsigned long(__stdcall *)(void *))NuStreamProcessClientFn,
        &m_oSingleton.threads[i], 1);
  }
  m_oSingleton.job_finished = CreateSemaphoreA(0, 0, 8, 0);
  printf("Initialized NuStreamProcessManager [%ukB]", 0x172);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058feb0
i32 NuStreamProcessManager::InitializeCommandList() {
  critical_section = NuThreadCreateCriticalSection();
  tail = 0;
  head = 0;
  for (u32 i = 0; i < NUSPMANAGER_NUM_JOBS - 1; i++) {
    commands[i].Set(NuStreamProcessCommandInfo::NONE, 0);
  }
  commands[NUSPMANAGER_NUM_JOBS - 1].Set(NuStreamProcessCommandInfo::WRAP, 0);
  num_submitted = 0;
  f5c80c = 0;
  num_waits = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058ff60
i32 NuStreamProcessManager::Shutdown() {
  m_bIsInitialized = 0;
  return 0;
}

// FUNCTION: LEGOBATMAN 0x0058ff70
void NuStreamProcessManager::CommandListSync() {
  for (u32 i = tail; i != head; i = (i + 1) % NUSPMANAGER_NUM_JOBS) {
    NuStreamProcessCommandInfo *e = &Get()->commands[i];
    NuStreamProcessJob *o = e->GetJob();
    WaitForJob(o);
  }
}

// FUNCTION: LEGOBATMAN 0x0058ffe0
i32 NuStreamProcessManager::ProcessNextPendingCommand() {
  NuStreamProcessCommandInfo *e = &commands[head];
  switch (e->GetType()) {
  case NuStreamProcessCommandInfo::NONE:
    return 0;
  case NuStreamProcessCommandInfo::WRAP:
    head = 0;
    return 1;
  case NuStreamProcessCommandInfo::SYNC:
    CommandListSync();
    head = head + 1;
    return 1;
  case NuStreamProcessCommandInfo::SKIP:
    head = head + 1;
    return 1;
  }
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590090
NuStreamProcessCommandInfo::CommandType NuStreamProcessCommandInfo::GetType() {
  return type;
}

// FUNCTION: LEGOBATMAN 0x005900a0
i32 NuStreamProcessManager::GetNextPendingJob(NuStreamProcessJob *&out) {
  i32 claimed = 0;
  out = 0;
  NuStreamProcessCommandInfo *cur;
  NuThreadCriticalSectionBegin(Get()->critical_section);
  while (Get()->ProcessNextPendingCommand()) {
  }
  cur = &Get()->commands[Get()->head];
  if (cur->GetType() == NuStreamProcessCommandInfo::RUN_JOB) {
    out = cur->GetJob();
    m_oSingleton.head = m_oSingleton.head + 1;
    claimed = 1;
  }
  NuThreadCriticalSectionEnd(Get()->critical_section);
  return claimed;
}

// FUNCTION: LEGOBATMAN 0x00590140
i32 NuStreamProcessManager::SubmitCommand(
    NuStreamProcessCommandInfo::CommandType a, NuStreamProcessJob *b) {
  u32 idx;
  idx = tail;
  tail = tail + 1;
  if (tail == NUSPMANAGER_NUM_JOBS - 1) {
    tail = 0;
  }
  if (commands[tail].NumJobsWithStatus(NUSPJOB_FINISHED, true)) {
    NuThreadCriticalSectionEnd(critical_section);
    WaitForJob(commands[tail].GetJob());
    NuThreadCriticalSectionBegin(critical_section);
  }
  commands[idx].Set(a, b);
  commands[tail].Set(NuStreamProcessCommandInfo::NONE, 0);
  for (u32 i = 0; i < num_threads; i++) {
    NuThreadSignalSend(threads[i]);
  }
  NuThreadCriticalSectionEnd(critical_section);
  return 0;
}

// FUNCTION: LEGOBATMAN 0x00590260
i32 NuStreamProcessManager::Submit(NuStreamProcessJob *p) {
  p->id = Get()->num_submitted;
  p->SetStatus(NUSPJOB_WAITING);
  Get()->num_submitted++;
  Get()->SubmitCommand(NuStreamProcessCommandInfo::RUN_JOB, p);
  return p->id;
}

// FUNCTION: LEGOBATMAN 0x005902c0
i32 NuStreamProcessManager::SubmitSyncCommand() {
  return Get()->SubmitCommand(NuStreamProcessCommandInfo::SYNC, 0);
}

// FUNCTION: LEGOBATMAN 0x005902e0
void NuStreamProcessManager::NotifyJobFinished() {
  ReleaseSemaphore(m_oSingleton.job_finished, 1, 0);
}

// FUNCTION: LEGOBATMAN 0x00590300
void NuStreamProcessManager::WaitForJobFinishedEvent(u32 milliseconds) {
  WaitForSingleObject(m_oSingleton.job_finished, milliseconds);
}

struct DebugLine {
  char text[0x200];
};

#pragma intrinsic(strlen)

// FUNCTION: LEGOBATMAN 0x00590320
void NuStreamProcessManager::DebugPrintCommandList() {
  // /Od assigns stack slots by name: keep these names.
  u32 headId;
  i32 sentCount;
  i32 size_;
  char page_[0x200];
  char logLen[0x2800];

  logLen[0] = 0;
  headId = Get()->head;
  for (u32 y = 0; y < NUSPMANAGER_NUM_JOBS; y++) {
    NuStreamProcessCommandInfo *commandLen = &Get()->commands[y];
    i32 refs_;
    i32 secondEnd;
    if (y == headId) {
      if (commandLen->GetJob() != 0) {
        refs_ = commandLen->GetJob()->GetStatus();
      } else {
        refs_ = 0;
      }
      sprintf(logLen, "%s%u*%u|", logLen, commandLen->GetType(), refs_);
    } else {
      if (commandLen->GetJob() != 0) {
        secondEnd = commandLen->GetJob()->GetStatus();
      } else {
        secondEnd = 0;
      }
      sprintf(logLen, "%s%u:%u|", logLen, commandLen->GetType(), secondEnd);
    }
  }
  Get();
  sprintf(logLen, "%s[%u - pc: %u na: %u]\n", logLen,
          NumJobsWithStatus(NUSPJOB_RUNNING, false), headId, Get()->tail);
  size_ = strlen(logLen);
  sentCount = 0;
  while (size_ > 0) {
    *(DebugLine *)page_ = *(DebugLine *)(logLen + sentCount);
    page_[0x1ff] = 0;
    DebugPrintLine(page_);
    sentCount += 0x200;
  }
}

// FUNCTION: LEGOBATMAN 0x00590550
void NuStreamProcessManager::DebugPrintLine(char *) {}

// The header's, this file's copy.
// FUNCTION: LEGOBATMAN 0x00590560
static void VuVecSet(VuVec *output, f32 x, f32 y, f32 z, f32 w);

// SYNTHETIC: LEGOBATMAN 0x00590590 NuStreamProcessManager::NuStreamProcessManager

// FUNCTION: LEGOBATMAN 0x005905e0
NuStreamProcessCommandInfo::NuStreamProcessCommandInfo() {
  type = NONE;
  job = 0;
}
