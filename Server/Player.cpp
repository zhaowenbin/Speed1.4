#include "Message.h"
#include<unordered_map>
#include <stdio.h>
#include <time.h>
#include <map>
#include <string>
#include <mutex>
#include "Database.h"
#include "Item.h"
#include "sqlite/sqlite3.h"
#include "yaml-cpp/yaml.h"
#include <iostream>
#include "Room.h"
//#include "ConmData.h"
//extern char* newname;
extern std::vector<DWORD> LoadedItemIDs1;
extern std::vector<DWORD> LoadedItemIDs2;

extern void LoadRegisterBoxCfg();
extern int Borderset[2];
extern int Rankset[2];
extern std::map<long, RoomNode*> Rooms;
extern std::map<long, ClientNode*> Clients;
extern std::recursive_mutex Mutex;
extern std::recursive_mutex ClientMutex;
extern sqlite3* PlayerDB;
extern ClientNode* GetClient(long Uin);
extern ClientNode Sys;
extern void NotifyRankedMatchSeasonInfo(ClientNode* Client, UINT SrcUin);
extern sqlite3* UserDB;
extern ClientNode* GetClient(long Uin);
extern UINT RankGradeLevel[8];
extern UINT GetAppellationLevel(UINT ID);
extern void NotifySkillStoneKartInfo(ClientNode* Client, UINT ItemNum, KartStoneItemInfo* Items, bool HasMoreInfo);
extern void NotifySkillStoneKartMoreInfo(ClientNode* Client, UINT ItemNum, KartStoneItemInfo* Items, bool HasMoreInfo);
extern std::string qqurl;
//extern char NPCFlag;
//顶号消息
BYTE msg900[52] = { 0 };

void NotifyUseItemResult2(ClientNode* Client, int ItemID, int UseItemNum);
void NotifySpecialActivityInfo(ClientNode* Client);
void ResponseLogin(ClientNode* Client, UINT ClientVersion, UINT LoginType, UINT ItemNum, ItemInfo* Items, bool HasMoreInfo);
void ResponseKartRefitInfoMoreInfo(ClientNode* Client, UINT ItemNum, KartRefitItemInfo* Items, bool HasMoreInfo);
extern int GetMaxScore(int gradeLevel, int childLevel);



extern std::unordered_map<long, PETITEM*> PetItems;
extern PETITEM* GetPetItem(long PetID);
BOOL IsUserInTopList(long Uin);
UINT *RankTopList;
UINT* CharmTopList;
UINT* HonorTopList;
UINT* KartTopList;
UINT* ExperienceTopList;
UINT* BugletTopList;
UINT* GuildTopList;
UINT* LoverTopList;
UINT* NobleTopList;
UINT* EmperorTopList;
UINT* GuildScoreTopList;
UINT* GardenTopList;
INT AchievePointSum = 0;
std::mutex Achieve;
std::map<UINT, AchieveInfo*> AchieveInfosems;// 成就列表
extern sqlite3* PlayerDB3;

extern void DeleteClientBySystem(ClientNode* Client);

