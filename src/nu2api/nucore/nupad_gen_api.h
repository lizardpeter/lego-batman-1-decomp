#pragma once
// What other files use of nu2api/nucore/nupad_gen.cpp.

#include "common.h"

struct NUFILEDEVICE;
struct NuPadUnk006dd5b0;
struct nudathdr_s;
struct nufpar_s;
struct nupad_s;

extern "C" void NuFileUpCase(NUFILEDEVICE *device, char *filepath);
extern "C" void NuFileReldirFix(NUFILEDEVICE *device, char *path);
extern "C" i32 NuFileFormatName(char *dest, char *name, i32 capacity);
extern "C" i32 NuFileWrite(i32 file, void *data, i32 size);
extern "C" i32 NuFileWriteString(i32 file, char *str);
extern "C" void NuFParClose(nufpar_s *parser);
extern "C" nupad_s *NuPadOpen(i32 port, i32 slot);
extern "C" void NuPadSetStatus(i32 slot, i32 state);
extern "C" void *NuPtrBlockFix(void *block);
extern "C" i32 NuVideoGetAspect(void);
extern "C" i32 NuLanguageGet(void);
extern "C" void NuLanguageSet(i32 value);
extern "C" i32 NuRegionGet(void);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuStrLen(const char *s);
extern "C" i64 NuFileOpenSize(i32 id);
extern "C" i64 NuFilePos(i32 file);
extern "C" i32 NuStrICmpWC(char *pattern, char *text, char *wildcard);
extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" u16 *NuStringTableGetByName(char *name);
extern "C" NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);
extern "C" void NuFileClose(i32 file);
extern "C" f32 NuFParGetFloatRDP(nufpar_s *parser);
extern "C" void NuFParDestroy(NuPadUnk006dd5b0 *p);
extern "C" i32 NuFileOpen(char *path, i32 mode);
extern "C" i32 NuFileExistQuiet(char *filepath);
extern "C" i64 NuFileSize(char *filepath);
extern "C" i32 NuDatGetFileInfo(nudathdr_s *header, char *name, i64 *position,
                                i32 *length);
extern "C" i32 NuFileRead(i32 file, void *buf, i32 size);
extern "C" i32 NuFParGetLine(nufpar_s *parser);
extern "C" nufpar_s *NuFParOpen(i32 file_handle);
extern "C" nufpar_s *NuFParCreate(char *filename);
extern "C" void *NuFileLoad(char *filepath);
void Unk006d24b0(...);
extern "C" void NuFileGetAppDirectory(char *dest);
extern "C" void NuFileSetAppDirectory(char *path);
extern "C" i32 NuFParGetWord(nufpar_s *parser);
