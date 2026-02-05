#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "Item.h"

#include <unordered_map>
#include "yaml-cpp/yaml.h"
#include <filesystem>

std::unordered_map<UINT, Item*> Items;//hashmap
CarTreasure* CarTreasures;//夺宝配置
std::map<UINT, std::vector<CarTreasureInfo*>> CommonBoxAwards;
void LoadCommonBoxAwards()
{
	try
	{
		CommonBoxAwards.clear();
		std::filesystem::path path(".\\GameTreasureAward\\CommonBoxAward");
		if (exists(path))
		{
			auto begin = std::filesystem::recursive_directory_iterator(path); // 获取文件系统迭代器
			auto end = std::filesystem::recursive_directory_iterator();		  // end迭代器
			for (auto& it = begin; it != end; it++)
			{
				auto& entry = *it;
				if (std::filesystem::is_regular_file(entry))
				{ // 是否是普通文件
					auto& PathInfo = entry.path();
					if (PathInfo.extension() == ".yml")
					{
						UINT Type;
						Type = atof(PathInfo.filename().string().c_str());
						auto path = PathInfo.string();
						const YAML::Node CommonBoxAward = YAML::LoadFile(path);
						for (size_t i = 0; i < CommonBoxAward.size();i++) {
							CarTreasureInfo* CarT = new CarTreasureInfo;
							CarT->ItemId = CommonBoxAward[i]["ItemId"].as<UINT>();
							CarT->AvailPeriod = CommonBoxAward[i]["AvailPeriod"].as<INT>();
							CarT->ItemNum = CommonBoxAward[i]["ItemNum"].as<UINT>();
							CarT->ExchangePieceNum = CommonBoxAward[i]["PieceNum"].as<UINT>();
							CommonBoxAwards[Type].insert(CommonBoxAwards[Type].end(), CarT);
						}

					}
				}
			}
		}
	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);

		printf("兑换商城配置文件出错！\n");
	}
}
void LoadCarTreasure()
{
	try
	{
		if (CarTreasures) {
			delete CarTreasures;
		}
		YAML::Node Config = YAML::LoadFile(".\\GameTreasureAward\\CarTreasure.yml");
		CarTreasures = new CarTreasure;
		YAML::Node ItemsCfg = Config["Items"];
		if (ItemsCfg && ItemsCfg.size() > 1) {
			for (size_t i = 0; i < ItemsCfg.size(); i++)
			{
				YAML::Node Cfg = ItemsCfg[i];
				CarTreasureInfo* Treasure = new CarTreasureInfo;
				Treasure->ItemId = Cfg["ItemId"].as<UINT>();
				Treasure->ItemNum = Cfg["ItemNum"].as<UINT>();
				Treasure->AvailPeriod = Cfg["AvailPeriod"].as<INT>();
				if (Cfg["ItemType"]) {
					Treasure->ItemType = Cfg["ItemType"].as<UINT>();
				}
				if (Cfg["ExchangePieceNum"]) {
					Treasure->ExchangePieceNum = Cfg["ExchangePieceNum"].as<UINT>();
				}
				if (Cfg["CanExchange"]) {
					Treasure->CanExchange = Cfg["CanExchange"].as<UINT>();
				}
				if (Cfg["Probability"]) {

					Treasure->iProbability = Cfg["Probability"].as<UINT>();
				}
				if (Cfg["OtherAttribute"]) {

					Treasure->OtherAttribute = Cfg["OtherAttribute"].as<UINT>();
				}
				if (Treasure->iProbability > CarTreasures->MaxRate) {//看你妈呢 我比你大你就得用我的值
					CarTreasures->MaxRate = Treasure->iProbability;
				}
				//非常复杂的map
				CarTreasures->TreasureMap[Treasure->iProbability].insert(CarTreasures->TreasureMap[Treasure->iProbability].end(), Treasure);

				CarTreasures->Treasures.insert(CarTreasures->Treasures.end(), Treasure);

				if (Treasure->ItemType == 1) {//我比较贪 极品全部给我把

					CarTreasures->JPTreasures.insert(CarTreasures->JPTreasures.end(), Treasure);
				}
				else {
					if (Treasure->iProbability > CarTreasures->MaxRate2) {//看你妈呢 我比你大你就得用我的值
						CarTreasures->MaxRate2 = Treasure->iProbability;
					}
					CarTreasures->PtTreasureMap[Treasure->iProbability].insert(CarTreasures->PtTreasureMap[Treasure->iProbability].end(), Treasure);

				}

				Cfg.reset();
			}
		}

	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);

		printf("夺宝配置文件出错！\n");
	}
}

