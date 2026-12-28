#pragma once
// What other files use of batman/pc/nusound.cpp.

#include "../../nu2api/nucore/common.h"

struct UnkNuSoundInitParam;
struct nufpar_s;
struct sfx_file_info_s;

iptr NuSoundGetUnk009e7b48(void);
i32 NuSound3SetReverb(i32 v);
void FUN_00534c90(sfx_file_info_s *a, iptr b, iptr c);
extern "C" i32 NuSoundInitPS(UnkNuSoundInitParam *p);
void NuSoundUnk00535360(const f32 *pos, i32 chan, i32 vol, i32 p4, i32 p5,
                        f32 p6, i32 p7, f32 p8, f32 p9, i32 p10);
i32 NuSound3StopStereoStream(i32 which);
i32 NuSound3ResumeStereoStream(i32 which);
i32 NuSound3PauseStereoStream(i32 which);
void NuSound3SetStreamVolume(i32 which, i32 vol);
extern "C" i32 NuSoundGetStereoStreamStatus(i32 flag);
void NuSoundUnk00535970(iptr value, i32 count);
void NuSound3SetSFXPitch(i32);
void NuSound3FlushLoops(void);
void Unk_00535a80(i32, i32);
void NuSound3StopRumble(void);
void Unk_00535b80(f32);
void Unk_00535b90(void *, void *);
i32 FUN_00535bf0(void);
void NuSound3CancelCheckStereo(void);
void NuSound3GetStreamInfo(i32, void *);
extern "C" iptr NuSoundCreateReverbEffect(void *, void *);
extern "C" iptr NuSoundParseReverbEffect(nufpar_s *, void *, void *);
void NuSoundMgrUnk00536140(void);
void NuSound3StopSFX(void);
