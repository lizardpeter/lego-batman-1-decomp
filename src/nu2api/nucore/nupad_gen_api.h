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
extern "C" i32 NuFileWrite(iptr file, void *data, i32 size);
i64 NuFileSeek(iptr file, i64 offset, i32 whence);
i32 NuFileWriteInt(iptr file, i32 value);
u32 NuFileWriteUnsignedInt(iptr file, u32 value);
i32 NuFileWriteShort(iptr file, i16 value);
i32 NuFileWriteUnsignedShort(iptr file, u16 value);
extern "C" i32 NuFileWriteString(iptr file, char *str);
extern "C" void NuFParClose(nufpar_s *parser);
extern "C" nupad_s *NuPadOpen(i32 port, i32 slot);
void NuPadSetConnected(i32 pad, char connected);
void NuPadUnk006d5ca0(i32 value);
extern "C" i32 NuPadGetPort(i32 i);
extern "C" i32 NuPadGetPlayer(i32 pad);
extern "C" void NuPadInit(void);
extern "C" i32 NuPadRead(nupad_s *pad);
extern "C" void NuPadSetMotors(nupad_s *pad, i32 motor0, i32 motor1);
extern "C" void NuPadResetState(i32 keep);
extern "C" void NuPadMapPlayerToPort(i32 player, i32 port);
extern "C" void NuPadUpdatePads(void);
extern "C" void NuPadSetStatus(i32 slot, i32 state);
extern "C" void *NuPtrBlockFix(void *block);
extern "C" i32 NuVideoGetAspect(void);
extern "C" i32 NuLanguageGet(void);
extern "C" void NuLanguageSet(i32 value);
extern "C" i32 NuRegionGet(void);
extern "C" i32 NuStrCpy(char *dst, const char *src);
extern "C" i32 NuStrLen(const char *s);
extern "C" i64 NuFileOpenSize(iptr id);
extern "C" i64 NuFilePos(iptr file);
extern "C" i32 NuStrICmpWC(char *pattern, char *text, char *wildcard);
extern "C" i32 NuStrICmp(const char *a, const char *b);
extern "C" u16 *NuStringTableGetByName(char *name);
extern "C" NUFILEDEVICE *NuFileGetDeviceFromPath(char *path);
extern "C" void NuFileClose(iptr file);
extern "C" f32 NuFParGetFloatRDP(nufpar_s *parser);
extern "C" void NuFParDestroy(NuPadUnk006dd5b0 *p);
extern "C" iptr NuFileOpen(char *path, i32 mode);
extern "C" i32 NuFileExistQuiet(char *filepath);
extern "C" i64 NuFileSize(char *filepath);
extern "C" i32 NuDatGetFileInfo(nudathdr_s *header, char *name, i64 *position,
                                i32 *length);
extern "C" i32 NuFileRead(iptr file, void *buf, i32 size);
extern "C" i32 NuFParGetLine(nufpar_s *parser);
extern "C" nufpar_s *NuFParOpen(iptr file_handle);
extern "C" nufpar_s *NuFParCreate(char *filename);
extern "C" void *NuFileLoad(char *filepath);
void Unk006d24b0(...);
extern "C" void NuFileGetAppDirectory(char *dest);
extern "C" void NuFileSetAppDirectory(char *path);
extern "C" i32 NuFParGetWord(nufpar_s *parser);

extern "C" f32 NuFParGetFloat(nufpar_s *parser);
extern "C" iptr NuFParGetInt(nufpar_s *parser);
extern "C" i32 NuFParInterpretWord(nufpar_s *parser);
extern "C" nufpar_s *NuFParCreateMem(char *name, char *buffer, i32 bufferSize);
