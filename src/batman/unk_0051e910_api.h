#pragma once
// What other files use of batman/unk_0051e910.cpp.

#include "../nu2api/nucore/common.h"

struct FRAME_PAD;
struct NuPad;

extern "C" void NuMouseRead(void);
void PcInputCopyCapture(i32 idx, i32 flag, i32 slot);
extern "C" i32 NuPad_Interface_GetMaxDevices(void);
extern "C" void NuPadOpenPS(FRAME_PAD *pad);
extern "C" void NuPadClosePS(FRAME_PAD *pad);
extern "C" void NuPadInitPS(NuPad *);
void PcInput_SetCtrlStringPlayer(i8 v);
i32 PcInput_GetCtrlStringPlayer(void);
extern "C" void PcInput_DisableAllKeyboards(void);
i32 PcInput_HashAuxiliaryBindings(void);
extern "C" void NudxInput_SetMenuInput(i32);
extern "C" void NudxInput_Clearflags(void);
extern "C" i32 PcInput_ScanForAnyInput(u32 excluded, u8 kinds, i32 *kind,
                                       i32 *value, i32 skip_active);
extern "C" i32 NuPadGetDeadzoneByPortPS(i32 port);
extern "C" void PcInput_EnableKeyboards(const i16 *keys, i32 count);
void PcInputSaveConfiguration(void);
extern "C" i32 NuPadReadOutputs(i32 port, u8 *lx, u8 *ly, u8 *rx, u8 *ry,
                                u8 *l1, u8 *l2, u8 *r1, u8 *r2, u32 *buttons,
                                u8 *unknown, i32 *flags);
extern "C" i32 PCSettingsUseHires(void);
char PcInput_SelectConfiguration(i32 a, i32 b, i32 c);
