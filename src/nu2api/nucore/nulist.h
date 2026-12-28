// adapted from saga nu2api/nucore/nulist.h
#pragma once

#include "nulist_unk_api.h"

typedef struct nulistlnk_s {
  struct nulistlnk_s *next;
  struct nulistlnk_s *prev;
} NULISTLNK;

typedef struct nulisthdr_s {
  union {
    NULISTLNK *head; // 0x0
    i32 a;           // 0x0
    void *h;         // 0x0
  };
  union {
    NULISTLNK *tail; // 0x4
    i32 b;           // 0x4
    void *t;         // 0x4
  };
} NULISTHDR;

#ifdef __cplusplus
extern "C" {
#endif

NULISTLNK *NuListGetTail(NULISTHDR *list);

// WARN: Some function names do not match the mac 1.0.1 names i think
// void NuListAppend(NULISTHDR *list, NULISTLNK *node);
// int NuLinkedListCheck(NULISTHDR *list);
// void NuLinkedListInsert(NULISTHDR *list, NULISTLNK *node);
// void NuLinkedListInsertBefore(NULISTHDR *list, NULISTLNK *position,
//                               NULISTLNK *node);
// void NuLinkedListInsertAfter(NULISTHDR *list, NULISTLNK *position,
//                              NULISTLNK *node);
// void NuListRemove(NULISTHDR *list, NULISTLNK *node);
//
// NULISTLNK *NuLinkedListGetHead(NULISTHDR *list);
// NULISTLNK *NuLinkedListGetTail(NULISTHDR *list);
//
// NULISTLNK *NuLinkedListGetPrev(NULISTHDR *list, NULISTLNK *node);
// NULISTLNK *NuLinkedListGetNext(NULISTHDR *list, NULISTLNK *node);

#ifdef __cplusplus
}
#endif
