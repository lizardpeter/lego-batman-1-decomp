#pragma once
// What other files use of gameapi/edtools/unk_007994c0.cpp.

#include "../../nu2api/nucore/common.h"

class EdStream;

void SerialiseString(EdStream &stream, void *data, i32 count);
void Unk_00799380(EdStream &stream, void *data, i32);
void Unk_007993a0(EdStream &stream, void *data, i32);
void SerialiseChar(EdStream &stream, void *data, i32);
void SerialiseShort(EdStream &stream, void *data, i32);
void SerialiseConvertedInt(EdStream &stream, void *data, i32 unused, i32 type);
void Unk_0079d2f0(EdStream &stream, void *data, i32);
void Unk_0079d310(EdStream &stream, void *data, i32);
