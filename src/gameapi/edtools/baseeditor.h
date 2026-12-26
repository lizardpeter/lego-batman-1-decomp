#pragma once

// The editors of the level editor. Names from saga-pc's editor/edlevelall.h,
// slots from the vtables (0x90aca8, 0x90afcc, 0x90ace0).

#include "../../nu2api/nucore/common.h"
#include <stddef.h>

union variptr_u;
class EdStream;
struct EdInputContext;
struct MemoryBuffer;
struct eduimenu_s;

class BaseEditor;

// The list link, whose constructor tests its own address (saga-pc CSListLink).
struct BaseEditorLink {
  BaseEditorLink() {
    BaseEditorLink *link = this;
    if (link != NULL) {
      link->next = NULL;
      link->previous = NULL;
    }
  }

  BaseEditor *next;     // 0x4
  BaseEditor *previous; // 0x8
};

class BaseEditor : public BaseEditorLink { // size 0x10
public:
  BaseEditor() {}
  virtual ~BaseEditor() {}
  virtual void Initialise(variptr_u &buffer, variptr_u &buffer_end, i32 id);
  virtual const char *GetName();
  virtual i32 ReadBlock(void *data);
  virtual void WriteBlock(i32 file);
  virtual void Serialise(EdStream &stream);
  virtual void LoadLevel(i32 level); // not in saga-pc: a made-up name
  virtual void ClearLevel(i32 level);
  virtual void Flush();
  virtual void Enter();
  virtual void Exit();
  virtual void Process(EdInputContext &input);
  virtual void Render();

  static void WriteBeginBlock(i32 file, i32 type);
  static void WriteEndBlock(i32 file);
  static void WriteMetaData(i32 file, i32 type, i32 version, i32 count);
  void ReadBuffer(void **destination, void *source, i32 size);

  i32 id; // 0xc
};

class ClassEditor : public BaseEditor { // size 0x10
public:
  ClassEditor();
  virtual void Initialise(variptr_u &buffer, variptr_u &buffer_end, i32 id);
  virtual const char *GetName();
  virtual i32 ReadBlock(void *data);
  virtual void WriteBlock(i32 file);
  virtual void Serialise(EdStream &stream);
  virtual void LoadLevel(i32 level);
  virtual void ClearLevel(i32 level);
  virtual void Flush();
  virtual void Enter();
  virtual void Exit();

  void UpdateLists(MemoryBuffer *first, MemoryBuffer *second);
  void PreLoadInitialisation(MemoryBuffer *first, MemoryBuffer *second);
  void PostLoadInitialisation(MemoryBuffer *first, MemoryBuffer *second);
  void PreSaveInitialisation();
  void PostSaveInitialisation();
};

extern ClassEditor theClassEditor;

class EditorSettings { // size 0xc
public:
  EditorSettings();
  virtual ~EditorSettings() {}
  void AddMenuItems(eduimenu_s *menu);
  void Serialise(EdStream &stream);

  f32 cursor_radius; // 0x4
  i32 snap_terrain;  // 0x8
};
