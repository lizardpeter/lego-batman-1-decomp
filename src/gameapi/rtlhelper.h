#pragma once

// The editor's interfaces to a level's lights and its fog (RTTI, vtables
// 0x8680e4 and 0x868164).

#include "edtools/edclassinterface.h"

struct RTL_LIGHT;
struct Unk0058b970Owner;

class RTLHelper : public EdClassInterface { // size 0x8c
public:
  RTLHelper();
  virtual void Flush();
  virtual i32 GetNumObjects();
  virtual void *GetNextObject(void *object);
  virtual void *CreateObject(void *data, i32 guid, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void EnterEditor();
  virtual void ClearLevel(i32 level);
  virtual void PreLoadInitialisation(MemoryBuffer *a, MemoryBuffer *b);
  virtual void PostLoadInitialisation(MemoryBuffer *a, MemoryBuffer *b);
  virtual void PreSaveInitialisation();
  virtual void PostSaveInitialisation();

  char *Get(i32 level);
  void Free(i32 level);
  Unk0058b970Owner *GetIndexedSet(u32 level);

  i32 unk_08;
  char *sets[32]; // 0x0c
};

class FogHelper : public EdClassInterface { // size 0x8
public:
  FogHelper();
  virtual void Flush();
  virtual i32 GetNumObjects();
  virtual void *GetNextObject(void *object);
  virtual void *CreateObject(void *data, i32 guid, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);
  virtual void ClearLevel(i32 level);
};

extern RTLHelper theRTLHelper;
extern FogHelper theFogHelper;
