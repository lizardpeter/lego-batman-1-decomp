// gameapi/edtools: EdRef (saga gameapi_edtools_types.h), shared by the
// EdRef* files.

#pragma once

#include "../../nu2api/nucore/common.h"
#include <stddef.h>

class EdStream;
struct EdControl;

struct EdRef;

// The list link (saga-pc CSListLink), whose constructor tests its own address.
struct EdRefLink {
  EdRefLink() {
    EdRef **links = &next;
    if (links != NULL) {
      links[0] = NULL;
      links[1] = NULL;
    }
  }

  EdRef *next;     // 0x04
  EdRef *previous; // 0x08
};

struct EdRef : EdRefLink { // size 0x28, vtable 0x90af34
  EdRef(char *type_name, char *member_name, i32 offset, i32 member_size,
        i32 member_attributes, EdControl *member_control,
        i32 group);
  EdRef() {}
  // From the "EdRef" pool.
  static void *operator new(size_t size);
  static void *operator new(size_t, void *memory) throw() { return memory; }
  static void operator delete(void *memory);

  virtual void *GetMemberObject(void *object);
  virtual void GetMemberData(void *object, i32 type, void *data, i32 size);
  virtual void SetMemberData(void *object, i32 type, void *data, i32 size,
                             i16 *changed);

  void Serialise(EdStream &stream, i32 *class_mapping);
  i32 HasAttributes(i32 mask);
  void CheckType(i32 requested_type);
  i32 GetTypeSize(i32 requested_type, i32 data_size);
  i32 GetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);
  i32 SetAttributeData(void *object, i32 attribute, i32 requested_type,
                       void *data, i32 data_size);

  i32 type_id;           // 0x0c
  char *name;            // 0x10
  i32 member_offset;     // 0x14
  i32 size;              // 0x18
  i32 attributes;        // 0x1c
  EdControl *control;    // 0x20
  i32 replication_group; // 0x24
};
