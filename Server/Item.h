#pragma once
#include <iostream>
#include <unordered_map>
#include <map>c
enum ItemType
{
	EAIT_Unknown,
	EAIT_CAR,
	EAIT_SKIN,
	EAIT_CLOTHES,
	EAIT_PROP,
	EAIT_PET,
	EAIT_STONE
};
struct AchieveInfo
{
	UINT ID;
	UINT ShowType;
	UINT LogicType;
	UINT Status;
	UINT Progress;
	UINT TotalProgress;
	INT FinTime;
	INT AchieveValue;
	double AchieveFlagType;
	UINT zhanwei;
};

//赛车宝石槽数量对应关系
class KartStoneNum
{
public:
	UINT ID;  //赛车ID
	UINT yxnum;//圆形宝石槽数量
	UINT sjxnum;//三角形宝石槽数量
};
struct CarTreasureInfo {
	UINT ItemId = 0;
	UINT ItemNum = 0;
	INT AvailPeriod = 0;
	INT OtherAttribute = 0;
	UINT iProbability = 0;
	UINT ItemType = 0;
	UINT ExchangePieceNum = 0;
	UINT CanExchange = 0;
};
struct CarTreasure {
	UINT MaxRate = 0;
	UINT MaxRate2 = 0;
	std::vector<CarTreasureInfo*> Treasures;
	std::vector<CarTreasureInfo*> JPTreasures;
	std::map<UINT, std::vector<CarTreasureInfo*>> TreasureMap;
	std::map<UINT, std::vector<CarTreasureInfo*>> PtTreasureMap;
};
class Item
{
public:
	UINT ID;
	UINT Type;
	std::string Name;
	std::string Mess;
};

void LoadItemConfig();
void LoadCarTreasure();
UINT GetItemType(UINT ID);
void LoadCommonBoxAwards();
void LoadAchieveInfo();