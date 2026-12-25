#pragma once
// Character animation queries defined in apiobject_unk.cpp. The packet and
// model types are only forward-declared here; callers cast their own views
// (MoveAnimPacket, MoveModel, ...) to these, as C++ mangles the pointer types.

#include "../nu2api/nucore/common.h"

#include "apiobject_unk_api.h"

struct ANIMPACKET_s;
struct CHARACTERMODEL_s;
