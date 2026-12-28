#pragma once

// The job system. Class and method names are the Mac symbols'; the names of
// members are made up, except m_oSingleton, m_aRegisteredBinaries,
// m_uiNumRegisteredBinaries and m_bIsInitialized.

#include "../nucore/common.h"

// Where a job is in its life. The names follow DebugPrintJobStatuses' text.
enum _NuStreamProcessJobStatus {
  NUSPJOB_NOT_SUBMITTED = 0,
  NUSPJOB_WAITING = 1,
  NUSPJOB_RUNNING = 2,
  NUSPJOB_FINISHED = 3,
  NUSPJOB_AVAILABLE = 4,
};

struct VuVec;
// One argument, with its data behind it when that is copied into the job.
struct _NuStreamProcessArgument { // size 0x40
  union {
    iptr data;          // 0x0
    const VuVec *verts; // 0x0, 4 clip-space points per item
  };
  u32 size; // 0x4
  union {
    iptr local_offset;      // 0x8
    unsigned int *countPtr; // 0x8
  };
  u32 f0c;         // 0xc
  i32 next_offset; // 0x10
  u32 f14;         // 0x14
  i64 source;      // 0x18
  i32 address;     // 0x20
  i32 address_2;   // 0x24
  u32 f28;         // 0x28
  i32 f2c;         // 0x2c
  u32 f30;         // 0x30
  u32 f34;         // 0x34
  u32 f38;         // 0x38
  u32 index;       // 0x3c
};

struct NuStreamProcessPacket { // size 0xc
  i32 header_size;
  char *data;
  i32 data_size;
};

struct NuStreamProcessBinary { // size 0x8
  i32 id;
  void (*run)(_NuStreamProcessArgument **arguments, u32 count);
};

#define NUSPJOB_MAX_ARGUMENTS 9

class NuStreamProcessJob { // size 0x5c0
public:
  NuStreamProcessJob();
  static NuStreamProcessJob *Create(u32 binary_id);
  void Destroy();
  void Run();
  void AddArgument(const void *source, u32 size, u32 f30, const void *local,
                   u32 local_size, bool f34, bool f38);

  void Initialize();
  void InitializeFirst();
  void SetToControlJob();
  void SetBinary(u32 id);
  void ResolvePacketInfo();
  void ExecuteHere(i32 destroy);

  u32 GetNumArguments() const;
  _NuStreamProcessArgument *const *GetArguments() const;
  char *GetStatusAddress();
  i32 GetStatus();
  void SetStatus(i32 status);
  i32 IsUnfinished();
  NuStreamProcessBinary *GetBinary() const;

  i32 id;                                                     // 0x000
  u8 sync_first;                                              // 0x004
  u8 num_arguments;                                           // 0x005
  _NuStreamProcessArgument *arguments[NUSPJOB_MAX_ARGUMENTS]; // 0x008
  NuStreamProcessPacket packets[NUSPJOB_MAX_ARGUMENTS];       // 0x02c
  char *end;                                                  // 0x098
  u8 is_control;                                              // 0x09c
  char pad_9d[0xa4 - 0x9d];
  i32 local_store_size; // 0x0a4
  i32 fa8;
  i32 fac;
  i32 fb0;
  char status; // 0x0b4
  char pad_b5[0x134 - 0xb5];
  char argument_data[0x5b4 - 0x134]; // 0x134
  NuStreamProcessJob *next;          // 0x5b4, of those available
  NuStreamProcessBinary *binary;     // 0x5b8
  bool same_binary;                  // 0x5bc
};

class NuStreamProcessCommandInfo { // size 0x8
public:
  enum CommandType {
    RUN_JOB = 0,
    NONE = 1,
    WRAP = 2,
    SYNC = 3,
    SKIP = 4,
  };

  NuStreamProcessCommandInfo();
  void Set(CommandType type, NuStreamProcessJob *job);
  i32 NumJobsWithStatus(_NuStreamProcessJobStatus status, bool invert) const;
  CommandType GetType();
  NuStreamProcessJob *GetJob();

  CommandType type;
  NuStreamProcessJob *job;
};

#define NUSPMANAGER_NUM_JOBS 0x100

class NuStreamProcessManager { // size 0x5c838
public:
  static NuStreamProcessManager *Get();
  static NuStreamProcessBinary *GetBinary(u32 index);
  static NuStreamProcessBinary *GetBinaryById(u32 id);
  static NuStreamProcessJob *CreateJob();
  static NuStreamProcessJob *CreateJob(u32 binary_id);
  static void RegisterAvailableJob(NuStreamProcessJob *job);
  static void DebugPrintJobStatuses();
  static i32 GetNumJobsSubmitted();
  static i32 NumJobsWithStatus(_NuStreamProcessJobStatus status, bool invert);
  static void WaitForJobs(u32 binary_id);
  static void WaitForJobs();
  static void WaitForJob(u32 id);
  static void WaitForJob(const NuStreamProcessJob *job);
  void InitializeJobsPool();

  static u32 IsInitialized();
  static i32 RegisterBinary(const char *name,
                            void (*run)(_NuStreamProcessArgument **, u32));
  i32 InitializeCommandList();
  static i32 Initialize(u32 num_threads);
  static i32 Shutdown();
  static void NotifyJobFinished();
  static void WaitForJobFinishedEvent(u32 milliseconds);
  static void DebugPrintCommandList();
  static void DebugPrintLine(char *text);
  i32 SubmitCommand(NuStreamProcessCommandInfo::CommandType type,
                    NuStreamProcessJob *job);
  static i32 SubmitSyncCommand();
  static i32 Submit(NuStreamProcessJob *job);
  void CommandListSync();
  i32 ProcessNextPendingCommand();
  static i32 GetNextPendingJob(NuStreamProcessJob *&job);

  i32 critical_section;                                      // 0x00000
  NuStreamProcessCommandInfo commands[NUSPMANAGER_NUM_JOBS]; // 0x00004
  u32 tail;                                                  // 0x00804
  NuStreamProcessJob jobs[NUSPMANAGER_NUM_JOBS];             // 0x00808
  i32 num_submitted;                                         // 0x5c808
  i32 f5c80c;
  NuStreamProcessJob *first_available; // 0x5c810
  NuStreamProcessJob *last_available;  // 0x5c814
  unsigned __int64 num_waits;          // 0x5c818
  u32 head;                            // 0x5c820
  i32 threads[3];                      // 0x5c824
  u32 num_threads;                     // 0x5c830
  void *job_finished;                  // 0x5c834, a semaphore

  static u32 m_uiNumRegisteredBinaries;
  static u8 m_bIsInitialized;
  static NuStreamProcessBinary m_aRegisteredBinaries[16];
  static NuStreamProcessManager m_oSingleton;
};

u32 NuUtilNameToHash(const char *name);
void NuStreamProcessManagerInit(u32 num_threads);
i32 NuStreamProcessManagerExit(void);
u32 GetJobArguments(_NuStreamProcessArgument **&arguments,
                    const NuStreamProcessJob *job);
