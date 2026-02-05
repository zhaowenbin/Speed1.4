#include "Ranked.h"
#include "yaml-cpp/yaml.h"
extern sqlite3* PlayerDB;

//std::map<UINT, RankedAdvancedInfo*> RankedAdvanceds;
std::vector<RankedAdvancedInfo*> RankedAdvanceds;
//加载排位加分道具配置
NOINLINE void LoadRankedAdvancedConfig()
{
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Advanced\\RankedAdvanced.yml");
		for (const auto& RankedInfo : Config)
		{
			//RankedAdvancedInfo
			//YAML::Node map = Config[i];
			//printf("LoadRankedAdvancedConfig ItemId:%u Add:%u\n", RankedInfo["ItemId"].as<UINT>(), RankedInfo["Add"].as<UINT>());
			RankedAdvancedInfo* pAdvancedInfo = new RankedAdvancedInfo;
			if (pAdvancedInfo){
				pAdvancedInfo->ItemId = RankedInfo["ItemId"].as<UINT>();
				pAdvancedInfo->Add = RankedInfo["Add"].as<UINT>();
				RankedAdvanceds.emplace_back(pAdvancedInfo);
			}
		}

	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		printf("加载地图文件出错\n");
	}
	//UINT a2 = GetEquipedItemAdvanced(10004);
	//printf("a2[%d]!\n", a2);

	printf("加载排位加分道具配置完成[%d]!\n", RankedAdvanceds.size());
}

UINT GetEquipedItemAdvanced(UINT Uin) {

	//WriteEquipedItemNEW
	UINT RankAddScore = 0;
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;
	if (RankedAdvanceds.size() >= 1) {
		sql = "SELECT ItemID FROM Item WHERE Uin = ? AND ItemID = ? AND Status=1;";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
			for (const auto& RankedAdvanced : RankedAdvanceds) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, RankedAdvanced->ItemId);
				if (sqlite3_step(stmt) == SQLITE_ROW) {
					//UINT ItemID = sqlite3_column_int(stmt, 0);

					//玩家有这个道具并且佩戴了
					//printf("EquipedItemID[%d][%d]!\n", ItemID, RankedAdvanced->ItemId);

					RankAddScore += RankedAdvanced->Add;
				}

				// 重置语句，以便下次使用
				sqlite3_reset(stmt);
				// 清除之前绑定的参数，准备下一次绑定
				sqlite3_clear_bindings(stmt);
			}
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;
	}

	return RankAddScore;
}


