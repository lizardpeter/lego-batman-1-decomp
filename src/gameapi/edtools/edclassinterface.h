#pragma once

// The editor's class interfaces. Names from saga-pc's editor/edlevelall.h, slots
// and hierarchy from the vtables and RTTI (0x86805c). MSVC lays overloaded
// virtuals out in reverse order of declaration.

#include "../../nu2api/nucore/common.h"
#include <stddef.h>

struct EdClass;
struct EdRef;
struct VuVec;
struct eduimenu_s;
class EdStream;
struct EdInputContext;
struct MemoryBuffer;

class EdClassInterface { // size 0x8
public:
  EdClassInterface() : object_class(NULL) {}
  virtual ~EdClassInterface() {}
  virtual void Flush() = 0;
  virtual i32 GetNumObjects() = 0;
  virtual void *GetNextObject(void *object) = 0;
  virtual void *GetNextObject(void *object, i32 (*filter)(void *));
  virtual void *CreateObject(void *data, i32 guid, i32 flags) = 0;
  virtual void DestroyObject(void *object, i32 flags) = 0;
  virtual void DefunctObject(void *object);
  virtual void ReviveObject(void *object);
  virtual void SetObjectGuid(void *object, i32 guid);
  virtual i32 GetObjectGuid(void *object);
  virtual i32 GetConstructorData(void *object, void *data, i32 size);
  virtual void Construct(void *object, void *data);
  virtual void Process(void *object, EdInputContext &input);
  virtual void Render(void *object, i32 flags);
  virtual void EnterEditor();
  virtual void ExitEditor();
  virtual void EnterLevel();
  virtual void ExitLevel();
  // Not in saga-pc, so these two names are made up.
  virtual void LoadLevel(u32 level);
  virtual void ClearLevel(i32 level);
  virtual void UpdateLists(MemoryBuffer *a, MemoryBuffer *b);
  virtual void PreLoadInitialisation(MemoryBuffer *a, MemoryBuffer *b);
  virtual void PostLoadInitialisation(MemoryBuffer *a, MemoryBuffer *b);
  virtual void PreSaveInitialisation();
  virtual void PostSaveInitialisation();
  virtual void SerialiseObject(EdStream &stream, void *object);
  virtual f32 DistanceToObject(VuVec &origin, VuVec &direction, void *object,
                               EdRef **reference);
  virtual f32 DistanceToObject(VuVec &origin, void *object, EdRef **reference);
  virtual i32 AddMenuItems(eduimenu_s *menu);
  virtual void Import();

  EdClass *object_class; // 0x4
};

class Placeable;

class PlaceableInterface : public EdClassInterface { // size 0xc
public:
  PlaceableInterface();
  Placeable *Find(char *name);
  i32 Find(char *name, Placeable **objects, i32 capacity);
  i32 DebugOutputObjects();

  i32 scene_id; // 0x8
};

class KnotHelper : public EdClassInterface { // size 0x14
public:
  KnotHelper();
  virtual void Flush();
  virtual i32 GetNumObjects();
  virtual void *GetNextObject(void *object);
  virtual void *CreateObject(void *data, i32 guid, i32 flags);
  virtual void DestroyObject(void *object, i32 flags);

  EdRef *position_member;    // 0x08
  EdRef *in_tangent_member;  // 0x0c
  EdRef *out_tangent_member; // 0x10
};
