#pragma once

// The level editor. Names from saga-pc's editor/edlevelall.h where the two
// games agree; this one has 32 scenes.

#include "../../nu2api/nucore/common.h"
#include "../../nu2api/nucore/numem.h"
#include "../thing.h"
#include "baseeditor.h"

class EdStream;
class EdFileInputStream;
class EdFileOutputStream;

// saga-pc: CSList<BaseEditor>, whose type differs between the files here.
struct BaseEditorList {
  BaseEditorList() : first(NULL), last(NULL), count(0) {}
  BaseEditor *first;
  BaseEditor *last;
  i32 count;
};

class LevelEditor : public BaseThing { // size 0x165c
public:
  LevelEditor();
  virtual const char *GetName();
  virtual void ProcessEvenWhenPaused(ThingProcessData *data);
  virtual void Display(ThingRenderData *data);

  struct Scene { // size 0xa8
    char name[0x20];
    char directory[0x80];
    void *scene;      // 0xa0
    i32 active : 1;   // 0xa4
    i32 editable : 1; //
    i32 flag2 : 1;
    i32 flag3 : 1;
  };

  void SubInitialise(variptr_u &buffer, variptr_u &buffer_limit,
                     i32 from_front);
  i32 Load(char *filename, variptr_u *buffer, variptr_u *buffer_end, i32 flags);
  i32 Save();
  i32 ReadStream(EdFileInputStream &stream);
  i32 WriteStream(EdFileOutputStream &stream);
  i32 LoadState(variptr_u *buffer, variptr_u *buffer_end,
                variptr_u *scratch_begin, variptr_u *scratch_end,
                variptr_u *file_begin, variptr_u *file_end);
  i32 SaveState(variptr_u *buffer, variptr_u *buffer_end);
  i32 SaveState(i32 scene_index, variptr_u *buffer, variptr_u *buffer_end);
  void BeginMultiLoad(variptr_u *buffer, variptr_u *buffer_end);
  void EndMultiLoad(variptr_u *buffer, variptr_u *buffer_end);
  void SetSaveFilename(char *name);
  void RegisterEditor(BaseEditor *editor);
  void Flush();
  i32 AddScene(char *name, void *scene, u32 active, u32 extra);
  void ClearLevel(i32 index);
  void *FindScene(char *name);
  i32 FindSceneId(char *name);
  i32 IsSceneActive(void *scene);
  i32 IsEditable(i32 index);
  Scene *GetScene(u32 index);
  void *GetSceneHandle(u32 index);
  void SetSceneFlag3(u32 index, i32 value);
  i32 GetSceneFlag3(i32 index);

  EditorSettings settings;    // 0x0010
  i32 f1c;                    // 0x001c
  i32 active;                 // 0x0020
  u8 loading;                 // 0x0024
  u8 destroying_objects;      // 0x0025
  i32 buffer_from_front;      // 0x0028
  u32 f2c;                    // 0x002c
  i32 scene_count;            // 0x0030
  Scene scenes[32];           // 0x0034
  BaseEditorList editors;     // 0x1534
  BaseEditor *active_editor;  // 0x1540
  char save_filename[0x80];   // 0x1544
  char editor_filename[0x80]; // 0x15c4
  i32 file_version;           // 0x1644
  i32 multi_load_active;      // 0x1648
  u8 current_led_file;        // 0x164c
  VARIPTR buffer_cursor;      // 0x1650
  VARIPTR buffer_begin;       // 0x1654
  VARIPTR buffer_end;         // 0x1658
};

// GLOBAL: LEGOBATMAN 0x02a126a8
extern LevelEditor theLevelEditor;