void LoadAchieveInfo()//成就
{
	YAML::Node Config = YAML::LoadFile(".\\Config\\AchieveInfo.yml");
	for (size_t i = 0; i < Config.size(); i++)
	{
		YAML::Node item = Config[i];
		AchieveInfo* Achieve = new AchieveInfo;
		Achieve->ID = item["ID"].as<UINT>();
		Achieve->ShowType = item["ShowType"].as<UINT>();
		Achieve->LogicType = item["LogicType"].as<UINT>();
		Achieve->Status = item["Status"].as<UINT>();
		Achieve->Progress = item["Progress"].as<UINT>();
		Achieve->TotalProgress = item["TotalProgress"].as<UINT>();
		AchievePointSum += item["TotalProgress"].as<UINT>();
		Achieve->FinTime = item["FinTime"].as<LONG>();
		Achieve->AchieveValue = item["AchieveValue"].as<LONG>();
		Achieve->AchieveFlagType = item["AchieveFlagType"].as<double>();
		Achieve->zhanwei = item["zhanwei"].as<UINT>();
		AchieveInfosems[Achieve->ID] = Achieve;
	}
	printf("LoadAchieveInfo success\n");
}
void AutoDeleteClient()
{
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter;
	for (iter = Clients.begin(); iter != Clients.end();)
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			if (DstClient->deleteflag)
			{
				iter = Clients.erase(iter);
				delete DstClient;
			}
			else
			{
				iter++;
			}
		}
		else
		{
			iter++;
		}
	}
}
BOOL IsUserInTopList(long Uin)
{
	for (char i = 0; i < 30; i++)
	{
		if (CharmTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	for (char i = 0; i < 30; i++)
	{
		if (ExperienceTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	for (char i = 0; i < 30; i++)
	{
		if (KartTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	for (char i = 0; i < 30; i++)
	{
		if (HonorTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	for (char i = 0; i < 30; i++)
	{
		if (RankTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	for (char i = 0; i < 30; i++)
	{
		if (BugletTopList[i] == Uin)
		{
			return TRUE;
		}
	}
	return FALSE;

}
void UpdateTopList()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	//荣誉红人数组
	int index = 0;
	sql = "SELECT Uin FROM BaseInfo order by TotalHonor DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			HonorTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//魅力红人数组
	index = 0;
	sql = "SELECT Uin FROM BaseInfo order by Charm DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			CharmTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//排位红人数组
	index = 0;
	sql = "SELECT R.Uin FROM RankInfo R join BaseInfo B on R.Uin=B.Uin order by R.GradeLevel DESC,R.GradeScore DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			RankTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//赛车红人数组
	index = 0;
	sql = sql = "select I.Uin as Uin,count(I.ItemType) as KartNum  From Item I Join BaseInfo B on I.Uin=B.Uin where ItemType=1 group by I.Uin order by KartNum DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			KartTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//等级红人数组
	index = 0;
	sql = "SELECT Uin FROM BaseInfo order by Experience DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			ExperienceTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//喇叭红人数组
	index = 0;
	sql = "SELECT Uin FROM BaseInfo order by BugletTalk DESC limit 0,30;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			BugletTopList[index] = sqlite3_column_int(stmt, 0);
			index++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}
void LoadTopList()
{
	RankTopList = new UINT[30];
	CharmTopList = new UINT[30];
	HonorTopList = new UINT[30];
	KartTopList = new UINT[30];
	ExperienceTopList = new UINT[30];
	BugletTopList = new UINT[30];
	memset(RankTopList, 0, sizeof(UINT) * 30);
	memset(CharmTopList, 0, sizeof(UINT) * 30);
	memset(HonorTopList, 0, sizeof(UINT) * 30);
	memset(KartTopList, 0, sizeof(UINT) * 30);
	memset(ExperienceTopList, 0, sizeof(UINT) * 30);
	memset(BugletTopList, 0, sizeof(UINT) * 30);
	UpdateTopList();
}



BOOL WritePlayerDBBaseInfo(BYTE*& p, UINT Uin,ClientNode* Client)
{ //PlayerDBBaseInfo
	
	WORD len;
	BYTE* pPlayerDBBaseInfo = p;
	Write16(pPlayerDBBaseInfo, 0); //len

	char* NickName = NULL;
	char* newname = NULL;
	char Gender = 0;
	char Country = 0;
	UINT License = 0;
	UINT Experience = 0;
	UINT SuperMoney = 0;
	UINT Money = 0;
	UINT WinNum = 0;
	UINT SecondNum = 0;
	UINT ThirdNum = 0;
	UINT TotalNum = 0;
	UINT CurHonor = 0;
	UINT TotalHonor = 0;
	UINT TodayHonor = 0;
	UINT RelaxTime = 0;
	UINT MonthDurationBefor = 0;
	UINT MonthDurationCur = 0;
	UINT Charm = 0;
	UINT DurationGame = 0;
	UINT DanceExp = 0;
	UINT Coupons = 0;
	UINT Admiration = 0;
	UINT LuckMoney = 0;	
	UINT TeamWorkExp = 0;
	UINT RegTime = 0;
	std::string Signature = "";
	UINT WearAppellation = 0;
	UINT SetUseQQHead = 0;
	UINT SetUseQQKuang = 0;
	UINT EquipBackPlateId = 0;
	std::string qq = "";
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	UINT AchievePoint = AchievePointSum; 

	sql = "SELECT NickName,Gender,Country,License,Experience,SuperMoney,Money,WinNum,SecondNum,ThirdNum,TotalNum,CurHonor,TotalHonor,TodayHonor,RelaxTime,MonthDurationBefor,MonthDurationCur,Charm,DurationGame,DanceExp,Coupons,Admiration,LuckMoney,TeamWorkExp,AchievePoint,RegTime,Signature,WearAppellation,SetUseQQHead,SetUseQQKuang,EquipBackPlateId,qq  FROM BaseInfo  WHERE Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			NickName = (char*)sqlite3_column_text(stmt, 0);
			newname = myutf8trans(NickName);

			Gender = sqlite3_column_int(stmt, 1);
			Country = sqlite3_column_int(stmt, 2);
			License = sqlite3_column_int(stmt, 3);
			Experience = sqlite3_column_int(stmt, 4);
			SuperMoney = sqlite3_column_int(stmt, 5);
			Money = sqlite3_column_int(stmt, 6);
			WinNum = sqlite3_column_int(stmt, 7);
			SecondNum = sqlite3_column_int(stmt, 8);
			ThirdNum = sqlite3_column_int(stmt, 9);
			TotalNum = sqlite3_column_int(stmt, 10);
			CurHonor = sqlite3_column_int(stmt, 11);
			TotalHonor = sqlite3_column_int(stmt, 12);
			TodayHonor = sqlite3_column_int(stmt, 13);
			RelaxTime = sqlite3_column_int(stmt, 14);
			MonthDurationBefor = sqlite3_column_int(stmt, 15);
			MonthDurationCur = sqlite3_column_int(stmt, 16);
			Charm = sqlite3_column_int(stmt, 17);
			DurationGame = sqlite3_column_int(stmt, 18);
			DanceExp = sqlite3_column_int(stmt, 19);
			Coupons = sqlite3_column_int(stmt, 20);
			Admiration = sqlite3_column_int(stmt, 21);
			LuckMoney = sqlite3_column_int(stmt, 22);
			TeamWorkExp = sqlite3_column_int(stmt, 23);
			AchievePoint = sqlite3_column_int(stmt, 24);
			RegTime = sqlite3_column_int(stmt, 25);
			Signature = (char*)sqlite3_column_text(stmt, 26);
			WearAppellation= sqlite3_column_int(stmt, 27);
			SetUseQQHead = sqlite3_column_int(stmt, 28);
			SetUseQQKuang= sqlite3_column_int(stmt, 29);
            EquipBackPlateId=sqlite3_column_int(stmt, 30);
			qq= (char*)sqlite3_column_text(stmt, 31);
			Client->WearAppellation = WearAppellation; //佩戴的称号
		}
		else
		{
			sqlite3_finalize(stmt);
			stmt = NULL;
			return FALSE;//查不到人返回
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	memset(pPlayerDBBaseInfo, 0, 17);
	if (newname)
	{
		memcpy((char*)pPlayerDBBaseInfo, newname, strlen(newname));
		delete[] newname;
		newname = NULL;
	}
	pPlayerDBBaseInfo += MaxNickName;
	

	Write8(pPlayerDBBaseInfo, Gender | 0x48);//性别
	Write8(pPlayerDBBaseInfo, Country);
	Write32(pPlayerDBBaseInfo, License);//许可证，驾照
	Write32(pPlayerDBBaseInfo, Experience);//Experience 经验数量决定等级显示
	Write32(pPlayerDBBaseInfo, SuperMoney); //点券
	Write32(pPlayerDBBaseInfo, Money); //酷币
	Write32(pPlayerDBBaseInfo, WinNum);
	Write32(pPlayerDBBaseInfo, SecondNum);
	Write32(pPlayerDBBaseInfo, ThirdNum);
	Write32(pPlayerDBBaseInfo, TotalNum);
	Write32(pPlayerDBBaseInfo, CurHonor);//荣誉
	Write32(pPlayerDBBaseInfo, TotalHonor);
	Write32(pPlayerDBBaseInfo, TodayHonor);
	Write32(pPlayerDBBaseInfo, RelaxTime);//休闲时间
	Write32(pPlayerDBBaseInfo, MonthDurationBefor);
	Write32(pPlayerDBBaseInfo, MonthDurationCur);
	Write32(pPlayerDBBaseInfo, Charm);//魅力值
	Write32(pPlayerDBBaseInfo, DurationGame);
	Write32(pPlayerDBBaseInfo, DanceExp);
	Write32(pPlayerDBBaseInfo, Coupons); //消费券
	Write32(pPlayerDBBaseInfo, Admiration);
	Write32(pPlayerDBBaseInfo, LuckMoney);
	Write32(pPlayerDBBaseInfo, TeamWorkExp);
	Write32(pPlayerDBBaseInfo, AchievePoint);//成就点
	Write32(pPlayerDBBaseInfo, RegTime);

	strcpy_s((char*)pPlayerDBBaseInfo, MaxSignature, Signature.c_str());
	pPlayerDBBaseInfo += MaxSignature;
	//Write32(pPlayerDBBaseInfo, SetUseQQHead);
	//Write32(pPlayerDBBaseInfo, SetUseQQKuang);
	//Write32(pPlayerDBBaseInfo, EquipBackPlateId);

	Write32(pPlayerDBBaseInfo, 0); //LuckyMatchPoint
	Write32(pPlayerDBBaseInfo, 0); //LuckyMatchNum
	Write16(pPlayerDBBaseInfo, 0); //LuckyMatchFirstNum
	Write8(pPlayerDBBaseInfo, 0); //LuckyMatchBestRand
	Write32(pPlayerDBBaseInfo, 0); //LuckyMatchWinNum
	Write32(pPlayerDBBaseInfo, 0); //FizzPointTotal
	Write16(pPlayerDBBaseInfo, 0); //FizzPointDaily
	Write16(pPlayerDBBaseInfo, 0); //FizzPointWeekly
	Write16(pPlayerDBBaseInfo, 0); //FizzPointLastWeek 上周流行音乐
	Write8(pPlayerDBBaseInfo, 0); //FizzLotteryStatus
	Write32(pPlayerDBBaseInfo, 0); //FizzLastUpdateTime
	Write32(pPlayerDBBaseInfo, 0); //SNSLocaleCode 
	Write32(pPlayerDBBaseInfo, 0); //AuctionRightUnlockTime 
	Write8(pPlayerDBBaseInfo, 0); //ReserveFlag 保留标志
	Write32(pPlayerDBBaseInfo, 999999); //CurConsumeScore当前消费分数
	Write32(pPlayerDBBaseInfo, 999999); //HistoryConsumeScore
	Write8(pPlayerDBBaseInfo, 0); //CrashModeSponsorID崩溃模式发起人id
	Write32(pPlayerDBBaseInfo, 9999999); //Popularity人气
	Write32(pPlayerDBBaseInfo, 0); //LadderMatchAchievePoint阶梯匹配实现点
	Write32(pPlayerDBBaseInfo, 0); //Cash现金
	Write32(pPlayerDBBaseInfo, 1); //PlayerGPMIdentity玩家GPM身份
	Write32(pPlayerDBBaseInfo, 9999999); //PointTotalScore积分总分
	Write32(pPlayerDBBaseInfo, 9742); //totalMapMedalNum
	Write32(pPlayerDBBaseInfo, 0); //lastMapMedalNum
	Write32(pPlayerDBBaseInfo, 9742); //curMapMedalNum
	Write32(pPlayerDBBaseInfo, 451); //curMapMedalSeasonId
	Write32(pPlayerDBBaseInfo, 0); //lastClearMapMedalTime
#ifndef ZingSpeed
	Write32(pPlayerDBBaseInfo, 0); //max2048Score
	Write32(pPlayerDBBaseInfo, 0); //curPlay2048LeftNum
	Write32(pPlayerDBBaseInfo, 0); //CheerValue欢呼值
	Write16(pPlayerDBBaseInfo, 0x2b); //SeasonID赛季id
	Write32(pPlayerDBBaseInfo, 0); //LastCheerValue
	Write32(pPlayerDBBaseInfo, 0); //SpeedBean飞车豆
	Write32(pPlayerDBBaseInfo, 0); //SpeedCoin飞车币
#endif

	len = pPlayerDBBaseInfo - p;
	Set16(p, len);
	p += len;
}

void WritePlayerGuildInfo(BYTE*& p, UINT Uin, ClientNode* Client)
{ //PlayerGuildInfo
	WORD len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* GuildName = NULL;
	char* newname = NULL;
	int GuildID = 0;
	char Duty = 0;
	BYTE* pPlayerGuildInfo = p;
	Write16(pPlayerGuildInfo, 0); //len
	sql = "SELECT GI.GuildID,GI.Duty,GL.Name FROM GuildInfo GI join GuildList GL on GI.GuildID=GL.ID where GI.Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			GuildID = sqlite3_column_int(stmt, 0);
			Duty = sqlite3_column_int(stmt, 1);
			GuildName = (char*)sqlite3_column_text(stmt, 2);
			newname = myutf8trans(GuildName);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	memset(pPlayerGuildInfo, 0, 17);
	if (newname)
	{
		memcpy(pPlayerGuildInfo, newname, strlen(newname));
		delete[] newname;
	}
	pPlayerGuildInfo += 17;

	Write16(pPlayerGuildInfo, Duty); //Duty 
	Write32(pPlayerGuildInfo, GuildID); //GuildID
	Write32(pPlayerGuildInfo, 0); //Right
	Write32(pPlayerGuildInfo, 0); //Medal
	Write32(pPlayerGuildInfo, 0); //Contribute

	memset(pPlayerGuildInfo, 0, 9); //m_szDutyTitle[]:
	pPlayerGuildInfo += 9;

	len = pPlayerGuildInfo - p;
	Set16(p, len);
	p += len;
}
UINT WriteEquipedItem(BYTE*& p, ClientNode* Client)//写入当前装备的项目让对方看到的
{ //EquipedItem
	const char* psql = NULL;
	sqlite3_stmt* pstmt = NULL;
	WORD len;

	BYTE* pItemNum = p;
	Write16(p, 0); //EquipedItemNum

	
	
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result,presult;
	size_t i = 0;
	UINT KartItemId = 0;
	sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute  FROM Item WHERE Uin = ?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			UINT ItemID = sqlite3_column_int(stmt, 0);
			BYTE Status = sqlite3_column_int(stmt, 3);

			if (Status)
			{ //PlayerItemInfo
				i++;
				if (GetItemType(ItemID) == EAIT_CAR)
				{
					Client->KartID=ItemID;

					//printf("WriteEquipedItem Uin:%d KartID:%d\n", Client->Uin, Client->KartID);

					if (Client->KartSkinID != 0)
					{
						ItemID = Client->KartSkinID;
					}
					//KartItemId = ItemID;
				}
				BYTE* pItemInfo = p;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, ItemID);
				Write32(pItemInfo, sqlite3_column_int(stmt, 1));
				Write32(pItemInfo, sqlite3_column_int(stmt, 2));
				Write8(pItemInfo, Status);
				Write32(pItemInfo, sqlite3_column_int(stmt, 4));
				Write32(pItemInfo, sqlite3_column_int(stmt, 5));
#ifndef ZingSpeed
				Write16(pItemInfo, 0); //ItemType
#endif
				len = pItemInfo - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set16(pItemNum, (WORD)i);
	
	return KartItemId;
}

UINT WriteEquipedItem2(BYTE*& p, long Uin,ClientNode* Client)//写入当前装备的项目让对方看到的
{ //EquipedItem
	WORD len;

	BYTE* pItemNum = p;
	Write16(p, 0); //EquipedItemNum

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	size_t i = 0;
	UINT KartItemId = 0;
	sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute  FROM Item WHERE Uin = ?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			UINT ItemID = sqlite3_column_int(stmt, 0);
			BYTE Status = sqlite3_column_int(stmt, 3);

			if (Status)
			{ //PlayerItemInfo
				i++;
				if (GetItemType(ItemID) == EAIT_CAR)
				{
					KartItemId = ItemID;
				}

				BYTE* pItemInfo = p;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, ItemID);
				Write32(pItemInfo, sqlite3_column_int(stmt, 1));
				Write32(pItemInfo, sqlite3_column_int(stmt, 2));
				Write8(pItemInfo, Status);
				Write32(pItemInfo, sqlite3_column_int(stmt, 4));
				Write32(pItemInfo, sqlite3_column_int(stmt, 5));
#ifndef ZingSpeed
				Write16(pItemInfo, 0); //ItemType
#endif
				len = pItemInfo - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set16(pItemNum, (WORD)i);

	return KartItemId;
}

void WriteVisbleInfo(ClientNode* Client, BYTE*& p, UINT Uin, char SeatID, short PlayerID)//写其他玩家可见信息
{ //PlayerRoomVisibleInfo
	//printf("PlayerID：%d\n", PlayerID);

	WORD len;
	int Identity = ID_IDENTIFY_QQLEVEL1 | ID_IDENTIFY_QQLEVEL2 | ID_IDENTIFY_QQLEVEL3 | ID_IDENTIFY_SPEEDMEMBER | ID_IDENTIFY_QQFLAG | ID_IDENTIFY_HAVEWORD | ID_IDENTIFY_FINISHQQFLAG;

	BYTE* pPlayerRoomVisibleInfo = p;
	Write16(pPlayerRoomVisibleInfo, 0); //len

	Write32(pPlayerRoomVisibleInfo, Uin); //Uin
	if (HonorTopList[0] == Uin)
	{
		Identity |= ID_IDENTIFY_KING;
	}
	else if (HonorTopList[1] == Uin || HonorTopList[2] == Uin)
	{
		Identity |= ID_IDENTIFY_INFANTE;
	}
	Write32(pPlayerRoomVisibleInfo, Identity); //Identity
	Write8(pPlayerRoomVisibleInfo, SeatID); //SeatID
	Write8(pPlayerRoomVisibleInfo, 0); //TeamID
	Write16(pPlayerRoomVisibleInfo, PlayerID); //PlayerID
	Write8(pPlayerRoomVisibleInfo, 0); //Status

	WritePlayerDBBaseInfo(pPlayerRoomVisibleInfo, Uin, Client);
	WritePlayerGuildInfo(pPlayerRoomVisibleInfo, Uin, Client);
	WriteEquipedItem(pPlayerRoomVisibleInfo, Client);





	Write16(pPlayerRoomVisibleInfo, 1); //PetNum in WriteVisbleInfo


	{ //PetInfo
	   //国服宠物数据结构
		BYTE* pPetInfo = pPlayerRoomVisibleInfo;
		Write16(pPetInfo, 0); //len
		Write32(pPetInfo, Uin); //Uin
		Write32(pPetInfo, Client->PetID); //PetId黄金神兽  
		memset(pPetInfo, 0, 17);
		memcpy(pPetInfo, "宠物", 5);
		pPetInfo += 17;
		Write32(pPetInfo, 0);
		Write32(pPetInfo, 0);
		Write8(pPetInfo, 0);

		Write8(pPetInfo, Client->PetStatus);//当前宠物形态 黄金神兽 最高4级 

		Write16(pPetInfo, 0x00);//SkillNum

		Write32(pPetInfo, 0x0a); //StrengLevel强化等级 个人信息宠物图标有+5
		Write8(pPetInfo, 0x4); //TopStatus 变形形态
		//变形功能大于1开启
		{ //CommonInfo
			BYTE* pCommonInfo = pPetInfo;
			Write16(pCommonInfo, 0); //len

			Write32(pCommonInfo, 0x5); //HuanHuaLevel幻化等级
			Write8(pCommonInfo, 0x1); //CanHuanHua

			len = pCommonInfo - pPetInfo;
			Set16(pPetInfo, (WORD)len);
			pPetInfo += len;
		}
		len = pPetInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);

		pPlayerRoomVisibleInfo += len;
	}



	{ //PlayerGuildMatchInfo
		BYTE* pPlayerGuildMatchInfo = pPlayerRoomVisibleInfo;
		Write16(pPlayerGuildMatchInfo, 0); //len

		Write32(pPlayerGuildMatchInfo, 0); //SelfPoint
		Write32(pPlayerGuildMatchInfo, 0); //WinNum
		Write32(pPlayerGuildMatchInfo, 0); //TotalNum

		len = pPlayerGuildMatchInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	char IsInTopList = 0;
	IsInTopList = IsUserInTopList(Uin);

	Write8(pPlayerRoomVisibleInfo, IsInTopList); //IsInTopList
	Write8(pPlayerRoomVisibleInfo, 0); //LoverRaceOrPro
	Write8(pPlayerRoomVisibleInfo, 0); //TmpEffectNum
	//m_stPlayerRoomVisibleInfo[].m_aiTmpEffectItems[]


	Write8(pPlayerRoomVisibleInfo, 0); //OBState
	Write8(pPlayerRoomVisibleInfo, 0); //DebutOrX5
	Write8(pPlayerRoomVisibleInfo, 0); //RandKeyFlag


	Write16(pPlayerRoomVisibleInfo, 0x0107); //VipFlag

	Write8(pPlayerRoomVisibleInfo, 0); //HaveAppellation

	{ //NobleInfo
		BYTE* pNobleInfo = pPlayerRoomVisibleInfo;
		Write16(pNobleInfo, 0); //len

		Write32(pNobleInfo, Client->NobleID); //NobleID
		Write8(pNobleInfo, Client->NobleLevel); //NobleLevel
		Write32(pNobleInfo, Client->NoblePoint); //NoblePoint
		Write32(pNobleInfo, -1); //NobleLeftDays

		len = pNobleInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}

	Write8(pPlayerRoomVisibleInfo, 0); //HasCarryWizard
#ifndef ZingSpeed
	{ //GuildVipBaseInfo
		BYTE* pGuildVipBaseInfo = pPlayerRoomVisibleInfo;
		Write16(pGuildVipBaseInfo, 0); //len

		Write8(pGuildVipBaseInfo, Client->GuildVipLevel); //GuildVipLevel
		Write32(pGuildVipBaseInfo, Client->GuildVipPoint); //GuildVipPoint

		len = pGuildVipBaseInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
#endif
	Write32(pPlayerRoomVisibleInfo, 0); //ExFlag

	Write8(pPlayerRoomVisibleInfo, 0); //HaveLDMBaseInfo


	Write8(pPlayerRoomVisibleInfo, 0); //HasWl

#ifndef ZingSpeed
	Write8(pPlayerRoomVisibleInfo, 1); //HasLoverVip
	for (size_t i = 0; i < 1; i++)
	{ //LoverVipInfo
		BYTE* pLoverVipInfo = pPlayerRoomVisibleInfo;
		Write16(pLoverVipInfo, 0); //len

		Write8(pLoverVipInfo, Client->LoverVipLevel); //LoverVipLevel
		Write32(pLoverVipInfo, Client->LoverVipPoint); //LoverVipPoint
		Write8(pLoverVipInfo, 0); //GrowRate

		len = pLoverVipInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
#endif ZingSpeed
	Write8(pPlayerRoomVisibleInfo, 0); //HasBattleModeSkillInfoList

	Write8(pPlayerRoomVisibleInfo, 1); //HasGarden
	for (size_t i = 0; i < 1; i++)
	{ //PersonalGardenBaseInfo
		BYTE* pPersonalGardenBaseInfo = pPlayerRoomVisibleInfo;
		Write16(pPersonalGardenBaseInfo, 0); //len

		Write8(pPersonalGardenBaseInfo, Client->GardenLevel); //GardenLevel
		Write32(pPersonalGardenBaseInfo, Client->GardenPoint); //GardenPoint
		Write8(pPersonalGardenBaseInfo, 10); //GrowRate
		Write32(pPersonalGardenBaseInfo, -1); //GardenExpireTime
		{ //SimpleInfo
			BYTE* pSimpleInfo = pPersonalGardenBaseInfo;
			Write16(pSimpleInfo, 0); //len

			Write32(pSimpleInfo, 0); //WeekPopularity
			Write32(pSimpleInfo, 0); //TotalPopularity
			Write32(pSimpleInfo, 0); //LastUpdatePopularityTime
			Write8(pSimpleInfo, 0); //PrivateType

			len = pSimpleInfo - pPersonalGardenBaseInfo;
			Set16(pPersonalGardenBaseInfo, (WORD)len);
			pPersonalGardenBaseInfo += len;
		}

		len = pPersonalGardenBaseInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	{ //ConsumeVipInfo
		BYTE* pConsumeVipInfo = pPlayerRoomVisibleInfo;
		Write16(pConsumeVipInfo, 0); //len

		Write32(pConsumeVipInfo, 9); //VipLevel
		Write32(pConsumeVipInfo, 0); //CharmValueOfMonth
		Write32(pConsumeVipInfo, 0); //SearchTreasureNums
		Write32(pConsumeVipInfo, 0); //GetTreasureNums

		len = pConsumeVipInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write8(pPlayerRoomVisibleInfo, 1); //HaveBaby
	{ //LoverBabyInfo
		BYTE* pLoverBabyInfo = pPlayerRoomVisibleInfo;
		Write16(pLoverBabyInfo, 0); //len

		Write32(pLoverBabyInfo, 71555); // LoveBabyID
		Write32(pLoverBabyInfo, 71555); //ItemID
		Write32(pLoverBabyInfo, 5);		 // GrowValue
		Write32(pLoverBabyInfo, 5);		 // MentalValue
		Write32(pLoverBabyInfo, 5);			 // BabyProfileLevel
		Write32(pLoverBabyInfo, 5);			 // BabyStrengthLevel
		Write32(pLoverBabyInfo, 100);			 // BabyGrowLevel
		memset(pLoverBabyInfo, 0, 17);
		memcpy(pLoverBabyInfo, "宝宝1", 5); //LoveBabyNickName[]
		pLoverBabyInfo += 17;
		Write16(pLoverBabyInfo, 0); // BabyStat
		Write16(pLoverBabyInfo, Client->LoverBaby1EquipStat); // EquipStat
		Write16(pLoverBabyInfo, 5);//LoverBabyTransferdStatus

		len = pLoverBabyInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	{ //EmperorInfo钻皇信息
		BYTE* pEmperorInfo = pPlayerRoomVisibleInfo;
		Write16(pEmperorInfo, 0); //len

		Write8(pEmperorInfo, Client->EmperorLevel); //EmperorLevel
		Write32(pEmperorInfo, Client->EmperorPoint); //EmperorPoint
		Write32(pEmperorInfo, -1); //EmperorLeftDays
		Write8(pEmperorInfo, 10); //EmperorGrowRate

		len = pEmperorInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write16(pPlayerRoomVisibleInfo, 0); //RaceCardNums

	{ //GansterScoreInfo
		BYTE* pGansterScoreInfo = pPlayerRoomVisibleInfo;
		Write16(pGansterScoreInfo, 0); //len

		Write32(pGansterScoreInfo, 0); //GansterSeasonID
		Write32(pGansterScoreInfo, 0); //GansterScore
		Write32(pGansterScoreInfo, 0); //PoliceScore
		Write32(pGansterScoreInfo, 0); //TotalGansterScore

		len = pGansterScoreInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write32(pPlayerRoomVisibleInfo, 0); //OlympicId
	Write32(pPlayerRoomVisibleInfo, 0); //NPCEliminateWinTimes
	Write8(pPlayerRoomVisibleInfo, 0); //OriginTeamID
	Write8(pPlayerRoomVisibleInfo, 0); //NxNpc
	Write16(pPlayerRoomVisibleInfo, 0); //NxNpcAILevel
	{ //EquippedActiveKartInfo
		BYTE* pEquippedActiveKartInfo = pPlayerRoomVisibleInfo;
		Write16(pEquippedActiveKartInfo, 0); //len

		Write8(pEquippedActiveKartInfo, 0); //HaveActiveInfo
		Write32(pEquippedActiveKartInfo, 0); //KartID
		Write32(pEquippedActiveKartInfo, 0); //ActiveLevel

		len = pEquippedActiveKartInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write8(pPlayerRoomVisibleInfo, 0); //SpecialActivityStatus
	Write8(pPlayerRoomVisibleInfo, 0); //AreaID
	Write8(pPlayerRoomVisibleInfo, 1); //HaveRaiseSecondBaby
	{ //SecondLoverBabyInfo
		BYTE* pSecondLoverBabyInfo = pPlayerRoomVisibleInfo;
		Write16(pSecondLoverBabyInfo, 0); //len
		Write32(pSecondLoverBabyInfo, 71554); // LoveBabyID
		Write32(pSecondLoverBabyInfo, 71554); //ItemID
		Write32(pSecondLoverBabyInfo, 5);		 // GrowValue
		Write32(pSecondLoverBabyInfo, 5);		 // MentalValue
		Write32(pSecondLoverBabyInfo, 5);			 // BabyProfileLevel
		Write32(pSecondLoverBabyInfo, 5);			 // BabyStrengthLevel
		Write32(pSecondLoverBabyInfo, 100);			 // BabyGrowLevel
		memset(pSecondLoverBabyInfo, 0, 17);
		memcpy(pSecondLoverBabyInfo, "宝宝2", 5); //LoveBabyNickName[]
		pSecondLoverBabyInfo += 17;
		Write16(pSecondLoverBabyInfo, 0); // BabyStat
		Write16(pSecondLoverBabyInfo, Client->LoverBaby2EquipStat); // EquipStat
		Write16(pSecondLoverBabyInfo, 5);//LoverBabyTransferdStatus
		len = pSecondLoverBabyInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}

	Write8(pPlayerRoomVisibleInfo, 1); //HasRankedMatchInfo
	for (size_t i = 0; i < 1; i++)
	{ //RankedMatchGradeInfo
		BYTE* pRankedMatchGradeInfo = pPlayerRoomVisibleInfo;
		Write16(pRankedMatchGradeInfo, 0); //len

		Write32(pRankedMatchGradeInfo, RankGradeLevel[Client->GradeLevel]); //GradeLevel
		Write32(pRankedMatchGradeInfo, Client->ChildLevel); //ChildLevel
		Write32(pRankedMatchGradeInfo, 0); //GradeScore
		Write32(pRankedMatchGradeInfo, 0); //MaxGradeScore
		Write32(pRankedMatchGradeInfo, 0); //TotalScore

		len = pRankedMatchGradeInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write8(pPlayerRoomVisibleInfo, 0); //HasHuanLingChangeInfo

	Write8(pPlayerRoomVisibleInfo, 0); //EquipSealType
	Write16(pPlayerRoomVisibleInfo, 0); //Role
	Write8(pPlayerRoomVisibleInfo, 0); //SpecialActivityIDNum
	Write8(pPlayerRoomVisibleInfo, 0); //CrewID
	Write8(pPlayerRoomVisibleInfo, 1); //SpecialActivityInfoNum 职业生涯图标段位
	for (size_t i = 0; i < 1; i++)
	{ //SpecialActivityInfo
		BYTE* pSpecialActivityInfo = pPlayerRoomVisibleInfo;
		Write16(pSpecialActivityInfo, 0); //len

		Write8(pSpecialActivityInfo, 1); //ProfessionLicenseInfoNum
		for (size_t i = 0; i < 1; i++)
		{ //ProfessionLicenseInfo
			BYTE* pProfessionLicenseInfo = pSpecialActivityInfo;
			Write16(pProfessionLicenseInfo, 0); //len

			Write8(pProfessionLicenseInfo, 6); //BigLevel
			Write8(pProfessionLicenseInfo, 5); //SmallLevel

			len = pProfessionLicenseInfo - pSpecialActivityInfo;
			Set16(pSpecialActivityInfo, (WORD)len);
			pSpecialActivityInfo += len;
		}

		len = pSpecialActivityInfo - pPlayerRoomVisibleInfo;
		Set16(pPlayerRoomVisibleInfo, (WORD)len);
		pPlayerRoomVisibleInfo += len;
	}
	Write8(pPlayerRoomVisibleInfo, 0); //ParaNum

	Write8(pPlayerRoomVisibleInfo, 0); //ItemNum

	Write8(pPlayerRoomVisibleInfo, 0); //TDCExcluItemNum

	Write8(pPlayerRoomVisibleInfo, 0); //EquipNiChangItemNum

	Write8(pPlayerRoomVisibleInfo, 0); //TestKartGameType
	Write32(pPlayerRoomVisibleInfo, 0); //GameTestKartID
	Write8(pPlayerRoomVisibleInfo, 0); //HasStarsFightingInfo

	Write8(pPlayerRoomVisibleInfo, 0); //RoomBGSetting


	len = pPlayerRoomVisibleInfo - p;
	Set16(p, len);
	p += len;
}



int RegisterBoxnum = 0;
ItemInfo* RegisterBox2 = NULL;
void LoadRegisterBoxCfg()
{
	int allitem;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\RegisterBox.yml");
		allitem = Config.size();
		RegisterBoxnum = allitem;
		RegisterBox2 = new ItemInfo[allitem];
		memset(RegisterBox2, 0, sizeof(ItemInfo) * allitem);
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = Config[j];//0开头
			RegisterBox2[j].ItemID = ItemCfg["ItemId"].as<int>();
			RegisterBox2[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			RegisterBox2[j].ObtainTime = ItemCfg["ObtainTime"].as<int>();
			RegisterBox2[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			ItemCfg.reset();
		}
		printf("Load RegisterBox Success!\n");
	}
	catch (const std::exception&)
	{
		printf("Load RegisterBox Error!\n");
	}
}
bool getall=0;
void RequestRegister2(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* newname;

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	const char* Nickname = (char*)Body;
	newname =G2U(Nickname);
	
	Body += MaxNickName;

	BYTE Gender = Read8(Body);
	BYTE Country = Read8(Body);
	BOOL isNameExist = 0;
	
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	sql = "SELECT 1 FROM BaseInfo Where NickName=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		if (newname)
		{
			sqlite3_bind_text(stmt, 1, newname, strlen(newname), SQLITE_TRANSIENT);
		}
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			isNameExist = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
	if (isNameExist != 0)
	{
		
		ResponseStartGame(Client, "用户名已存在!");
		delete[] newname;//释放内存 防止重复名过多内存泄露
		return;
	}

	
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

	sql = "INSERT INTO Player (Uin,VipFlag,IsInTopList,NobleID) VALUES (?,?,?,?);";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, 0x0107);
		sqlite3_bind_int(stmt, 3, 1);
		sqlite3_bind_int(stmt, 4, Client->Uin);
		result = sqlite3_step(stmt);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(PlayerDB));
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//注册送点券
	sql = "INSERT INTO BaseInfo (Uin,NickName,Gender,Country,SuperMoney) VALUES (?,?,?,?,1000);";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (newname)
		{
			sqlite3_bind_text(stmt, 2, newname, strlen(newname), SQLITE_TRANSIENT);
			delete[] newname;
			newname = NULL;
		}
		sqlite3_bind_int(stmt, 3, Gender);
		sqlite3_bind_int(stmt, 4, Country);
		result = sqlite3_step(stmt);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(PlayerDB));
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	UINT RoleID = Read32(Body);
	UINT HairID = Read32(Body);
	UINT FaceID = Read32(Body);
	UINT CoatID = Read32(Body);
	UINT GloveID = Read32(Body);
	UINT TrousersID = Read32(Body);
	UINT KartID = Read32(Body);
	UINT ColorID = Read32(Body);

	PlayerDB_AddItem(Client,Client->Uin, RoleID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, HairID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, FaceID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, CoatID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, GloveID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, TrousersID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, KartID, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, ColorID, 1, -1, true);
	//3D 男装
	PlayerDB_AddItem(Client, Client->Uin, 27178, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27179, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27180, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27181, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27182, 1, -1, true);
	//3D 女装
	PlayerDB_AddItem(Client, Client->Uin, 27190, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27191, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27192, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27193, 1, -1, true);
	PlayerDB_AddItem(Client, Client->Uin, 27194, 1, -1, true);
	
	
	for (int i = 0; i < RegisterBoxnum; i++)
	{   
		PlayerDB_AddItem(Client, Client->Uin, RegisterBox2[i].ItemID, RegisterBox2[i].ItemNum, RegisterBox2[i].AvailPeriod, false);
	}
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	if (getall)
	{
		PlayerDB_AddItemall(Client, Client->Uin, LoadedItemIDs1, 1, -1, false);
		PlayerDB_AddItemall(Client, Client->Uin, LoadedItemIDs2, 1, -1, false);
	}
	ItemInfo Items[200];
	size_t ItemNum = 0;
	bool HasMoreInfo = false;
	sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute  FROM Item WHERE Uin = ?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(PlayerDB2));
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	if (stmt)
	{
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Items[ItemNum].ItemID = sqlite3_column_int(stmt, 0);
			Items[ItemNum].ItemNum = sqlite3_column_int(stmt, 1);
			Items[ItemNum].AvailPeriod = sqlite3_column_int(stmt, 2);
			Items[ItemNum].Status = sqlite3_column_int(stmt, 3);
			Items[ItemNum].ObtainTime = sqlite3_column_int(stmt, 4);
			Items[ItemNum].OtherAttribute = sqlite3_column_int(stmt, 5);
			Items[ItemNum].ItemType = 0;
			if (Items[ItemNum].Status && GetItemType(Items[ItemNum].ItemID) == EAIT_CAR)
			{
				Client->KartID = Items[ItemNum].ItemID;
				//printf("KartID:%d\n", Client->KartID);
			}

			ItemNum++;
			if (ItemNum >= 200)
			{
				HasMoreInfo = true;
				break;
			}
		}
	}
	ResponseRegister(Client, Nickname, Gender, Country, ItemNum, Items);
	if (stmt)
	{
		while (HasMoreInfo)
		{
			ItemNum = 0;
			HasMoreInfo = false;
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Items[ItemNum].ItemID = sqlite3_column_int(stmt, 0);
				Items[ItemNum].ItemNum = sqlite3_column_int(stmt, 1);
				Items[ItemNum].AvailPeriod = sqlite3_column_int(stmt, 2);
				Items[ItemNum].Status = sqlite3_column_int(stmt, 3);
				Items[ItemNum].ObtainTime = sqlite3_column_int(stmt, 4);
				Items[ItemNum].OtherAttribute = sqlite3_column_int(stmt, 5);
				Items[ItemNum].ItemType = 0;
				if (Items[ItemNum].Status && GetItemType(Items[ItemNum].ItemID) == EAIT_CAR)
				{
					Client->KartID = Items[ItemNum].ItemID;
					//printf("KartID:%d\n", Client->KartID);
				}

				ItemNum++;
				if (ItemNum >= 200)
				{
					HasMoreInfo = true;
					break;
				}
			}
			NotifyClientAddItem(Client, ItemNum, Items);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	

	ResponseSkipFreshTask(Client); //跳过新手任务
}


void ResponseRegister(ClientNode* Client, const char* Nickname, BYTE  Gender, BYTE Country, UINT ItemNum, ItemInfo* Items)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin);

	strcpy_s((char*)p, MaxNickName, Nickname);
	p += MaxNickName;

	Write8(p, Gender);
	Write8(p, Country);

	Write16(p, ItemNum); //AddItemNum
	{
		for (size_t i = 0; i < ItemNum; i++)
		{
			BYTE* pItemInfo = p;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, Items[i].ItemID);
			Write32(pItemInfo, Items[i].ItemNum);
			Write32(pItemInfo, Items[i].AvailPeriod);
			Write8(pItemInfo, Items[i].Status);
			Write32(pItemInfo, Items[i].ObtainTime);
			Write32(pItemInfo, Items[i].OtherAttribute);
#ifndef ZingSpeed
			Write16(pItemInfo, Items[i].ItemType); //ItemType
#endif

			len = pItemInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}

	Write16(p, 0); //AddTaskNum

	Write8(p, 0); //ReasonLen


	len = p - buf;
	SendToClient(Client, 129, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void InsertItem(ClientNode* Client)//通知客户端加全部数据
{
	
	const char* sql;
	sqlite3_stmt* stmt = NULL;
	int result;
	bool hasMore=true;
	ItemInfo Items[200];//一次发送200条数据 老方法会卡400上限 通过responselogin后调用
	size_t ItemNum = 0;
	sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute  FROM Item WHERE Uin = ? ;";
 	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
 	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(Client->PlayerDB2));
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	if (stmt)
	{
		while (hasMore)
		{
			ItemNum = 0;
			hasMore = false;
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Items[ItemNum].ItemID = sqlite3_column_int(stmt, 0);
				Items[ItemNum].ItemNum = sqlite3_column_int(stmt, 1);
				Items[ItemNum].AvailPeriod = sqlite3_column_int(stmt, 2);
				Items[ItemNum].Status = sqlite3_column_int(stmt, 3);
				Items[ItemNum].ObtainTime = sqlite3_column_int(stmt, 4);
				Items[ItemNum].OtherAttribute = sqlite3_column_int(stmt, 5);
				Items[ItemNum].ItemType = 0;

				/*if (Items[ItemNum].ItemID == 127618)
				{
					printf("ItemID:%d Status:%d ItemType:%d\n", Items[ItemNum].ItemID, Items[ItemNum].Status, GetItemType(Items[ItemNum].ItemID) == EAIT_CAR);
				}*/

				if (Items[ItemNum].Status && GetItemType(Items[ItemNum].ItemID) == EAIT_CAR)
				{
					Client->KartID = Items[ItemNum].ItemID;
					//printf("KartID:%d\n", Client->KartID);
				}

				ItemNum++;
				if (ItemNum >=200)
				{
					hasMore = true;
					break;
				}
			}
			NotifyClientAddItem(Client, ItemNum, Items);
			ItemStatus NewStatus;
			for (size_t i = 0; i < ItemNum; i++)
			{
				if (Items[i].Status)
				{
					NewStatus.ItemID = Items[i].ItemID;
					NewStatus.NewStatus = true;
					ResponseChangeItemStatus(Client, 1,&NewStatus);
				}
			}

		}
		sqlite3_finalize(stmt);
		stmt = NULL;

	}
}

//void NotifyLoginMoreInfoNew(ClientNode* Client, sqlite3_stmt* ItemStmt, bool* HasMoreItemInfo)
//{
//	BYTE buf[18192];BYTE* p = buf;size_t len;
//	USHORT ItemCount = 0;
//	bool HasNext = false;
//
//	BYTE* pItemNum = p;
//	Write16(p, 0); //ItemNum
//	{
//		if (ItemStmt && *HasMoreItemInfo) {
//			ItemCount = 0;
//			*HasMoreItemInfo = false;
//			while (sqlite3_step(ItemStmt) == SQLITE_ROW)
//			{
//				UINT uItemID = sqlite3_column_int(ItemStmt, 0);
//				UCHAR uStatus = sqlite3_column_int(ItemStmt, 3);
//
//				if (uStatus == 1 && GetItemType(uItemID) == EAIT_CAR){
//					Client->KartID = uItemID;
//					//printf("KartID:%d\n", Client->KartID);
//				}
//
//				BYTE* pItemInfo = p;
//				Write16(pItemInfo, 0); //len
//
//				Write32(pItemInfo, uItemID);//ItemID
//				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 1));//ItemNum
//				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 2));//AvailPeriod
//				Write8(pItemInfo, uStatus);//Status
//				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 4));//ObtainTime
//				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 5));//OtherAttribute
//				Write16(pItemInfo, 0); //ItemType
//
//				len = pItemInfo - p;
//				Set16(p, (WORD)len);
//				p += len;
//
//				ItemCount++;
//				if (ItemCount >= 200) {
//					HasNext = true;
//					*HasMoreItemInfo = true;
//					break;
//				}
//			}
//		}
//	}
//	Set16(pItemNum, ItemCount);
//	//printf("ResponseLoginNEW ItemCount: %d HasNext: %d\n", ItemCount, HasNext);
//
//
//	Write16(p, 0); //TaskNum
//	/*
//m_astPlayerDBTaskInfo[].m_iTaskID
//m_astPlayerDBTaskInfo[].m_shOptionID
//m_astPlayerDBTaskInfo[].m_cStatus
//m_astPlayerDBTaskInfo[].m_bPrevStatus
//m_astPlayerDBTaskInfo[].m_iProgressRate
//m_astPlayerDBTaskInfo[].m_iOther
//m_astPlayerDBTaskInfo[].m_uiTakeTime
//m_astPlayerDBTaskInfo[].m_uiLastUpdateTime
//	*/
//
//	Write16(p, 0); //PetNum
//	
//
//	Write16(p, 0); //MapNum
//	/*
//m_astRecord[].m_iMapID
//m_astRecord[].m_iRecord
//m_astRecord[].m_iLastUpdateTime
//	*/
//
//
//	Write16(p, 0); //OverdueItemNum
//	/*
//m_astOverdueItem[].m_iItemID
//m_astOverdueItem[].m_iOverdueTime
//m_astOverdueItem[].m_iOtherAttr
//	*/
//
//	Write16(p, 0); //StoneKartNum
//	/*
//m_astKartStoneGrooveInfo[].m_iKartID
//m_astKartStoneGrooveInfo[].m_iStoneGrooveNum
//m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iStoneUseOccaType
//m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iSkillStoneID
//	*/
//
//	//Write8(p, HasNext);
//	Write16(p, HasNext);
//
//
//	len = p - buf;
//	SendToClient(Client, 223, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Notify);
//}

void NotifyLoginMoreInfoNew(ClientNode* Client, sqlite3_stmt* ItemStmt, bool* HasMoreItemInfo)
{
	BYTE buf[18192]; BYTE* p = buf; size_t len;
	USHORT ItemCount = 0;
	bool HasNext = false;
	ItemInfo Items[200];
	size_t ItemNum = 0;
	BYTE* pItemNum = p;
	Write16(p, 0); //ItemNum
	{
		if (ItemStmt && *HasMoreItemInfo) {
			ItemCount = 0;
			*HasMoreItemInfo = false;
			while (sqlite3_step(ItemStmt) == SQLITE_ROW)
			{

				BYTE* pItemInfo = p;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 0));//ItemID
				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 1));//ItemNum
				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 2));//AvailPeriod
				Write8(pItemInfo, sqlite3_column_int(ItemStmt, 3));//Status
				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 4));//ObtainTime
				Write32(pItemInfo, sqlite3_column_int(ItemStmt, 5));//OtherAttribute
				Write16(pItemInfo, 0); //ItemType
				Items[ItemNum].ItemID = sqlite3_column_int(ItemStmt, 0);
				Items[ItemNum].ItemNum = sqlite3_column_int(ItemStmt, 1);
				Items[ItemNum].AvailPeriod = sqlite3_column_int(ItemStmt, 2);
				Items[ItemNum].Status = sqlite3_column_int(ItemStmt, 3);
				Items[ItemNum].ObtainTime = sqlite3_column_int(ItemStmt, 4);
				Items[ItemNum].OtherAttribute = sqlite3_column_int(ItemStmt, 5);
				//Items[ItemNum].gender = sqlite3_column_int(ItemStmt, 6);
				Items[ItemNum].ItemType = 0;
				len = pItemInfo - p;
				Set16(p, (WORD)len);
				p += len;
				if (Items[ItemNum].Status && GetItemType(Items[ItemNum].ItemID) == EAIT_CAR)
				{
					Client->KartID = Items[ItemNum].ItemID;
					// printf("KartID:%d\n", Client->KartID);
				}
				ItemCount++;
				if (ItemCount >= 200) {
					HasNext = true;
					*HasMoreItemInfo = true;
					break;
				}
			}
		}
	}
	Set16(pItemNum, ItemCount);
	//printf("ResponseLoginNEW ItemCount: %d HasNext: %d\n", ItemCount, HasNext);


	Write16(p, 0); //TaskNum
	/*
m_astPlayerDBTaskInfo[].m_iTaskID
m_astPlayerDBTaskInfo[].m_shOptionID
m_astPlayerDBTaskInfo[].m_cStatus
m_astPlayerDBTaskInfo[].m_bPrevStatus
m_astPlayerDBTaskInfo[].m_iProgressRate
m_astPlayerDBTaskInfo[].m_iOther
m_astPlayerDBTaskInfo[].m_uiTakeTime
m_astPlayerDBTaskInfo[].m_uiLastUpdateTime
	*/

	Write16(p, 0); //PetNum

	Write16(p, 0); //MapNum
	/*
m_astRecord[].m_iMapID
m_astRecord[].m_iRecord
m_astRecord[].m_iLastUpdateTime
	*/


	Write16(p, 0); //OverdueItemNum
	/*
m_astOverdueItem[].m_iItemID
m_astOverdueItem[].m_iOverdueTime
m_astOverdueItem[].m_iOtherAttr
	*/

	Write16(p, 0); //StoneKartNum
	/*
m_astKartStoneGrooveInfo[].m_iKartID
m_astKartStoneGrooveInfo[].m_iStoneGrooveNum
m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iStoneUseOccaType
m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iSkillStoneID
	*/

	//Write8(p, HasNext);
	Write16(p, HasNext);


	len = p - buf;
	SendToClient(Client, 223, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Notify);
}


void initiOtherInfo(ClientNode* Client)
{
	char* NickName = NULL;
	char* newname = NULL;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	sql = "SELECT WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,AntiCollisionWeight,KartHeadRefitItemID,KartTailRefitItemID,KartFlankRefitItemID,KartTireRefitItemID,ShapeSuitID,Speed2Weight,DriftVecWeight,AdditionalZSpeedWeight FROM KartRefit Where Uin=? and KartID=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, Client->KartID);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{

			Client->ClientKartRefitItemInfo.WWeight = sqlite3_column_int(stmt, 0);
			
			Client->ClientKartRefitItemInfo.SpeedWeight = sqlite3_column_int(stmt, 1);
			Client->ClientKartRefitItemInfo.JetWeight = sqlite3_column_int(stmt, 2);
			Client->ClientKartRefitItemInfo.SJetWeight = sqlite3_column_int(stmt, 3);
			Client->ClientKartRefitItemInfo.AccuWeight = sqlite3_column_int(stmt, 4);
			Client->ClientKartRefitItemInfo.AntiCollisionWeight = sqlite3_column_int(stmt, 5);
			Client->ClientKartRefitItemInfo.KartHeadRefitItemID = sqlite3_column_int(stmt, 6);
			Client->ClientKartRefitItemInfo.KartTailRefitItemID = sqlite3_column_int(stmt, 7);
			Client->ClientKartRefitItemInfo.KartFlankRefitItemID = sqlite3_column_int(stmt, 8);
			Client->ClientKartRefitItemInfo.KartTireRefitItemID = sqlite3_column_int(stmt, 9);
			Client->KartSkinID = Client->ClientKartRefitItemInfo.ShapeSuitID = sqlite3_column_int(stmt, 10);
			Client->ClientKartRefitItemInfo.Speed2Weight = sqlite3_column_int(stmt, 11);
			Client->ClientKartRefitItemInfo.DriftVecWeight = sqlite3_column_int(stmt, 12);
			Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight = sqlite3_column_int(stmt, 13);
	
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	//查询PetItem所有宠物id 并查看Item是否有装备的宠物
	//多表联合查询
	sql = "SELECT P.PetID,P.Status FROM PetItem P join Item I on P.PetID=I.ItemID where I.Status=1 and I.Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result== SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Client->PetID = sqlite3_column_int(stmt, 0);
			Client->PetStatus = sqlite3_column_int(stmt, 1);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//查询改装加成
	sql = "SELECT 1 FROM Item Where ItemId=120258 and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			//Client->GlobalAddcard = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//查询宝石加成
	sql = "SELECT 1 FROM Item Where ItemId=18554 and Status=1 and Uin=?;"; //两颗四级
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Client->GlobalStone = 1;
			
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	

	
	sql = "SELECT 1 FROM Item Where ItemId=19756 and Status=1 and Uin=?;";  //三颗六级
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Client->GlobalStone = 2;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "SELECT 1 FROM Item Where ItemId=18555 and Status=1 and Uin=?;";  //三颗四级
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Client->GlobalStone = 3;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "SELECT 1 FROM Item Where ItemId=18553 and Status=1 and Uin=?;";  //五颗六级
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Client->GlobalStone = 4;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	try
	{
		//查询用户名称,魅力
		sql = "SELECT NickName,Experience,Money,SuperMoney,TotalHonor,Charm,BugletTalk,DanceExp,SetUseQQHead,SetUseQQKuang,EquipBackPlateId,qq FROM BaseInfo  WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				NickName = (char*)sqlite3_column_text(stmt, 0);
				newname = myutf8trans(NickName);
				if (newname)
				{
					memset(Client->NickName, 0, 17);
					memcpy(Client->NickName, newname, strlen(newname));
					delete[] newname;
					newname = NULL;
				}
				Client->Experience = sqlite3_column_int(stmt, 1);
				Client->Money = sqlite3_column_int(stmt, 2);
				Client->SuperMoney = sqlite3_column_int(stmt, 3);
				Client->TotalHonor = sqlite3_column_int(stmt, 4);
				Client->Charm = sqlite3_column_int(stmt, 5);
				Client->BugletTalk = sqlite3_column_int(stmt, 6);
				Client->DanceExp = sqlite3_column_int(stmt, 7);
				Client->SetUseQQHead = sqlite3_column_int(stmt, 8);
				Client->SetUseQQKuang = sqlite3_column_int(stmt, 9);
				Client->EquipBackPlateId = sqlite3_column_int(stmt, 10);
				//替换 QQ 号 
				char* qqnumber = (char*)sqlite3_column_text(stmt, 11);
				memcpy(Client->QQHeadUrl, qqnumber, MaxQQHeadUrl);
				std::string url = qqurl;
				size_t pos = qqurl.find("QQ号");
				if (pos != std::string::npos) {
					url.replace(pos, 3, Client->QQHeadUrl); // 3 是 "QQ号" 的长度
				}
				memcpy(Client->QQHeadUrl, url.c_str(), MaxQQHeadUrl);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
	

	//查询车队信息
	sql = "SELECT GI.GuildID,GI.Duty,GL.Name FROM GuildInfo GI join GuildList GL on GI.GuildID=GL.ID where GI.Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			Client->GuildID = sqlite3_column_int(stmt, 0);
			Client->GuildDuty = sqlite3_column_int(stmt, 1);
			NickName = (char*)sqlite3_column_text(stmt, 2);
			newname = myutf8trans(NickName);
			if (newname)
			{
				memset(Client->GuildName, 0, 17);
				memcpy(Client->GuildName, newname, strlen(newname));
				delete[] newname;
				newname = NULL;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}
void NotifyS2CMyKartAltasMoreInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ItemNum
	for (size_t i = 0; i < 0; i++)
	{ //ItemInfoArray
		BYTE* pItemInfoArray = p;
		Write16(pItemInfoArray, 0); //len

		Write32(pItemInfoArray, 0); //ItemID
		Write32(pItemInfoArray, 0); //RefitCout
		{ //AltasCurKartAttr
			BYTE* pAltasCurKartAttr = pItemInfoArray;
			Write16(pAltasCurKartAttr, 0); //len

			Write32(pAltasCurKartAttr, 0); //Uin
			Write32(pAltasCurKartAttr, 0); //KartId
			Write32(pAltasCurKartAttr, 0); //RefitCout
			Write16(pAltasCurKartAttr, 0); //MaxFlags
			Write16(pAltasCurKartAttr, 0); //WWeight
			Write16(pAltasCurKartAttr, 0); //SpeedWeight
			Write16(pAltasCurKartAttr, 0); //JetWeight
			Write16(pAltasCurKartAttr, 0); //SJetWeight
			Write16(pAltasCurKartAttr, 0); //AccuWeight
			Write32(pAltasCurKartAttr, 0); //ShapeRefitCount
			Write32(pAltasCurKartAttr, 0); //KartHeadRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartTailRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartFlankRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartTireRefitItemID
			{ //KartRefitExInfo
				BYTE* pKartRefitExInfo = pAltasCurKartAttr;
				Write16(pKartRefitExInfo, 0); //len

				Write8(pKartRefitExInfo, 0); //SpeedRefitStar
				Write8(pKartRefitExInfo, 0); //JetRefitStar
				Write8(pKartRefitExInfo, 0); //SJetRefitStar
				Write8(pKartRefitExInfo, 0); //AccuRefitStar
				Write8(pKartRefitExInfo, 0); //SpeedAddRatio
				Write8(pKartRefitExInfo, 0); //JetAddRatio
				Write8(pKartRefitExInfo, 0); //SJetAddRatio
				Write8(pKartRefitExInfo, 0); //AccuAddRatio

				len = pKartRefitExInfo - pAltasCurKartAttr;
				Set16(pAltasCurKartAttr, (WORD)len);
				pAltasCurKartAttr += len;
			}
			Write32(pAltasCurKartAttr, 0); //SecondRefitCount
			Write16(pAltasCurKartAttr, 0); //Speed2Weight
			Write16(pAltasCurKartAttr, 0); //DriftVecWeight
			Write16(pAltasCurKartAttr, 0); //AdditionalZSpeedWeight
			Write16(pAltasCurKartAttr, 0); //AntiCollisionWeight
			Write16(pAltasCurKartAttr, 0); //LuckyValue
			Write16(pAltasCurKartAttr, 0); //RefitLuckyValueMaxWeight
			Write32(pAltasCurKartAttr, 0); //ShapeSuitID
			Write8(pAltasCurKartAttr, 0); //LegendSuitLevel
			Write32(pAltasCurKartAttr, 0); //LegendSuitLevelChoice
			Write32(pAltasCurKartAttr, 0); //ShapeLegendSuitID

			len = pAltasCurKartAttr - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}
		{ //AltasKartStoneGrooveInfo
			BYTE* pAltasKartStoneGrooveInfo = pItemInfoArray;
			Write16(pAltasKartStoneGrooveInfo, 0); //len

			Write32(pAltasKartStoneGrooveInfo, 0); //KartID
			Write32(pAltasKartStoneGrooveInfo, 0); //StoneGrooveNum
			for (size_t i = 0; i < 0; i++)
			{ //StoneGrooveInfo
				BYTE* pStoneGrooveInfo = pAltasKartStoneGrooveInfo;
				Write16(pStoneGrooveInfo, 0); //len

				Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
				Write32(pStoneGrooveInfo, 0); //SkillStoneID

				len = pStoneGrooveInfo - pAltasKartStoneGrooveInfo;
				Set16(pAltasKartStoneGrooveInfo, (WORD)len);
				pAltasKartStoneGrooveInfo += len;
			}

			len = pAltasKartStoneGrooveInfo - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}
		{ //AltasKartActiveLevelInfo
			BYTE* pAltasKartActiveLevelInfo = pItemInfoArray;
			Write16(pAltasKartActiveLevelInfo, 0); //len

			Write32(pAltasKartActiveLevelInfo, 0); //KartType
			Write32(pAltasKartActiveLevelInfo, 0); //ItemID
			Write32(pAltasKartActiveLevelInfo, 0); //ActiveLevel

			len = pAltasKartActiveLevelInfo - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}

		len = pItemInfoArray - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //HasNext

	len = p - buf;
	SendToClient(Client, 13704, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyS2CMyKartAltas(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//UINT Karts[3] = { 129099,119059 ,109563 };
	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ItemNum
	for (size_t i = 0; i < 0; i++)
	{ //ItemInfoArray
		BYTE* pItemInfoArray = p;
		Write16(pItemInfoArray, 0); //len

		Write32(pItemInfoArray, 0); //ItemID
		Write32(pItemInfoArray, 0); //RefitCout
		{ //AltasCurKartAttr
			BYTE* pAltasCurKartAttr = pItemInfoArray;
			Write16(pAltasCurKartAttr, 0); //len

			Write32(pAltasCurKartAttr, Client->Uin); //Uin
			Write32(pAltasCurKartAttr, 0); //KartId
			Write32(pAltasCurKartAttr, 0); //RefitCout
			Write16(pAltasCurKartAttr, 0); //MaxFlags
			Write16(pAltasCurKartAttr, 0); //WWeight
			Write16(pAltasCurKartAttr, 0); //SpeedWeight
			Write16(pAltasCurKartAttr, 0); //JetWeight
			Write16(pAltasCurKartAttr, 0); //SJetWeight
			Write16(pAltasCurKartAttr, 0); //AccuWeight
			Write32(pAltasCurKartAttr, 0); //ShapeRefitCount
			Write32(pAltasCurKartAttr, 0); //KartHeadRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartTailRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartFlankRefitItemID
			Write32(pAltasCurKartAttr, 0); //KartTireRefitItemID
			{ //KartRefitExInfo
				BYTE* pKartRefitExInfo = pAltasCurKartAttr;
				Write16(pKartRefitExInfo, 0); //len

				Write8(pKartRefitExInfo, 0); //SpeedRefitStar
				Write8(pKartRefitExInfo, 0); //JetRefitStar
				Write8(pKartRefitExInfo, 0); //SJetRefitStar
				Write8(pKartRefitExInfo, 0); //AccuRefitStar
				Write8(pKartRefitExInfo, 0); //SpeedAddRatio
				Write8(pKartRefitExInfo, 0); //JetAddRatio
				Write8(pKartRefitExInfo, 0); //SJetAddRatio
				Write8(pKartRefitExInfo, 0); //AccuAddRatio

				len = pKartRefitExInfo - pAltasCurKartAttr;
				Set16(pAltasCurKartAttr, (WORD)len);
				pAltasCurKartAttr += len;
			}
			Write32(pAltasCurKartAttr, 0); //SecondRefitCount
			Write16(pAltasCurKartAttr, 0); //Speed2Weight
			Write16(pAltasCurKartAttr, 0); //DriftVecWeight
			Write16(pAltasCurKartAttr, 0); //AdditionalZSpeedWeight
			Write16(pAltasCurKartAttr, 0); //AntiCollisionWeight
			Write16(pAltasCurKartAttr, 0); //LuckyValue
			Write16(pAltasCurKartAttr, 0); //RefitLuckyValueMaxWeight
			Write32(pAltasCurKartAttr, 0); //ShapeSuitID
			Write8(pAltasCurKartAttr, 0); //LegendSuitLevel
			Write32(pAltasCurKartAttr, 0); //LegendSuitLevelChoice
			Write32(pAltasCurKartAttr, 0); //ShapeLegendSuitID

			len = pAltasCurKartAttr - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}
		{ //AltasKartStoneGrooveInfo
			BYTE* pAltasKartStoneGrooveInfo = pItemInfoArray;
			Write16(pAltasKartStoneGrooveInfo, 0); //len

			Write32(pAltasKartStoneGrooveInfo,0); //KartID
			Write32(pAltasKartStoneGrooveInfo, 0); //StoneGrooveNum
			for (size_t i = 0; i < 0; i++)
			{ //StoneGrooveInfo
				BYTE* pStoneGrooveInfo = pAltasKartStoneGrooveInfo;
				Write16(pStoneGrooveInfo, 0); //len

				Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
				Write32(pStoneGrooveInfo, 0); //SkillStoneID

				len = pStoneGrooveInfo - pAltasKartStoneGrooveInfo;
				Set16(pAltasKartStoneGrooveInfo, (WORD)len);
				pAltasKartStoneGrooveInfo += len;
			}

			len = pAltasKartStoneGrooveInfo - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}
		{ //AltasKartActiveLevelInfo
			BYTE* pAltasKartActiveLevelInfo = pItemInfoArray;
			Write16(pAltasKartActiveLevelInfo, 0); //len

			Write32(pAltasKartActiveLevelInfo, 0); //KartType
			Write32(pAltasKartActiveLevelInfo, 0); //ItemID
			Write32(pAltasKartActiveLevelInfo, 0); //ActiveLevel

			len = pAltasKartActiveLevelInfo - pItemInfoArray;
			Set16(pItemInfoArray, (WORD)len);
			pItemInfoArray += len;
		}

		len = pItemInfoArray - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //HasMoreInfo

	len = p - buf;
	SendToClient(Client, 13706, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyTaskProgressRate(ClientNode* Client,UINT TaskID, UINT ProgressRate, UINT Status)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	{ //TaskStatusInfo
		BYTE* pTaskStatusInfo = p;
		Write16(pTaskStatusInfo, 0); //len

		Write32(pTaskStatusInfo, TaskID); //TaskID
		Write8(pTaskStatusInfo, Status); //Status
		Write32(pTaskStatusInfo, ProgressRate); //ProgressRate
		Write32(pTaskStatusInfo, 0); //Other
		Write32(pTaskStatusInfo, 0); //LastUpdateTime

		len = pTaskStatusInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //RandTaskUpdateFlag

	len = p - buf;
	SendToClient(Client, 536, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}




void NotifyTaskAward(ClientNode* Client, UINT TaskID)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	ItemInfo* Items=NULL;
	size_t allitem;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\OnlineAward.yml");
		allitem = Config.size();
		Items = new ItemInfo[allitem];
		memset(Items, 0, sizeof(ItemInfo) * allitem);
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = Config[j];//0开头
			Items[j].ItemID = ItemCfg["ItemId"].as<int>();
			Items[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			Items[j].ObtainTime = ItemCfg["ObtainTime"].as<int>();
			Items[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			ItemCfg.reset();
		}
	}
	catch (const std::exception&)
	{
		if (Items)
		{
			delete[] Items;
		}
		printf("在线半小时奖励配置异常!\n");
		return;
	}

	//先查防止内存数据出问题
	sql = "SELECT Experience,SuperMoney,Money FROM BaseInfo  WHERE Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			Client->Experience = sqlite3_column_int(stmt, 0);
			Client->SuperMoney = sqlite3_column_int(stmt, 1);
			Client->Money = sqlite3_column_int(stmt, 2);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Client->SuperMoney += 5000;//赠送点券
	Write32(p, Client->Uin); // Uin
	Write32(p, TaskID);		 // TaskID
	//148-150在线奖励任务
	
	//NotifyAddTaskInfo不添加148-150任务 可以触发奖励弹窗
	//NotifyAddTaskInfo添加后不触发奖励弹窗可以在任务进度里面查看奖励物品
	{						 // TaskAward
		BYTE* pTaskAward = p;
		Write16(pTaskAward, 0); // len

		Write32(pTaskAward, 0); // AwardMoney
		Write32(pTaskAward, Client->Money); // TotalMoney
		Write32(pTaskAward, 5000); // AwardSuperMoney
		Write32(pTaskAward, Client->SuperMoney); // TotalSuperMoney
		Write32(pTaskAward, 0); // AwardExp
		Write32(pTaskAward, Client->Experience); // TotalExp
		Write32(pTaskAward, allitem);	   // AwardItemNum
		
		sql = "UPDATE BaseInfo SET SuperMoney=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->SuperMoney);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		
		for (size_t i = 0; i < allitem; i++)
		{ // AwardItemInfo
			BYTE* pAwardItemInfo = pTaskAward;
			Write16(pAwardItemInfo, 0); // len

			Write32(pAwardItemInfo, Items[i].ItemID); // ItemID
			Write32(pAwardItemInfo, Items[i].ItemNum);		// ItemNum
			Write32(pAwardItemInfo, Items[i].AvailPeriod);	// AvailPeriod
			Write8(pAwardItemInfo, 0);		// Status
			Write32(pAwardItemInfo, Items[i].ObtainTime);		// ObtainTime
			Write32(pAwardItemInfo, 0);		// OtherAttribute
			Write16(pAwardItemInfo, 0);		// ItemType

			len = pAwardItemInfo - pTaskAward;
			Set16(pTaskAward, (WORD)len);
			pTaskAward += len;
			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			PlayerDB_AddItem(Client, Client->Uin, Items[i].ItemID, Items[i].ItemNum, Items[i].AvailPeriod, 0);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			
		}
		
		Write32(pTaskAward, 0); // AwardCoupons
		Write32(pTaskAward, 0); // TotalCoupons
		Write32(pTaskAward, 0); // AwardLuckMoney
		Write32(pTaskAward, 0); // TotalLuckMoney
		Write32(pTaskAward, 0); // AwardTeamWorkExp
		Write32(pTaskAward, 0); // TotalTeamWorkExp
		Write32(pTaskAward, 0); // AwardWlCash
		Write32(pTaskAward, 0); // AwardWlCrystal
		Write32(pTaskAward, 0); // AwardWlDegree
		Write32(pTaskAward, 0); // ChumCircleActivity
		Write32(pTaskAward, 0); // GuildScore
		Write16(pTaskAward, 0); // AppellcationID
		Write16(pTaskAward, 0); // ScoreJingJi
		Write8(pTaskAward, 0);	// ExtendInfoNum
		Write32(pTaskAward, 0); // LiveExp
		Write32(pTaskAward, 0); // AwardSpeedCoin
		Write32(pTaskAward, 0); // TotalSpeedCoin

		len = pTaskAward - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0);				// NextTaskID
	Write16(p, 0);				// Type
	Write32(p, 0); // TaskWindowType
	Write8(p, 0);				// TaskTipsLen
	Write8(p, 0);				// ParaNum
	len = p - buf;
	SendToClient(Client, 537, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	delete[] Items;
}
void OnlineTest()
{
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter;
	for (iter = Clients.begin(); iter != Clients.end(); iter++)
	{
		ClientNode* Client = iter->second;
		if (Client)
		{
			Client->OnlineTime += 60;//每次加10秒
			Client->TotalOnlineTime += 60;//每次加10秒
			if (Client->OnlineTime >= 900)//如果在线半个小时
			{
				//发送进度
				NotifyTaskProgressRate(Client, 148, Client->OnlineTime / 60, 1);
				NotifyTaskProgressRate(Client, 149, Client->TotalOnlineTime / 60, 0);
				NotifyTaskAward(Client, 148);//发送在线奖励
				Client->OnlineTime = 0;//重置在线时间并继续检测

			}
			else
			{
				NotifyTaskProgressRate(Client, 148, Client->OnlineTime / 60, 0);
				NotifyTaskProgressRate(Client, 149, Client->TotalOnlineTime / 60, 0);
			}
		}
	}
}

void NotifyAddTaskInfo(ClientNode* Client)
{

	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p,5); //TaskNum
	//for (size_t i = 0; i < 1; i++)
	{ //PlayerDBTaskInfo
		BYTE* pPlayerDBTaskInfo = p;
		Write16(pPlayerDBTaskInfo, 0); //len

		Write32(pPlayerDBTaskInfo, 0x06a5); //TaskID 紫钻练习场任务 
		Write16(pPlayerDBTaskInfo, 0); //OptionID
		Write8(pPlayerDBTaskInfo, 0); //Status
		Write8(pPlayerDBTaskInfo, 0); //PrevStatus
		Write32(pPlayerDBTaskInfo, 0); //ProgressRate
		Write32(pPlayerDBTaskInfo, 0); //Other
		Write32(pPlayerDBTaskInfo, 0); //TakeTime
		Write32(pPlayerDBTaskInfo, 0); //LastUpdateTime

		len = pPlayerDBTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //PlayerDBTaskInfo
		BYTE* pPlayerDBTaskInfo = p;
		Write16(pPlayerDBTaskInfo, 0); //len

		Write32(pPlayerDBTaskInfo, 0x49); 
		Write16(pPlayerDBTaskInfo, 0); //OptionID
		Write8(pPlayerDBTaskInfo, 0); //Status
		Write8(pPlayerDBTaskInfo, 0); //PrevStatus
		Write32(pPlayerDBTaskInfo, 0); //ProgressRate
		Write32(pPlayerDBTaskInfo, 0); //Other
		Write32(pPlayerDBTaskInfo, 0); //TakeTime
		Write32(pPlayerDBTaskInfo, 0); //LastUpdateTime

		len = pPlayerDBTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //PlayerDBTaskInfo
		BYTE* pPlayerDBTaskInfo = p;
		Write16(pPlayerDBTaskInfo, 0); //len

		Write32(pPlayerDBTaskInfo, 0x6e); 
		Write16(pPlayerDBTaskInfo, 0); //OptionID
		Write8(pPlayerDBTaskInfo, 0); //Status
		Write8(pPlayerDBTaskInfo, 0); //PrevStatus
		Write32(pPlayerDBTaskInfo, 0); //ProgressRate
		Write32(pPlayerDBTaskInfo, 0); //Other
		Write32(pPlayerDBTaskInfo, 0); //TakeTime
		Write32(pPlayerDBTaskInfo, 0); //LastUpdateTime

		len = pPlayerDBTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //PlayerDBTaskInfo
		BYTE* pPlayerDBTaskInfo = p;
		Write16(pPlayerDBTaskInfo, 0); //len

		Write32(pPlayerDBTaskInfo, 148);
		Write16(pPlayerDBTaskInfo, 0); //OptionID
		Write8(pPlayerDBTaskInfo, 0); //Status
		Write8(pPlayerDBTaskInfo, 0); //PrevStatus
		Write32(pPlayerDBTaskInfo, 0); //ProgressRate
		Write32(pPlayerDBTaskInfo, 0); //Other
		Write32(pPlayerDBTaskInfo, 0); //TakeTime
		Write32(pPlayerDBTaskInfo, 0); //LastUpdateTime

		len = pPlayerDBTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //PlayerDBTaskInfo
		BYTE* pPlayerDBTaskInfo = p;
		Write16(pPlayerDBTaskInfo, 0); //len

		Write32(pPlayerDBTaskInfo, 149);
		Write16(pPlayerDBTaskInfo, 0); //OptionID
		Write8(pPlayerDBTaskInfo, 0); //Status
		Write8(pPlayerDBTaskInfo, 0); //PrevStatus
		Write32(pPlayerDBTaskInfo, 0); //ProgressRate
		Write32(pPlayerDBTaskInfo, 0); //Other
		Write32(pPlayerDBTaskInfo, 0); //TakeTime
		Write32(pPlayerDBTaskInfo, 0); //LastUpdateTime

		len = pPlayerDBTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 557, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
//其他添加宠物方法
void NotifyAddPet(ClientNode* Client, PETITEM* PetItem)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	{ //PetInfo
		BYTE* pPetInfo = p;
		Write16(pPetInfo, 0); //len

		Write32(pPetInfo, Client->Uin); //Uin
		Write32(pPetInfo, PetItem->PetID); //PetId
		memset(pPetInfo, 0, 17);
		memcpy(pPetInfo, PetItem->PetName, 17);
		pPetInfo += 17;
		Write32(pPetInfo, 0x00000000);
		Write32(pPetInfo, 0x00000000);
		Write8(pPetInfo, 0x01);//IsProper
		//后16字节
				//2字节等级
		Write16(pPetInfo, PetItem->Level);
		//8字节前后经验值
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);

		Write8(pPetInfo, PetItem->Status);

		//4字节前后体力值
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);
		Write8(pPetInfo, 0x11);

		Write16(pPetInfo, 3); //PetSkillNum
		{ //PetSkillList
			BYTE* pPetSkillList = pPetInfo;
			Write16(pPetSkillList, 0); //len

			Write16(pPetSkillList, PetItem->SkillID1); //SkillID
			Write8(pPetSkillList, 1); //Status
			Write8(pPetSkillList, 1); //Active
			Write32(pPetSkillList, PetItem->SkillValue1); //Value

			len = pPetSkillList - pPetInfo;
			Set16(pPetInfo, (WORD)len);
			pPetInfo += len;
		}
		{ //PetSkillList
			BYTE* pPetSkillList = pPetInfo;
			Write16(pPetSkillList, 0); //len

			Write16(pPetSkillList, PetItem->SkillID2); //SkillID
			Write8(pPetSkillList, 2); //Status
			Write8(pPetSkillList, 1); //Active
			Write32(pPetSkillList, PetItem->SkillValue2); //Value

			len = pPetSkillList - pPetInfo;
			Set16(pPetInfo, (WORD)len);
			pPetInfo += len;
		}
		{ //PetSkillList
			BYTE* pPetSkillList = pPetInfo;
			Write16(pPetSkillList, 0); //len

			Write16(pPetSkillList, PetItem->SkillID3); //SkillID
			Write8(pPetSkillList, 3); //Status
			Write8(pPetSkillList, 1); //Active
			Write32(pPetSkillList, PetItem->SkillValue3); //Value

			len = pPetSkillList - pPetInfo;
			Set16(pPetInfo, (WORD)len);
			pPetInfo += len;
		}
		Write32(pPetInfo, PetItem->StrengLevel); //StrengLevel
		Write8(pPetInfo, PetItem->Status); //TopStatus
		{ //CommonInfo
			BYTE* pCommonInfo = pPetInfo;
			Write16(pCommonInfo, 0); //len

			Write32(pCommonInfo, 0); //HuanHuaLevel
			Write8(pCommonInfo, 0); //CanHuanHua

			len = pCommonInfo - pPetInfo;
			Set16(pPetInfo, (WORD)len);
			pPetInfo += len;
		}

		len = pPetInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 586, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyLoginMsg(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 1); //MsgNum
	for (size_t i = 0; i < 1; i++)
	{ //LoginMsgList
		BYTE* pLoginMsgList = p;
		Write16(pLoginMsgList, 0); //len

		Write8(pLoginMsgList, 0); //MsgType
		Write16(pLoginMsgList, 0); //UrlLen
		Write16(pLoginMsgList, 12); //MsgLen
		memcpy(pLoginMsgList, "hello world!", 12);
		pLoginMsgList += 12;
		len = pLoginMsgList - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 575, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientLoveBabyInfoWhenLogIn(ClientNode* Client)
{
	if (Client->EngageUin == 0) {
		return;
	}
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 1); //HaveLoveBaby
	Write16(p, 1); //BeNoticed
	{ //LoveBabyInfo
		BYTE* pLoveBabyInfo = p;
		Write16(pLoveBabyInfo, 0); //len

		Write32(pLoveBabyInfo, 71555); //LoveBabyID
		Write32(pLoveBabyInfo, Client->Uin); //MasterLoveUin
		Write32(pLoveBabyInfo, Client->EngageUin); //ViceLoveUin
		Write32(pLoveBabyInfo, 100); //GrowValue
		Write32(pLoveBabyInfo, 100); //MentalValue
		Write32(pLoveBabyInfo, 100); //BabyGrowLevel
		Write32(pLoveBabyInfo, 5); //BabyProfileLevel
		Write32(pLoveBabyInfo, 0); //BabyStrengthLevel
		Write32(pLoveBabyInfo, 0); //BabyPLValue
		Write32(pLoveBabyInfo, 0); //BabyOrgPLValue
		memset(pLoveBabyInfo, 0, 17);
		memcpy(pLoveBabyInfo, "宝宝1", 5); //LoveBabyNickName[]
		pLoveBabyInfo += 17;
		Write16(pLoveBabyInfo, 0); //BabyStat
		Write16(pLoveBabyInfo, 0); //RemainingActiveDay
		Write16(pLoveBabyInfo, 1); //BackGroundID
		Write16(pLoveBabyInfo, 0); //LoverBabyGender
		Write16(pLoveBabyInfo, 0); //MentalTotalValue
		Write32(pLoveBabyInfo, 0); //NextGrowLevelGrowValue
		Write32(pLoveBabyInfo, 71555); //LoverBabyItemID
		Write16(pLoveBabyInfo, Client->LoverBaby1EquipStat); //EquipStat

		Write32(pLoveBabyInfo, 1); //BabySkillNums
		for (size_t i = 0; i < 1; i++)
		{ //SkillInfos
			BYTE* pSkillInfos = pLoveBabyInfo;
			Write16(pSkillInfos, 0); //len

			Write16(pSkillInfos, 15); //SkillID 
			Write8(pSkillInfos, 1); //Status
			Write8(pSkillInfos, 1); //Active
			Write32(pSkillInfos, 500); //Value 

			len = pSkillInfos - pLoveBabyInfo;
			Set16(pLoveBabyInfo, (WORD)len);
			pLoveBabyInfo += len;
		}


		Write16(pLoveBabyInfo, 0); //TreatMentalValue
		Write32(pLoveBabyInfo, 0); //DailyLikeNum
		Write32(pLoveBabyInfo, 0); //TotalLikeNum
		Write32(pLoveBabyInfo, 0); //DailyLearningNum
		Write32(pLoveBabyInfo, 0); //DaliyLearningLimtNum
		Write32(pLoveBabyInfo, 0); //AlreadyLikeNums
		Write32(pLoveBabyInfo, 0); //RemainingLikeNums
		Write16(pLoveBabyInfo, 5); //BabyTransferdProfileLevel
		Write16(pLoveBabyInfo, 0); //HaveBirthPresent

		len = pLoveBabyInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //SecondLoveBabyInfo
		BYTE* pSecondLoveBabyInfo = p;
		Write16(pSecondLoveBabyInfo, 0); //len

		Write32(pSecondLoveBabyInfo, 71554); //LoveBabyID
		Write32(pSecondLoveBabyInfo, Client->Uin); //MasterLoveUin
		Write32(pSecondLoveBabyInfo, Client->EngageUin); //ViceLoveUin
		Write32(pSecondLoveBabyInfo, 100); //GrowValue
		Write32(pSecondLoveBabyInfo, 100); //MentalValue
		Write32(pSecondLoveBabyInfo, 100); //BabyGrowLevel
		Write32(pSecondLoveBabyInfo, 5); //BabyProfileLevel
		Write32(pSecondLoveBabyInfo, 0); //BabyStrengthLevel
		Write32(pSecondLoveBabyInfo, 0); //BabyPLValue
		Write32(pSecondLoveBabyInfo, 0); //BabyOrgPLValue
		memset(pSecondLoveBabyInfo, 0, 17);
		memcpy(pSecondLoveBabyInfo, "宝宝2", 5); //LoveBabyNickName[]
		pSecondLoveBabyInfo += 17;
		Write16(pSecondLoveBabyInfo, 0); //BabyStat
		Write16(pSecondLoveBabyInfo, 0); //RemainingActiveDay
		Write16(pSecondLoveBabyInfo, 1); //BackGroundID
		Write16(pSecondLoveBabyInfo, 1); //LoverBabyGender
		Write16(pSecondLoveBabyInfo, 0); //MentalTotalValue
		Write32(pSecondLoveBabyInfo, 0); //NextGrowLevelGrowValue
		Write32(pSecondLoveBabyInfo, 71554); //LoverBabyItemID
		Write16(pSecondLoveBabyInfo, Client->LoverBaby2EquipStat); //EquipStat
		Write32(pSecondLoveBabyInfo, 1); //BabySkillNums
		for (size_t i = 0; i < 1; i++)
		{ //PetSkillList
			BYTE* pPetSkillList = pSecondLoveBabyInfo;
			Write16(pPetSkillList, 0); //len

			Write16(pPetSkillList, 15); //SkillID
			Write8(pPetSkillList, 1); //Status
			Write8(pPetSkillList, 1); //Active
			Write32(pPetSkillList, 500); //Value

			len = pPetSkillList - pSecondLoveBabyInfo;
			Set16(pSecondLoveBabyInfo, (WORD)len);
			pSecondLoveBabyInfo += len;
		}
		Write16(pSecondLoveBabyInfo, 0); //TreatMentalValue
		Write32(pSecondLoveBabyInfo, 0); //DailyLikeNum
		Write32(pSecondLoveBabyInfo, 0); //TotalLikeNum
		Write32(pSecondLoveBabyInfo, 0); //DailyLearningNum
		Write32(pSecondLoveBabyInfo, 0); //DaliyLearningLimtNum
		Write32(pSecondLoveBabyInfo, 0); //AlreadyLikeNums
		Write32(pSecondLoveBabyInfo, 0); //RemainingLikeNums
		Write16(pSecondLoveBabyInfo, 5); //BabyTransferdProfileLevel
		Write16(pSecondLoveBabyInfo, 0); //HaveBirthPresent

		len = pSecondLoveBabyInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //LoverBabyCfgInfo
		BYTE* pLoverBabyCfgInfo = p;
		Write16(pLoverBabyCfgInfo, 0); //len

		Write32(pLoverBabyCfgInfo, 0); //LikeAddMentalValue
		Write32(pLoverBabyCfgInfo, 0); //DailyLikeAddMentalValue
		Write32(pLoverBabyCfgInfo, 0); //DailyBeLikedNumsToGetCoupon
		Write32(pLoverBabyCfgInfo, 0); //AwardCouponNums
		Write32(pLoverBabyCfgInfo, 0); //LearningAddGrowValue
		Write32(pLoverBabyCfgInfo, 0); //LearningTime

		len = pLoverBabyCfgInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //SecondLoverBabyCfgInfo
		BYTE* pSecondLoverBabyCfgInfo = p;
		Write16(pSecondLoverBabyCfgInfo, 0); //len

		Write32(pSecondLoverBabyCfgInfo, 0); //LikeAddMentalValue
		Write32(pSecondLoverBabyCfgInfo, 0); //DailyLikeAddMentalValue
		Write32(pSecondLoverBabyCfgInfo, 0); //DailyBeLikedNumsToGetCoupon
		Write32(pSecondLoverBabyCfgInfo, 0); //AwardCouponNums
		Write32(pSecondLoverBabyCfgInfo, 0); //LearningAddGrowValue
		Write32(pSecondLoverBabyCfgInfo, 0); //LearningTime

		len = pSecondLoverBabyCfgInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 1); //HaveRaisedSecondBaby
	Write8(p, Client->LoverBaby1EquipStat + Client->LoverBaby2EquipStat); //EquipBabyStatus
	Write16(p, 0); //RemainingDanceNums
	Write16(p, 0); //RemainingMaimengNums
	Write16(p, 0); //MaxDanceNums
	Write16(p, 0); //MaxMaimengNums

	len = p - buf;
	SendToClient(Client, 24370, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyBriefGuildInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	memset(p, 0, 17);//GuildName[]
	memcpy(p, Client->GuildName, 17);//必写 不然个人信息无法触发15009
	p += 17;
	Write32(p, Client->GuildID); //GuildID
	Write16(p, Client->GuildDuty); //Duty
	Write32(p, 0); //Right
	Write32(p, 0); //Medal
	Write32(p, 0); //Contribute
	Write16(p, 0); //TeamAddition
	Write32(p, 0); //GuildScore
	Write32(p, 0); //LeaderUin
	Write16(p, 0); //YesterdayMaxOnline
	Write32(p, 0); //LastSingleLoginTime
	Write16(p, 0); //GuildLevel
	Write8(p, 0); //TitleLen
	Write32(p, 0); //DayChallenge
	Write32(p, 0); //CurSeasonId
	Write16(p, 0); //LastSeasonMapID
	Write16(p, 0); //LastSeasonRank
	Write32(p, 0); //LastHero
	Write32(p, 0); //CurHero
	Write32(p, 0); //LastEnlistedTime
	Write32(p, 0); //LastModGuildNameTime
	Write32(p, 0); //GuildCreateTime
	Write32(p, 0); //JoinGuildTime
	Write32(p, 0); //ScoreRank
	Write32(p, 0); //WonderLandID
	Write16(p, 0); //MemberNum
	Write32(p, 0); //Prosperity
	Write16(p, 0); //WonderLandDuty
	Write32(p, 0); //TotalWlDegree
	Write32(p, 0); //WeeklyWlDegree
	Write32(p, 0); //LastCheckWlDegreeTime
	Write32(p, 0); //WeeklyWlDegreeForMatch
	Write32(p, 0); //WeeklyMatchScore
	Write32(p, 0); //WeeklyUsedMatchScore
	Write32(p, 0); //TotalMatchScore
	Write32(p, 0); //WeeklyGettedWlWelfareIdBitSet
	Write32(p, 0); //LastGetWlBonusTime
	Write32(p, 0); //BanWlTalkEndTime
	Write32(p, 0); //GetWlBonusEndTime
	Write32(p, 0); //LastDayCheerValue
	Write32(p, 0); //LastDayCheerCnt
	Write32(p, 0); //LastRegisterTime
	Write32(p, 0); //CurrentOnLineGuildMembers
	Write8(p, 0); //LeaderFirstOpened
	Write8(p, 0); //AppliedChampionship

	len = p - buf;
	SendToClient(Client, 15205, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void CheckRankData(ClientNode* Client)
{
	if (Client && Client->GradeScore < 0) {
		Client->GradeScore = 0;
		//PlayerDB_SetRankedInfo(Client);
	}
}
void RequestLogin(ClientNode* Client, BYTE* Body, size_t BodyLen)//请求登录
{
	
	
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	UINT ClientVersion = Read32(Body);

	//QQNickName[20]
	Body += MaxQQNickName;
	//Gender
	Body += 1;
	//IconID
	Body += 1;

	UINT AttachIdentify = Read32(Body);// 确认身份
	UINT LoginType = Read32(Body);
	UINT LoaderTipVersion = Read32(Body);
	UINT ClientStatusContex = Read32(Body);
	BYTE IsSimplifyVersion = Read8(Body);
	UINT CurTopMapRecordVersion = Read32(Body);
	UINT CurKartRoomPushInfoVersion = Read32(Body);
	
	
	//初始化一些数据
	Client->Uin = Uin;
	
	Client->PlayerDB2 =PlayerDB ;
	//printf("ClientVersion:%d, LoginType:%d\n", ClientVersion, LoginType);
	
	
	ResponseLogin(Client, ClientVersion, LoginType, 0, NULL, true);
	CheckRankData(Client);
	{
		//Body 茉莉 2024.3.08点44分
		const char* sql = nullptr;
		sqlite3_stmt* ItemStmt = nullptr;
		bool HasMoreItemInfo = true;

		sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute  FROM Item WHERE Uin = ?;";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &ItemStmt, nullptr) == SQLITE_OK) {
			sqlite3_bind_int(ItemStmt, 1, Uin);

			while (HasMoreItemInfo){
				//通知客户端玩家还有道具 信息
				NotifyLoginMoreInfoNew(Client, ItemStmt, &HasMoreItemInfo);
			}
		}
		//释放资源
		sqlite3_finalize(ItemStmt);
		ItemStmt = nullptr;
	}


	//InsertItem(Client);//添加背包道具

	NotifyClientVipFlag(Client);//通知客户端vip标志
	
	NotifyMsgBox(Client);
	NotifyRandRoomNameList(Client);
	NotifyTopListDesc(Client);
	NotifySpeed2Cfg(Client);
	//DWORD dwStart = GetTickCount64(); //取windows启动到现在的流逝时间(毫秒)
	NotifySvrConfig(Client);//添加服务端配置
	NotifySvrConfig2(Client);
#ifndef ZingSpeed
	NotifySvrConfig3(Client);//NPC配置
	//DWORD dwUsed = GetTickCount64() - dwStart; //计算该函数所消耗的时间
	//printf("login lost:%d ms\n", dwUsed);
	NotifyTopUIItemInfoNew(Client);
	//NotifyRedPointInfo(Client);
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	KartStoneItemInfo Items[50];
	size_t ItemNum = 0;
	bool HasMoreInfo = false;
	sql = "SELECT KartID,ID  FROM KartStoneGroove WHERE Uin = ?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(PlayerDB2));
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	if (stmt)
	{
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Items[ItemNum].KartId = sqlite3_column_int(stmt, 0);
			Items[ItemNum].StoneID = sqlite3_column_int(stmt, 1);
			ItemNum++;
			if (ItemNum >= 50)
			{
				HasMoreInfo = true;
				break;
			}
		}
	}
	NotifySkillStoneKartInfo(Client,ItemNum,Items,HasMoreInfo);//添加赛车宝石配置
	if (stmt)
	{
		while (HasMoreInfo)
		{
			ItemNum = 0;
			HasMoreInfo = false;
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Items[ItemNum].KartId = sqlite3_column_int(stmt, 0);
				Items[ItemNum].StoneID = sqlite3_column_int(stmt, 1);
				ItemNum++;
				if (ItemNum >= 50)
				{
					HasMoreInfo = true;
					break;
				}
			}
			NotifySkillStoneKartMoreInfo(Client, ItemNum, Items, HasMoreInfo);//添加更多赛车宝石配置
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	//CheckAndUpdateGmStatus(Client->Uin); //检查gm的时间
	notifyGMAlmostExpired(Client);  
	checkAndUpdateGMIfExpired(Client);  
	initiOtherInfo(Client);
	if (Client->WearAppellation > 0)
	{
		ResponseWearAppellation(Client, Client->WearAppellation);
	}
	//可以再次使用该连接
	NotifyAddTaskInfo(Client);//添加任务配置
	//NotifyS2CMyKartAltas(Client);//车库图集 图册
	//登录时通知 点击别人的个人信息车库会触发13705 RequestC2SSearchKartAltas消息
	NotifyRankedMatchSeasonInfo(Client, Client->Uin);//通知排位等级
	NotifySpecialActivityInfo(Client);//通知职业生涯段位信息
	NotifyLoginMsg(Client);
	NotifyClientLoveBabyInfoWhenLogIn(Client);
	if (Client->GuildID)
	{
		NotifyBriefGuildInfo(Client);
	}
	NotifyPetStrengCfgInfo(Client);
	NotifyPetHuanHuaCfgInfo(Client);
#endif
	
}
void CheckDupUser(UINT Uin, ClientNode* Client)
{
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	ClientNode* OldClient = GetClient(Uin);
	if (OldClient)
	{
		BYTE* buf2 = msg900;
		buf2 += 2;
		Write32(buf2, Uin);
		SendToClient(OldClient, 900, msg900, 52, OldClient->ConnID, FE_PLAYER, OldClient->ConnID, Notify);
		char ip[24] = { 0 };
		memcpy(ip, OldClient->Ip, 24);
		OldClient->Server->Disconnect(OldClient->ConnID);
		if (!Client)
		{
			DisConnectUser(ip, Uin);
		}
	}
	Clients[Uin] = Client;
}
void ResponseLogin(ClientNode* Client, UINT ClientVersion, UINT LoginType, UINT ItemNum, ItemInfo* Items, bool HasMoreInfo)
{


	BYTE* buf = new BYTE[40960];//大包堆分配
	if (!buf)
	{
		return;
	}
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	const char* sql3 = NULL;
	int result3;
	sqlite3_stmt* stmt3 = NULL;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	USHORT ResultID = 0;
	UINT NobleID = 0;
	const char* Reason = "";
	int Identity = ID_IDENTIFY_QQLEVEL1 | ID_IDENTIFY_QQLEVEL2 | ID_IDENTIFY_QQLEVEL3 | ID_IDENTIFY_QQFLAG | ID_IDENTIFY_HAVEWORD | ID_IDENTIFY_FINISHQQFLAG;
	int IsInTopList = 0;
	char* LoginTime = 0;
	char* NewLoginTime = 0;
	char CurLoginTm[27]{ 0 };
	char NewDay = 0;
	if (!Client->IsLogin)
	{
		ResultID = 1;
		Reason = "the password is incorrect";
	}
	else
	{
		sql = "SELECT VipFlag,LastLoginTime,NobleID,NobleLevel,NoblePoint,GuildVipLevel,GuildVipPoint,LoverVipLevel,LoverVipPoint,EmperorLevel,EmperorPoint,GardenLevel,GardenPoint FROM Player WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				ResultID = 0;
				if (sqlite3_column_int(stmt, 0) != 0)//紫钻
				{
					Identity |= ID_IDENTIFY_SPEEDMEMBER;
				}

				LoginTime = (char*)sqlite3_column_text(stmt, 1);
				NewLoginTime = myutf8trans(LoginTime);
				Client->NobleID = sqlite3_column_int(stmt, 2);
				Client->NobleLevel = sqlite3_column_int(stmt, 3);
				Client->NoblePoint = sqlite3_column_int(stmt, 4);
				Client->GuildVipLevel = sqlite3_column_int(stmt, 5);
				Client->GuildVipPoint = sqlite3_column_int(stmt, 6);
				Client->LoverVipLevel = sqlite3_column_int(stmt, 7);
				Client->LoverVipPoint = sqlite3_column_int(stmt, 8);
				Client->EmperorLevel = sqlite3_column_int(stmt, 9);
				Client->EmperorPoint = sqlite3_column_int(stmt, 10);
				Client->GardenLevel = sqlite3_column_int(stmt, 11);
				Client->GardenPoint = sqlite3_column_int(stmt, 12);
			}
			else
			{
				ResultID = 1; //未注册
			}
		}
		else
		{
			ResultID = 1;
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		convertTimeStamp2TimeStr(time(0), CurLoginTm);
		if (NewLoginTime)
		{
			if (strcmp(NewLoginTime, CurLoginTm) != 0)
			{
				NewDay = 1;
			}
			delete[] NewLoginTime;
		}
		if (NewDay)
		{
			if (Client->NobleLevel >= 1)//皇族成长
			{
				Client->NoblePoint += 10;
				if (Client->NobleLevel == 1 && Client->NoblePoint >= 300)
				{
					Client->NobleLevel++;
				}
				else if (Client->NobleLevel == 2 && Client->NoblePoint >= 900)
				{
					Client->NobleLevel++;
				}
				else if (Client->NobleLevel == 3 && Client->NoblePoint >= 2000)
				{
					Client->NobleLevel++;
				}
				else if (Client->NobleLevel == 4 && Client->NoblePoint >= 4000)
				{
					Client->NobleLevel++;
				}
				else if (Client->NobleLevel == 5 && Client->NoblePoint >= 8000)
				{
					Client->NobleLevel++;
				}
				else if (Client->NobleLevel == 6 && Client->NoblePoint >= 30000)
				{
					Client->NobleLevel++;
				}
			}
			if (Client->GardenLevel >= 1)//后花园成长
			{
				Client->GardenPoint += 10;
				if (Client->GardenLevel == 1 && Client->GardenPoint >= 500)
				{
					Client->GardenLevel++;
				}
				else if (Client->GardenLevel == 2 && Client->GardenPoint >= 1800)
				{
					Client->GardenLevel++;
				}
				else if (Client->GardenLevel == 3 && Client->GardenPoint >= 4500)
				{
					Client->GardenLevel++;
				}
				else if (Client->GardenLevel == 4 && Client->GardenPoint >= 8000)
				{
					Client->GardenLevel++;
				}
				else if (Client->GardenLevel == 5 && Client->GardenPoint >= 14000)
				{
					Client->GardenLevel++;
				}
			}
			if (Client->GuildVipLevel >= 1)//车队贵族成长
			{
				Client->GuildVipPoint += 10;
			}
			if (Client->LoverVipLevel >= 1)//情侣成长
			{
				Client->LoverVipPoint += 10;
			}
			if (Client->EmperorLevel >= 1)//钻皇成长
			{
				Client->EmperorPoint += 10;
			}
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET LastLoginTime=?,NobleLevel=?,NoblePoint=?,GuildVipPoint=?,LoverVipPoint=?,EmperorPoint=?,GardenLevel=?,GardenPoint=? WHERE Uin = ?;", -1, &stmt3, NULL) == SQLITE_OK) {
				sqlite3_bind_text(stmt3, 1, CurLoginTm, strlen(CurLoginTm), SQLITE_TRANSIENT);
				sqlite3_bind_int(stmt3, 2, Client->NobleLevel);
				sqlite3_bind_int(stmt3, 3, Client->NoblePoint);
				sqlite3_bind_int(stmt3, 4, Client->GuildVipPoint);
				sqlite3_bind_int(stmt3, 5, Client->LoverVipPoint);
				sqlite3_bind_int(stmt3, 6, Client->EmperorPoint);
				sqlite3_bind_int(stmt3, 7, Client->GardenLevel);
				sqlite3_bind_int(stmt3, 8, Client->GardenPoint);
				sqlite3_bind_int(stmt3, 9, Client->Uin);
				sqlite3_step(stmt3);
			}
		}

		int TopListUin = Client->Uin;
		IsInTopList = IsUserInTopList(TopListUin);

		if (HonorTopList[0] == TopListUin)
		{
			Identity |= ID_IDENTIFY_KING;
		}
		else if (HonorTopList[1] == TopListUin || HonorTopList[2] == TopListUin)
		{
			Identity |= ID_IDENTIFY_INFANTE;
		}

	}

	Write16(p, ResultID); //ResultID 0为成功标志

	Write8(p, sizeof(Client->Key)); //KeyGameDataLength 密钥长度
	memcpy(p, Client->Key, sizeof(Client->Key));//对称加密密钥
	p += sizeof(Client->Key);

	Write32(p, Client->Uin);//用户登录id
	Write32(p, Identity);
	Write16(p, Client->ConnID); //用户连接id
	Write32(p, LoginType); //LoginType
	Write32(p, 4); //GameSvrdIdentity游戏服务标识

	WritePlayerDBBaseInfo(p, Client->Uin,Client);//发送基础信息
	
	Write16(p, 0); //ItemNum 发送道具信息


	Write16(p, 0); //TaskNum 任务信息
	/*
m_astPlayerDBTaskInfo[].m_iTaskID
m_astPlayerDBTaskInfo[].m_shOptionID
m_astPlayerDBTaskInfo[].m_cStatus
m_astPlayerDBTaskInfo[].m_bPrevStatus
m_astPlayerDBTaskInfo[].m_iProgressRate
m_astPlayerDBTaskInfo[].m_iOther
m_astPlayerDBTaskInfo[].m_uiTakeTime
m_astPlayerDBTaskInfo[].m_uiLastUpdateTime
	*/

	Write8(p, 0); //RecomCountry
	Write32(p, (UINT)time(nullptr)); //ServerTime 服务器时间

	len = strlen(Reason);//原因
	Write8(p, (BYTE)len); //ReasonLen
	memcpy(p, Reason, len);//原因数据
	p += len;

	{ //PlayerRelationInfo玩家关系信息
		char* NickName = NULL;
		char* newname = NULL;
		sql = "SELECT EngageUin,Baby1EquipStat,Baby2EquipStat FROM EngageInfo WHERE Uin = ?;";
		result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Client->EngageUin = sqlite3_column_int(stmt, 0);
				Client->LoverBaby1EquipStat = sqlite3_column_int(stmt, 1);
				Client->LoverBaby2EquipStat = sqlite3_column_int(stmt, 2);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	
		if (Client->EngageUin != 0)
		{
			sql = "SELECT NickName FROM BaseInfo  WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->EngageUin);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					NickName = (char*)sqlite3_column_text(stmt, 0);
					newname = myutf8trans(NickName);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}

		BYTE* pPlayerRelationInfo = p;
		Write16(pPlayerRelationInfo, 0); //len
		Write32(pPlayerRelationInfo, Client->Uin); //SrcUin
		if (Client->EngageUin != 0)
		{
			Write32(pPlayerRelationInfo, 0x3); //RelationFlag
		}
		else
		{
			Write32(pPlayerRelationInfo, 0); //RelationFlag
		}
	
		Write32(pPlayerRelationInfo, Client->EngageUin); //RelationUin

		Write8(pPlayerRelationInfo, 17);//NickNameLen
		memset(pPlayerRelationInfo, 0, MaxNickName);
		//RelationNickName[]
		if (newname)
		{
			memcpy(pPlayerRelationInfo, newname, strlen(newname));
			delete[] newname;
			newname = NULL;
		}

		pPlayerRelationInfo += MaxNickName;


		Write32(pPlayerRelationInfo, 0); //EngageTime
		Write32(pPlayerRelationInfo, 0); //NextCanBookingTimeLimit
		Write32(pPlayerRelationInfo, 0); //BeginHoneyMoonTime
		Write32(pPlayerRelationInfo, 0); //EndHoneyMoonTime
		Write8(pPlayerRelationInfo, 0x4); //EngageFlag
		len = pPlayerRelationInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	
	BYTE* pMapNum = p;
	Write16(p, 0); //MapNum 地图数据
	{
		const char* sq1 = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;
		size_t i = 0;
		sql = "SELECT MapID,Record  FROM MapRecord WHERE Uin = ?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Client->Uin);
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{// Record
				i++;

				BYTE* pRecord = p;
				Write16(pRecord, 0);//len

				Write32(pRecord, sqlite3_column_int(stmt, 0));//MapID
				Write32(pRecord, sqlite3_column_int(stmt, 1));//Record

				len = pRecord - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		Set16(pMapNum, (WORD)i);
	}
	
	/*
	* 宠物信息
	*/
	int totalpet = 0;
	BYTE* pTotalPet = p;
	Write16(p, 0); //PetNum ResponseLogin
	std::unordered_map<long, PETITEM*>::iterator iter;//加宠物
	for (iter = PetItems.begin(); iter != PetItems.end(); iter++)
	{
		PETITEM* PetItem = iter->second;
		totalpet++;
		if (totalpet == 300)
		{
			totalpet--;
			break;
		}
		{ //PetInfo
		//国服宠物数据结构
			BYTE* pPetInfo = p;
			Write16(pPetInfo, 0); //len
			Write32(pPetInfo, Client->Uin); //Uin
			Write32(pPetInfo, PetItem->PetID); //PetId  画中仙
			memcpy(pPetInfo, PetItem->PetName, 23);
			pPetInfo += 23;
			Write8(pPetInfo, 0x01);//IsProper
	//后16字节
			//2字节等级
			Write16(pPetInfo, PetItem->Level);
			//8字节前后经验值
			Write16(pPetInfo, PetItem->Level);

			Write32(pPetInfo, 238966); // CurLevelExp
			Write32(pPetInfo, 238966);
			Write8(pPetInfo, PetItem->Status);						// Status
			Write16(pPetInfo, 1); // PL
			Write16(pPetInfo, 100);							// TotalPL);			// CurLevelMaxExp

			//所有技能如果要生效 需要对指定性能进行处理
			Write16(pPetInfo, 0x03);//SkillNum 最多3个技能
			{ //PetSkillList
				BYTE* pPetSkillList = pPetInfo;
				Write16(pPetSkillList, 0); //len
				Write16(pPetSkillList, PetItem->SkillID1);//SkillID //1落后补偿 //2撞击保护 //4引擎 6燃料 7点火 8进气 
				Write8(pPetSkillList, 0x01);//SkillStatus技能栏offset=6+10*3+6=42
				Write8(pPetSkillList, 0x01);//SkillActive
				Write32(pPetSkillList, PetItem->SkillValue1);//SkillValue
				len = pPetSkillList - pPetInfo;;
				Set16(pPetInfo, (WORD)len);
				pPetInfo += len;
			}
			{ //PetSkillList
				BYTE* pPetSkillList = pPetInfo;
				Write16(pPetSkillList, 0); //len
				Write16(pPetSkillList, PetItem->SkillID2);//SkillID 
				Write8(pPetSkillList, 0x02);
				Write8(pPetSkillList, 0x01);//SkillActive
				Write32(pPetSkillList, PetItem->SkillValue2);//SkillValue
				len = pPetSkillList - pPetInfo;;
				Set16(pPetInfo, (WORD)len);
				pPetInfo += len;
			}
			{ //PetSkillList
				BYTE* pPetSkillList = pPetInfo;
				Write16(pPetSkillList, 0); //len
				Write16(pPetSkillList, PetItem->SkillID3);//SkillID 
				Write8(pPetSkillList, 0x03);
				Write8(pPetSkillList, 0x01);//SkillActive
				Write32(pPetSkillList, PetItem->SkillValue3);//SkillValue
				len = pPetSkillList - pPetInfo;;
				Set16(pPetInfo, (WORD)len);
				pPetInfo += len;
			}

			Write32(pPetInfo, PetItem->StrengLevel); //StrengLevel强化等级 个人信息宠物图标有+5
			Write8(pPetInfo, PetItem->Status); //TopStatus 变形形态
			//变形功能大于1开启
			{ //CommonInfo
				BYTE* pCommonInfo = pPetInfo;
				Write16(pCommonInfo, 0); //len

				Write32(pCommonInfo, 0); //HuanHuaLevel幻化等级
				Write8(pCommonInfo, 0); //CanHuanHua

				len = pCommonInfo - pPetInfo;
				Set16(pPetInfo, (WORD)len);
				pPetInfo += len;
			}
			Write16(pPetInfo, 1); //PKStar
			Write32(pPetInfo, 1); //PetSkinID
			len = pPetInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	//最多传输300个宠物
	Set16(pTotalPet, totalpet);

	Write8(p, IsInTopList); //IsInTopList
	Write32(p, (DWORD)time(nullptr)); //LastLoginTime
	Write32(p, 9999); //MasterPoint
	Write8(p, 0); //LoginRealNameFlag

	//ExRightFlag[]
#ifndef ZingSpeed
	if (ClientVersion > 18457)
	{
		memset(p, 0, 24);
		p += 24;
	}
	else
#endif
	{
		memset(p, 0, 16);
		p += 16;
	}


	Write8(p, 0); //OverdueItemNum过期道具



	
	Write32(p, 0); //StoneKartNum赛车宝石数据


	Write32(p, 0); //LockedMapID
	Write32(p, 0); //TotalGuildProsperity
	Write32(p, 0); //ClientStatusContex
	Write8(p, 0); //IsHoneyMoon 
	Write8(p, HasMoreInfo); //HasMoreInfo 更多信息 通知客户端我还有道具信息
	Write16(p, 0); //CurSvrID
	{ //NobleInfo 贵族信息
		BYTE* pNobleInfo = p;
		Write16(pNobleInfo, 0); //len

		Write32(pNobleInfo, Client->NobleID); //NobleID
		Write8(pNobleInfo, Client->NobleLevel); //NobleLevel
		Write32(pNobleInfo, Client->NoblePoint); //NoblePoint
		Write32(pNobleInfo, -1); //NobleLeftDays

		len = pNobleInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write16(p, 60000); //ExtendItemNum扩展道具数量
	Write8(p, 60); //UpdateOnlineInfoInterval更新在线信息间隔

#ifndef ZingSpeed
	{ //GuildVipBaseInfo GuildVip信息车队贵族
		BYTE* pGuildVipBaseInfo = p;
		Write16(pGuildVipBaseInfo, 0); //len

		Write8(pGuildVipBaseInfo, Client->GuildVipLevel); //GuildVipLevel
		Write32(pGuildVipBaseInfo, Client->GuildVipPoint); //GuildVipPoint

		len = pGuildVipBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //GuildVipOtherInfo
		BYTE* pGuildVipOtherInfo = p;
		Write16(pGuildVipOtherInfo, 0); //len

		Write32(pGuildVipOtherInfo, 30); //GuildVipLeftDays
		Write8(pGuildVipOtherInfo, 0); //CanReceiveGift

		len = pGuildVipOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
#endif
	Write8(p, 0); //HasLDMInfo
	/*
m_astPlayerLDMBaseInfo[%d].m_u8Grade
m_astPlayerLDMBaseInfo[%d].m_u32Score
m_astPlayerLDMBaseInfo[%d].m_u32MaxScore
m_astPlayerLDMBaseInfo[%d].m_u32MaxGrade
	*/

	Write32(p, 0); //ForbiddenModeFreeTime禁止模式空闲时间
	Write32(p, 0); //ForbiddenModeBitSet

#ifndef ZingSpeed
	{ //LoverVipBaseInfo 情侣贵族信息
		BYTE* pLoverVipBaseInfo = p;
		Write16(pLoverVipBaseInfo, 0); //len

		Write8(pLoverVipBaseInfo, Client->LoverVipLevel); //LoverVipLevel
		Write32(pLoverVipBaseInfo, Client->LoverVipPoint); //LoverVipPoint
		Write8(pLoverVipBaseInfo, 10); //GrowRate

		len = pLoverVipBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //LoverVipOtherInfo
		BYTE* pLoverVipOtherInfo = p;
		Write16(pLoverVipOtherInfo, 0); //len

		Write32(pLoverVipOtherInfo, 30); //LoverVipLeftDays
		Write8(pLoverVipOtherInfo, 1); //CanReceiveGift
		Write8(pLoverVipOtherInfo, 0); //ShowExpireTips

		len = pLoverVipOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
#endif
	Write8(p, 0); //SkateTaskLevel 轮滑任务级别
	Write32(p, 0); //SkateCoin
	Write8(p, 0); //SkateExpSkillLevel
	Write16(p, 0); //SkateCoinCountDaily
	Write32(p, 0); //SkateCoinHistoryTotal
	Write32(p, 0); //MaxDayPveScore
	Write32(p, 0); //MaxHistoryPveScore

#ifndef ZingSpeed
	Write32(p, 0); //LoveValue

	Write8(p, 0); //HasCheerAddition 欢呼值添加
	/*
m_astCheerAdditon[%d].m_ushExpAddition
m_astCheerAdditon[%d].m_ushWageAddition
	*/


	{ //PersonalGardenBaseInfo个人花园基本信息
		BYTE* pPersonalGardenBaseInfo = p;
		Write16(pPersonalGardenBaseInfo, 0); //len

		Write8(pPersonalGardenBaseInfo, Client->GardenLevel); //GardenLevel
		Write32(pPersonalGardenBaseInfo, Client->GardenPoint); //GardenPoint
		Write8(pPersonalGardenBaseInfo, 10); //GrowRate
		Write32(pPersonalGardenBaseInfo, -1); //GardenExpireTime
		{ //SimpleInfo
			BYTE* pSimpleInfo = pPersonalGardenBaseInfo;
			Write16(pSimpleInfo, 0); //len

			Write32(pSimpleInfo, 0); //WeekPopularity
			Write32(pSimpleInfo, 0); //TotalPopularity
			Write32(pSimpleInfo, 0); //LastUpdatePopularityTime
			Write8(pSimpleInfo, 0); //PrivateType

			len = pSimpleInfo - pPersonalGardenBaseInfo;
			Set16(pPersonalGardenBaseInfo, (WORD)len);
			pPersonalGardenBaseInfo += len;
		}

		len = pPersonalGardenBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //ConsumeVipInfo消费Vip
		BYTE* pConsumeVipInfo = p;
		Write16(pConsumeVipInfo, 0); //len

		Write32(pConsumeVipInfo, 9); //VipLevel
		Write32(pConsumeVipInfo, 0); //CharmValueOfMonth
		Write32(pConsumeVipInfo, 0); //SearchTreasureNums
		Write32(pConsumeVipInfo, 0); //GetTreasureNums

		len = pConsumeVipInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //EmperorInfo钻皇信息
		BYTE* pEmperorInfo = p;
		Write16(pEmperorInfo, 0); //len

		Write8(pEmperorInfo, Client->EmperorLevel); //EmperorLevel
		Write32(pEmperorInfo, Client->EmperorPoint); //EmperorPoint
		Write32(pEmperorInfo, -1); //EmperorLeftDays
		Write8(pEmperorInfo, 10); //EmperorGrowRate

		len = pEmperorInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //EmperorOtherInfo
		BYTE* pEmperorOtherInfo = p;
		Write16(pEmperorOtherInfo, 0); //len

		Write32(pEmperorOtherInfo, 0); //ExpiredTime
		Write8(pEmperorOtherInfo, 0); //ShowExpireTips

		len = pEmperorOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //ShuttleScoreWeek


	{ //ActivityInfo活动信息
		BYTE* pActivityInfo = p;
		Write16(pActivityInfo, 0); //len

		Write32(pActivityInfo, 0); //TotalActivity
		Write32(pActivityInfo, 0); //ActivityLevel

		len = pActivityInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //GansterScoreInfo
		BYTE* pGansterScoreInfo = p;
		Write16(pGansterScoreInfo, 0); //len

		Write32(pGansterScoreInfo, 0); //GansterSeasonID
		Write32(pGansterScoreInfo, 0); //GansterScore
		Write32(pGansterScoreInfo, 0); //PoliceScore
		Write32(pGansterScoreInfo, 0); //TotalGansterScore

		len = pGansterScoreInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //OlympicId
	Write32(p, 0); //NPCEliminateWinTimes

	{ //BorderInfo
		BYTE* pBorderInfo = p;
		Write16(pBorderInfo, 0); //len

		Write32(pBorderInfo, 0x2b); //SeasonID
		Write32(pBorderInfo, 0x3); //Zhanxun
		Write32(pBorderInfo, 0x3); //SeasonZhanxun

		len = pBorderInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //ReduceReturnRate
	Write32(p, 0); //ReduceReturnAvailPeriod
	Write8(p, 0); //SpecialActivityStatus
	Write32(p, 0); //ThemeHouseDressDegreeValue

	Write32(p, 1); //3DRoomEnabled
	Write8(p,1); //3DRoomEnabled_OB
	Write8(p, 0); //BuyZizuanPopupOpen

	Write32(p, 0); //BuyZizuanPopupLimit
	Write8(p, 1); //EnableReconnectOpt

	//查询排位信息  排位边框
	const char* sql2 = NULL;
	sqlite3_stmt* stmt2 = NULL;
	int result2;
	sql = "SELECT GradeScore,GradeLevel,ChildLevel,TotalScore,PromotionMatch,CurrentPromotionRoundNums,CurrentPromotionWinRoundNums,CurrentPromotionLoseRoundNums,PromotionRecordTag FROM RankInfo Where Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Client->GradeScore = sqlite3_column_int(stmt, 0);
			Client->GradeLevel = sqlite3_column_int(stmt, 1);
			Client->ChildLevel = sqlite3_column_int(stmt, 2);
			Client->TotalScore = sqlite3_column_int(stmt, 3);
			Client->PromotionMatch = sqlite3_column_int(stmt, 4);
			Client->CurrentPromotionRoundNums = sqlite3_column_int(stmt, 5);
			Client->CurrentPromotionWinRoundNums = sqlite3_column_int(stmt, 6);
			Client->CurrentPromotionLoseRoundNums = sqlite3_column_int(stmt, 7);
			Client->PromotionRecordTag = sqlite3_column_int(stmt, 8);
			if (Client->GradeLevel > 7)
			{
				Client->GradeLevel = 7;
			}
		}
		else  //查不到则插入默认数据（目前默认青铜起步）
		{
			//查询不到执行插入操作（新号）
			sql2 = "INSERT INTO RankInfo (Uin,GradeScore,GradeLevel,ChildLevel,TotalScore,RankBorder,RankTag)VALUES (?,?,?,?,?,?,?);";
			result2 = sqlite3_prepare_v2(PlayerDB, sql2, -1, &stmt2, NULL);
			if (result2 == SQLITE_OK) {
				sqlite3_bind_int(stmt2, 1, Client->Uin);
				sqlite3_bind_int(stmt2, 2, 0);  //子段位现有分数
				sqlite3_bind_int(stmt2, 3, 0);  //大段位等级
				sqlite3_bind_int(stmt2, 4, 3);  //子段位等级（新号默认从青铜3开始）
				sqlite3_bind_int(stmt2, 5, 0);  //排位总分数
				sqlite3_bind_int(stmt2, 6, 0);  //排位边框开启状态
				sqlite3_bind_int(stmt2, 7, 1);  //排位标签开启状态
				result2 = sqlite3_step(stmt2);
			}
			sqlite3_finalize(stmt2);
			stmt2 = NULL;

			Client->GradeScore = 0;
			Client->GradeLevel = 0;
			Client->ChildLevel = 3;
			Client->TotalScore = 0;

		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sqlite3_finalize(stmt);
	stmt = NULL;

	Write8(p, 1); //HasRankedMatchInfo
	{ //RankedMatchGradeInfo
		BYTE* pRankedMatchGradeInfo = p;
		Write16(pRankedMatchGradeInfo, 0); //len

		Write32(pRankedMatchGradeInfo, RankGradeLevel[Client->GradeLevel]); //GradeLevel 排位等级图标
		Write32(pRankedMatchGradeInfo, Client->ChildLevel); //ChildLevel
		Write32(pRankedMatchGradeInfo, 0); //GradeScore
		Write32(pRankedMatchGradeInfo, 0); //MaxGradeScore
		Write32(pRankedMatchGradeInfo, 0); //TotalScore

		len = pRankedMatchGradeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //HasHuanLingChangeInfo
	/*
m_astHuanLingSuitInfo[%d].m_iSuitID
m_astHuanLingSuitInfo[%d].m_ucChangeLevel
	*/

	Write8(p, 1); //EquipSealType
	Write8(p, 1); //hCreditStarFlag

	int RankBorderFlag = 0;  //排位边框开启标志，默认开启

	sql = "SELECT RankBorder FROM RankInfo WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			RankBorderFlag = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Write8(p, RankBorderFlag); //PersonalPanelSelectRankedMatchFrameTag

	Write8(p, 0); //VersionURLLen
	Write8(p, 0); //PrivacyURLLen

	int RankTagFlag = 1;  //排位标签开启标志，默认开启

	sql = "SELECT RankTag FROM RankInfo WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			RankTagFlag = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Write8(p, RankTagFlag); //PersonalRankedMatchLevelShowTag

	Write16(p, 0); //LeftDeletingRoleDays
	Write8(p, 0); //OnlyRspEquippedItem
	Write32(p, 0); //LoginSwitchFlag1
	Write16(p, 0); //LeftUploadPLogNum
#endif

	len = p - buf;
	int MsgID = GetServerType(Client->ServerID);
	if (MsgID == Relax)
	{
		MsgID = 98;
	}
	else if (MsgID == Dance)
	{
		MsgID = 95;
	}
	else
	{
		if (ResultID == 0)
		{//顶号
			ClientNode* OldClient = GetClient(Client->Uin);
			if (OldClient != NULL)
			{
				BYTE* buf2 = msg900;
				buf2 += 2;
				Write32(buf2, Client->Uin);
				SendToClient(OldClient, 900, msg900, 52, OldClient->ConnID, FE_PLAYER, OldClient->ConnID, Notify);
				ResponseLogout(OldClient);
				OldClient->Server->Disconnect(OldClient->ConnID);
			}
		}
		//DWORD dwStart = GetTickCount64(); //取windows启动到现在的流逝时间(毫秒)
		std::lock_guard<std::recursive_mutex> lg(ClientMutex);
		Clients[Client->Uin] = Client;
		Client->OnlineTime = 0;
		Client->TotalOnlineTime = 0;
		//DWORD dwUsed = GetTickCount64() - dwStart; //计算该函数所消耗的时间
		//printf("Clients Add lost:%d ms\n", dwUsed);
		MsgID = 100;//回复RequestLogin消息id
	}

	//printf("ServerID:%d\n", Client->ServerID);
	SendToClient(Client, MsgID, buf, len, Client->ConnID, FE_GAMESVRD, Client->ConnID, Response);

	delete[] buf;
}

void NotifyLoginMoreInfo(ClientNode* Client, UINT ItemNum, ItemInfo* Items, bool HasNext)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;


	Write16(p, ItemNum); //ItemNum
	{
		for (size_t i = 0; i < ItemNum; i++)
		{
			BYTE* pItemInfo = p;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, Items[i].ItemID);
			Write32(pItemInfo, Items[i].ItemNum);
			Write32(pItemInfo, Items[i].AvailPeriod);
			Write8(pItemInfo, Items[i].Status);
			Write32(pItemInfo, Items[i].ObtainTime);
			Write32(pItemInfo, Items[i].OtherAttribute);
#ifndef ZingSpeed
			Write16(pItemInfo, Items[i].ItemType); //ItemType
#endif

			len = pItemInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}

	Write16(p, 0); //TaskNum
	/*
m_astPlayerDBTaskInfo[].m_iTaskID
m_astPlayerDBTaskInfo[].m_shOptionID
m_astPlayerDBTaskInfo[].m_cStatus
m_astPlayerDBTaskInfo[].m_bPrevStatus
m_astPlayerDBTaskInfo[].m_iProgressRate
m_astPlayerDBTaskInfo[].m_iOther
m_astPlayerDBTaskInfo[].m_uiTakeTime
m_astPlayerDBTaskInfo[].m_uiLastUpdateTime
	*/

	Write16(p, 0);//PetNum




	
	Write16(p, 0); //MapNum
	/*
m_astRecord[].m_iMapID
m_astRecord[].m_iRecord
m_astRecord[].m_iLastUpdateTime
	*/


	Write16(p, 0); //OverdueItemNum
	/*
m_astOverdueItem[].m_iItemID
m_astOverdueItem[].m_iOverdueTime
m_astOverdueItem[].m_iOtherAttr
	*/

	Write16(p, 0); //StoneKartNum 赛车宝石数量
	/*
m_astKartStoneGrooveInfo[].m_iKartID
m_astKartStoneGrooveInfo[].m_iStoneGrooveNum
m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iStoneUseOccaType
m_astKartStoneGrooveInfo[].m_astStoneGrooveInfo[].m_iSkillStoneID
	*/

	Write8(p, HasNext);


	len = p - buf;
	SendToClient(Client, 223, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void RequestLogout(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	UINT LogOutFlag = Read32(Body);
	int ServerKickReason = Read32(Body);
	//ResponseLogout(Client);
	char ip[24] = { 0 };
	memcpy(ip, Client->Ip, 24);
	DisConnectUser(ip, Client->Uin);//断开所有连接

}
void ResponseLogout(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 101, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestHello(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseHello(Client, Uin, Time);
}
void ResponseHello(ClientNode* Client, UINT Uin, UINT Time)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write32(p, Time); //Time
	Write32(p, Uin); //Uin
	Write32(p, (DWORD)time(nullptr)); //ServerTimec
	Write32(p, 0);//ServerMicroSecond
	Write16(p, 0);//LeftDeletingRoleDays
	//NotifyBugletTalk(&Sys, const_cast<char*>("如果你是花,你会害怕春天离开你,但如果你是春天,你就永远会有花."), 200, 12);
	
#ifndef ZingSpeed
	Write32(p, 0); //ServerMicroSecond
#endif

	len = p - buf;
	
	SendToClient(Client, 112, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestChangeGender(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	BYTE NewGender = Read8(Body);
	ItemStatus GenderItem[2] = { 0 };
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "UPDATE BaseInfo SET Gender=?  WHERE Uin=? ;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, NewGender);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	char HasResult = 1;
	if (NewGender == 0)//男切女
	{
		GenderItem[0].ItemID = 10022;
		GenderItem[0].NewStatus = 0;
		GenderItem[1].ItemID = 10018;
		GenderItem[1].NewStatus = 1;
		sql = "Select Status from Item Where Uin=? and ItemID=10022;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
			if (result != SQLITE_ROW)
			{
				HasResult = 0;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (!HasResult)
		{
			//没有执行插入操作
			sql = "INSERT INTO Item (Uin,ItemID,ItemNum,AvailPeriod,Status,ItemType) VALUES (?,?,?,?,?,?);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, 10022);
				sqlite3_bind_int(stmt, 3, 1);
				sqlite3_bind_int(stmt, 4, -1);
				sqlite3_bind_int(stmt, 5, 0);
				sqlite3_bind_int(stmt, 6, 0);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		else
		{
			sql = " UPDATE Item SET Status=0  WHERE Uin=? and ItemID = 10022;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		sql = " UPDATE Item SET Status=1  WHERE Uin=? and ItemID = 10018;";//女
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	else//女切男
	{
		GenderItem[0].ItemID = 10018;
		GenderItem[0].NewStatus = 0;
		GenderItem[1].ItemID = 10022;
		GenderItem[1].NewStatus = 1;
		sql = "Select Status from Item Where Uin=? and ItemID=10018;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
			if (result != SQLITE_ROW)
			{
				HasResult = 0;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (!HasResult)
		{
			//没有执行插入操作
			sql = "INSERT INTO Item (Uin,ItemID,ItemNum,AvailPeriod,Status,ItemType) VALUES (?,?,?,?,?,?);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, 10018);
				sqlite3_bind_int(stmt, 3, 1);
				sqlite3_bind_int(stmt, 4, -1);
				sqlite3_bind_int(stmt, 5, 0);
				sqlite3_bind_int(stmt, 6, 0);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		else
		{
			sql = " UPDATE Item SET Status=0  WHERE Uin=? and ItemID = 10018;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		sql = " UPDATE Item SET Status=1  WHERE Uin=? and ItemID = 10022;";//男
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}

	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);


	ResponseChangeGender(Client, NewGender, 0);
	ResponseChangeItemStatus(Client, 2,GenderItem);
}
void ResponseChangeGender(ClientNode* Client, BYTE NewGender, BYTE UseType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write8(p, NewGender);
	Write8(p, 0); //ReasonLen
#ifndef ZingSpeed
	Write8(p, UseType);
#endif

	len = p - buf;
	SendToClient(Client, 162, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyChangeItemStatus(ClientNode* Client, ClientNode* MyClient, USHORT ItemNum, ItemStatus* ItemStatus)
{
	//通知所有人变化装备 有皮肤直接更新皮肤
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, MyClient->Uin);
	
	Write16(p, ItemNum);
	for (size_t i = 0; i < ItemNum; i++)
	{
		BYTE* pItemStatus = p;
		Write16(pItemStatus, 0); //len

		Write32(pItemStatus, ItemStatus[i].ItemID);
		Write32(pItemStatus, 1); //ItemNum
		Write32(pItemStatus, -1); //AvailPeriod
		Write8(pItemStatus, ItemStatus[i].NewStatus); //Status
		Write32(pItemStatus, 1); //ObtainTime
		Write32(pItemStatus, 0); //OtherAttribute
		Write16(pItemStatus, 0); //ItemType

		len = pItemStatus - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //SpecFlag

	Write16(p, 1); //KartNum
	for (size_t i = 0; i < 1; i++)
	{ //KartRefitInfo
		BYTE* pKartRefitInfo = p;
		Write16(pKartRefitInfo, 0); //len

		Write32(pKartRefitInfo, MyClient->Uin); //Uin
		Write32(pKartRefitInfo, MyClient->KartID); //KartId
		Write32(pKartRefitInfo, 0); //RefitCout
		Write16(pKartRefitInfo, 0); //MaxFlags
		Write16(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.WWeight); //WWeight
		Write16(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.SpeedWeight); //SpeedWeight
		Write16(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.JetWeight); //JetWeight
		Write16(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.SJetWeight); //SJetWeight
		Write16(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.AccuWeight); //AccuWeight
		Write32(pKartRefitInfo, 0); //ShapeRefitCount
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.KartHeadRefitItemID); //KartHeadRefitItemID
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.KartTailRefitItemID); //KartTailRefitItemID
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.KartFlankRefitItemID); //KartFlankRefitItemID
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.KartTireRefitItemID); //KartTireRefitItemID
		Write32(pKartRefitInfo, 0); //SecondRefitCount
		Write16(pKartRefitInfo, 0); //Speed2Weight
		Write16(pKartRefitInfo, 0); //DriftVecWeight
		Write16(pKartRefitInfo, 0); //AdditionalZSpeedWeight
		Write16(pKartRefitInfo, 0); //AntiCollisionWeight
		Write16(pKartRefitInfo, 0); //LuckyValue
		Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.ShapeSuitID); //ShapeSuitID
		Write8(pKartRefitInfo, 10); //LegendSuitLevel
		Write32(pKartRefitInfo, 1111); //LegendSuitLevelChoice
		Write32(pKartRefitInfo, MyClient->ClientKartRefitItemInfo.ShapeSuitID); //ShapeLegendSuitID

		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //ChangeType

#ifndef ZingSpeed
	Write8(p, 0); //EquipNiChangItemNum

#endif



	len = p - buf;
	SendToClient(Client, 527, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}

void RequestChangeItemStatus(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//修改当前装备状态 赛车数据库status 1 为装备上 0为卸下
	//0 0 27 11 0 2b 37 b3 0 2 0 7 0 1 8d fd 1 0 7 0 1 f2 80 0 0 0 0 0 0 0 0 0 d0 25
	// 回复
	// // 0000+item数量如0002+长度0007+变更装备id如0001d117+状态01+长度0007+当前装备id如0002724+状态00+000000
	

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	USHORT ItemNum = Read16(Body);

	if (ItemNum == 0)
	{
		return;
	}
	ItemStatus* aItemStatus = new ItemStatus[ItemNum];
	if (!aItemStatus)
	{
		return;
	}
	for (size_t i = 0; i < ItemNum; i++)
	{
		BYTE* pItemStatus = Body;
		USHORT len = Read16(pItemStatus);

		aItemStatus[i].ItemID = Read32(pItemStatus);
		aItemStatus[i].NewStatus = Read8(pItemStatus);

		Body += len;
	}
	/*
m_ucSpecFlag
m_ucChangeType
m_usItemNum
m_stEquipedItem[]
m_iNewKartID
	*/

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	
	
	if (95405 == aItemStatus[0].ItemID)//机甲特别处理
	{
		aItemStatus[0].ItemID = 12720;
	}
	if (96462 == aItemStatus[0].ItemID)
	{
		aItemStatus[0].ItemID = 34393;
	}
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "UPDATE Item SET Status=? WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	
	for (size_t i2 = 0; i2 < ItemNum; i2++)
	{
		//循环修改当前装备状态 第一次修改是新装备status为1 第二次是老装备 status为0
		//size_t i = 0;
		if (result == SQLITE_OK) {
			if (i2 == 0)//新装备设置为1
			{
				//如果1&&车辆类型为1 则设置新的车辆id
				if (GetItemType(aItemStatus[i2].ItemID) == EAIT_CAR)
				{
					//这是新车
					Client->KartID = aItemStatus[i2].ItemID;//返回给客户端设置的车辆id
					//printf("NewKartID:%d\n", Client->KartID);
				}
				sqlite3_bind_int(stmt, 1, 0x01);
				//printf("NewItemID:%d\n", aItemStatus[i2].ItemID);
			}
			else
			{
				sqlite3_bind_int(stmt, 1, 0x00);
			}
			if (ItemNum == 1)
			{
				if (aItemStatus[0].ItemID == 120258)//改装加成卡
				{
					if (aItemStatus[0].NewStatus == 1)
					{
						Client->GlobalAddcard = 1;
						ResponseStartGame(Client, "装备改装加成卡，赛车性能全局 +29！！");
					}
					else
					{
						Client->GlobalAddcard = 0;
					}
				}
				else if (aItemStatus[0].ItemID == 18554)//奶糖宝石加成卡
				{
					if (aItemStatus[0].NewStatus == 1)
					{
						Client->GlobalStone = 1;
						//printf("%d", Client->GlobalStone);
						ResponseStartGame(Client, "装备奶糖宝石卡，两颗四级宝石！！");
					}
					else
					{
						Client->GlobalStone = 0;
					}
				}
				
				else if (aItemStatus[0].ItemID == 18555)//薄荷糖宝石加成卡
				{
					if (aItemStatus[0].NewStatus == 1)
					{
						Client->GlobalStone = 3;
						ResponseStartGame(Client, "装备薄荷宝石加成卡，三颗四级宝石！！");
					}
					else
					{
						Client->GlobalStone = 0;
					}
				}
				else if (aItemStatus[0].ItemID == 19756)//菠萝糖宝石加成卡
				{
					if (aItemStatus[0].NewStatus == 1)
					{
						Client->GlobalStone = 2;
						ResponseStartGame(Client, "装备菠萝糖宝石卡，赛车全局三颗六级宝石！！");
					}
					else
					{
						Client->GlobalStone = 0;
					}
				}
				else if (aItemStatus[0].ItemID == 18553)//菠萝糖宝石加成卡
				{
					if (aItemStatus[0].NewStatus == 1)
					{
						Client->GlobalStone = 4;
						ResponseStartGame(Client, "装备菠萝糖宝石卡，赛车全局五颗六级宝石！！");
					}
					else
					{
						Client->GlobalStone = 0;
					}
				}
				
				sqlite3_bind_int(stmt, 1, aItemStatus[i2].NewStatus);
			}
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, aItemStatus[i2].ItemID);
			sqlite3_step(stmt);
			
		}
		sqlite3_reset(stmt);
	}
	
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	
	
	PETITEM* PetItem = GetPetItem(aItemStatus[0].ItemID);
	//更改装备的物品是宠物
	if (PetItem != NULL)
	{
		if (aItemStatus[0].NewStatus == 1)
		{
			Client->PetID = PetItem->PetID;
			Client->PetStatus = PetItem->Status;
		}
		else
		{
			Client->PetID = 0;  //取消装备
			Client->PetStatus = 0;
		}
	}
	if (GetItemType(aItemStatus[0].ItemID) == EAIT_CAR)//如果是更换车辆
	{
		
		
		sql = "SELECT WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,KartHeadRefitItemID,KartTailRefitItemID,KartFlankRefitItemID,KartTireRefitItemID,ShapeSuitID FROM KartRefit Where Uin=? and KartID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, aItemStatus[0].ItemID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Client->ClientKartRefitItemInfo.WWeight= sqlite3_column_int(stmt, 0);
				Client->ClientKartRefitItemInfo.SpeedWeight = sqlite3_column_int(stmt, 1);
				Client->ClientKartRefitItemInfo.JetWeight = sqlite3_column_int(stmt,2);
				Client->ClientKartRefitItemInfo.SJetWeight = sqlite3_column_int(stmt, 3);
				Client->ClientKartRefitItemInfo.AccuWeight = sqlite3_column_int(stmt, 4);
				Client->ClientKartRefitItemInfo.KartHeadRefitItemID = sqlite3_column_int(stmt, 5);
				Client->ClientKartRefitItemInfo.KartTailRefitItemID = sqlite3_column_int(stmt,6);
				Client->ClientKartRefitItemInfo.KartFlankRefitItemID = sqlite3_column_int(stmt, 7);
				Client->ClientKartRefitItemInfo.KartTireRefitItemID = sqlite3_column_int(stmt, 8);
				Client->KartSkinID=Client->ClientKartRefitItemInfo.ShapeSuitID = sqlite3_column_int(stmt, 9);
				
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		
	}
	ResponseChangeItemStatus(Client, ItemNum, aItemStatus);
	do
	{
		RoomNode* Room = GetRoom(Client->RoomID);
		if (!Room)
		{
			break;
		}
		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient)
			{
				if (RoomClient != Client)
				{
					NotifyChangeItemStatus(RoomClient, Client, ItemNum, aItemStatus);
				}
			}
		}
	} while (false);
	
	delete[] aItemStatus;
}

void ResponseChangeItemStatus(ClientNode* Client, USHORT ItemNum, ItemStatus* ItemStatus)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	

	Write16(p, 0); //ResultID

	Write16(p, ItemNum);

	for (size_t i = 0; i < ItemNum; i++)
	{
		BYTE* pItemStatus = p;
		Write16(pItemStatus, 0); //len

		Write32(pItemStatus, ItemStatus[i].ItemID);
		Write8(pItemStatus, ItemStatus[i].NewStatus);

		len = pItemStatus - p;//长度 指针相减得到 2+4+1=7
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //ReasonLen

	Write8(p, 0); //SpecFlag
	Write8(p, 0); //ChangeType


	len = p - buf;
	//数据包Body分析 
	// 0000+item数量如0002+长度0007+变更装备id如0001d117+状态01
	//+长度0007+当前装备id如0002724+状态00+000000
	//printf("变更装备发送内容： \n");
	// printf("内容大小：%d\n", len);
	//for (int i = 0;i < len;i++)
	//{
	//	printf("%x ", *(buf+i));
	//}
	//printf("\n");
	SendToClient(Client, 130, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestChangeModel(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE NewModel = Read8(Body);
	//UCHAR UseType = Read8(Body);

	ResponseChangeModel(Client, NewModel);
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		return;
	}
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient != Client)
			{
				NotifyChangeModel(RoomClient, Client->Uin, NewModel);
			}
		}
	}
}
void ResponseChangeModel(ClientNode* Client, BYTE NewModel)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write8(p, NewModel);
#ifndef ZingSpeed
	Write8(p, 0); //UseType
	Write8(p, 0); //TDCExcluItemNum
	//Write32(p, 0); //TDCExclusiveItemID[]
#endif

	len = p - buf;
	SendToClient(Client, 277, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void NotifyChangeModel(ClientNode* Client, UINT Uin, BYTE NewModel)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Uin);
	Write8(p, NewModel);
#ifndef ZingSpeed
	Write8(p, 0); //TDCExcluItemNum
	//Write32(p, 0); //TDCExclusiveItemID[]
#endif

	len = p - buf;
	SendToClient(Client, 278, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyClientVipFlag(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0x0107); //VipFlag
	Write16(p, 0); //MsgLen
	Write16(p, 0); //VipGrowRate

	len = p - buf;
	SendToClient(Client, 948, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void RequestInlaySkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	int KartID = Read32(Body);
	int StoneGrooveID = Read32(Body);
	int SkillStoneID = Read32(Body);

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	
	
	int ID = -1;
	sql = "SELECT ID  FROM KartStoneGroove  WHERE Uin=? AND KartID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, KartID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			ID = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
	if (ID != -1)
	{
		sql = "UPDATE KartStone SET StoneUseOccaType=?,SkillStoneID=?  WHERE ID=? AND StoneGrooveID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, 0);
			sqlite3_bind_int(stmt, 2, SkillStoneID);
			sqlite3_bind_int(stmt, 3, ID);
			sqlite3_bind_int(stmt, 4, StoneGrooveID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	NotifyUpdateKartSkillStoneInfo(Client, KartID);
	
	NotifyUseItemResult2(Client, SkillStoneID, 1);
	
	ResponseInlaySkillStone(Client, KartID, StoneGrooveID, SkillStoneID);
}
void ResponseInlaySkillStone(ClientNode* Client, int KartID, int StoneGrooveID, int SkillStoneID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write16(p, 0); //ReasonLen
	Write32(p, KartID);
	Write32(p, StoneGrooveID);
	Write32(p, SkillStoneID);

	len = p - buf;
	SendToClient(Client, 901, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyUpdateKartSkillStoneInfo(ClientNode* Client, int KartID)
{
	BYTE buf[819200]; BYTE* p = buf; size_t len;

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	int ID = -1;
	sql = "SELECT ID  FROM KartStoneGroove  WHERE Uin=? AND KartID=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, KartID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			ID = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (ID == -1)
	{
		return;
	}

	Write32(p, Client->Uin); //Uin
	{ //KartStoneInfo
		BYTE* pKartStoneInfo = p;
		Write16(pKartStoneInfo, 0); //len

		Write32(pKartStoneInfo, KartID); //KartID

		BYTE* pStoneGrooveNum = pKartStoneInfo;
		Write32(pKartStoneInfo, 0); //StoneGrooveNum
		{
			int StoneGrooveNum = 0;
			const char* sql = NULL;
			sqlite3_stmt* stmt = NULL;
			int result;
			sql = "SELECT StoneUseOccaType,SkillStoneID  FROM KartStone WHERE ID = ?;";
			result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, ID);
				while (sqlite3_step(stmt) == SQLITE_ROW)
				{ //StoneGrooveInfo
					StoneGrooveNum++;

					BYTE* pStoneGrooveInfo = pKartStoneInfo;
					Write16(pStoneGrooveInfo, 0); //len

					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 0)); //StoneUseOccaType
					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 1)); //SkillStoneID

					len = pStoneGrooveInfo - pKartStoneInfo;
					Set16(pKartStoneInfo, (WORD)len);
					pKartStoneInfo += len;
				}
			}
			else
			{
				printf("%s\n", sqlite3_errmsg(PlayerDB2));
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			Set32(pStoneGrooveNum, StoneGrooveNum);
		}


		len = pKartStoneInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 906, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void NotifyKickFromServer(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ReasonID
	Write32(p, Client->Uin); //SrcUin
	Write8(p, 0); //ReasonLen
	Write8(p, 0); //AntiCheatMode
	Write8(p, 0); //KickType

	len = p - buf;
	SendToClient(Client, 900, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Notify);
}

void RequestKartRefitInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);


	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;


	KartRefitItemInfo Items[70];
	size_t ItemNum = 0;
	bool HasMoreInfo = false;

	sql = "SELECT KartID,RefitCout,MaxFlags,WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,"
		"AntiCollisionWeight,ShapeRefitCount,KartHeadRefitItemID,KartTailRefitItemID,KartFlankRefitItemID,"
		"KartTireRefitItemID,ShapeSuitID,Speed2Weight,DriftVecWeight,AdditionalZSpeedWeight,LegendSuitLevel,"
		"LegendSuitLevelChoice,ShapeLegendSuitID,SkinSuitID,SecondRefitCount FROM KartRefit WHERE Uin = ? order by KartID DESC;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
	}
	if (stmt)
	{
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Items[ItemNum].KartId = sqlite3_column_int(stmt, 0);
			Items[ItemNum].RefitCout = sqlite3_column_int(stmt, 1);
			Items[ItemNum].MaxFlags = sqlite3_column_int(stmt, 2);
			Items[ItemNum].WWeight = sqlite3_column_int(stmt, 3);
			Items[ItemNum].SpeedWeight = sqlite3_column_int(stmt, 4);
			Items[ItemNum].JetWeight = sqlite3_column_int(stmt, 5);
			Items[ItemNum].SJetWeight = sqlite3_column_int(stmt, 6);
			Items[ItemNum].AccuWeight = sqlite3_column_int(stmt, 7);
			Items[ItemNum].AntiCollisionWeight = sqlite3_column_int(stmt, 8);
			Items[ItemNum].ShapeRefitCount = sqlite3_column_int(stmt, 9);
			Items[ItemNum].KartHeadRefitItemID = sqlite3_column_int(stmt, 10);
			Items[ItemNum].KartTailRefitItemID = sqlite3_column_int(stmt, 11);
			Items[ItemNum].KartFlankRefitItemID = sqlite3_column_int(stmt, 12);
			Items[ItemNum].KartTireRefitItemID = sqlite3_column_int(stmt, 13);
			Items[ItemNum].ShapeSuitID = sqlite3_column_int(stmt, 14);
			Items[ItemNum].Speed2Weight = sqlite3_column_int(stmt, 15);
			Items[ItemNum].DriftVecWeight = sqlite3_column_int(stmt, 16);
			Items[ItemNum].AdditionalZSpeedWeight = sqlite3_column_int(stmt, 17);

			Items[ItemNum].LegendSuitLevel = sqlite3_column_int(stmt, 18);
			Items[ItemNum].LegendSuitLevelChoice = sqlite3_column_int(stmt, 19);
			Items[ItemNum].ShapeLegendSuitID = sqlite3_column_int(stmt, 20);
			Items[ItemNum].SkinSuitID = sqlite3_column_int(stmt, 21);
			Items[ItemNum].SecondRefitCount = sqlite3_column_int(stmt, 22);

			ItemNum++;
			if (ItemNum >= 70)
			{
				HasMoreInfo = true;
				break;
			}
		}
	}

	ResponseKartRefitInfo(Client, ItemNum, Items, HasMoreInfo);
	if (stmt)
	{
		while (HasMoreInfo)
		{
			ItemNum = 0;
			HasMoreInfo = false;
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Items[ItemNum].KartId = sqlite3_column_int(stmt, 0);
				Items[ItemNum].RefitCout = sqlite3_column_int(stmt, 1);
				Items[ItemNum].MaxFlags = sqlite3_column_int(stmt, 2);
				Items[ItemNum].WWeight = sqlite3_column_int(stmt, 3);
				Items[ItemNum].SpeedWeight = sqlite3_column_int(stmt, 4);
				Items[ItemNum].JetWeight = sqlite3_column_int(stmt, 5);
				Items[ItemNum].SJetWeight = sqlite3_column_int(stmt, 6);
				Items[ItemNum].AccuWeight = sqlite3_column_int(stmt, 7);
				Items[ItemNum].AntiCollisionWeight = sqlite3_column_int(stmt, 8);
				Items[ItemNum].ShapeRefitCount = sqlite3_column_int(stmt, 9);
				Items[ItemNum].KartHeadRefitItemID = sqlite3_column_int(stmt, 10);
				Items[ItemNum].KartTailRefitItemID = sqlite3_column_int(stmt, 11);
				Items[ItemNum].KartFlankRefitItemID = sqlite3_column_int(stmt, 12);
				Items[ItemNum].KartTireRefitItemID = sqlite3_column_int(stmt, 13);
				Items[ItemNum].ShapeSuitID = sqlite3_column_int(stmt, 14);
				Items[ItemNum].Speed2Weight = sqlite3_column_int(stmt, 15);
				Items[ItemNum].DriftVecWeight = sqlite3_column_int(stmt, 16);
				Items[ItemNum].AdditionalZSpeedWeight = sqlite3_column_int(stmt, 17);

				Items[ItemNum].LegendSuitLevel = sqlite3_column_int(stmt, 18);
				Items[ItemNum].LegendSuitLevelChoice = sqlite3_column_int(stmt, 19);
				Items[ItemNum].ShapeLegendSuitID = sqlite3_column_int(stmt, 20);
				Items[ItemNum].SkinSuitID = sqlite3_column_int(stmt, 21);
				Items[ItemNum].SecondRefitCount = sqlite3_column_int(stmt, 22);

				ItemNum++;
				if (ItemNum >= 70)
				{
					HasMoreInfo = true;
					break;
				}
			}
			ResponseKartRefitInfoMoreInfo(Client, ItemNum, Items, HasMoreInfo);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}

}

void ResponseKartRefitInfo(ClientNode* Client, UINT ItemNum, KartRefitItemInfo* Items, bool HasMoreInfo)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin

	BYTE* pKartNum = p;
	Write16(p, ItemNum); //KartNum
	for (size_t i = 0; i < ItemNum; i++)
	{ 
		UINT uSkinSuitID = Items[i].SkinSuitID;
		if (uSkinSuitID < 1)
			uSkinSuitID = Items[i].ShapeSuitID;
		
		//KartRefitInfo
		BYTE* pKartRefitInfo = p;
		Write16(pKartRefitInfo, 0); //len

		Write32(pKartRefitInfo, Client->Uin); //Uin
		Write32(pKartRefitInfo, Items[i].KartId); //KartId
		Write32(pKartRefitInfo, Items[i].RefitCout); //RefitCout
		Write16(pKartRefitInfo, Items[i].MaxFlags); //MaxFlags
		Write16(pKartRefitInfo, Items[i].WWeight); //WWeight
		Write16(pKartRefitInfo, Items[i].SpeedWeight); //SpeedWeight
		Write16(pKartRefitInfo, Items[i].JetWeight); //JetWeight
		Write16(pKartRefitInfo, Items[i].SJetWeight); //SJetWeight
		Write16(pKartRefitInfo, Items[i].AccuWeight); //AccuWeight
		Write32(pKartRefitInfo, Items[i].ShapeRefitCount); //ShapeRefitCount
		Write32(pKartRefitInfo, Items[i].KartHeadRefitItemID); //KartHeadRefitItemID
		Write32(pKartRefitInfo, Items[i].KartTailRefitItemID); //KartTailRefitItemID
		Write32(pKartRefitInfo, Items[i].KartFlankRefitItemID); //KartFlankRefitItemID
		Write32(pKartRefitInfo, Items[i].KartTireRefitItemID); //KartTireRefitItemID
		{ //KartRefitExInfo 星星
			BYTE* pKartRefitExInfo = pKartRefitInfo;
			Write16(pKartRefitExInfo, 0); //len

			Write8(pKartRefitExInfo, 3); //SpeedRefitStar
			Write8(pKartRefitExInfo, 3); //JetRefitStar
			Write8(pKartRefitExInfo, 3); //SJetRefitStar
			Write8(pKartRefitExInfo, 3); //AccuRefitStar
			Write8(pKartRefitExInfo, 10); //SpeedAddRatio
			Write8(pKartRefitExInfo, 10); //JetAddRatio
			Write8(pKartRefitExInfo, 10); //SJetAddRatio
			Write8(pKartRefitExInfo, 10); //AccuAddRatio

			len = pKartRefitExInfo - pKartRefitInfo;
			Set16(pKartRefitInfo, (WORD)len);
			pKartRefitInfo += len;
		}
		Write32(pKartRefitInfo, Items[i].SecondRefitCount); //SecondRefitCount
		Write16(pKartRefitInfo, Items[i].Speed2Weight); //Speed2Weight
		Write16(pKartRefitInfo, Items[i].DriftVecWeight); //DriftVecWeight
		Write16(pKartRefitInfo, Items[i].AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pKartRefitInfo, Items[i].AntiCollisionWeight); //AntiCollisionWeight
		Write16(pKartRefitInfo, 0); //LuckyValue
		Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, uSkinSuitID); //ShapeSuitID
		Write8(pKartRefitInfo, Items[i].LegendSuitLevel); //LegendSuitLevel
		Write32(pKartRefitInfo, Items[i].LegendSuitLevelChoice); //LegendSuitLevelChoice
		Write32(pKartRefitInfo, Items[i].ShapeLegendSuitID); //ShapeLegendSuitID

		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

#ifndef ZingSpeed
	Write32(p, 0); //MaxLuckyWeight
	Write32(p, 0); //LuckyValue
	Write32(p, 0); //MaxLuckyValue
	Write8(p, 0); //LevelNum

	Write8(p, HasMoreInfo); //HasMoreInfo
#endif
	len = p - buf;
	SendToClient(Client, 271, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseKartRefitInfoMoreInfo(ClientNode* Client, UINT ItemNum, KartRefitItemInfo* Items, bool HasMoreInfo)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, ItemNum); //KartNum
	for (size_t i = 0; i < ItemNum; i++)
	{ 
		UINT uSkinSuitID = Items[i].SkinSuitID;
		if (uSkinSuitID < 1)
			uSkinSuitID = Items[i].ShapeSuitID;
		
		//KartRefitInfo
		BYTE* pKartRefitInfo = p;
		Write16(pKartRefitInfo, 0); //len

		Write32(pKartRefitInfo, Client->Uin); //Uin
		Write32(pKartRefitInfo, Items[i].KartId); //KartId
		Write32(pKartRefitInfo, Items[i].RefitCout); //RefitCout
		Write16(pKartRefitInfo, Items[i].MaxFlags); //MaxFlags
		Write16(pKartRefitInfo, Items[i].WWeight); //WWeight
		Write16(pKartRefitInfo, Items[i].SpeedWeight); //SpeedWeight
		Write16(pKartRefitInfo, Items[i].JetWeight); //JetWeight
		Write16(pKartRefitInfo, Items[i].SJetWeight); //SJetWeight
		Write16(pKartRefitInfo, Items[i].AccuWeight); //AccuWeight
		Write32(pKartRefitInfo, Items[i].ShapeRefitCount); //ShapeRefitCount
		Write32(pKartRefitInfo, Items[i].KartHeadRefitItemID); //KartHeadRefitItemID
		Write32(pKartRefitInfo, Items[i].KartTailRefitItemID); //KartTailRefitItemID
		Write32(pKartRefitInfo, Items[i].KartFlankRefitItemID); //KartFlankRefitItemID
		Write32(pKartRefitInfo, Items[i].KartTireRefitItemID); //KartTireRefitItemID
		{ //KartRefitExInfo
			BYTE* pKartRefitExInfo = pKartRefitInfo;
			Write16(pKartRefitExInfo, 0); //len

			Write8(pKartRefitExInfo, 0); //SpeedRefitStar
			Write8(pKartRefitExInfo, 0); //JetRefitStar
			Write8(pKartRefitExInfo, 0); //SJetRefitStar
			Write8(pKartRefitExInfo, 0); //AccuRefitStar
			Write8(pKartRefitExInfo, 0); //SpeedAddRatio
			Write8(pKartRefitExInfo, 0); //JetAddRatio
			Write8(pKartRefitExInfo, 0); //SJetAddRatio
			Write8(pKartRefitExInfo, 0); //AccuAddRatio

			len = pKartRefitExInfo - pKartRefitInfo;
			Set16(pKartRefitInfo, (WORD)len);
			pKartRefitInfo += len;
		}
		Write32(pKartRefitInfo, Items[i].SecondRefitCount); //SecondRefitCount
		Write16(pKartRefitInfo, Items[i].Speed2Weight); //Speed2Weight
		Write16(pKartRefitInfo, Items[i].DriftVecWeight); //DriftVecWeight
		Write16(pKartRefitInfo, Items[i].AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pKartRefitInfo, Items[i].AntiCollisionWeight); //AntiCollisionWeight
		Write16(pKartRefitInfo, 0); //LuckyValue
		Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, uSkinSuitID); //ShapeSuitID
		Write8(pKartRefitInfo, Items[i].LegendSuitLevel); //LegendSuitLevel
		Write32(pKartRefitInfo, Items[i].LegendSuitLevelChoice); //LegendSuitLevelChoice
		Write32(pKartRefitInfo, Items[i].ShapeLegendSuitID); //ShapeLegendSuitID

		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, HasMoreInfo); //HasNext

	len = p - buf;
	SendToClient(Client, 318, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestNewGetFriendList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseNewGetFriendList(Client);
	NotifyAppellationList(Client); //通知拥有的称号列表
}

void ResponseNewGetFriendList(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	
	
	
	UINT FriendNum = 0;
	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write16(p, 0xFF); //MaxFriendNum
	Write16(p,1); //TotalFriendNum
	Write16(p,1); //FriendGroupNum
	
	for (size_t i = 0; i < 1; i++)
	{ //FriendGroupInfo
		BYTE* pFriendGroupInfo = p;
		Write16(pFriendGroupInfo, 0); //len

		Write16(pFriendGroupInfo, 0); //GroupID
		//GroupName[]
		memset(pFriendGroupInfo, 0, 17);
		memcpy(pFriendGroupInfo, "我的好友", 9);
		pFriendGroupInfo += MaxNickName;
		BYTE* pFriendNum = pFriendGroupInfo;
		Write16(pFriendGroupInfo, 0); //FriendNum
		sql = "SELECT FriendUin FROM FriendInfo WHERE Uin = ?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			while (sqlite3_step(stmt) == SQLITE_ROW)
			{
				FriendNum++;
				{ //Friend
					BYTE* pFriend = pFriendGroupInfo;
					Write16(pFriend, 0); //len

					Write32(pFriend, sqlite3_column_int(stmt, 0)); //FriendUin
					Write32(pFriend, 0); //RelationFlag
					Write32(pFriend, 0); //Degree
					Write8(pFriend, 0); //Flag
					Write32(pFriend, 0); //ReadedEventID

					len = pFriend - pFriendGroupInfo;
					Set16(pFriendGroupInfo, (WORD)len);
					pFriendGroupInfo += len;
				}

			}
			Set16(pFriendNum, FriendNum);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		
		len = pFriendGroupInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 163, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	
}
void NotifyClientAddItem1(ClientNode* Client, UINT ItemNum, ItemInfo* Items)
{
	BYTE buf[81920];
	BYTE* p = buf;
	size_t len;
	ItemInfo* Items2 = Items;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	int validity = 0;

	BOOL isExist = TRUE;

	// 开启数据库事务
	sqlite3_exec(PlayerDB, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

	// 先查询是否有这个物品，使用互斥锁来保证并发安全
	//itemAddMutex.lock();
	for (size_t i = 0; i < ItemNum; i++)
	{
		sql = "SELECT ItemNum,AvailPeriod FROM Item WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, Items2[i].ItemID);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				Items2[i].ItemNum = sqlite3_column_int(stmt, 0);
				validity = sqlite3_column_int(stmt, 1);
			}
			else
			{
				isExist = FALSE;
			}
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;
	}
	//itemAddMutex.unlock();



	// 提交数据库事务
	sqlite3_exec(PlayerDB, "COMMIT TRANSACTION;", nullptr, nullptr, nullptr);

	Write32(p, Client->Uin); //Uin
	Write32(p, Client->Uin); //SrcUin
	Write16(p, ItemNum); //ItemNum
	{
		for (size_t i = 0; i < ItemNum; i++)
		{
			BYTE* pItemInfo = p;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, Items2[i].ItemID);
			Write32(pItemInfo, Items2[i].ItemNum);
			Write32(pItemInfo, Items2[i].AvailPeriod);//为0是物品栏显示个数 -1显示永久 抽奖列表会显示已拥有
			Write8(pItemInfo, Items2[i].Status);
			Write32(pItemInfo, (UINT)time(0));//Items[i].ObtainTime 该属性放在道具添加在背包的最前面还是最后面
			Write32(pItemInfo, Items2[i].OtherAttribute);
#ifndef ZingSpeed
			Write8(pItemInfo, Items2[i].ItemType); //ItemType
#endif

			len = pItemInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}

	Write16(p, 0); //AttachLen
	Write16(p, 0); //AddKartNum
	Write8(p, 0); //IncRedPacketNum

	len = p - buf;
	SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientAddItem(ClientNode* Client, UINT ItemNum, ItemInfo* Items) //12-15
{

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	ItemInfo* Items2 = Items;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	int validity = 0;

	BOOL isExist = TRUE;

	// 开启数据库事务
	sqlite3_exec(PlayerDB, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr);

	// 先查询是否有这个物品，使用互斥锁来保证并发安全
	//itemAddMutex.lock();
	for (size_t i = 0; i < ItemNum; i++)
	{
		sql = "SELECT ItemNum,AvailPeriod FROM Item WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, Items2[i].ItemID);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				Items2[i].ItemNum = sqlite3_column_int(stmt, 0);
				validity = sqlite3_column_int(stmt, 1);
			}
			else
			{
				isExist = FALSE;
			}
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;
	}
	//itemAddMutex.unlock();

	

	// 提交数据库事务
	sqlite3_exec(PlayerDB, "COMMIT TRANSACTION;", nullptr, nullptr, nullptr);

	Write32(p, Client->Uin); //Uin
	Write32(p, Client->Uin); //SrcUin
	Write16(p, ItemNum); //ItemNum
	{
		for (size_t i = 0; i < ItemNum; i++)
		{
			BYTE* pItemInfo = p;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, Items2[i].ItemID);
			Write32(pItemInfo, Items2[i].ItemNum);
			Write32(pItemInfo, Items2[i].AvailPeriod);//为0是物品栏显示个数 -1显示永久 抽奖列表会显示已拥有
			Write8(pItemInfo, Items2[i].Status);
			Write32(pItemInfo, (UINT)time(0));//Items[i].ObtainTime 该属性放在道具添加在背包的最前面还是最后面
			Write32(pItemInfo, Items2[i].OtherAttribute);
#ifndef ZingSpeed
			Write8(pItemInfo, Items2[i].ItemType); //ItemType
#endif

			len = pItemInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}

	Write16(p, 0); //AttachLen
	Write16(p, 0); //AddKartNum
	Write8(p, 0); //IncRedPacketNum

	len = p - buf;
	SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
//void NotifyClientAddItem(ClientNode* Client, UINT ItemNum, ItemInfo* Items)
//{
//
//	BYTE buf[8192]; BYTE* p = buf; size_t len;
//
//	Write32(p, Client->Uin); //Uin
//	Write32(p, Client->Uin); //SrcUin
//	Write16(p, ItemNum); //ItemNum
//	{
//		for (size_t i = 0; i < ItemNum; i++)
//		{
//			BYTE* pItemInfo = p;
//			Write16(pItemInfo, 0); //len
//
//			Write32(pItemInfo, Items[i].ItemID);
//			Write32(pItemInfo, Items[i].ItemNum);
//			Write32(pItemInfo, Items[i].AvailPeriod);//为0是物品栏显示个数 -1显示永久 抽奖列表会显示已拥有
//			Write8(pItemInfo, Items[i].Status);
//			Write32(pItemInfo, (UINT)time(0));//Items[i].ObtainTime 该属性放在道具添加在背包的最前面还是最后面
//			Write32(pItemInfo, Items[i].OtherAttribute);
//#ifndef ZingSpeed
//			Write16(pItemInfo, Items[i].ItemType); //ItemType
//#endif
//
//			len = pItemInfo - p;
//			Set16(p, (WORD)len);
//			p += len;
//		}
//	}
//
//	Write16(p, 0); //AttachLen
//	Write16(p, 0); //AddKartNum
//	Write8(p, 0); //IncRedPacketNum
//
//	len = p - buf;
//	SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
//}

void RequestDeleteOneItem(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	int ItemID = Read32(Body);


	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "DELETE FROM Item  WHERE Uin=? AND  ItemID = ?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		result = sqlite3_step(stmt);
	}
	else
	{
		printf("%s\n", sqlite3_errmsg(PlayerDB));
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	ResponseDeleteOneItem(Client, ItemID);
}
void ResponseDeleteOneItem(ClientNode* Client, int ItemID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write32(p, ItemID); //ItemID
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 261, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyUseItemResult2(ClientNode* Client, int ItemID, int UseItemNum)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int CurrentItemNum = 0;
	//GetItemNum

	if (sqlite3_prepare_v2(PlayerDB, "SELECT ItemNum from Item WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemID);

		if (sqlite3_step(stmt) == SQLITE_ROW) CurrentItemNum = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	int realnum = CurrentItemNum - UseItemNum;
	if (realnum <= 0)
	{
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM Item  WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, ItemID);
			sqlite3_step(stmt);
		}
	}
	else
	{
		if (sqlite3_prepare_v2(PlayerDB, "UPDATE Item SET ItemNum=? WHERE Uin = ? AND ItemID = ?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, realnum);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, ItemID);
			sqlite3_step(stmt);
		}
	}

	sqlite3_finalize(stmt);
	stmt = NULL;
	NotifyUseItemResult(Client, ItemID, UseItemNum, realnum);

}

void NotifyUseItemResult(ClientNode* Client, int ItemID, int UseItemNum, int CurrentItemNum)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, ItemID); //ItemID
	Write32(p, UseItemNum); //UseItemNum
	Write32(p, CurrentItemNum); //CurrentItemNum

	len = p - buf;
	SendToClient(Client, 556, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestRefitKart(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	int KartItemId = Read32(Body);

	UCHAR KartNameLen = Read8(Body);
	Body += KartNameLen;

	int RefitItemId = Read32(Body);

	int Reserved = Read32(Body);
#ifndef ZingSpeed
	//Read16 2字节 是批量改装的数量
	short RefitCount = Read16(Body);
	short RefitTimes = Read16(Body);
#endif
	//printf("[RequestRefitKart] KartItemId: %d, KartNameLen: %d, RefitItemId: %d, Reserved: %d\n", KartItemId, KartNameLen, RefitItemId, Reserved);

	const char* Reason = "改装成功!";

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int RefitItemNum = 0;
	//查询当前车辆改装信息
	//short MaxFlags = 0;
	short WWeight = 0;
	short SpeedWeight = 0;
	short JetWeight = 0;
	short SJetWeight = 0;
	short AccuWeight = 0;
	short AntiCollisionWeight = 0;
	char RefitUseItem = 0;
	bool hasRefitData = false; // 标记是否有改装数据 


	sqlite3* PlayerDB2 = Client->PlayerDB2;
	//GetItemNum
	if (sqlite3_prepare_v2(PlayerDB2, "SELECT ItemNum from Item WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, RefitItemId);

		if (sqlite3_step(stmt) == SQLITE_ROW) RefitItemNum = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//查询当前改装属性
	sql = "SELECT WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,AntiCollisionWeight FROM KartRefit WHERE Uin=? AND KartID=?;";
	if (sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, KartItemId);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			hasRefitData = true;// 检查是否存在改装数据

			WWeight = sqlite3_column_int(stmt, 0);
			SpeedWeight = sqlite3_column_int(stmt, 1);
			JetWeight = sqlite3_column_int(stmt, 2);
			SJetWeight = sqlite3_column_int(stmt, 3);
			AccuWeight = sqlite3_column_int(stmt, 4);
			AntiCollisionWeight = sqlite3_column_int(stmt, 5);

		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	char RefitLimit = 0;

	while (RefitCount > 0) //注释
	{
		RefitCount--;
		if (RefitItemNum > 0) {
			//改装上限29
			switch (RefitItemId)
			{
			case 12376: //Đánh lửa+1 //点火装置+1
				SJetWeight += 1;
				if (SJetWeight > 29)
				{
					SJetWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12377: //Bơm khí+1 //进气系统+1
				AccuWeight += 1;
				if (AccuWeight > 29)
				{
					AccuWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12378: //Nhiên liệu+1 //燃料系统+1
				JetWeight += 1;
				if (JetWeight > 29)
				{
					JetWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12379: //Giảm Sóc+1 //悬挂系统+1
				WWeight += 1;
				if (WWeight > 29)
				{
					WWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12380: //Động cơ+1 //引擎装置+1
				SpeedWeight += 1;
				if (SpeedWeight > 29)
				{
					SpeedWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12386: //Đánh lửa+2
				SJetWeight += 2;
				if (SJetWeight > 29)
				{
					SJetWeight = 29;
					RefitLimit = 0;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12387: //Bơm khí+2
				AccuWeight += 2;
				if (AccuWeight > 29)
				{
					AccuWeight = 29;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12388: //Nhiên liệu+2
				JetWeight += 2;
				if (JetWeight > 29)
				{
					JetWeight = 29;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12389: //Giảm Sóc+2
				WWeight += 2;
				if (WWeight > 29)
				{
					WWeight = 29;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12390: //Động cơ+2
				SpeedWeight += 2;
				if (SpeedWeight > 29)
				{
					SpeedWeight = 29;
					RefitLimit = 1;
				    ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 96597: ///防护+1
				AntiCollisionWeight += 1;
				if (AntiCollisionWeight > 29)
				{
					AntiCollisionWeight = 29;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 96599: //防护+2
				AntiCollisionWeight += 2;
				if (AntiCollisionWeight > 50)
				{
					AntiCollisionWeight = 50;
				    RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 12384: //悬挂-1
				WWeight -= 1;
				if (WWeight <= 0)
				{
					WWeight = 0;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			case 96598: //防护-1
				AntiCollisionWeight -= 1;
				if (AntiCollisionWeight <= 0)
				{
					AntiCollisionWeight = 0;
					RefitLimit = 1;
					ResponseStartGame(Client, "宝贝已经不能改了噢!");
					break;
				}
				break;
			default:
				//printf("改装部位:%u\n", RefitItemId);
				break;
		}
			if (RefitLimit == 1)
			{
				break;
			}
			RefitItemNum--;
			RefitUseItem++;
		}
	}



	if (KartItemId == Client->KartID)
	{
		//更新内存性能
		Client->ClientKartRefitItemInfo.WWeight = WWeight;
		Client->ClientKartRefitItemInfo.SpeedWeight = SpeedWeight;
		Client->ClientKartRefitItemInfo.JetWeight = JetWeight;
		Client->ClientKartRefitItemInfo.SJetWeight = SJetWeight;
		Client->ClientKartRefitItemInfo.AccuWeight = AccuWeight;
		Client->ClientKartRefitItemInfo.AntiCollisionWeight = AntiCollisionWeight;
	}


	try
	{
		if (sqlite3_exec(PlayerDB, "BEGIN", NULL, NULL, NULL) != SQLITE_OK) {
			throw std::runtime_error("RequestRefitKart 开始事务失败");
		}

		// 如果不存在改装数据，则插入基本改装数据。这样做也为后面的更新操作准备数据
		if (!hasRefitData) {
			sql = "INSERT INTO KartRefit (Uin, KartID) VALUES (?, ?);";
			if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL) != SQLITE_OK) {
				throw std::runtime_error("RequestRefitKart 准备插入改装数据的语句失败");
			}
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartItemId);

			if (sqlite3_step(stmt) != SQLITE_DONE) {
				throw std::runtime_error("RequestRefitKart 执行插入改装数据失败");
			}
			sqlite3_finalize(stmt);
			stmt = nullptr;
		}

		sql = "UPDATE KartRefit SET RefitCout=RefitCout+1, SJetWeight=?,AccuWeight=?,JetWeight=?,WWeight=?,SpeedWeight=?,AntiCollisionWeight=?  WHERE Uin=? AND KartID=?;";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, SJetWeight);
			sqlite3_bind_int(stmt, 2, AccuWeight);
			sqlite3_bind_int(stmt, 3, JetWeight);
			sqlite3_bind_int(stmt, 4, WWeight);
			sqlite3_bind_int(stmt, 5, SpeedWeight);
			sqlite3_bind_int(stmt, 6, AntiCollisionWeight);
			sqlite3_bind_int(stmt, 7, Client->Uin);
			sqlite3_bind_int(stmt, 8, KartItemId);
			result = sqlite3_step(stmt);
		}

		sqlite3_finalize(stmt);
		stmt = nullptr;
	}
	catch (const std::runtime_error& e)
	{
		std::cerr << "数据库操作异常: " << e.what() << std::endl;
		// 发生异常时回滚事务
		sqlite3_exec(PlayerDB, "ROLLBACK;", NULL, NULL, NULL); // 发生异常时回滚事务
		if (stmt != nullptr) {
			sqlite3_finalize(stmt);
		}
		//做回包错误显示处理
		static char buffer[256];
		sprintf_s(buffer, sizeof(buffer), "数据库操作异常: %s", e.what());
		ResponseStartGame(Client, buffer);
		return;
	}




	if (RefitItemNum <= 0) {//Delete Item
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM Item  WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, RefitItemId);
			sqlite3_step(stmt);
		}
	}
	else
	{
		if (sqlite3_prepare_v2(PlayerDB, "UPDATE Item SET ItemNum=? WHERE Uin = ? AND ItemID = ?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, RefitItemNum);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, RefitItemId);
			sqlite3_step(stmt);
		}
	}
	sqlite3_finalize(stmt);
	stmt = nullptr;
	//提交事务
	sqlite3_exec(PlayerDB, "COMMIT", NULL, NULL, NULL);

	ResponseRefitKart(Client, KartItemId, Reason, SJetWeight, AccuWeight, JetWeight, WWeight, SpeedWeight, AntiCollisionWeight);
	NotifyUseItemResult(Client, RefitItemId, RefitUseItem, RefitItemNum);


}


void ResponseRefitKart(ClientNode* Client, int KartItemId, const char* Reason, short inc_SJetWeight, short inc_AccuWeight, short inc_JetWeight, short inc_WWeight, short inc_SpeedWeight, short inc_AntiCollisionWeight)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 0); //Result
	Write32(p, Client->Uin); //Uin
	Write32(p, KartItemId); //KartItemId
	{ //Increasement增长属性

		BYTE* pIncreasement = p;
		Write16(pIncreasement, 0); //len

		Write32(pIncreasement, Client->Uin); //Uin
		Write32(pIncreasement, KartItemId); //KartId
		Write32(pIncreasement, 0); //RefitCout
		Write16(pIncreasement, 0); //MaxFlags
		Write16(pIncreasement, inc_WWeight); //WWeight
		Write16(pIncreasement, inc_SpeedWeight); //SpeedWeight
		Write16(pIncreasement, inc_JetWeight); //JetWeight
		Write16(pIncreasement, inc_SJetWeight); //SJetWeight
		Write16(pIncreasement, inc_AccuWeight); //AccuWeight
		Write32(pIncreasement, 0); //ShapeRefitCount
		Write32(pIncreasement, 0); //KartHeadRefitItemID
		Write32(pIncreasement, 0); //KartTailRefitItemID
		Write32(pIncreasement, 0); //KartFlankRefitItemID
		Write32(pIncreasement, 0); //KartTireRefitItemID
#ifndef ZingSpeed
		Write32(pIncreasement, 0); //SecondRefitCount进阶修改
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.Speed2Weight); //Speed2Weight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.DriftVecWeight); //DriftVecWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pIncreasement, inc_AntiCollisionWeight); //AntiCollisionWeight
		Write16(pIncreasement, 0); //LuckyValue
		Write16(pIncreasement, 0); //RefitLuckyValueMaxWeight
		Write32(pIncreasement, 0); //ShapeSuitID 皮肤适配id
		Write8(pIncreasement, 0); //LegendSuitLevel
		Write32(pIncreasement, 0); //LegendSuitLevelChoice
		Write32(pIncreasement, 0); //ShapeLegendSuitID 传奇皮肤适配id
#endif

		len = pIncreasement - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //CurAttr
		BYTE* pCurAttr = p;
		Write16(pCurAttr, 0); //len

		Write32(pCurAttr, Client->Uin); //Uin
		Write32(pCurAttr, KartItemId); //KartId
		Write32(pCurAttr, 0); //RefitCout
		Write16(pCurAttr, 0); //MaxFlags
		Write16(pCurAttr, inc_WWeight); //WWeight
		Write16(pCurAttr, inc_SpeedWeight); //SpeedWeight
		Write16(pCurAttr, inc_JetWeight); //JetWeight
		Write16(pCurAttr, inc_SJetWeight); //SJetWeight
		Write16(pCurAttr, inc_AccuWeight); //AccuWeight
		Write32(pCurAttr, 0); //ShapeRefitCount
		Write32(pCurAttr, 0); //KartHeadRefitItemID
		Write32(pCurAttr, 0); //KartTailRefitItemID
		Write32(pCurAttr, 0); //KartFlankRefitItemID
		Write32(pCurAttr, 0); //KartTireRefitItemID
#ifndef ZingSpeed
		Write32(pCurAttr, 0); //SecondRefitCount
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.Speed2Weight); //Speed2Weight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.DriftVecWeight); //DriftVecWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pCurAttr, inc_AntiCollisionWeight); //AntiCollisionWeight
		Write16(pCurAttr, 0); //LuckyValue
		Write16(pCurAttr, 0); //RefitLuckyValueMaxWeight
		Write32(pCurAttr, 0); //ShapeSuitID
		Write8(pCurAttr, 0); //LegendSuitLevel
		Write32(pCurAttr, 0); //LegendSuitLevelChoice
		Write32(pCurAttr, 0); //ShapeLegendSuitID
#endif
		len = pCurAttr - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 500); //ExpAward
	Write32(p, 250); //MoneyAward

	len = strlen(Reason);
	Write16(p, (WORD)len); //ReasonLen
	memcpy(p, Reason, len);
	p += len;

#ifndef ZingSpeed
	Write16(p, 0); //RefitTimes
	Write16(p, 1); //ResponseIdx
	Write8(p, 1); //LastIdx
	Write32(p, 0); //LuckyValue
#endif

	len = p - buf;
	//PrintfBody(0, 0, buf, len);
	SendToClient(Client, 174, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void ResponseSkinChange(ClientNode* Client, int KartItemId, int SkinItemId,int karthead, int kartail, int karflank, int kartire)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	UINT ShapeSuitID = SkinItemId;
	/*switch (SkinItemId)//传奇皮肤
	{
	case 120246:
		ShapeSuitID = 118729;
		break;
	case 127359:
		ShapeSuitID = 126537;
		break;
	case 127360:
		ShapeSuitID = 127365;
		break;
	case 123513:
		ShapeSuitID = 123238;
		break;
	case 126355:
		ShapeSuitID = 127437;
		break;
	}*/

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write32(p, KartItemId); //KartItemID
	{ //KartRefitExInfo
		BYTE* pKartRefitExInfo = p;
		Write16(pKartRefitExInfo, 0); //len

		Write8(pKartRefitExInfo, 0); //SpeedRefitStar
		Write8(pKartRefitExInfo, 0); //JetRefitStar
		Write8(pKartRefitExInfo, 0); //SJetRefitStar
		Write8(pKartRefitExInfo, 0); //AccuRefitStar
		Write8(pKartRefitExInfo, 0); //SpeedAddRatio
		Write8(pKartRefitExInfo, 0); //JetAddRatio
		Write8(pKartRefitExInfo, 0); //SJetAddRatio
		Write8(pKartRefitExInfo, 0); //AccuAddRatio

		len = pKartRefitExInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 4); //RefitItemNum
	Write32(p, karthead); //RefitItemID[]
	Write32(p, kartail); //RefitItemID[]
	Write32(p, karflank); //RefitItemID[]
	Write32(p, kartire); //RefitItemID[]
	Write32(p, SkinItemId); //ShapeSuitID
	{ //RefitClientInfo
		BYTE* pRefitClientInfo = p;
		Write16(pRefitClientInfo, 0); //len

		Write32(pRefitClientInfo, Client->Uin); //Uin
		Write32(pRefitClientInfo, KartItemId); //KartId
		Write32(pRefitClientInfo, 0); //RefitCout
		Write16(pRefitClientInfo, 0); //MaxFlags
		Write16(pRefitClientInfo, 0); //WWeight
		Write16(pRefitClientInfo, 0); //SpeedWeight
		Write16(pRefitClientInfo, 0); //JetWeight
		Write16(pRefitClientInfo, 0); //SJetWeight
		Write16(pRefitClientInfo, 0); //AccuWeight
		Write32(pRefitClientInfo, 0); //ShapeRefitCount
		Write32(pRefitClientInfo, 0); //KartHeadRefitItemID
		Write32(pRefitClientInfo, 0); //KartTailRefitItemID
		Write32(pRefitClientInfo, 0); //KartFlankRefitItemID
		Write32(pRefitClientInfo, 0); //KartTireRefitItemID
		{ //KartRefitExInfo
			BYTE* pKartRefitExInfo = pRefitClientInfo;
			Write16(pKartRefitExInfo, 0); //len

			Write8(pKartRefitExInfo, 0); //SpeedRefitStar
			Write8(pKartRefitExInfo, 0); //JetRefitStar
			Write8(pKartRefitExInfo, 0); //SJetRefitStar
			Write8(pKartRefitExInfo, 0); //AccuRefitStar
			Write8(pKartRefitExInfo, 0); //SpeedAddRatio
			Write8(pKartRefitExInfo, 0); //JetAddRatio
			Write8(pKartRefitExInfo, 0); //SJetAddRatio
			Write8(pKartRefitExInfo, 0); //AccuAddRatio

			len = pKartRefitExInfo - pRefitClientInfo;
			Set16(pRefitClientInfo, (WORD)len);
			pRefitClientInfo += len;
		}
		Write32(pRefitClientInfo, 0); //SecondRefitCount
		Write16(pRefitClientInfo, 0); //Speed2Weight
		Write16(pRefitClientInfo, 0); //DriftVecWeight
		Write16(pRefitClientInfo, 0); //AdditionalZSpeedWeight
		Write16(pRefitClientInfo, 0); //AntiCollisionWeight
		Write16(pRefitClientInfo, 0); //LuckyValue
		Write16(pRefitClientInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pRefitClientInfo, ShapeSuitID); //ShapeSuitID
		Write8(pRefitClientInfo, 10); //LegendSuitLevel
		Write32(pRefitClientInfo,1111); //LegendSuitLevelChoice
		Write32(pRefitClientInfo, SkinItemId); //ShapeLegendSuitID

		len = pRefitClientInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 316, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestModifyPlayerSignature(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);

	char Signature[MaxSignature] = {};
	memcpy(Signature, p, MaxSignature);
	p += MaxSignature;

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	sql = "UPDATE BaseInfo SET Signature=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, Signature, strnlen_s(Signature, MaxSignature), SQLITE_TRANSIENT);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	ResponseModifyPlayerSignature(Client, Signature);
}

void ResponseModifyPlayerSignature(ClientNode* Client, char* Signature)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen

	//Signature[]
	memcpy(p, Signature, MaxSignature);
	p += MaxSignature;


	len = p - buf;
	SendToClient(Client, 376, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestFindPlayerByQQ(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);

	char NickName[MaxNickName] = {};
	memcpy(NickName, p, MaxNickName); //被查找昵称
	p += MaxNickName;
	


	UINT DstUin = Read32(p);//被查找Uin
	UINT DstNobleID = Read32(p);//被查找皇族ID
	UCHAR Contex = Read8(p);
#ifndef ZingSpeed
	UCHAR AreaIdDst = Read8(p);
	UCHAR IgnoreByQQ2Msg = Read8(p);
	UCHAR SimpleInfo = Read8(p);
#endif

	/*
	伴侣查询专用判断，若无此判断，点击玩家伴侣资料时会无法跳转（客户端资料内写入伴侣资料Uin是：伴侣Uin - 10000，
	例如10099 - 10000 = 99，数据库中Uin的起步数为10001，因此当被查询的Uin值小于10000时，则加10000）。
	*/
	if (DstUin < 10000)
	{
		DstUin += 10000;
	}

	//std::cout << "玩家查看他人信息：" << Client->NickName << "--被查看玩家Uin：" << DstUin << std::endl;
	//g_newname.clear();
	ResponseFindPlayerByQQ(Client, DstUin, NickName, DstNobleID); 

	
	//printf("查找的名称:%s\n", NickName);

}


void ResponseFindPlayerByQQ(ClientNode* Client, UINT DstUin, char* NickName, UINT DstNobleID )
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	UINT KartItemId = 0;
	UINT NobleID = 0;
	BOOL findresult;
	BOOL result;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int sqlresult;
	int Identity = ID_IDENTIFY_QQLEVEL1 | ID_IDENTIFY_QQLEVEL2 | ID_IDENTIFY_QQLEVEL3 | ID_IDENTIFY_SPEEDMEMBER | ID_IDENTIFY_QQFLAG | ID_IDENTIFY_HAVEWORD | ID_IDENTIFY_FINISHQQFLAG;

	//UINT NobleID = 0;
	UINT NobleLevel = 0;
	UINT NoblePoint = 0;
	UINT GuildVipLevel = 0;
	UINT GuildVipPoint = 0;
	UINT LoverVipLevel = 0;
	UINT LoverVipPoint = 0;
	UINT EmperorLevel = 0;
	UINT EmperorPoint = 0;
	UINT GardenLevel = 0;
	UINT GardenPoint = 0;

	sqlite3* PlayerDB2 = Client->PlayerDB2;
	   if (NickName != NULL && strcmp(NickName, "") != 0 ) //根据昵称查找玩家
		{
			//printf("根据昵称查找玩家=====");

			char* utf8NickName = G2U(NickName);
			sql = "SELECT Uin FROM BaseInfo WHERE NickName=?;";
			sqlresult = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (sqlresult == SQLITE_OK)
			{
				sqlite3_bind_text(stmt, 1, utf8NickName, strlen(utf8NickName), SQLITE_TRANSIENT);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					DstUin = sqlite3_column_int(stmt, 0);
				}
				else  //未查到
				{
					ResponseStartGame(Client, "输入的昵称不存在！");
					sqlite3_finalize(stmt);
					stmt = NULL;
					return;
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		else if (DstNobleID != 0)  //根据皇族ID查找玩家
		{
			//printf("根据皇族ID查找玩家=====");
			sql = "SELECT Uin FROM Player WHERE NobleID=?;";
			sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (sqlresult == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstNobleID);
				sqlresult = sqlite3_step(stmt);
				if (sqlresult == SQLITE_ROW)
				{
					DstUin = sqlite3_column_int(stmt, 0);
				}
				else
				{
					ResponseStartGame(Client, "输入的皇族ID不存在！");
					sqlite3_finalize(stmt);
					stmt = NULL;
					return;
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		UINT WearAppellation = 0;
		UINT SetUseQQHead = 0;
		UINT SetUseQQKuang = 0;
		UINT EquipBackPlateId = 0;
		//查询称号
		sql = "SELECT WearAppellation ,SetUseQQHead,SetUseQQKuang,EquipBackPlateId FROM BaseInfo WHERE Uin=?;";
		sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (sqlresult == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, DstUin);
			sqlresult = sqlite3_step(stmt);
			if (sqlresult == SQLITE_ROW)
			{
				WearAppellation = sqlite3_column_int(stmt, 0);
				SetUseQQHead = sqlite3_column_int(stmt, 1);
				SetUseQQKuang = sqlite3_column_int(stmt, 2);
				EquipBackPlateId = sqlite3_column_int(stmt, 3);
				//IsInTopList = sqlite3_column_int(stmt, 1);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		sql = "SELECT VipFlag,NobleID,NobleLevel,NoblePoint,GuildVipLevel,GuildVipPoint,LoverVipLevel,LoverVipPoint,EmperorLevel,EmperorPoint,GardenLevel,GardenPoint FROM Player WHERE Uin=?;";
		sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (sqlresult == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, DstUin);
			sqlresult = sqlite3_step(stmt);
			if (sqlresult == SQLITE_ROW)
			{
				NobleID = sqlite3_column_int(stmt, 1);
				NobleLevel = sqlite3_column_int(stmt, 2);
				NoblePoint = sqlite3_column_int(stmt, 3);
				GuildVipLevel = sqlite3_column_int(stmt, 4);
				GuildVipPoint = sqlite3_column_int(stmt, 5);
				LoverVipLevel = sqlite3_column_int(stmt, 6);
				LoverVipPoint = sqlite3_column_int(stmt, 7);
				EmperorLevel = sqlite3_column_int(stmt, 8);
				EmperorPoint = sqlite3_column_int(stmt, 9);
				GardenLevel = sqlite3_column_int(stmt, 10);
				GardenPoint = sqlite3_column_int(stmt, 11);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		UINT EngageUin = 0;
		UINT Baby1EquipStat = 0;
		UINT Baby2EquipStat = 0;
		sql = "SELECT EngageUin,Baby1EquipStat,Baby2EquipStat FROM EngageInfo WHERE Uin = ?;";
		sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (sqlresult == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, DstUin);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				EngageUin = sqlite3_column_int(stmt, 0);
				Baby1EquipStat = sqlite3_column_int(stmt, 1);
				Baby2EquipStat = sqlite3_column_int(stmt, 2);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		Write16(p, 0); //ResultID
		{ //PlayerInfo
			BYTE* pPlayerInfo = p;
			Write16(pPlayerInfo, 0); //len

			Write32(pPlayerInfo, DstUin); //Uin
			if (HonorTopList[0] == DstUin)
			{
				Identity |= ID_IDENTIFY_KING;
			}
			else if (HonorTopList[1] == DstUin || HonorTopList[2] == DstUin)
			{
				Identity |= ID_IDENTIFY_INFANTE;
			}
			Write32(pPlayerInfo, Identity); //Identity
			Write16(pPlayerInfo, 0); //PlayerID

			ClientNode* DstClient = new ClientNode;  //新建一个被查找玩家的容器Clinet(仅用于传递数据，使用完立即释放，目前仅用于存储称号)
			DstClient->PlayerDB2 = Client->PlayerDB2; //使用查找玩家的数据库操作对象

			findresult = WritePlayerDBBaseInfo(pPlayerInfo, DstUin, Client);
			if (findresult == FALSE)
			{
				//ResponseStartGame(Client, "查找的玩家不存在！！");
				delete DstClient; //销毁
				DstClient = nullptr;
				return;
			}
			WritePlayerGuildInfo(pPlayerInfo, DstUin, Client);
			KartItemId = WriteEquipedItem2(pPlayerInfo, DstUin, Client);

			Write32(pPlayerInfo, 0); //MasterPoint
			Write32(pPlayerInfo, 0); //TotalGuildProsperity

			Write16(pPlayerInfo, 0x0107); //VipFlag
			Write16(pPlayerInfo, 0); //VipGrowRate


			Write8(pPlayerInfo, 1); //AppellationNum 佩戴的称号
			for (size_t i = 0; i < 1; i++)
			{ // Record
				BYTE* pRecord = pPlayerInfo;
				Write16(pRecord, 0); // len

				Write8(pRecord, WearAppellation);		 			   // Type 
				Write8(pRecord, GetAppellationLevel(WearAppellation)); // Level 
				Write8(pRecord, 1);					 				   // Status
				Write8(pRecord, 0);					 				   // Difficulty
				Write32(pRecord, 0);			 					   // MapId
				Write32(pRecord, 0);					 			   // Value

				len = pRecord - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

			{ //NobleInfo
				BYTE* pNobleInfo = pPlayerInfo;
				Write16(pNobleInfo, 0); //len

				Write32(pNobleInfo, NobleID); //NobleID
				Write8(pNobleInfo, NobleLevel); //NobleLevel
				Write32(pNobleInfo, NoblePoint); //NoblePoint
				Write32(pNobleInfo, -1); //NobleLeftDays

				len = pNobleInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

			Write8(pPlayerInfo, 0); //HasCarryWizard

#ifndef ZingSpeed
			{ //GuildVipBaseInfo
				BYTE* pGuildVipBaseInfo = pPlayerInfo;
				Write16(pGuildVipBaseInfo, 0); //len

				Write8(pGuildVipBaseInfo, GuildVipLevel); //GuildVipLevel
				Write32(pGuildVipBaseInfo, GuildVipPoint); //GuildVipPoint

				len = pGuildVipBaseInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

#endif

			Write8(pPlayerInfo, 0); //HasLDMInfo


#ifndef ZingSpeed
			Write8(pPlayerInfo, 1); //HasLoverVip

			for (size_t i = 0; i < 1; i++)
			{ //LoverVipInfo
				BYTE* pLoverVipInfo = pPlayerInfo;
				Write16(pLoverVipInfo, 0); //len

				Write8(pLoverVipInfo, LoverVipLevel); //LoverVipLevel
				Write32(pLoverVipInfo, LoverVipPoint); //LoverVipPoint
				Write8(pLoverVipInfo, 10); //GrowRate

				len = pLoverVipInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

#endif

			Write8(pPlayerInfo, 0); //IsShowMounts

#ifndef ZingSpeed
			Write8(pPlayerInfo, 1); //HasGarden

			{ //PersonalGardenBaseInfo
				BYTE* pPersonalGardenBaseInfo = pPlayerInfo;
				Write16(pPersonalGardenBaseInfo, 0); //len

				Write8(pPersonalGardenBaseInfo, GardenLevel); //GardenLevel
				Write32(pPersonalGardenBaseInfo, GardenPoint); //GardenPoint
				Write8(pPersonalGardenBaseInfo, 10); //GrowRate
				Write32(pPersonalGardenBaseInfo, -1); //GardenExpireTime
				{ //SimpleInfo
					BYTE* pSimpleInfo = pPersonalGardenBaseInfo;
					Write16(pSimpleInfo, 0); //len

					Write32(pSimpleInfo, 0); //WeekPopularity
					Write32(pSimpleInfo, 0); //TotalPopularity
					Write32(pSimpleInfo, 0); //LastUpdatePopularityTime
					Write8(pSimpleInfo, 0); //PrivateType

					len = pSimpleInfo - pPersonalGardenBaseInfo;
					Set16(pPersonalGardenBaseInfo, (WORD)len);
					pPersonalGardenBaseInfo += len;
				}

				len = pPersonalGardenBaseInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}


			Write8(pPlayerInfo, 1); //isConsumeVip
			Write32(pPlayerInfo, 9); //ConsumeVipLevel
			Write32(pPlayerInfo, 0); //SearchTreasureNums 
			Write32(pPlayerInfo, 0); //GetTreasureNums 
			Write32(pPlayerInfo, 0); //ConsumeVipCharmVlaueOfMonth 
			{ //EmperorInfo
				BYTE* pEmperorInfo = pPlayerInfo;
				Write16(pEmperorInfo, 0); //len

				Write8(pEmperorInfo, EmperorLevel); //EmperorLevel
				Write32(pEmperorInfo, EmperorPoint); //EmperorPoint
				Write32(pEmperorInfo, -1); //EmperorLeftDays
				Write8(pEmperorInfo, 10); //EmperorGrowRate

				len = pEmperorInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}
			{ //EmperorOtherInfo
				BYTE* pEmperorOtherInfo = pPlayerInfo;
				Write16(pEmperorOtherInfo, 0); //len

				Write32(pEmperorOtherInfo, 30); //ExpiredTime
				Write8(pEmperorOtherInfo, 0); //ShowExpireTips

				len = pEmperorOtherInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}
			{ //ActivityInfo
				BYTE* pActivityInfo = pPlayerInfo;
				Write16(pActivityInfo, 0); //len

				Write32(pActivityInfo, 0); //TotalActivity
				Write32(pActivityInfo, 0); //ActivityLevel

				len = pActivityInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

			Write8(pPlayerInfo, 0); //HaveWakedKartAttributeAddInfo
			{ //WakeKartAttributeAddInfo
				BYTE* pWakeKartAttributeAddInfo = pPlayerInfo;
				Write16(pWakeKartAttributeAddInfo, 0); //len

				Write16(pWakeKartAttributeAddInfo, 0); //AccAddValue
				Write16(pWakeKartAttributeAddInfo, 0); //SpeedAddValue
				Write16(pWakeKartAttributeAddInfo, 0); //JetAddValue
				Write16(pWakeKartAttributeAddInfo, 0); //SJetAddValue

				len = pWakeKartAttributeAddInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}
			Write8(pPlayerInfo, 1); //HaveLoverBabyInfo
			{ //FindLoverBabyInfo
				BYTE* pFindLoverBabyInfo = pPlayerInfo;
				Write16(pFindLoverBabyInfo, 0); //len

				Write32(pFindLoverBabyInfo, 5); //BabyStatus
				Write32(pFindLoverBabyInfo, 71555); //LoverBabyItemID
				Write32(pFindLoverBabyInfo, 71555); //LoverBabyID
				Write32(pFindLoverBabyInfo, 100); //BabyGrowLevel
				Write32(pFindLoverBabyInfo, 5); //BabyStrengthLevel
				Write16(pFindLoverBabyInfo, 0); //LoverBabyStat
				Write16(pFindLoverBabyInfo, Baby1EquipStat); //LoverBabyEquipStat
				Write16(pFindLoverBabyInfo, 0); //LoverBabyTransferdStatus

				len = pFindLoverBabyInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}


			{ //GansterScoreInfo
				BYTE* pGansterScoreInfo = pPlayerInfo;
				Write16(pGansterScoreInfo, 0); //len

				Write32(pGansterScoreInfo, 0); //GansterSeasonID
				Write32(pGansterScoreInfo, 0); //GansterScore
				Write32(pGansterScoreInfo, 0); //PoliceScore
				Write32(pGansterScoreInfo, 0); //TotalGansterScore

				len = pGansterScoreInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

			Write32(pPlayerInfo, 0); //OlympicId
			Write32(pPlayerInfo, 0); //LastOlympicUpdateTime
			Write32(pPlayerInfo, 0); //NPCEliminateWinTimes
			{ //BorderInfo
				BYTE* pBorderInfo = pPlayerInfo;
				Write16(pBorderInfo, 0); //len

				Write32(pBorderInfo, 1); //SeasonID
				Write32(pBorderInfo, 0); //Zhanxun
				Write32(pBorderInfo, 0); //SeasonZhanxun

				len = pBorderInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}
			Write8(pPlayerInfo, 0); //SpecialActivityID
			Write32(pPlayerInfo, 0); //ThemeHouseCollectValue 0x64
			Write8(pPlayerInfo, 1); //HaveSecondLoverBabyInfo
			{ //SecondLoverBabyInfo
				BYTE* pSecondLoverBabyInfo = pPlayerInfo;
				Write16(pSecondLoverBabyInfo, 0); //len
				Write32(pSecondLoverBabyInfo, 5); //BabyStatus 形态
				Write32(pSecondLoverBabyInfo, 71554); //LoverBabyItemID
				Write32(pSecondLoverBabyInfo, 71554); //LoverBabyID
				Write32(pSecondLoverBabyInfo, 100); //BabyGrowLevel
				Write32(pSecondLoverBabyInfo, 5); //BabyStrengthLevel
				Write16(pSecondLoverBabyInfo, 0); //LoverBabyStat
				Write16(pSecondLoverBabyInfo, Baby2EquipStat); //LoverBabyEquipStat
				Write16(pSecondLoverBabyInfo, 0); //LoverBabyTransferdStatus

				len = pSecondLoverBabyInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}

			Write8(pPlayerInfo, Baby1EquipStat + Baby2EquipStat); //EquipBaby
			Write8(pPlayerInfo, 0); //ActiveStatus
			Write32(pPlayerInfo, 0); //HelperLev




			//查询排位信息
			sql = "SELECT GradeLevel,ChildLevel FROM RankInfo Where Uin=?;";
			sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (sqlresult == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstUin);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					int leveltemp = sqlite3_column_int(stmt, 0);
					int childlevel = sqlite3_column_int(stmt, 1);
					if (leveltemp > 7)
					{
						leveltemp = 7;
					}
					else if (leveltemp >= 6)
					{
						childlevel = 1;
					}
					Write8(pPlayerInfo, 1); //HasRankedMatchInfo
					for (size_t i = 0; i < 1; i++)
					{ //RankedMatchGradeInfo
						BYTE* pRankedMatchGradeInfo = pPlayerInfo;
						Write16(pRankedMatchGradeInfo, 0); //len

						Write32(pRankedMatchGradeInfo, RankGradeLevel[leveltemp]); //GradeLevel
						Write32(pRankedMatchGradeInfo, childlevel); //ChildLevel
						Write32(pRankedMatchGradeInfo, 0); //GradeScore
						Write32(pRankedMatchGradeInfo, 0); //MaxGradeScore
						Write32(pRankedMatchGradeInfo, 0); //TotalScore

						len = pRankedMatchGradeInfo - pPlayerInfo;
						Set16(pPlayerInfo, (WORD)len);
						pPlayerInfo += len;
					}
					Write16(pPlayerInfo, 1); //PlayerSeasonInfoNums
					for (size_t i = 0; i < 1; i++)
					{ //PlayerSeasonInfos
						BYTE* pPlayerSeasonInfos = pPlayerInfo;
						Write16(pPlayerSeasonInfos, 0); //len

						Write16(pPlayerSeasonInfos, 0); //SeasonID
						Write16(pPlayerSeasonInfos, RankGradeLevel[leveltemp]); //GradeLevel
						Write8(pPlayerSeasonInfos, childlevel); //ChildLevel
						Write16(pPlayerSeasonInfos, 0); //HighGradeLevel
						Write8(pPlayerSeasonInfos, 0); //HighChildLevel
						Write8(pPlayerSeasonInfos, 0); //SeasonInfoProcesedTag
						Write8(pPlayerSeasonInfos, 0); //SeasonComputeInfoTipTag
						Write16(pPlayerSeasonInfos, 0); //SeasonInheritTag
						Write8(pPlayerSeasonInfos, 0); //SeasonInheritTipTag
						Write16(pPlayerSeasonInfos, 0); //SpeedGodNums
						Write32(pPlayerSeasonInfos, 0); //SpeedRoundNums
						Write32(pPlayerSeasonInfos, 0); //SpeedFinishRoundNums
						Write32(pPlayerSeasonInfos, 0); //TotalRankIndex
						Write32(pPlayerSeasonInfos, 0); //ContiFinishRoundNums
						Write32(pPlayerSeasonInfos, 0); //SpeedKillAllRoundNums
						Write32(pPlayerSeasonInfos, 0); //PropRoundNums
						Write32(pPlayerSeasonInfos, 0); //PropFinishRoundNums
						Write32(pPlayerSeasonInfos, 0); //ContiFinishPropRoundNums
						Write32(pPlayerSeasonInfos, 0); //PropKillAllRoundNums
						Write8(pPlayerSeasonInfos, 0); //LastRoundIndex
						Write32(pPlayerSeasonInfos, 0); //OpenDate
						Write32(pPlayerSeasonInfos, 0); //CloseDate
						Write32(pPlayerSeasonInfos, 0); //HistroyContFinishRoundNums

						len = pPlayerSeasonInfos - pPlayerInfo;
						Set16(pPlayerInfo, (WORD)len);
						pPlayerInfo += len;
					}
				}
				else
				{
					Write8(pPlayerInfo, 0); //HasRankedMatchInfo
					Write16(pPlayerInfo, 0); //PlayerSeasonInfoNums
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;

			Write8(pPlayerInfo, 1); //IsHelperAppOnline
			Write32(pPlayerInfo, 0); //RankedMatchSpeedGodNums
			Write8(pPlayerInfo, 0); //EquipSealType

			Write8(pPlayerInfo, 0); //HasHuanLingChangeInfo


			Write8(pPlayerInfo, 0); //SpecialActivityIDNum

			int RankBorderFlag = 0;  //排位边框开启标志，默认开启

			sql = "SELECT RankBorder FROM RankInfo WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstUin);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					RankBorderFlag = sqlite3_column_int(stmt, 0);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;

			Write8(pPlayerInfo, RankBorderFlag); //PersonalPanelSelectRankedMatchFrameTag  1关闭排位边框  0开启排位边框

			Write8(pPlayerInfo, 1); //SpecialActivityInfoNum
			for (size_t i = 0; i < 1; i++)
			{ //SpecialActivityInfo
				BYTE* pSpecialActivityInfo = pPlayerInfo;
				Write16(pSpecialActivityInfo, 0); //len

				Write8(pSpecialActivityInfo, 1); //ProfessionLicenseInfoNum
				for (size_t i = 0; i < 1; i++)
				{ //ProfessionLicenseInfo
					BYTE* pProfessionLicenseInfo = pSpecialActivityInfo;
					Write16(pProfessionLicenseInfo, 0); //len

					Write8(pProfessionLicenseInfo, 6); //BigLevel
					Write8(pProfessionLicenseInfo, 5); //SmallLevel

					len = pProfessionLicenseInfo - pSpecialActivityInfo;
					Set16(pSpecialActivityInfo, (WORD)len);
					pSpecialActivityInfo += len;
				}

				len = pSpecialActivityInfo - pPlayerInfo;
				Set16(pPlayerInfo, (WORD)len);
				pPlayerInfo += len;
			}


			int RankTagFlag = 1;  //排位标签开启标志，默认开启

			sql = "SELECT RankTag FROM RankInfo WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstUin);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					RankTagFlag = sqlite3_column_int(stmt, 0);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;


			Write8(pPlayerInfo, RankTagFlag); //PersonalRankedMatchLevelShowTag  0关闭排位标签  1开启排位标签

			Write8(pPlayerInfo, 0); //ItemNum


			Write8(pPlayerInfo, 0); //ExRightFlagLen

			Write8(pPlayerInfo, 0); //EquipNiChangItemNum

#endif
			len = pPlayerInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
		Write8(p, GetClient(DstUin) ? 1 : 0); //IsOnLine   0不在线  1多人游戏大厅
		{ //PositionInfo
			BYTE* pPositionInfo = p;
			Write16(pPositionInfo, 0); //len

			Write8(pPositionInfo, 0); //ServerType
			Write16(pPositionInfo, 0); //Status
			Write32(pPositionInfo, 0); //ServerID
			{ //RoomInfo
				BYTE* pRoomInfo = pPositionInfo;
				Write16(pRoomInfo, 0); //len

				Write16(pRoomInfo, 0); //RoomID
				Write16(pRoomInfo, 0); //BaseGameMode
				Write16(pRoomInfo, 0); //SubGameMode
				Write8(pRoomInfo, 0); //CurrentPlayerNum
				Write8(pRoomInfo, 0); //TotalSeatNum
				Write8(pRoomInfo, 0); //Status
				Write32(pRoomInfo, 0); //MapID
				Write16(pRoomInfo, 0); //Flag

				//RoomName[]
				memset(pRoomInfo, 0, MaxRoomName);
				pRoomInfo += MaxRoomName;

				Write8(pRoomInfo, 0); //HasFBInfo
#ifndef ZingSpeed
				Write8(pRoomInfo, 0); //SpeFlag
				Write32(pRoomInfo, 0); //RoomNo
				Write16(pRoomInfo, 0); //SvrId
				Write16(pRoomInfo, 0); //SceneID
				Write8(pRoomInfo, 0); //CurrentOBNum
				Write8(pRoomInfo, 0); //TotalOBNum
				Write8(pRoomInfo, 0); //SpecialActivityStatus
				Write8(pRoomInfo, 0); //AllowAutoStart
				Write32(pRoomInfo, 0); //Gender
				Write32(pRoomInfo, 0); //LocaleCode
				Write8(pRoomInfo, 0); //TalkRoomBGID
				Write8(pRoomInfo, 0); //SpecialActivityIDNum

				Write8(pRoomInfo, 0); //SpecialActivityInfoNum


				Write8(pRoomInfo, 0); //ValueNum
				//Write32(pRoomInfo, 0); //EnterRoomValue[]
				Write8(pRoomInfo, 0); //ParaNum
				//Write32(pRoomInfo, 0); //ParaList[]
				Write32(pRoomInfo, 0); //GSvrRoomNo

				//OwnerName[]
				memset(pRoomInfo, 0, MaxNickName);
				pRoomInfo += MaxNickName;
#endif
				len = pRoomInfo - pPositionInfo;
				Set16(pPositionInfo, (WORD)len);
				pPositionInfo += len;
			}
			Write8(pPositionInfo, 0); //StatusLen
			Write8(pPositionInfo, 1); //CanJoin

			len = pPositionInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
		Write8(p, 0); //ReasonLen
		{ //PlayerRelationInfo

			UINT EngageUin = 0;

			char* NickName = NULL;
			char* newname = NULL;
			sql = "SELECT EngageUin FROM EngageInfo WHERE Uin = ?;";
			sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (sqlresult == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstUin);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					EngageUin = sqlite3_column_int(stmt, 0);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			if (EngageUin != 0)
			{
				sql = "SELECT NickName FROM BaseInfo  WHERE Uin=?;";
				sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
				if (sqlresult == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, EngageUin);
					sqlresult = sqlite3_step(stmt);
					if (sqlresult == SQLITE_ROW)
					{
						NickName = (char*)sqlite3_column_text(stmt, 0);
						newname = myutf8trans(NickName);
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
			}
			BYTE* pPlayerRelationInfo = p;
			Write16(pPlayerRelationInfo, 0); //len

			Write32(pPlayerRelationInfo, DstUin); //SrcUin
			if (EngageUin != 0)
			{
				Write32(pPlayerRelationInfo, 0x3); //RelationFlag
			}
			else
			{
				Write32(pPlayerRelationInfo, 0); //RelationFlag
			}

			Write32(pPlayerRelationInfo, 0); //RelationUin 0x0


			Write8(pPlayerRelationInfo, 17);//NickNameLen
			memset(pPlayerRelationInfo, 0, MaxNickName);
			//RelationNickName[]
			if (newname)
			{
				memcpy(pPlayerRelationInfo, newname, strlen(newname));
				delete[] newname;
				newname = NULL;
			}

			pPlayerRelationInfo += MaxNickName;

			Write32(pPlayerRelationInfo, 0); //EngageTime
			Write32(pPlayerRelationInfo, 0); //NextCanBookingTimeLimit
			Write32(pPlayerRelationInfo, 0); //BeginHoneyMoonTime
			Write32(pPlayerRelationInfo, 0); //EndHoneyMoonTime
			Write8(pPlayerRelationInfo, 0x4); //EngageFlag 0x4

			len = pPlayerRelationInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}

		{ //CurKartAttr
		  //改装赛车
			BYTE* pCurKartAttr = p;
			Write16(pCurKartAttr, 0); //len

			int RefitCout = 0;
			short MaxFlags = 0;
			short WWeight = 0;
			short SpeedWeight = 0;
			short JetWeight = 0;
			short SJetWeight = 0;
			short AccuWeight = 0;
			short AntiCollisionWeight = 0;
			short Speed2Weight = 0;
			short DriftVecWeight = 0;
			short AdditionalZSpeedWeight = 0;
			int ShapeRefitCount = 0;
			int KartHeadRefitItemID = 0;
			int KartTailRefitItemID = 0;
			int KartFlankRefitItemID = 0;
			int KartTireRefitItemID = 0;
			int SecondRefitCount = 0;
			UINT ShapeSuitID = 0;
			UINT ShapeLegendSuitID = 0;
			sql = "SELECT RefitCout,MaxFlags,WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,AntiCollisionWeight,ShapeRefitCount,KartHeadRefitItemID,KartTailRefitItemID,KartFlankRefitItemID,KartTireRefitItemID,ShapeSuitID,Speed2Weight,DriftVecWeight,AdditionalZSpeedWeight,SecondRefitCount  FROM KartRefit WHERE Uin=? AND KartID=?;";
			sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
			if (sqlresult == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, DstUin);
				sqlite3_bind_int(stmt, 2, KartItemId);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					RefitCout = sqlite3_column_int(stmt, 0);
					//printf("查看别人的RefitCout:%d\n", RefitCout);
					MaxFlags = sqlite3_column_int(stmt, 1);
					WWeight = sqlite3_column_int(stmt, 2);
					SpeedWeight = sqlite3_column_int(stmt, 3);
					JetWeight = sqlite3_column_int(stmt, 4);
					SJetWeight = sqlite3_column_int(stmt, 5);
					AccuWeight = sqlite3_column_int(stmt, 6);
					AntiCollisionWeight = sqlite3_column_int(stmt, 7);
					ShapeRefitCount = sqlite3_column_int(stmt, 8);
					KartHeadRefitItemID = sqlite3_column_int(stmt, 9);
					KartTailRefitItemID = sqlite3_column_int(stmt, 10);
					KartFlankRefitItemID = sqlite3_column_int(stmt, 11);
					KartTireRefitItemID = sqlite3_column_int(stmt, 12);
					ShapeSuitID = sqlite3_column_int(stmt, 13);
					Speed2Weight = sqlite3_column_int(stmt, 14);
					DriftVecWeight = sqlite3_column_int(stmt, 15);
					AdditionalZSpeedWeight = sqlite3_column_int(stmt, 16);
					SecondRefitCount = sqlite3_column_int(stmt, 17);
				}
			}
			else
			{
				printf("12345:%s\n", sqlite3_errmsg(PlayerDB2));
			}
			sqlite3_finalize(stmt);
			stmt = NULL;

			Write32(pCurKartAttr, DstUin); //Uin
			Write32(pCurKartAttr, KartItemId); //KartId
			Write32(pCurKartAttr, RefitCout); //RefitCout
			Write16(pCurKartAttr, MaxFlags); //MaxFlags
			Write16(pCurKartAttr, WWeight); //WWeight
			Write16(pCurKartAttr, SpeedWeight); //SpeedWeight
			Write16(pCurKartAttr, JetWeight); //JetWeight
			Write16(pCurKartAttr, SJetWeight); //SJetWeight
			Write16(pCurKartAttr, AccuWeight); //AccuWeight
			Write32(pCurKartAttr, ShapeRefitCount); //ShapeRefitCount
			Write32(pCurKartAttr, KartHeadRefitItemID); //KartHeadRefitItemID
			Write32(pCurKartAttr, KartTailRefitItemID); //KartTailRefitItemID
			Write32(pCurKartAttr, KartFlankRefitItemID); //KartFlankRefitItemID
			Write32(pCurKartAttr, KartTireRefitItemID); //KartTireRefitItemID
			{ //KartRefitExInfo   星星
				BYTE* pKartRefitExInfo = pCurKartAttr;
				Write16(pKartRefitExInfo, 0); //len

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

				len = pKartRefitExInfo - pCurKartAttr;
				Set16(pCurKartAttr, (WORD)len);
				pCurKartAttr += len;
			}
#ifndef ZingSpeed
			Write32(pCurKartAttr, SecondRefitCount); //SecondRefitCount
			Write16(pCurKartAttr, Speed2Weight); //Speed2Weight
			Write16(pCurKartAttr, DriftVecWeight); //DriftVecWeight
			Write16(pCurKartAttr, AdditionalZSpeedWeight); //AdditionalZSpeedWeight
			Write16(pCurKartAttr, AntiCollisionWeight); //AntiCollisionWeight
			Write16(pCurKartAttr, 0); //LuckyValue
			Write16(pCurKartAttr, 0); //RefitLuckyValueMaxWeight
			Write32(pCurKartAttr, ShapeSuitID); //ShapeSuitID
			Write8(pCurKartAttr, 10); //LegendSuitLevel
			Write32(pCurKartAttr, 1111); //LegendSuitLevelChoice
			Write32(pCurKartAttr, ShapeSuitID); //ShapeLegendSuitID
#endif
			len = pCurKartAttr - p;
			Set16(p, (WORD)len);
			p += len;
		}

		ClientNode* DstClient = GetClient(DstUin);
		if (!DstClient)
		{
			Write16(p, 0);
		}
		else
		{
			Write16(p, 1); //PetNum responsefindplayerbyqq
			{ //PetInfo
				//国服宠物数据结构
				BYTE* pPetInfo = p;
				Write16(pPetInfo, 0); //len
				Write32(pPetInfo, DstUin); //Uin

				Write32(pPetInfo, DstClient->PetID); //PetId黄金神兽  
				memset(pPetInfo, 0, 17);
				memcpy(pPetInfo, "宠物", 5);
				pPetInfo += 17;
				Write32(pPetInfo, 0);
				Write32(pPetInfo, 0);
				Write8(pPetInfo, 0);

				Write8(pPetInfo, DstClient->PetStatus);//当前宠物形态 黄金神兽 最高4级 

				Write16(pPetInfo, 0x00);//SkillNum

				Write32(pPetInfo, 0x0a); //StrengLevel强化等级 个人信息宠物图标有+5
				Write8(pPetInfo, 0x4); //TopStatus 变形形态
				//变形功能大于1开启
				{ //CommonInfo
					BYTE* pCommonInfo = pPetInfo;
					Write16(pCommonInfo, 0); //len

					Write32(pCommonInfo, 0x5); //HuanHuaLevel幻化等级
					Write8(pCommonInfo, 0x1); //CanHuanHua

					len = pCommonInfo - pPetInfo;
					Set16(pPetInfo, (WORD)len);
					pPetInfo += len;
				}
				len = pPetInfo - p;
				Set16(p, (WORD)len);

				p += len;
			}
		}
		char IsInTopList = 0;
		IsInTopList = IsUserInTopList(DstUin);

		Write8(p, IsInTopList); //IsInTopList
		int ID = -1;
		sql = "SELECT ID  FROM KartStoneGroove  WHERE Uin=? AND KartID=?;";
		sqlresult = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
		if (sqlresult == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, DstUin);
			sqlite3_bind_int(stmt, 2, KartItemId);
			sqlresult = sqlite3_step(stmt);
			if (sqlresult == SQLITE_ROW)
			{
				ID = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		{ //KartStoneInfo
			BYTE* pKartStoneInfo = p;
			Write16(pKartStoneInfo, 0); //len
			Write32(pKartStoneInfo, KartItemId); //KartID
			BYTE* pStoneGrooveNum = pKartStoneInfo;
			Write32(pKartStoneInfo, 0); //StoneGrooveNum
			{
				int StoneGrooveNum = 0;
				const char* sql = NULL;
				sqlite3_stmt* stmt = NULL;
				int result;
				sql = "SELECT StoneUseOccaType,SkillStoneID  FROM KartStone WHERE ID = ?;";
				result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, ID);
					while (sqlite3_step(stmt) == SQLITE_ROW)
					{ //StoneGrooveInfo
						StoneGrooveNum++;

						BYTE* pStoneGrooveInfo = pKartStoneInfo;
						Write16(pStoneGrooveInfo, 0); //len

						Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 0)); //StoneUseOccaType
						Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 1)); //SkillStoneID

						len = pStoneGrooveInfo - pKartStoneInfo;
						Set16(pKartStoneInfo, (WORD)len);
						pKartStoneInfo += len;
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
				Set32(pStoneGrooveNum, StoneGrooveNum);
			}
			len = pKartStoneInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}

		Write8(p, 0); //Contex

		{ //PlayerWlVisibleInfo
			BYTE* pPlayerWlVisibleInfo = p;
			Write16(pPlayerWlVisibleInfo, 0); //len

			Write32(pPlayerWlVisibleInfo, 0); //WonderLandID

			//WonderLandName[]
			memset(pPlayerWlVisibleInfo, 0, MaxNickName);
			pPlayerWlVisibleInfo += MaxNickName;

			Write16(pPlayerWlVisibleInfo, 0); //WonderLandDuty
			Write8(pPlayerWlVisibleInfo, 0); //SubType
			Write8(pPlayerWlVisibleInfo, 0); //GuildGrade

			len = pPlayerWlVisibleInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}

		Write32(p, 0); //SkateCoin
		Write32(p, 0); //MaxDayPveScore
		Write32(p, 0); //MaxHistoryPveScore

		{ //EquipedCarBattleModeSkillInfoList
			BYTE* pEquipedCarBattleModeSkillInfoList = p;
			Write16(pEquipedCarBattleModeSkillInfoList, 0); //len

			Write8(pEquipedCarBattleModeSkillInfoList, 0); //SkillNum


			len = pEquipedCarBattleModeSkillInfoList - p;
			Set16(p, (WORD)len);
			p += len;
		}
#ifndef ZingSpeed
		Write8(p, 0); //HasCCVisibleInfo


		Write8(p, 0); //HasCheerAddition


		Write32(p, 0); //LoveValue
		Write16(p, 0); //CanEnterChannelFalg[]
		Write8(p, 0); //SpecialActivityID
		Write32(p, 0); //ThemeHouseDressDegreeValue
		Write8(p, 0); //AreaIdDst
		Write8(p, 0); //SpecialActivityIDNum
		Write8(p, 0); //SimpleInfo
#endif

		len = p - buf;
		SendToClient(Client, 122, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	}



void RequestGetAchieveList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);

	ResponseGetAchieveList(Client, DstUin);
}

void ResponseGetAchieveList(ClientNode* Client, UINT DstUin)
{

	int n = 642; // n好像不能太大

	BYTE buf[8192 * 3];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	Write32(p, DstUin);		 // DstUin
	Write16(p, 0);			 // Result

	Write16(p, AchieveInfosems.size()); // AchieveNum
	std::map<UINT, AchieveInfo*>::iterator iter;
	for (iter = AchieveInfosems.begin(); iter != AchieveInfosems.end(); iter++)
	{ // Achieves
		AchieveInfo* AchieveInfo = iter->second;
		BYTE* pAchieves = p;
		Write16(pAchieves, 0); // len

		Write16(pAchieves, AchieveInfo->ID);			  // ID  //7937
		Write8(pAchieves, AchieveInfo->ShowType);		  // ShowType
		Write8(pAchieves, AchieveInfo->LogicType);		  // LogicType
		Write8(pAchieves, 3);							  // Status
		Write16(pAchieves, AchieveInfo->TotalProgress);	  // Progress
		Write16(pAchieves, AchieveInfo->TotalProgress);	  // TotalProgress
		Write32(pAchieves, AchieveInfo->FinTime);		  // FinTime
		Write16(pAchieves, AchieveInfo->AchieveValue);	  // AchieveValue
		Write32(pAchieves, AchieveInfo->AchieveFlagType); // AchieveFlagType
		Write32(pAchieves, AchieveInfo->zhanwei);		  // zhanwei

		len = pAchieves - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 373, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void NotifyUpdateAchieveProgress(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, 1);			 // AchieveNum
	for (size_t i = 0; i < 1; i++)
	{ // Achieve
		BYTE* pAchieve = p;
		Write16(pAchieve, 0); // len

		Write16(pAchieve, 1); // ID
		Write8(pAchieve, 1);  // ShowType
		Write8(pAchieve, 0);  // LogicType
		Write8(pAchieve, 0);  // Status
		Write16(pAchieve, 0); // Progress
		Write16(pAchieve, 0); // TotalProgress
		Write32(pAchieve, 0); // FinTime
		Write16(pAchieve, 0); // AchieveValue
		Write32(pAchieve, 0); // AchieveFlagType

		len = pAchieve - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 759, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void ResponseGetGroupFriendBaseInfo(ClientNode* Client,UINT Uin,char *newname)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write16(p, 0); //GroupID
	{ //GroupFriendBaseInfo
		BYTE* pGroupFriendBaseInfo = p;
		Write16(pGroupFriendBaseInfo, 0); //len

		Write32(pGroupFriendBaseInfo, Uin); //Uin
		memset(pGroupFriendBaseInfo, 0, 17);
		if (newname)
		{
			memcpy(pGroupFriendBaseInfo, newname, strlen(newname));
		}
		pGroupFriendBaseInfo += 17;
		len = pGroupFriendBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 148, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetGroupFriendBaseInfo(ClientNode* Client)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	
	
	char* NickName = NULL;
	char* newname = NULL;
	//联合查询
	sql = "SELECT F.Uin,B.NickName FROM FriendInfo F join BaseInfo b  on F.Uin=B.Uin WHERE F.FriendUin = ?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			NickName = (char*)sqlite3_column_text(stmt, 1);
			newname = myutf8trans(NickName);
			ResponseGetGroupFriendBaseInfo(Client, sqlite3_column_int(stmt, 0),newname);
			if (newname)
			{
				delete[] newname;
				newname = NULL;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
}

void NotifySpecialActivityInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ActivityID
	Write8(p, 0); //Flag
	Write32(p, 0); //OpenDate
	Write32(p, 0); //CloseDate
	Write32(p, 0); //OpenTime
	Write32(p, 0); //CloseTime
	Write8(p, 0); //SpecialActivityIDNum
	Write8(p, 1); //SpecialActivityInfoNum
	for (size_t i = 0; i < 1; i++)
	{ //SpecialActivityInfo
		BYTE* pSpecialActivityInfo = p;
		Write16(pSpecialActivityInfo, 0); //len

		Write8(pSpecialActivityInfo, 1); //ProfessionLicenseInfoNum
		for (size_t i = 0; i < 1; i++)
		{ //ProfessionLicenseInfo
			BYTE* pProfessionLicenseInfo = pSpecialActivityInfo;
			Write16(pProfessionLicenseInfo, 0); //len

			Write8(pProfessionLicenseInfo, 6); //BigLevel
			Write8(pProfessionLicenseInfo, 5); //SmallLevel

			len = pProfessionLicenseInfo - pSpecialActivityInfo;
			Set16(pSpecialActivityInfo, (WORD)len);
			pSpecialActivityInfo += len;
		}

		len = pSpecialActivityInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24767, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseShapeLegendOperate(ClientNode* Client, UCHAR OpType, int ShapeID, UCHAR ShapeLevel, int NewShowChoice)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write8(p, OpType); //OpType
	Write16(p, 0); //ShapeNum
	Write32(p, ShapeID); //ShapeID
	Write8(p, ShapeLevel); //ShapeLevel
	Write8(p, 0); //HasRefit
	Write32(p, NewShowChoice); //NewShowChoice
	Write32(p, 0); //DirectMaxLevelShapeID
	Write32(p, 0); //DirectMaxShapePreLevel

	len = p - buf;
	SendToClient(Client, 319, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyChangeItemStatus2(ClientNode* Client, UINT Uin, USHORT ItemNum, ItemStatus* ItemStatus)
{
	BYTE* buf = new BYTE[8192]; if (!buf) { return; }
	BYTE* p = buf;
	size_t len;
	UINT KartId = 0;
	Write32(p, Uin);

	Write16(p, ItemNum);
	for (size_t i = 0; i < ItemNum; i++)
	{
		BYTE* pItemStatus = p;
		Write16(pItemStatus, 0); // len
		BYTE NewStatus = ItemStatus[i].NewStatus;
		UINT ItemID = ItemStatus[i].ItemID;
		UINT ItemType = GetItemType(ItemID);
		if (NewStatus)
		{
			if (ItemType == EAIT_CAR || ItemType == EAIT_SKIN)
			{
				KartId = ItemID;
			}
		}
		/*if (ItemStatus[i].NewStatus==1) {
			Client->KartID = ItemStatus[i].ItemID;
		}*/
		Write32(pItemStatus, ItemStatus[i].ItemID);
		Write32(pItemStatus, 1);					  // ItemNum
		Write32(pItemStatus, -1);					  // AvailPeriod
		Write8(pItemStatus, ItemStatus[i].NewStatus); // Status
		Write32(pItemStatus, 1);					  // ObtainTime
		Write32(pItemStatus, 0);					  // OtherAttribute
		Write16(pItemStatus, 0);					  // ItemType

		len = pItemStatus - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); // SpecFlag

	// Write16(p, 0); //KartNum
	// KartId
	//if (KartId >= 1)
	{
		// UINT ShapeSuitID = GetKartItemShapeSuitID(KartId, Uin);
		UINT ShapeSuitID = 0;
		//UINT KartId = 0;
		UINT LegendSuitLevel = 0;
		UINT LegendSuitLevelChoice = 0;
		UINT ShapeLegendSuitID = 0;
		const char* sql = nullptr;
		sqlite3_stmt* stmt = nullptr;
		sql = "SELECT ShapeSuitID,LegendSuitLevel,LegendSuitLevelChoice,ShapeLegendSuitID,KartID FROM KartRefit WHERE Uin = ? AND (KartID=? OR ShapeSuitID =?);";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartId);
			sqlite3_bind_int(stmt, 3, KartId);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				ShapeSuitID = sqlite3_column_int(stmt, 0);
				LegendSuitLevel = sqlite3_column_int(stmt, 1);
				LegendSuitLevelChoice = sqlite3_column_int(stmt, 2);
				ShapeLegendSuitID = sqlite3_column_int(stmt, 3);
				KartId = sqlite3_column_int(stmt, 4);
			}
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;

		Write16(p, 1); // KartNum
		{			   // KartRefitInfo
			BYTE* pKartRefitInfo = p;
			Write16(pKartRefitInfo, 0);						// len
			Write32(pKartRefitInfo, Uin);					// Uin
			Write32(pKartRefitInfo, KartId);				// KartId
			Write32(pKartRefitInfo, 99);					// RefitCout
			Write16(pKartRefitInfo, 0);						// MaxFlags
			Write16(pKartRefitInfo, 0);						// WWeight
			Write16(pKartRefitInfo, 0);						// SpeedWeight
			Write16(pKartRefitInfo, 0);						// JetWeight
			Write16(pKartRefitInfo, 0);						// SJetWeight
			Write16(pKartRefitInfo, 0);						// AccuWeight
			Write32(pKartRefitInfo, 4);						// ShapeRefitCount
			Write32(pKartRefitInfo, 0);						// KartHeadRefitItemID
			Write32(pKartRefitInfo, 0);						// KartTailRefitItemID
			Write32(pKartRefitInfo, 0);						// KartFlankRefitItemID
			Write32(pKartRefitInfo, 0);						// KartTireRefitItemID
			Write32(pKartRefitInfo, 0);						// SecondRefitCount
			Write16(pKartRefitInfo, 0);						// Speed2Weight
			Write16(pKartRefitInfo, 0);						// DriftVecWeight
			Write16(pKartRefitInfo, 0);						// AdditionalZSpeedWeight
			Write16(pKartRefitInfo, 0);						// AntiCollisionWeight
			Write16(pKartRefitInfo, 0);						// LuckyValue
			Write16(pKartRefitInfo, 0);						// RefitLuckyValueMaxWeight
			Write32(pKartRefitInfo, ShapeSuitID);			// ShapeSuitID
			Write8(pKartRefitInfo, LegendSuitLevel);		// LegendSuitLevel
			Write32(pKartRefitInfo, LegendSuitLevelChoice); // LegendSuitLevelChoice
			Write32(pKartRefitInfo, ShapeLegendSuitID);		// ShapeLegendSuitID

			len = pKartRefitInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	//else
	//{
	//	Write16(p, 0); // KartNum
	//}

	Write8(p, 0); // ChangeType

#ifndef ZingSpeed
	Write8(p, 0); // EquipNiChangItemNum

#endif

	len = p - buf;
	SendToClient(Client, 527, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Notify); delete[] buf;
}