std::vector<DWORD> LoadedItemIDs1; 
std::vector<DWORD> LoadedItemIDs2; 
void LoadItemConfig()
{
	//const size_t expectedSize1 = 1000;  // 假设预估最多有1000个元素，可根据实际情况调整
	//const size_t expectedSize2 = 2000;
	//LoadedItemIDs1.reserve(expectedSize1);
	//LoadedItemIDs2.reserve(expectedSize2);
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\Item.yml");
		YAML::Node item;
		for (size_t i = 0; i < Config.size(); i++)
		{
			item = Config[i];
			//std::unique_ptr<Item> pItem = std::make_unique<Item>(); 
			Item* pItem = new Item;
			pItem->ID = item["ID"].as<UINT>();
			std::string Type = item["Type"].as<std::string>();

			pItem->Name = item["Name"].as<std::string>();
			pItem->Mess = item["Mess"].as<std::string>();
			pItem->Type = EAIT_Unknown;
			//所有皮肤
			if (Type == "EAIT_SKIN" && pItem->Name.find("测试") == std::string::npos
				&& pItem->Name.find("test") == std::string::npos
				&& pItem->Name.find("改装") == std::string::npos && pItem->Name.find("作废") == std::string::npos && pItem->Mess.find("K2级轮滑")
				== std::string::npos && pItem->Mess.find("K1级轮滑")
				== std::string::npos && pItem->Mess.find("K0级轮滑")
				== std::string::npos)

			{
				LoadedItemIDs1.push_back(pItem->ID);
			}
			if (Type == "EAIT_CAR" && pItem->Name.find("测试") == std::string::npos
				&& pItem->Name.find("test") == std::string::npos
				&& pItem->Name.find("改装") == std::string::npos && pItem->Name.find("作废") == std::string::npos && pItem->Mess.find("K2级轮滑")
				== std::string::npos && pItem->Mess.find("K1级轮滑")
				== std::string::npos && pItem->Mess.find("K0级轮滑")
				== std::string::npos)

			{
				LoadedItemIDs2.push_back(pItem->ID);
			}

			if (Type == "EAIT_CAR")
			{
				pItem->Type = EAIT_CAR;
			}
			else if (Type == "EAIT_SKIN")
			{
				pItem->Type = EAIT_SKIN;
			}
			else if (Type == "EAIT_CLOTHES")
			{
				pItem->Type = EAIT_CLOTHES;
			}
			else if (Type == "EAIT_PROP")
			{
				pItem->Type = EAIT_PROP;
			}
			else if (Type == "EAIT_PET")
			{
				pItem->Type = EAIT_PET;
			}
			else if (Type == "EAIT_STONE")
			{
				pItem->Type = EAIT_STONE;
			}
			Items[pItem->ID] = pItem;

			//item.reset();
		}
	}
	catch (const std::exception& e)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		std::cerr << "Load Item Error: " << e.what() << std::endl;
		//exit(0);
	}
	//printf("Load Item Success! [GetItemType=%d]\n", GetItemType(127618));

	//std::string itemName = GetItemName(138407);
	//printf("The name of the item is: %s\n", itemName.c_str());
	//printf("GetItemType: %d\n", GetItemType(127618));
	printf("Load Item Success!\n");


}

void LoadItemConfig1()
{
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\Item.yml");
		YAML::Node item;
		for (size_t i = 0; i < Config.size(); i++)
		{
			item = Config[i];
			Item* pItem = new Item;
			pItem->ID = item["ID"].as<UINT>();
			std::string Type = item["Type"].as<std::string>();
			pItem->Name = item["Name"].as<std::string>();
			pItem->Type = EAIT_Unknown;
			if (Type == "EAIT_CAR")
			{
				pItem->Type = EAIT_CAR;
			}
			else if (Type == "EAIT_SKIN")
			{
				pItem->Type = EAIT_SKIN;
			}
			else if (Type == "EAIT_CLOTHES")
			{
				pItem->Type = EAIT_CLOTHES;
			}
			else if (Type == "EAIT_PROP")
			{
				pItem->Type = EAIT_PROP;
			}
			else if (Type == "EAIT_PET")
			{
				pItem->Type = EAIT_PET;
			}
			else if (Type == "EAIT_STONE")
			{
				pItem->Type = EAIT_STONE;
			}
			Items[pItem->ID] = pItem;
			//item.reset();
		}
	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		printf("Load Item Error!\n");
		//exit(0);
	}
	//printf("Load Item Success! [GetItemType%d]\n", GetItemType(127618));

	printf("Load Item Success!\n");
}

UINT GetItemType(UINT ID)
{
	Item* pItem = Items[ID];
	UINT Type = EAIT_Unknown;
	if (pItem)
	{
		Type = pItem->Type;
	}
	//printf("Type:%d\n", Type);
	return Type;
}

std::string GetItemName(UINT ItemID)
{
	// 根据 ItemID 获取对应的 Item 对象
	Item* pItem = Items[ItemID];

	// 检查 Item 是否有效
	if (pItem)
	{
		return pItem->Name; // 返回物品名称
	}

	// 如果没有找到对应的物品，返回空字符串或其他默认值
	return "Item not found";
}
