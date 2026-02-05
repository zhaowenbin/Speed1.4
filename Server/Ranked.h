#pragma once
#include "Message.h"

struct RankedAdvancedInfo
{
	UINT ItemId;//道具id
	UINT Add;//加成
};



void LoadRankedAdvancedConfig();
UINT GetEquipedItemAdvanced(UINT Uin);