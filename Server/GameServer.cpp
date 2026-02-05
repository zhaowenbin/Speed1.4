#include "GameServer.h" 
#include "Map.h"
#include "Ranked.h"
#include "Item.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <filesystem>
#include "yaml-cpp/yaml.h"
#include <algorithm>
//#include "ConmData.h" 
extern std::vector<DWORD> LoadedItemIDs2; // 用于存储所有加载的Item的ID
extern int xiazhu;
extern int itemidnumber;
extern std::string ccname;
 extern SUPERPROP SuperMoneyCard[3]; 
extern int borderset[5];//边境设置
BYTE jump24238[91];
BYTE jump24255[91];
extern std::recursive_mutex Mutex;
void NotifyRaceOver(ClientNode* Client, RoomNode* Room);
void NotifyRaceOverNew(ClientNode* Client, RoomNode* Room, bool First);
std::map<long, ClientNode*> Clients;
extern int PlayerDB_SeleteBaseInfoFps(UINT Uin);
extern std::string IP;
extern std::string Alltalktext;
extern std::string GetItemName(UINT ItemID); // 全e部
extern int numbertype;
extern void NotifyGenGameEndBoxAward1(ClientNode* Client, RoomNode* Room);
extern void NotifyGenGameEndBoxAward2(ClientNode* Client, RoomNode* Room);
extern void NotifyGenGameEndBoxAward3(ClientNode* Client, RoomNode* Room);
extern void ProcessBetResult(ClientNode* Client, RoomNode* Room);
extern USHORT TcpPort;
extern USHORT UdpPort;
extern std::map<long, RoomNode*> Rooms;
extern std::map<UINT, std::vector<CarTreasureInfo*>> CommonBoxAwards;
std::map<UINT, EncryptKartItem*> EncryptKartItems;//加密的赛车性能
std::vector<GradeInfo> GradeLevelInfo; //排位等级信息配置
std::map<UINT, AppellationInfo*> Appellations; // 称号配置
std::map<UINT, KartStoneNum*> KartStoneNumConfig;
//extern std::map<long, RoomNode*> Rooms;
std::set<int> YXBJ;
std::set<int> liushizhen;
BYTE taskaward[128] = { 0 };
BYTE BorderOver[187];
BYTE RankedOver[402];
//BYTE jump24238[91];
//BYTE jump24255[91];
//BYTE StartTimerChallenge[1024] = { 0 };
//BYTE StartTimerChallenge2[1024] = { 0 };
void ResponseGetSuperN2O(ClientNode* Client);
void ResponseGetSuperN2O2(ClientNode* Client);
extern std::string UITitleDispInfo_ADText;

extern UINT GameOverTime;
int Prob = 290;
std::map<int, int> MapLimitTimes;
extern void NotifyChangeReadyState(ClientNode* Client, UINT Uin, bool State);

void NotifyGenGameEndBoxAward(ClientNode* Client);
void NotifyRankedMatchSeasonInfo(ClientNode* Client, UINT SrcUin);
UINT RankGradeLevel[8] = { 0x14,0x15,0x16,0x17,0x18,0x19,0x1a,0x1b };
extern void RequestEnter3DRoom(ClientNode* Client);
extern void NotifyChangeRoomOwner(ClientNode* Client, RoomNode* Room);
extern UINT UnlockFPS;
extern PETITEM* GetPetItem(long PetID);
extern TREASUREBOX* GameEndBox;
void NotifyGameOver(ClientNode* Client, USHORT LeaveGameType, BYTE ParaNum, int* ParaList);
extern void QuickbugLeaveGame(ClientNode* Client);
extern int Rankset[2];
extern int Borderset[2];
extern SUPERPROP SuperProp[3];
extern char rankstone;
extern ADVANCEDCFG* BorderAdvancedCfg;
extern ADVANCEDCFG* RankAdvancedCfg;
extern int AllMapLimitTime;

void RequestAddToMatchQueue_MatchQueueType10ZD(ClientNode* Client, CONST USHORT MatchQueueType, RoomNode* PlayerRoom);
void NotifyAddToTeamMatchQueue(ClientNode* Client, CONST USHORT RoomID, CONST USHORT MatchQueueType, CONST UINT OwenerUin);
void NotifyMatchResultNew(ClientNode* Client, USHORT MatchQueueType, UINT MapID);
void ResponseRankedMatchDoBanMap(ClientNode* Client, CONST UCHAR Type);
void NotifyRankedRaceOver(ClientNode* Client, RoomNode* Room);
int GetRankAddScore(USHORT Rank);
int RankRaceFunc(ClientNode* Client, SHORT RankAddScore, UINT Rank);
UINT GetPromotionRecordTag(UINT PromotionRecordTag, UINT CurrentPromotionRoundNums);

int getMaxScorce(UINT level) {
	switch (level) {
	case 20:
		return 20;
	case 21:
		return 30;
	case 22:
		return 40;
	case 23:
		return 50;
	case 24:
		return 60;
	case 25:
		return 75;
	case 26:
		return 300;
	case 27:
		return 9999;
	default:
		return 0;
	}
}


//================================================================================================
//茉莉测试
struct MySkinRefitEffectsInfo {
	//UINT KartSkinID;
	UINT PID;
	UINT AffectID;
	UINT Param;
	UINT LifeTime;
	UINT RefitItem[10];
};


//赛车皮肤超级喷配置
const static std::unordered_map<UINT, MySkinRefitEffectsInfo> MySkinRefitEffectInfoMap = {
	// 初始化内容，示例：
	// {kartID, MySkinRefitEffectsInfo{kartID, PID, AffectID, Param, LifeTime, {RefitItem数组}}}
	{135165, { 777, 167, 6750, 3300, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 780 } }},//至尊影龙·青龙
	{135166, { 777, 167, 6700, 3100, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 801 } }},//至尊影龙·应龙
	{135167, { 777, 167, 6800, 3350, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 781 } }},//至尊影龙·烛龙
	{135168, { 777, 167, 6700, 3100, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 800 } }},//至尊影龙·冰夷
	{138124, { 777, 167, 6750, 3300, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 780 } }},//至尊盘龙·青龙
	{138125, { 777, 143, 6700, 3100, { 14300, 0, 0, 0, 0, 0, 0, 0, 0, 778 } }},//至尊盘龙·应龙
	{138126, { 777, 167, 6800, 3350, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 781 } }},//至尊盘龙·烛龙
	{138127, { 777, 143, 6700, 3100, { 14300, 0, 0, 0, 0, 0, 0, 0, 0, 779 } }},//至尊盘龙·冰夷 
	{144521, { 777, 143, 6700, 3100, { 14300, 0, 0, 0, 0, 0, 0, 0, 0, 779 } }},//奥丁 加
	{110710, { 777, 167, 6800, 3350, { 16700, 0, 0, 0, 0, 0, 0, 0, 0, 781 } }},//冰凤
};


struct CRankedMatcMapInfo // RankedMatcMapInfo
{
	UINT MapID;
	UINT Round;
};




//================================================================================================
std::mutex NPCMutex;
std::vector<UINT> RankedMatcMapList;
std::map<UINT, CRankedMatcMapInfo*> RankedMatcMaps;


//================================================================================================

NOINLINE void LoadRankedMatcMapCfg()
{
	const YAML::Node uRankedMatcMapCfg = YAML::LoadFile(".\\Config\\RankedMatcMapCfg.yml");
	const unsigned int RankedMatcMapNum = uRankedMatcMapCfg.size();
	if (RankedMatcMapNum) {
		RankedMatcMapList.reserve(RankedMatcMapNum);
		for (size_t i = 0; i < RankedMatcMapNum; i++) {
			CRankedMatcMapInfo* uRankedMapInfo = new CRankedMatcMapInfo;
			if (uRankedMapInfo) {
				const YAML::Node RankedMap = uRankedMatcMapCfg[i];

				uRankedMapInfo->MapID = RankedMap["MapID"].as<int>();
				uRankedMapInfo->Round = RankedMap["Round"].as<int>();

				RankedMatcMaps[uRankedMapInfo->MapID] = uRankedMapInfo;
				RankedMatcMapList.emplace_back(uRankedMapInfo->MapID);
			}
		}
	}
	printf("匹配地图加载完成[%d]!\n", RankedMatcMaps.size());
}

//返回指定称号对应的等级
UINT GetAppellationLevel(UINT ID)
{
	AppellationInfo* p = Appellations[ID];
	UINT Level = 0;
	if (p)
	{
		Level = p->Level;
	}
	return Level;
}
//加载称号配置文件
void LoadAppellationConfig()
{
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\Appellations.yml");
		for (size_t i = 0; i < Config.size(); i++)
		{
			YAML::Node item = Config[i];
			AppellationInfo* pAppellation = new AppellationInfo;
			pAppellation->Type = item["Type"].as<UINT>();
			pAppellation->Level = item["Level"].as<UINT>();
			pAppellation->Difficulty = item["Difficulty"].as<UINT>();
			pAppellation->MapId = item["MapId"].as<UINT>();
			pAppellation->Value = item["Value"].as<UINT>();
			Appellations[pAppellation->Type] = pAppellation;
		
			
		}
		printf("Load Appellations Success!\n");
	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		printf("加载称号配置文件失败！！\n");
	}
}

std::vector<int> GenerateDiffNumber(int min, int max, int num)
{
	int rnd;
	std::vector<int> diff;
	std::vector<int> tmp;//存储剩余的数
	//初始化
	for (int i = min; i < max + 1; i++)
	{
		tmp.emplace_back(i);
	}
	//srand((unsigned)time(0)); //初始化随机数种子
	srand(static_cast<unsigned int>(time(nullptr)));
	for (int i = 0; i < num; i++)
	{
		do {
			rnd = min + rand() % (max - min + 1);

		} while (tmp.at(rnd - min) == -1);
		diff.emplace_back(rnd);
		tmp.at(rnd - min) = -1;
	}
	return diff;
}


//================================================================================================
bool PlayerRankingCmp2(ClientNode* a, ClientNode* b) //函数名任意取，该函数为bool形 
{
	//return a->FinishTime > b->FinishTime;
	//return (a->FinishTime > 0 && b->FinishTime > 0) && (a->FinishTime < b->FinishTime);
	return a->FinishTime > 0 && b->FinishTime > 0;

}
void NotifyRaceOverNew_RankedMatch(RoomNode* Room)
{

	BYTE buf[18192]; BYTE* p = buf; size_t len;
	/*
		1,//QQ网吧
		2,//双倍经验
		3,//紫砖%55
		4,//亲友加成
		5,//装备加成
		6,//宠物加成
		7,//刷新记录
		8,//金牌网吧
		9,//蓝钻%20
		10,//白球
		11,//经验减半
		12,//双倍酷币
		13,//车队加成
		14,//师徒加成
		15,//挑战加成
		16,//活跃加成
		17,//舞蹈加成
		18,//网吧%5
		19,//网吧%10
		20,//网吧%15
		21,//网吧%20
		22,//会员%20
		23,//车队福利
		24,//连续登录
		25,//宠物经验
		26,//伴侣加成
		28,//管家%20
		29,//黄钻恩爱
		30,//车神加成
		31,//皇族房间
		32,//四倍经验
		33,//精灵技能
		34,//车队贵族
		35,//情侣贵族
		36,//金币加成
		37,//天天升级
		39,//勋章加成
		40,//经验3倍
		41,//经验4倍
		42,//经验6倍
		43,//经验8倍
		49,//经验10倍
		50,//经验12倍
		51,//经验15倍
	*/

	const static unsigned int SpecialAwardCfg[] =
	{
		5,	//装备加成
		16,//活跃加成
		3,	//紫砖%55
		35,	//情侣贵族
		22,	//会员%20
		9,//蓝钻%20
		//10,
	};




	//Race over get award
	UINT Experience = 100; //经验
	UINT Money = 100; //酷币
	//UINT SuperMoney = ServerConfig["RaceAward"]["SuperMoney"].as<UINT>(); //点券
	//UINT Coupons = ServerConfig["RaceAward"]["Coupons"].as<UINT>(); //消费券
	UINT LuckMoney = 100; //幸运币

	//std::cout << "=============================== NotifyRaceOver Player->Uin:  CurrentPlayerNum:" << Room->Player[0]->Uin << " --- " << Room->CurrentPlayerNum << std::endl;


	std::vector<ClientNode*> MatchPlayerList;//比赛玩家
	std::vector<ClientNode*> MatchIncompletePlayerList;//比赛未完成玩家
	MatchPlayerList.reserve(6);
	MatchIncompletePlayerList.reserve(6);

	int CurrentPlayerNum = 0;
	if (Room->CurrentPlayerNum > 1) {
		ClientNode* CurPlayer[6]{ 0 };
		//complete
		for (size_t i = 0; i < Room->CurrentPlayerNum; i++) {
			ClientNode* Player = Room->Player[i];
			if (Player) {
				CurPlayer[CurrentPlayerNum] = Player;
				CurrentPlayerNum++;
			}
		}
		std::sort(CurPlayer, CurPlayer + CurrentPlayerNum, PlayerRankingCmp2);

		for (size_t i = 0; i < CurrentPlayerNum; i++) {
			auto& Player = CurPlayer[i];
			if (Player->FinishTime > 0) {
				MatchPlayerList.emplace_back(Player);
			}
			else
			{
				MatchIncompletePlayerList.emplace_back(Player);
			}
		}

		for (size_t i = 0; i < MatchIncompletePlayerList.size(); i++) {
			auto& Player = MatchIncompletePlayerList[i];
			MatchPlayerList.emplace_back(Player);
		}
	}
	else
	{
		MatchPlayerList.emplace_back(Room->Player[0]);
		CurrentPlayerNum = 1;
	}

	//std::cout << Scoresort << std::endl;
	//std::cout << "===============================NotifyRaceOver" << std::endl;
	Write8(p, CurrentPlayerNum); //CurrentPlayerNum   当前玩家数量
	for (size_t j = 0; j < CurrentPlayerNum; j++)
	{
		auto& Player = MatchPlayerList[j];

		Player->Rank = j + 1;
		Player->Experience += Experience;
		Player->Money += Money;
		//Client->SuperMoney += SuperMoney;
		//Client->Coupons += Coupons;
		//Player->LuckMoney += LuckMoney;
		//PlayerDB_UpdateMoneyExp(Player);




		{ //RaceScore
			BYTE* pRaceScore = p;
			Write16(pRaceScore, 0); //len

			//auto& Player = MatchPlayerList[j];


			//printf("NotifyRaceOver Uin:%d FinishTime:%d\n", Player->Uin, Player->FinishTime);

			unsigned int FinishTime = Player->FinishTime;
			if (FinishTime == 0)FinishTime = -1;


			//Rank
			Write32(pRaceScore, Player->Uin); //Uin
			Write32(pRaceScore, FinishTime); //FinTime
			Write32(pRaceScore, 0); //TP
			Write32(pRaceScore, Money); //MoneyInc
			Write32(pRaceScore, Player->Money); //TotalMoney
			Write32(pRaceScore, Experience); //ExpInc
			Write32(pRaceScore, Player->Experience); //TotalExp


			if (Player->FinishTime > 1) {
				//SpecialAwardList.reserve(10);

				const unsigned char SpecialAwardCount = sizeof(SpecialAwardCfg) / sizeof(SpecialAwardCfg[0]);

				Write8(pRaceScore, SpecialAwardCount); //AwardNum 特别奖
				for (UCHAR x = 0; x < SpecialAwardCount; x++) {
					//m_iSpecialAward[]
					Write32(pRaceScore, SpecialAwardCfg[x]); //SpecialAward[]
				}
			}
			else
			{
				Write8(pRaceScore, 0); //AwardNum 特别奖
			}

			Write32(pRaceScore, 0); //TeamWorkExpInc
			Write32(pRaceScore, 0); //PropPoint
			Write32(pRaceScore, 0); //PropPointAddExp
			Write32(pRaceScore, 0); //LuckyMatchPointInc
			Write32(pRaceScore, 0); //LuckyMatchPointTotal
			Write32(pRaceScore, 0); //LuckyMatchScoreInc
			Write32(pRaceScore, 0); //LuckyMatchScoreTotal
			Write32(pRaceScore, LuckMoney); //LuckMoneyInc
			Write32(pRaceScore, 0); //LuckMoneyTotal
			Write32(pRaceScore, 0); //GuildScoreInc

			Write8(pRaceScore, 0); //CrazyPropAchieveNum
			//m_aiCrazyPropAchieve[]

			Write32(pRaceScore, 0); //IncWlMatchScore
			Write32(pRaceScore, 0); //IncWlDegree
			Write8(pRaceScore, 0); //IncItemNumByWl
			/*
	m_astRaceScore[].m_astIncItemInfoByWl[].m_shGenderItemNum
	m_astRaceScore[].m_astIncItemInfoByWl[].m_aiItemID[EGT_MAX]
	m_astRaceScore[].m_astIncItemInfoByWl[].m_shItemNum
	m_astRaceScore[].m_astIncItemInfoByWl[].m_iAvailPeriod
	m_astRaceScore[].m_astIncItemInfoByWl[].m_usBroadcastType
	m_astRaceScore[].m_astIncItemInfoByWl[].m_usBroadcastFlag
	m_astRaceScore[].m_astIncItemInfoByWl[].m_ucShowPriority
	m_astRaceScore[].m_astIncItemInfoByWl[].m_uchItemType
	m_astRaceScore[].m_astIncItemInfoByWl[].m_uchIgnoreItem
	m_astRaceScore[].m_astIncItemInfoByWl[].m_uiLimitPara
	m_astRaceScore[].m_astIncItemInfoByWl[].m_ucSpecialAwardCtrlType
	m_astRaceScore[].m_astIncItemInfoByWl[].m_ucAwardCtrlType
			*/



			Write32(pRaceScore, 0); //WlMutiplyCard
			Write32(pRaceScore, 0); //SkateCoinInc
			Write32(pRaceScore, 0); //SkateCoinTotal
			Write32(pRaceScore, 0); //SkateCoinHistoryTotal
			Write32(pRaceScore, 0); //TotalCoupons


			Write8(pRaceScore, 0); //ChallengeCheer
			/*
	m_astRaceScore[].m_stChallengeCheer[].m_ushGuildCheerValueInc
	m_astRaceScore[].m_stChallengeCheer[].m_ushCheerValueInc
	m_astRaceScore[].m_stChallengeCheer[].m_uiTotalCheerValue
	m_astRaceScore[].m_stChallengeCheer[].m_ushCouponsInc
	m_astRaceScore[].m_stChallengeCheer[].m_iGuildScoreInc
	m_astRaceScore[].m_stChallengeCheer[].m_iSuperMoneyInc
			*/

			Write32(pRaceScore, 0); //LoveValue
			Write32(pRaceScore, 0); //SkateCoinEmperorBonus
			Write32(pRaceScore, 0); //DetailRecordID

			Write8(pRaceScore, 0); //HasGangsterResult
		

			{ //EquippedActiveKartInfo
				BYTE* pEquippedActiveKartInfo = pRaceScore;
				Write16(pEquippedActiveKartInfo, 0); //len

				Write8(pEquippedActiveKartInfo, 1); //HaveActiveInfo
				Write32(pEquippedActiveKartInfo, Player->KartID); //KartID
				Write32(pEquippedActiveKartInfo, 10); //ActiveLevel 10

				len = pEquippedActiveKartInfo - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}


			Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo
			

			Write8(pRaceScore, 0); //HaveSkatePropRaceInfo
			/*
		m_astRaceScore[].m_stSkatePropRaceInfo[].m_uiScoreAdd
		m_astRaceScore[].m_stSkatePropRaceInfo[].m_uiScoreTotal
			*/

			Write8(pRaceScore, 0); //IsNewBox


			Write8(pRaceScore, 0); //HaveArrestScoreInfo
			

			Write8(pRaceScore, 1); //HasRankedMatchInfo
		

			for (size_t i = 0; i < 1; i++)
			{ //RankedMatchScore
				BYTE* pRankedMatchScore = pRaceScore;
				Write16(pRankedMatchScore, 0); //len

				{ //RankedMatchLastGradeInfo
					BYTE* pRankedMatchLastGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchLastGradeInfo, 0); //len

					Write32(pRankedMatchLastGradeInfo, RankGradeLevel[Player->GradeLevel]); //GradeLevel
					Write32(pRankedMatchLastGradeInfo, Player->ChildLevel); //ChildLevel
					Write32(pRankedMatchLastGradeInfo, Player->GradeScore); //GradeScore
					Write32(pRankedMatchLastGradeInfo, getMaxScorce(RankGradeLevel[Player->GradeLevel])); //MaxGradeScore
					Write32(pRankedMatchLastGradeInfo, 0); //TotalScore

					len = pRankedMatchLastGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}

				//处理排位增加分
				int RankAddScore = GetRankAddScore(i + 1);
				int FinishAddScore = 0;
				int GradeProtectAddScore = 0;
				int KillAllAddScore = 0;
				if (Player->FinishTime > 0) {
					//如果玩家完成比赛
					FinishAddScore = 1;
					int MyRankAdd = GetEquipedItemAdvanced(Player->Uin);
					RankAddScore += MyRankAdd;

					//printf("________排位结算装备加成分数:%d\n", MyRankAdd);

				}
				if (Player->GradeLevel == 20 || Player->GradeLevel == 21 || Player->GradeLevel == 22) {
					if (RankAddScore + FinishAddScore < 0) {
						GradeProtectAddScore -= RankAddScore + FinishAddScore;
					}
				}
				int RankType = RankRaceFunc(Player, RankAddScore + FinishAddScore + GradeProtectAddScore + KillAllAddScore, i + 1);
				{ //RankedMatchGradeInfo
					BYTE* pRankedMatchGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchGradeInfo, 0); //len

					Write32(pRankedMatchGradeInfo, RankGradeLevel[Player->GradeLevel]); //GradeLevel
					Write32(pRankedMatchGradeInfo, Player->ChildLevel); //ChildLevel
					Write32(pRankedMatchGradeInfo, Player->GradeScore); //GradeScore
					Write32(pRankedMatchGradeInfo, getMaxScorce(RankGradeLevel[Player->GradeLevel])); //MaxGradeScore
					Write32(pRankedMatchGradeInfo, 0); //TotalScore

					len = pRankedMatchGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				{ //RankedMatchPromoInfo
					BYTE* pRankedMatchPromoInfo = pRankedMatchScore;
					Write16(pRankedMatchPromoInfo, 0); //len
					if (Player->CurrentPromotionRoundNums == 0) {
						Write8(pRankedMatchPromoInfo, 0); //PromotionMatch
					}
					else {
						Write8(pRankedMatchPromoInfo, RankType); //PromotionMatch
					}

					Write32(pRankedMatchPromoInfo, 5); //PromotionRoundNums
					Write32(pRankedMatchPromoInfo, 3); //PromotionSuccessRoundNums
					if (Player->CurrentPromotionWinRoundNums == 3) {
						Write32(pRankedMatchPromoInfo, 3); //PromotionAlreadySuccessRoundNums
					}
					else {
						Write32(pRankedMatchPromoInfo, 0); //PromotionAlreadySuccessRoundNums
					}


					Write32(pRankedMatchPromoInfo, GetPromotionRecordTag(Player->PromotionRecordTag, Player->CurrentPromotionRoundNums)); //PromotionRecordTag
					Write32(pRankedMatchPromoInfo, Player->CurrentPromotionRoundNums); //CurrentPromotionRoundNums
					if (Player->CurrentPromotionWinRoundNums == 3) {
						Write32(pRankedMatchPromoInfo, 0); //PromoFailedMinusScore
						Write32(pRankedMatchPromoInfo, 12); //PromoSuccAddScore
					}
					else {
						Write32(pRankedMatchPromoInfo, -4); //PromoFailedMinusScore
						//Write32(pRankedMatchPromoInfo, 12); //PromoSuccAddScore
					}

					Write8(pRankedMatchPromoInfo, 0); //PromoDirectly
					Write8(pRankedMatchPromoInfo, 0); //GradeNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //RankedMemoryNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //PromotionExtraScore
					Write8(pRankedMatchPromoInfo, 0); //PromtRaceFailedDefendFlag

					len = pRankedMatchPromoInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				if (Player->CurrentPromotionWinRoundNums == 3) {//晋级成功


					Player->PromotionRecordTag = 2;
					Player->PromotionMatch = 0;
					Player->CurrentPromotionRoundNums = 0;
					Player->CurrentPromotionWinRoundNums = 0;
					Player->CurrentPromotionLoseRoundNums = 0;
					RankAddScore = 0;
					FinishAddScore = 0;
					KillAllAddScore = 0;
					GradeProtectAddScore = 0;
					//PlayerDB_SetRankedInfo(Player);
				}
				else if (Player->CurrentPromotionLoseRoundNums == 3) {//晋级失败

					Player->PromotionRecordTag = 2;
					Player->PromotionMatch = 0;
					Player->CurrentPromotionRoundNums = 0;
					Player->CurrentPromotionWinRoundNums = 0;
					Player->CurrentPromotionLoseRoundNums = 0;
					RankAddScore = 0;
					FinishAddScore = 0;
					KillAllAddScore = 0;
					GradeProtectAddScore = 0;
					//PlayerDB_SetRankedInfo(Player);
				}
				{ //RankedMatchComputeInfo
					BYTE* pRankedMatchComputeInfo = pRankedMatchScore;
					Write16(pRankedMatchComputeInfo, 0); //len

					Write32(pRankedMatchComputeInfo, RankAddScore); //RankAddScore
					Write32(pRankedMatchComputeInfo, FinishAddScore); //FinishAddScore
					Write32(pRankedMatchComputeInfo, KillAllAddScore); //KillAllAddScore
					Write32(pRankedMatchComputeInfo, GradeProtectAddScore); //GradeProtectAddScore
					Write32(pRankedMatchComputeInfo, RankAddScore + FinishAddScore + GradeProtectAddScore + KillAllAddScore); //GradeAddScore
					Write32(pRankedMatchComputeInfo, 0); //ProtectAddScoreGradeLimit
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinLimit
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByFinish
					Write32(pRankedMatchComputeInfo, 0); //BanMapExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //TeamRankAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTeamRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTask
					Write8(pRankedMatchComputeInfo, 0); //UseDoubleScoreItem
					Write8(pRankedMatchComputeInfo, 0); //UserNotDecreaseItem
					Write8(pRankedMatchComputeInfo, 0); //FinishSeasonChallengeTaskOrNot
					Write32(pRankedMatchComputeInfo, 0); //FinishedSeasonChallengeTaskIndex
					Write32(pRankedMatchComputeInfo, 0); //SeasonChallengeTaskProtectAddScore
					Write8(pRankedMatchComputeInfo, 0); //NotDecreaseReason
					Write8(pRankedMatchComputeInfo, 0); //HaveSpeedKingInfo
					
					Write8(pRankedMatchComputeInfo, 0); //HaveExtraComputeInfo
					
					Write32(pRankedMatchComputeInfo, 0); //SeasonNewMapAddScore
					Write8(pRankedMatchComputeInfo, 3); //SeasonChallengeBaseScore
					Write8(pRankedMatchComputeInfo, 3); //SeasonChallengeContiWinExtrScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeRegretDefeatScore
					Write8(pRankedMatchComputeInfo, 1); //SeasonChallengeRespectableOpponentScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddCoin
					Write8(pRankedMatchComputeInfo, 0); //SpeedFlashAddFactoryCoin
					Write8(pRankedMatchComputeInfo, 0); //PinnacleBattleAddScore
					Write8(pRankedMatchComputeInfo, 0); //PromotionExtraScore
					Write32(pRankedMatchComputeInfo, 0); //SavedExtraScore
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraTaskID
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeType
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveEffectID

					len = pRankedMatchComputeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				Write8(pRankedMatchScore, 0); //HavePromotionExtraScoreInfo 有晋升额外分数信息
				
				len = pRankedMatchScore - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}


			Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo
			
			Write8(pRaceScore, 0); //TeamID

			Write8(pRaceScore, 0); //HasRankedMatchArenaInfo
			

			Write32(pRaceScore, 0); //DistanceToEnd
			Write8(pRaceScore, 0); //ShortDistancWinPoint
			Write8(pRaceScore, 0); //Status


			Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo
		


			Write8(pRaceScore, 1); //ProfessionLicenseAwardNum
			
			for (size_t i = 0; i < 1; i++)
			{ //ProfessionLicenseAward
				BYTE* pProfessionLicenseAward = pRaceScore;
				Write16(pProfessionLicenseAward, 0); //len

				Write32(pProfessionLicenseAward, 0); //PointInc
				Write32(pProfessionLicenseAward, 28800); //PointLevelCur
				Write32(pProfessionLicenseAward, 14400); //PointLevelMax
				Write16(pProfessionLicenseAward, 12312); //IncResultID
				Write8(pProfessionLicenseAward, 0); //ShowQiPao
				Write32(pProfessionLicenseAward, 5250); //PointWeekTotal
				Write32(pProfessionLicenseAward, 0); //PointWeekCur
				{ //ProfessionLicenseInfo
					BYTE* pProfessionLicenseInfo = pProfessionLicenseAward;
					Write16(pProfessionLicenseInfo, 0); //len

					Write8(pProfessionLicenseInfo, 5); //BigLevel
					Write8(pProfessionLicenseInfo, 5); //SmallLevel

					len = pProfessionLicenseInfo - pProfessionLicenseAward;
					Set16(pProfessionLicenseAward, (WORD)len);
					pProfessionLicenseAward += len;
				}
				Write8(pProfessionLicenseAward, 1); //SwitchShowExtraAddPoint
				Write16(pProfessionLicenseAward, 0); //BeginOffsetSeconds

				len = pProfessionLicenseAward - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}

			{ //RaceResult
				BYTE* pRaceResult = pRaceScore;
				Write16(pRaceResult, 0); //len

				Write8(pRaceResult, 1); //PLExpPowerValid
				Write8(pRaceResult, 0); //PLHonorPowerValid
				Write8(pRaceResult, 1); //ExpMultiNum
				Write8(pRaceResult, 1); //HonorMultiNum

				len = pRaceResult - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}

			Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo
			

			Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData
			

			len = pRaceScore - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}

	
	Write8(p, 0); //WinTeamID
	Write32(p, 0); //WinType
	Write32(p, 23000); //AwardTime
	Write8(p, 0); //LuckyMatchResult
	Write8(p, 0); //LuckyMatchType

	Write8(p, 0); //PlayerNumber


	Write8(p, 0); //HasLadderMatchResult
	

	Write8(p, 0); //NeedFreshTutor
	Write8(p, 0); //hasMedalGameInfo
	


	Write8(p, 0); //KickOffPlayerNumber
	

	Write8(p, 0); //EliminatedRacerNum
	

	Write8(p, 0); //TeamNum
	

	Write8(p, 0); //NPCRacerNum
	

	Write8(p, 0); //hasGameFrameInfo
	

	Write8(p, 0); //hasDesperateEscapeTrophyInfo
	



	Write8(p, 0); //HasGameStageInfo
	

	len = p - buf;


	for (size_t j = 0; j < CurrentPlayerNum; j++) {
		auto& CurPlayer = MatchPlayerList[j];
		if (CurPlayer) {
			SendToClient(CurPlayer, 513, buf, len, CurPlayer->ServerID, FE_PLAYER, CurPlayer->ServerID, Notify);

			if (CurPlayer->FinishTime > 0) {
				NotifyGenGameEndBoxAward(CurPlayer);

			}

		}
	}
}

void NotifyPlayerFinishRaceNew(RoomNode* PlayerRoom, const int Uin, const bool NewRecord, const int FinTime)
{

	if (PlayerRoom) {
		BYTE buf[8192]; BYTE* p = buf; size_t len;

		Write32(p, Uin); //Uin
		Write8(p, NewRecord); //NewRecord
		Write32(p, FinTime); //FinTime

		len = p - buf;


		for (size_t i = 0; i < 6; i++) {
			auto& CurPlayer = PlayerRoom->Player[i];
			if (CurPlayer) {
				SendToClient(CurPlayer, 522, buf, len, CurPlayer->GameID, FE_GAMELOGIC, CurPlayer->ConnID, Notify);

			}
		}
	}


}

void NotifyCountDownNew(ClientNode* Client, UINT WinnerUin, bool WinnerNewRecord, UINT FinTime)
{
	RoomNode* PlayerRoom = (RoomNode*)Client->PlayerRoom;
	if (PlayerRoom) {
		BYTE buf[8192]; BYTE* p = buf; size_t len;

		Write32(p, 3000); //CountDownTime
		Write32(p, WinnerUin); //WinnerUin
		Write8(p, WinnerNewRecord); //WinnerNewRecord
		Write32(p, FinTime); //FinTime

		len = p - buf;

		for (size_t i = 0; i < 6; i++) {
			auto& CurPlayer = PlayerRoom->Player[i];
			if (CurPlayer) {
				SendToClient(CurPlayer, 512, buf, len, CurPlayer->GameID, FE_GAMELOGIC, CurPlayer->ConnID, Notify);
			}
		}

	}
}

void NotifyAddToTeamMatchQueue(ClientNode* Client, CONST USHORT RoomID, CONST USHORT MatchQueueType, CONST UINT OwenerUin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, RoomID); //RoomID
	Write16(p, MatchQueueType); //MatchQueueType
	Write32(p, OwenerUin); //OwenerUin

	len = p - buf;
	SendToClient(Client, 20213, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Notify);
}

void NotifyMatchResultNew(ClientNode* Client, USHORT MatchQueueType, UINT MapID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	bool HasEnterInfo = false;

	Write16(p, 0); //ResultId
	Write8(p, 0); //ReasonLen

	Write16(p, MatchQueueType); //MatchQueueType
	Write8(p, HasEnterInfo); //HasEnterInfo

	/*
	if (HasEnterInfo)
	{
		//EnterInfo
		BYTE* penterInfo = p;
		Write16(penterInfo, 0); //len

		{ //AddrInfo
			BYTE* paddrInfo = penterInfo;
			Write16(paddrInfo, 0); //len

			Write16(paddrInfo, g_MatchServerInfo.ServerInfo.ServerID); //SvrId
			Write32(paddrInfo, g_MatchServerInfo.ServerInfo.ServerIP); //SvrIP
			Write8(paddrInfo, 1); //TcpPortNum
			Write16(paddrInfo, g_MatchServerInfo.ServerInfo.TcpPort); //TcpPort[]
			Write8(paddrInfo, 1); //UdpPortNum
			Write16(paddrInfo, g_MatchServerInfo.ServerInfo.UdpPort); //UdpPort[]

			Write8(paddrInfo, 0); //HasMultiIPInfo
			
			for (size_t i = 0; i < 0; i++)
			{ //MultiIPInfo
				BYTE* pMultiIPInfo = paddrInfo;
				Write16(pMultiIPInfo, 0); //len

				Write8(pMultiIPInfo, 0); //IPCount
				Write32(pMultiIPInfo, 0); //ServerIP[]
				Write8(pMultiIPInfo, 0); //DomainLen

				len = pMultiIPInfo - paddrInfo;
				Set16(paddrInfo, (WORD)len);
				paddrInfo += len;
			}
			
			len = paddrInfo - penterInfo;
			Set16(penterInfo, (WORD)len);
			penterInfo += len;
		}
		Write32(penterInfo, Client->RoomID); //RoomId
		Write16(penterInfo, 0); //SceneID

		len = penterInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	Write32(p, MapID); //MapID
	Write16(p, 1); //MatchedRoomType
	Write16(p, 0); //TeamMatchType	10
	Write8(p, 0); //PVPType	0x7E976E95		1 0
	Write32(p, 0); //PVPKey 682946581		5DFE342B
	Write32(p, 0x01F7D69F); //GameSeqIDHigh  12345678	0x010E5F9E	011AAB06
	Write32(p, 0x019F5A66); //GameSeqIDLow   87654321	0x55D9A370	4A4C9914
	Write16(p, 0); //ForceTransCount
	//Write32(p, 0); //ForceTransMsgID[]
	Write16(p, 0); //PlayerMatchingType	10
	Write8(p, 4); //ParaNum
	Write32(p, 0); //ParaList[]
	Write32(p, 0); //ParaList[]
	Write32(p, 0); //ParaList[]
	Write32(p, 0); //ParaList[]

	len = p - buf;
	SendToClient(Client, 20081, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

NOINLINE void NotifyRankedMatchBanMapInfoNew(ClientNode* Client, CMatchBanMapInfo* MatchBanMapInfo, UINT ChooseTime)
{
	//通知排名匹配禁止地图信息
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{ //BanMapCfg
		BYTE* pBanMapCfg = p;
		Write16(pBanMapCfg, 0); //len

		Write32(pBanMapCfg, 0); //GradeLevelLimit	等级限制
		Write32(pBanMapCfg, ChooseTime); //ChooseTime 剩余秒 10
		Write32(pBanMapCfg, 3); //ShowTime
		Write32(pBanMapCfg, 8); //TotalMapNum
		Write32(pBanMapCfg, 7); //ChooseMapNum
		Write32(pBanMapCfg, 1); //BonusScore
		Write32(pBanMapCfg, 6); //PinnacleBattleTotalMapNum
		Write32(pBanMapCfg, 5); //PinnacleBattleChooseMapNum

		len = pBanMapCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 8); //MapNum
	for (size_t j = 0; j < 8; j++)
	{ //MapInfo
		BYTE* pMapInfo = p;
		Write16(pMapInfo, 0); //len

		Write32(pMapInfo, MatchBanMapInfo[j].MapID); //MapID
		Write32(pMapInfo, MatchBanMapInfo[j].Status); //Status
		Write8(pMapInfo, MatchBanMapInfo[j].ThemeMapOrNot); //ThemeMapOrNot
		Write8(pMapInfo, MatchBanMapInfo[j].SeasonNewMapOrNot); //SeasonNewMapOrNot
		Write8(pMapInfo, MatchBanMapInfo[j].PinnacleBattleMapOrNot); //PinnacleBattleMapOrNot
		Write16(pMapInfo, MatchBanMapInfo[j].TotalBeBannedNums); //TotalBeBannedNums
		Write16(pMapInfo, MatchBanMapInfo[j].FinalRandBanMapType); //FinalRandBanMapType

		len = pMapInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //Type

	len = p - buf;
	SendToClient(Client, 25009, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

NOINLINE void NotifyRankedMatchBanMapResult888(ClientNode* Client, CMatchBanMapInfo* MatchBanMapInfo)
{
	//通知排名赛禁地图结果
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 8); //MapNum
	for (size_t j = 0; j < 8; j++)
	{ //MapInfo
		BYTE* pMapInfo = p;
		Write16(pMapInfo, 0); //len

		Write32(pMapInfo, MatchBanMapInfo[j].MapID); //MapID
		Write32(pMapInfo, MatchBanMapInfo[j].Status); //Status
		Write8(pMapInfo, MatchBanMapInfo[j].ThemeMapOrNot); //ThemeMapOrNot
		Write8(pMapInfo, MatchBanMapInfo[j].SeasonNewMapOrNot); //SeasonNewMapOrNot
		Write8(pMapInfo, MatchBanMapInfo[j].PinnacleBattleMapOrNot); //PinnacleBattleMapOrNot
		Write16(pMapInfo, MatchBanMapInfo[j].TotalBeBannedNums); //TotalBeBannedNums
		Write16(pMapInfo, MatchBanMapInfo[j].FinalRandBanMapType); //FinalRandBanMapType

		len = pMapInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	//Write8(p, 0); //Type

	len = p - buf;
	SendToClient(Client, 25011, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

NOINLINE void NotifyBorderPlayerInfoNew(ClientNode* Client, RoomNode* Room)
{
	BYTE buf[18192]; BYTE* p = buf; size_t len;
	USHORT KartCount = 0;
	int PlayerCount = 0;
	int BaseGameMode = 0;
	int SubGameMode = 0;



	//Room->GameType = 113;//创建房间选择排位模式开始

	BaseGameMode = 40;
	SubGameMode = 1;

	Write32(p, BaseGameMode); //BaseMode
	Write32(p, SubGameMode); //SubMode

	BYTE* pPlayerCount = p;
	Write8(p, 0); //PlayerCount

	for (size_t i = 0; i < 6; i++) {
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient) {

			WriteVisbleInfo(RoomClient, p, RoomClient->Uin, 0, 0); //PlayerRoomVisibleInfo
			PlayerCount++;
		}
	}
	Set8(pPlayerCount, PlayerCount);

	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;

	sql = "select * from KartRefit where Uin=? and KartID=? limit 0,1;";

	BYTE* pKartNum = p;
	Write16(p, 0); //KartNum
	for (size_t i = 0; i < 6; i++)
	{ //KartRefitInfo

		ClientNode* CurPlayer = Room->Player[i];
		if (!CurPlayer) {
			continue;
		}

		UINT Uin = CurPlayer->Uin;
		UINT uKartID = CurPlayer->KartID;


		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, uKartID);
			if (sqlite3_step(stmt) == SQLITE_ROW) {

				UINT uShapeSuitID = sqlite3_column_int(stmt, 14);
				UINT uSkinSuitID = sqlite3_column_int(stmt, 23);
				if (uSkinSuitID > 1)
					uShapeSuitID = uSkinSuitID;

				{
					BYTE* pKartRefitInfo = p;
					Write16(pKartRefitInfo, 0); //len

					Write32(pKartRefitInfo, Uin); //Uin
					Write32(pKartRefitInfo, uKartID); //KartId
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 2)); //RefitCout
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 3)); //MaxFlags
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 4)); //WWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 5)); //SpeedWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 6)); //JetWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 7)); //SJetWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 8)); //AccuWeight
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 9)); //ShapeRefitCount
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 10)); //KartHeadRefitItemID
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 11)); //KartTailRefitItemID
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 12)); //KartFlankRefitItemID
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 13)); //KartTireRefitItemID
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 15)); //SecondRefitCount
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 17)); //Speed2Weight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 18)); //DriftVecWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 19)); //AdditionalZSpeedWeight
					Write16(pKartRefitInfo, sqlite3_column_int(stmt, 16)); //AntiCollisionWeight
					Write16(pKartRefitInfo, 0); //LuckyValue
					Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
					Write32(pKartRefitInfo, uShapeSuitID); //ShapeSuitID
					Write8(pKartRefitInfo, sqlite3_column_int(stmt, 20)); //LegendSuitLevel
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 21)); //LegendSuitLevelChoice
					Write32(pKartRefitInfo, sqlite3_column_int(stmt, 22)); //ShapeLegendSuitID

					len = pKartRefitInfo - p;
					Set16(p, (WORD)len);
					p += len;

				}

				KartCount++;
			}
			sqlite3_reset(stmt);
		}
	}

	sqlite3_finalize(stmt);
	stmt = nullptr;

	Set16(pKartNum, KartCount);

	Write8(p, 0); //HasMoreInfo
	Write8(p, 0); //HasGMMInfo
	/*
	for (size_t i = 0; i < 0; i++)
	{ //GMMSuit
		BYTE* pGMMSuit = p;
		Write16(pGMMSuit, 0); //len

		Write32(pGMMSuit, 0); //SuitMale1
		Write32(pGMMSuit, 0); //SuitFemale1
		Write32(pGMMSuit, 0); //SuitMale2
		Write32(pGMMSuit, 0); //SuitFemale2
		Write32(pGMMSuit, 0); //Head

		len = pGMMSuit - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 1); //HasRankedMatchSuitInfo
	for (size_t i = 0; i < 1; i++)
	{ //RankedMatchSuitInfo
		BYTE* pRankedMatchSuitInfo = p;
		Write16(pRankedMatchSuitInfo, 0); //len

		Write32(pRankedMatchSuitInfo, 104601); //SuitItemForMale1
		Write32(pRankedMatchSuitInfo, 104611); //SuitItemForFemale1
		Write32(pRankedMatchSuitInfo, 104601); //SuitItemForMale2
		Write32(pRankedMatchSuitInfo, 104611); //SuitItemForFemale2
		Write32(pRankedMatchSuitInfo, 0); //HeadItem
		Write32(pRankedMatchSuitInfo, 10045); //GloveItemMale
		Write32(pRankedMatchSuitInfo, 10032); //GloveItemFemale

		len = pRankedMatchSuitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 548, buf, len, Client->ConnID, FE_GAMESVRD, Client->ServerID, Notify);
}

NOINLINE void NotifyGameBegin_RankedMatch(ClientNode* Client, ClientNode* Player[])
{
	ClientNode* Players[6];
	UCHAR CurrentPlayers = 0;
	if (Player) {
		for (UCHAR i = 0; i < 6; i++) {
			if (Player[i]) {
				Players[CurrentPlayers] = Player[i];
				CurrentPlayers++;
			}
		}
	}
	else
	{
		Players[0] = Client;
		CurrentPlayers = 1;
	}

	BYTE buf[18192]; BYTE* p = buf; size_t len;

	Write32(p, 8000); //NormalLoadTime
	Write32(p, Client->MapID); //MapID
	//MapHash[]
	memset(p, 0, 32);
	p += 32;

	Write32(p, Client->GameID); //GameID
	Write32(p, (DWORD)time(nullptr)); //Seed

	Write8(p, CurrentPlayers);
	//m_aunRaceTrackOrders[MAX_MUCH_SEATNUMINROOM]
	int* aRaceTrackOrders = (int*)p;
	for (char i = 0; i < MAX_MUCH_SEATNUMINROOM; i++)
	{
		Write32(p, 0);
	}
	//起跑线并排的玩家
	int index[] = { 2,3,1,4,0,5 };
	for (char i = 0; i < CurrentPlayers; i++)
	{
		Set32((BYTE*)&aRaceTrackOrders[index[i]], Players[i]->Uin);
	}

	Write16(p, Client->TotalRound); //TotalMapRound 地图总圈数
	Write32(p, 0); //PropUpdateInterval
	Write32(p, PlayerDB_GetMapRecord(Client->Uin, Client->MapID, Client)); //Record


	Write8(p, 0); //NianShouTypeNum


	Write8(p, CurrentPlayers); //SyncCarNum
	for (UCHAR i = 0; i < CurrentPlayers; i++) {
		//SyncCar
		//CurUin
		UINT CurUin = Players[i]->Uin;
		UINT CurKartID = Players[i]->KartID;

		BYTE* pSyncCar = p;
		Write16(pSyncCar, 0); //len

		Write32(pSyncCar, CurUin); //PlayerUin
		Write32(pSyncCar, CurKartID); //CurCarID
		Write8(pSyncCar, 0); //HasStoneInfo 有宝石信息

		len = pSyncCar - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //ReportDataFlag	报表数据标志

	Write8(p, 0); //CheckDataNum
	/*
m_astMapCheckDiv[].m_shBeginIdx
m_astMapCheckDiv[].m_shEndIdx
	*/


	Write8(p, 0); //P2PMode
	Write8(p, 0); //TcpFrequence


	const static unsigned char acMultiInfo[] = {
	  0x00, 0x00, 0x00, 0x00, 0x64, 0x8F, 0x02, 0x49, 0x65, 0x02,
	  0x2C, 0x02, 0x28, 0x01, 0x01, 0x64, 0x8F, 0x02, 0x49, 0x12,
	  0x8B, 0x14, 0x29, 0x06, 0x07, 0xC0, 0xC4, 0x3B, 0xBE, 0xC0,
	  0xB4, 0x11, 0x83, 0xD2, 0xB6, 0x75, 0xB1, 0x1B, 0xE1, 0x9F,
	  0x54, 0xD1, 0xBC, 0xD1, 0xB0, 0xC8, 0x59, 0x04, 0x7A, 0xF1,
	};


	Write8(p, 50); //MultiInfoLen
	memset(p, 0, 50);
	memcpy(p, acMultiInfo, 50);
	p += 50;

	Write8(p, 1); //FeedBackEnabled 启用反馈

	Write8(p, 0); //SpeedSectionNum


	Write8(p, 0); //NormalSpeedSectionNum



	Write8(p, 0); //MemCheckInfoNum

	Write8(p, 4); //ExtraInfoInterval
	Write16(p, -1); //OffsetThreshold 65535
	Write32(p, 200); //SpeedRatioThreshold1
	Write32(p, 200); //SpeedRatioThreshold2
	Write32(p, 0); //HideTaskId
	Write8(p, 0); //HideTaskType
	Write32(p, 0); //HideTaskParam1
	Write8(p, 0); //ForceReportCPNum
	//m_au16ForceReportCP[]

	Write8(p, 0); //CliReserveFlag

	Write8(p, 0); //EnableAntiDriftCheat	反卡漂


	Write8(p, 0); //HasCrashModePara

	Write32(p, 0); //FizzStarTaskId
	Write8(p, 0); //FizzStarTaskType
	Write32(p, 0); //FizzStarTaskParam1
	Write32(p, 0); //LDMRecordID
	Write32(p, 0x005257C8); //GameSeq


	Write8(p, CurrentPlayers); //PlayerNums 玩家数量
	for (UCHAR i = 0; i < CurrentPlayers; i++) {
		//GameBeginPlayerInfo
		BYTE* pGameBeginPlayerInfo = p;
		Write16(pGameBeginPlayerInfo, 0); //len

		Write32(pGameBeginPlayerInfo, Players[i]->Uin); //Uin
		Write32(pGameBeginPlayerInfo, 0); //ChumCircleID

		Write8(pGameBeginPlayerInfo, 0); //SkillNums


		Write32(pGameBeginPlayerInfo, 0); //WorldEscapeTaskID

		{ //ProfessionLicenseInfo
			BYTE* pProfessionLicenseInfo = pGameBeginPlayerInfo;
			Write16(pProfessionLicenseInfo, 0); //len


			Write8(pProfessionLicenseInfo, 5); //BigLevel
			Write8(pProfessionLicenseInfo, 5); //SmallLevel


			len = pProfessionLicenseInfo - pGameBeginPlayerInfo;
			Set16(pGameBeginPlayerInfo, (WORD)len);
			pGameBeginPlayerInfo += len;
		}

		Write8(pGameBeginPlayerInfo, 0); //ParaNum


		Write32(pGameBeginPlayerInfo, 0); //StarsFightingStar
		Write8(pGameBeginPlayerInfo, 0); //ParaNum
		/*
m_astGameBeginPlayerInfo[].m_iParaList[]
		*/

		len = pGameBeginPlayerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}




	Write8(p, 0); //PlayeCheerNums
	/*
m_astCheers[]
	*/

	Write8(p, 0); //MapNum


	Write32(p, 0); //SpecialMapId
	Write8(p, 0); //NPCNum


	Write8(p, 0); //MapNum


	for (size_t i = 0; i < MAXNPCNUMINROOM; i++)
	{
		//m_aunNPCTrackOrders[]
		Write32(p, 0);
	}

	Write8(p, 0); //PlayerNum
	/*
m_astAvatarChangeInfo[].m_dwPlayerUin
m_astAvatarChangeInfo[].m_iHairID
m_astAvatarChangeInfo[].m_iCoatID
m_astAvatarChangeInfo[].m_iTrousersID
m_astAvatarChangeInfo[].m_iSuitID
m_astAvatarChangeInfo[].m_iKartID
m_astAvatarChangeInfo[].m_uchHasItemInfo
m_astAvatarChangeInfo[].m_stItemInfo[].m_iRoleID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iHairID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iFaceID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iGlassID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iCoatID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iGloveID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iTrousersID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iPersonarID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iTattooID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iWingID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iDecoratorID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iKartID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iColorID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iTrackID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iEffectID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iBrandID
m_astAvatarChangeInfo[].m_stItemInfo[].m_iTailID
	*/


	Write8(p, 0); //HasTowerInfo
	/*
m_stTowerLevelTask[].m_uiTaskID
m_stTowerLevelTask[].m_cLevelDifficulty
m_stTowerLevelTask[].m_uiSpecialFlag
MAX_TOWER_JUDGE_STAR_CONDITION_NUM_PERMAP
m_stTowerLevelTask[].m_astJudgeStarCondition[].m_uiType
m_stTowerLevelTask[].m_astJudgeStarCondition[].m_uiConditionNum
m_stTowerLevelTask[].m_uiTrackElementNum
m_stTowerLevelTask[].m_astTrackElement[].m_cType
m_stTowerLevelTask[].m_astTrackElement[].m_cCheckpointNum
m_stTowerLevelTask[].m_astTrackElement[].m_acCheckpoint[]
m_stTowerLevelTask[].m_astTrackElement[].m_uiCarID
m_stTowerLevelTask[].m_astTrackElement[].m_usReverseTimeLimit
m_stTowerLevelTask[].m_astTrackElement[].m_cCoinFrequence
m_stTowerLevelTask[].m_astTrackElement[].m_cCoinNumLimit
m_stTowerLevelTask[].m_astTrackElement[].m_cShadowID
	*/

	Write8(p, 0); //HasWeRelayGameBeginInfo
	/*
m_stWeRelayGameBeginInfo[].m_uiPlayerNum
m_stWeRelayGameBeginInfo[].m_astWeRelayGameBeginPlayerInfo[].m_uiUin
m_stWeRelayGameBeginInfo[].m_astWeRelayGameBeginPlayerInfo[].m_uiCarID
m_stWeRelayGameBeginInfo[].m_astWeRelayGameBeginPlayerInfo[].m_uiSuperN2O
m_stWeRelayGameBeginInfo[].m_astWeRelayGameBeginPlayerInfo[].m_uiScore
m_stWeRelayGameBeginInfo[].m_uiMapID
m_stWeRelayGameBeginInfo[].m_sTotalMapRound
m_stWeRelayGameBeginInfo[].m_bReportDataFlag
m_stWeRelayGameBeginInfo[].m_byCheckDataNum
m_stWeRelayGameBeginInfo[].m_astMapCheckDiv[].m_shBeginIdx
m_stWeRelayGameBeginInfo[].m_astMapCheckDiv[].m_shEndIdx
m_stWeRelayGameBeginInfo[].m_uiSuperN2OCoolDownTime
m_stWeRelayGameBeginInfo[].m_uiDis2No1ToFinishRace
	*/

	Write8(p, 1); //ChangeCar
	Write32(p, 0x01F7D69F); //GameSeqIDHigh	12345678
	Write32(p, 0x019F5A66); //GameSeqIDLow	87654321
	Write32(p, 0); //KubiBigCoinReplaceItem
	Write32(p, 0); //TimerChallengeJumpLevel
	Write8(p, 0); //ShadowRunDelay
	Write16(p, 0); //ShadowCatchUpContinuesTime

	Write8(p, 0); //ArrestPlayerNums
	/*
m_astArrestRoleInfo[].m_uiUin
m_astArrestRoleInfo[].m_bTeamID
	*/

	Write16(p, 0); //MonitorCheckPointBegin
	Write16(p, 0); //MonitorCheckPointEnd

	Write8(p, 0); //MonitorLapCnt
	Write8(p, 0); //GameType
	Write16(p, 0); //PointID
	Write16(p, 40); //BaseMode
	Write16(p, 1); //SubMode
	Write8(p, 0); //GameType
	Write16(p, 0); //ReportPosSpan

	Write16(p, 0); //PropID
	Write32(p, 0); //PropIndex
	Write16(p, 0); //PropNum


	Write8(p, 0); //BaseGameModeEx
	Write8(p, 0); //ParaNum
	//m_iParaList[]
	Write8(p, 0); //MapCheckpointFileIndex

	Write8(p, 0); //HasTimerChallenge2ndGameBeginInfo


	Write8(p, 0); //HasGameStageInfo
	

	Write8(p, 0); //CarCollectInfoNum
	


	Write16(p, 10); //ReportAntiCollisionDataTime 报告防冲突数据时间
	Write32(p, 0); //Duration
	Write32(p, 0); //BeginCDTime
	Write32(p, 0); //PropInteval
	Write32(p, 15); //MoveFreq


	Write8(p, 0); //HaveGameLogicTask


	Write16(p, 0); //RankedMatchBegainTipInfoType

	Write16(p, 0); //BegainTipLen


	Write8(p, 0); //BuffBum
	

	Write8(p, 0); //MapChallengeInfoNum


	Write8(p, 0); //IsChangeCar

	Write8(p, 0); //AnonymousMode
	
	Write8(p, 0); //IsTimeShuttleGen

	Write8(p, 0); //HalloweenDdventureInfoNum
	/*
m_stHalloweenDdventureInfo[].m_ushPlayerNum
m_stHalloweenDdventureInfo[].m_stCarCollectInfo[].m_uiUin
m_stHalloweenDdventureInfo[].m_stCarCollectInfo[].m_iCarCollectCarID
m_stHalloweenDdventureInfo[].m_stCarCollectInfo[].m_iCarCollectTaskID
	*/

	Write8(p, 7); //MaxPropEffectNum	最大道具效果数
	Write8(p, 1); //IsCrossNoCollision 是否 交叉无碰撞



	typedef struct CheckConditionInfo // CheckConditionInfo
	{
		USHORT CheckType;
		UCHAR CheckParaNum;
		UINT IntParas[11];
	}*LPCheckConditionInfo;
	typedef struct RecordCheckCondInfo // RecordCheckCondInfo
	{
		USHORT CheckRelation;
		UCHAR ConditionNum;
		CheckConditionInfo CheckCondition[11];
	}*LPRecordCheckCondInfo;
	const static RecordCheckCondInfo RecordCheckCondCfg[] =
	{
		//RecordCheckCondInfo
		{0,2,{{0,5,{600,-1,-1,-1,3000}},{0,5,{300,-1,0,1000,1000}}}},
		{1,2,{{0,5,{0,50,-1,-1,0}},{1,6,{0,40000,-1,-1,10000,0}}}},
		{0,1,{{2,0}}},
	};
	constexpr unsigned char RecordCheckCondNum = sizeof(RecordCheckCondCfg) / sizeof(RecordCheckCondCfg[0]); //

	Write8(p, RecordCheckCondNum); //RecordCheckCondNum
	/*
m_astRecordCheckConds[].m_usCheckRelation
m_astRecordCheckConds[].m_ucConditionNum
m_astRecordCheckConds[].m_astCheckConditions[].m_usCheckType
m_astRecordCheckConds[].m_astCheckConditions[].m_ucCheckParaNum
m_astRecordCheckConds[].m_astCheckConditions[].m_aIntParas[]
	*/
	for (const auto& RecordCheckConds : RecordCheckCondCfg)
	{ //RecordCheckConds
		BYTE* pRecordCheckConds = p;
		Write16(pRecordCheckConds, 0); //len

		Write16(pRecordCheckConds, RecordCheckConds.CheckRelation); //CheckRelation
		Write8(pRecordCheckConds, RecordCheckConds.ConditionNum); //ConditionNum
		for (UCHAR i = 0; i < RecordCheckConds.ConditionNum; i++)
		{ //CheckConditions
			BYTE* pCheckConditions = pRecordCheckConds;
			Write16(pCheckConditions, 0); //len

			Write16(pCheckConditions, RecordCheckConds.CheckCondition[i].CheckType); //CheckType
			Write8(pCheckConditions, RecordCheckConds.CheckCondition[i].CheckParaNum); //CheckParaNum
			for (size_t x = 0; x < RecordCheckConds.CheckCondition[i].CheckParaNum; x++) {
				Write32(pCheckConditions, RecordCheckConds.CheckCondition[i].IntParas[x]); //IntParas[]
			}

			len = pCheckConditions - pRecordCheckConds;
			Set16(pRecordCheckConds, (WORD)len);
			pRecordCheckConds += len;
		}

		len = pRecordCheckConds - p;
		Set16(p, (WORD)len);
		p += len;
	}



	Write32(p, 0); //GameBeginSwitchFlag	1971
	Write8(p, 0); //TriggerVeggieDogTask

	Write8(p, 0); //HasQSpeedCrystalInfo


	Write16(p, 3);//BorderRaceType

	constexpr static unsigned int RaceSyncParaList[] = { 200 ,1000 ,3000 ,200 };
	constexpr unsigned char RaceSyncParaNum = sizeof(RaceSyncParaList) / sizeof(RaceSyncParaList[0]); //

	Write8(p, RaceSyncParaNum);//RaceSyncParaNum
	for (const auto& RaceSyncPara : RaceSyncParaList) {
		Write32(p, RaceSyncPara);//RaceSyncParaList[]
	}

	Write8(p, 0);//QingHuaMysteryGroundDataNum
	Write32(p, 14);//SpeclEffectSwitchFlag  特效开启标志
	Write32(p, 15);//SpeclEffectSwitchFlag

	//修复复位无敌2秒+机甲等动作
	const char* buf1 = "\x00\x00\x00\x00\x01\x24\xb1\x7e\xaf\x2a\x78\xa6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x0b\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x37\x00\x00\x02\x00\x19\x00\x00\x05\x00\x00\x02\x58\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x0b\xb8\x00\x19\x00\x00\x05\x00\x00\x01\x2c\xff\xff\xff\xff\x00\x00\x00\x00\x00\x00\x03\xe8\x00\x00\x03\xe8\x00\x3b\x00\x01\x02\x00\x19\x00\x01\x05\x00\x00\x00\x00\x00\x00\x00\x32\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x00\x00\x00\x1d\x00\x01\x06\x00\x00\x00\x00\x00\x00\x9c\x40\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x27\x10\x00\x00\x00\x00\x00\x0a\x00\x00\x01\x00\x05\x00\x02\x00\x00\x00\x07\xb3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";
	//const char* buf1 = "\x00\x00\x00\x00\x01\x24\xb1\x7e\xaf\x2a\x78\xa6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x0b\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x37\x00\x00\x02\x00\x19\x00\x00\x05\x00\x00\x02\x58\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x0b\xb8\x00\x19\x00\x00\x05\x00\x00\x01\x2c\xff\xff\xff\xff\x00\x00\x00\x00\x00\x00\x03\xe8\x00\x00\x03\xe8\x00\x3b\x00\x01\x02\x00\x19\x00\x01\x05\x00\x00\x00\x00\x00\x00\x00\x32\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x00\x00\x00\x1d\x00\x01\x06\x00\x00\x00\x00\x00\x00\x9c\x40\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x27\x10\x00\x00\x00\x00\x00\x0a\x00\x00\x01\x00\x05\x00\x02\x00\x00\x00\x07\xb3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";
	memcpy(p, buf1, 236);
	p += 236;

	len = p - buf;

	/*char* pMsg3 = EByteToHexUA2((const unsigned char*)buf, len);
	printf("NotifyGameBegin_RankedMatch	Hex:%s\n", pMsg3);*/
	SendToClient(Client, 509, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}


//================================================================================================
//获取8龙皮肤ID
const static bool GetLongSkinId(CONST UINT KartSkinID)
{
	switch (KartSkinID)
	{
	case 110710:
		return true;
	case 135165:
		return true;
	case 135166:
		return true;
	case 135167:
		return true;
	case 135168:
		return true;
	case 138124:
		return true;
	case 138125:
		return true;
	case 138126:
		return true;
	case 138127:
		return true;
	default:
		break;
	}

	return false;

}


void WriteKartPhysParam(BYTE*& p, UINT Uin, UINT KartID, ClientNode* Client)
{
	//写赛车物理性能 客户端根据这个决定赛车的性能
	WORD len;
	BYTE* pKartPhysParam = p;
	Write16(pKartPhysParam, 0); //len

	INT curskill1, curskill2, curskill3;
	INT curskillv1 = 0;
	INT	curskillv2 = 0;
	INT	curskillv3 = 0;
	INT strengv1 = 0;
	INT strengv2 = 0;
	INT strengv3 = 0;
	INT skilln2o, skillhide, skillview, convertspeed;
	INT PetID = 0;
	INT status = 0;
	INT level = 0;
	INT strenglevel = 0;
	skilln2o = skillhide = skillview = convertspeed = 0;
	INT SuperN2ORate = 0, SuperN2OTime = 0;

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
	char peton = 0;
	float CompensateParamPet = 1.0;
	int CrashCompensatePowerPet = 0;
	int JetWeightPet = 0;
	int SJetWeightPet = 0;
	int AccuWeightPet = 0;
	int SpeedWeightPet = 0;
	if (Uin > 10000) //Not NPC
	{
		Client->SuperN2O = 0;
		Client->SuperJet = 0;
		Client->SuperJetKartFuelInc = 0;
		Client->CurrentAccelerateFuel = 0;
		Client->PropID = 0;
		RefitCout= Client->ClientKartRefitItemInfo.RefitCout;
		WWeight = Client->ClientKartRefitItemInfo.WWeight;
		SpeedWeight = Client->ClientKartRefitItemInfo.SpeedWeight;
		JetWeight = Client->ClientKartRefitItemInfo.JetWeight;
		SJetWeight = Client->ClientKartRefitItemInfo.SJetWeight;
		AccuWeight = Client->ClientKartRefitItemInfo.AccuWeight;
		AntiCollisionWeight = Client->ClientKartRefitItemInfo.AntiCollisionWeight;
		Speed2Weight = Client->ClientKartRefitItemInfo.Speed2Weight;
		DriftVecWeight = Client->ClientKartRefitItemInfo.DriftVecWeight;
		AdditionalZSpeedWeight = Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight;

		//查询是否装备有改装加成卡120258
		if (Client->GlobalAddcard == 1)
		{
			//如果有改装加成卡 全车29
			//进阶全40
			AntiCollisionWeight = SpeedWeight = JetWeight = SJetWeight = AccuWeight = 29;//29 
		}


		//查询PetItem所有宠物id 并查看Item是否有装备的宠物
		PETITEM* PetItem = NULL;
		if (Client->PetID != 0)
		{
			peton = 1;
			PetItem = GetPetItem(Client->PetID);
			if (PetItem)
			{
				curskill1 = PetItem->SkillID1;
				curskillv1 = PetItem->SkillValue1;
				curskill2 = PetItem->SkillID2;
				curskillv2 = PetItem->SkillValue2;
				curskill3 = PetItem->SkillID3;
				curskillv3 = PetItem->SkillValue3;
			}
		}

		if (peton == 1)
		{
			switch (curskill1)
			{
			case 1:
				CompensateParamPet = (float)curskillv1 / 100 + (float)strengv1 / 100; //落后补偿技能生效
				break;
			case 2://撞墙保护
				CrashCompensatePowerPet = curskillv1 + strengv1;
				break;
			case 4://引擎宝宝
				SpeedWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 6://燃料宝宝
				JetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 7://点火宝宝
				SJetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 8:///进气宝宝
				AccuWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			}
			switch (curskill2)
			{
			case 1:
				CompensateParamPet = (float)curskillv2 / 100 + (float)strengv2 / 100; //落后补偿技能生效
				break;
			case 2://撞墙保护
				CrashCompensatePowerPet = curskillv2 + strengv2;
				break;
			case 4://引擎宝宝
				SpeedWeightPet = curskillv2 / 10 + strengv2 / 10;
				break;
			case 6://燃料宝宝
				JetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 7://点火宝宝
				SJetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 8:///进气宝宝
				AccuWeightPet = curskillv2 / 10 + strengv2 / 10;
				break;
			}

			switch (curskill3)
			{
			case 1:
				CompensateParamPet = (float)curskillv3 / 100 + (float)strengv3 / 100;//落后补偿技能生效
				break;
			case 2://撞墙保护
				CrashCompensatePowerPet = curskillv3 + strengv3;
				break;
			case 4://引擎宝宝
				SpeedWeightPet = curskillv3 / 10 + strengv3 / 10;
				break;
			case 6://燃料宝宝
				JetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 7://点火宝宝
				SJetWeightPet = curskillv1 / 10 + strengv1 / 10;
				break;
			case 8:///进气宝宝
				AccuWeightPet = curskillv3 / 10 + strengv3 / 10;
				break;
			}
			if (PetItem && PetItem->StrengLevel > 0)
			{
				for (size_t i = 0; i < PetItem->NumSkills; i++)
				{
					if (PetItem->Skills[i].SkillID != 0 && PetItem->Skills[i].SkillValue != 0)
					{
						switch (PetItem->Skills[i].SkillID)
						{
						case 1:
							CompensateParamPet += PetItem->Skills[i].SkillValue;//落后补偿技能生效
							break;
						case 2://撞墙保护
							CrashCompensatePowerPet += PetItem->Skills[i].SkillValue;
							break;
						case 4://引擎宝宝
							SpeedWeightPet += PetItem->Skills[i].SkillValue;
							break;
						case 6://燃料宝宝
							JetWeightPet += PetItem->Skills[i].SkillValue;
							break;
						case 7://点火宝宝
							SJetWeightPet += PetItem->Skills[i].SkillValue;
							break;
						case 8:///进气宝宝
							AccuWeightPet += PetItem->Skills[i].SkillValue;
							break;
						}
					}
				}
			}
		}
		//查询赛车技能
		KARTSKILL* KartSkill = NULL;
		KartSkill = GetKartSkill(KartID);


		if (KartSkill)
		{
			Client->SuperN2O = KartSkill->SuperN2O1;
			skilln2o = KartSkill->SuperN2O2;
			skillhide = KartSkill->SkillHide;
			skillview = KartSkill->SkillView;
			convertspeed = KartSkill->ConvertSpeed;
			SuperN2ORate = KartSkill->SuperN2ORate;
			SuperN2OTime = KartSkill->SuperN2OTime;
		}
		if (skilln2o != 0)
			skilln2o = 1;
		if (skillhide != 0)
			skillhide = 4;
		if (skillview != 0)
			skillview = 2;
	}

	//("Uin:%u KartID:%u KartSkinID:%u\n", Uin, KartID, Client->KartSkinID);


	char FilePath[MAX_PATH];
	UINT PhysInfosize;
	if (Uin > 10000)
	{
		if (Client->KartSkinID != 0)
		{
			sprintf_s(FilePath, ".\\Kart\\%d.yml", Client->KartSkinID);
		}
		else
		{
			sprintf_s(FilePath, ".\\Kart\\%d.yml", KartID);
		}
	}
	else
	{
		sprintf_s(FilePath, ".\\Kart\\%d.yml", KartID);
	}
	//sprintf_s(FilePath, ".\\Kart\\%d.yml", KartID);
	YAML::Node config = YAML::LoadFile(FilePath);

	Write32(pKartPhysParam, KartID);

	YAML::Node PhysInfo = config["PhysInfo"];

	bool IsMySkinRefitEffect = false;
	auto it = MySkinRefitEffectInfoMap.find(Client->KartSkinID);
	if (it != MySkinRefitEffectInfoMap.end()) {
		//判断是否为特殊皮肤
		IsMySkinRefitEffect = true;
	}

	//PhysInfosize = PhysInfo.size() + 1;
	PhysInfosize = PhysInfo.size();
	if (Uin > 10000) {
		if (Client->KartSkinID == 127616 || Client->KartSkinID == 144521) {
			PhysInfosize += 1;
			Client->IsRefitItem = true;
		}	
		if (IsMySkinRefitEffect){
			++PhysInfosize;
			Client->IsRefitItem = true;
		}
	}
	Write8(pKartPhysParam, (BYTE)PhysInfosize); //PhysInfoCount
	YAML::Node PhysInfoParam;
	for (size_t i = 0; i < PhysInfo.size(); i++)
	{
		PhysInfoParam = PhysInfo[i];
		{ //PhysInfo
			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len

			int PID = PhysInfoParam["PID"].as<int>();
			int AffectID = PhysInfoParam["AffectID"].as<int>();
			int Param = PhysInfoParam["Param"].as<int>();
			int LifeTime = PhysInfoParam["LifeTime"].as<int>();


			//TODO: 应该限制最大值, 但懒得做限制, 因为不同赛车等级是不同的, 留给后人去折腾吧!
			switch (PID)//增强kart车辆部分性能
			{
			case 1: //燃料
				Param += (10 * JetWeight + JetWeightPet);
				LifeTime += (8 * JetWeight + JetWeightPet);
				break;
			case 2001: //点火
				Param += (10 * SJetWeight + SJetWeightPet);// 
				LifeTime += (4 * SJetWeight + SJetWeightPet);//点火时长
				break;
			case 99999: //进气
				Param += (300 * AccuWeight + AccuWeightPet);
				break;
			default:
				break;
			}

			Write32(pPhysInfo, PID);
			Write32(pPhysInfo, AffectID);
			Write32(pPhysInfo, Param);
			Write32(pPhysInfo, LifeTime);

			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		PhysInfoParam.reset();
	}
	PhysInfo.reset();
	if (Uin > 10000){
		if (Client->KartSkinID == 127616 )
		{ //紫色超级氮气
			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len
			Write32(pPhysInfo, 777);//玉麒麟专属超级喷 必须写入这个数据才能显示专属氮气条 
			Write32(pPhysInfo, 100);
			
			Write32(pPhysInfo, SuperN2ORate + JetWeightPet);
			Write32(pPhysInfo, SuperN2OTime + JetWeightPet);
			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		if (Client->KartSkinID == 144526 )
		{ //紫色超级氮气
			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len
			Write32(pPhysInfo, 777);//玉麒麟专属超级喷 必须写入这个数据才能显示专属氮气条 
			Write32(pPhysInfo, 100);

			Write32(pPhysInfo, SuperN2ORate + JetWeightPet);
			Write32(pPhysInfo, SuperN2OTime + JetWeightPet);
			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		if (Client->KartSkinID == 144521)//
		{ //紫色超级氮气
			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len
			Write32(pPhysInfo, 777);//玉麒麟专属超级喷 必须写入这个数据才能显示专属氮气条
			Write32(pPhysInfo, 100);
			Write32(pPhysInfo, SuperN2ORate + JetWeightPet);
			Write32(pPhysInfo, SuperN2OTime + JetWeightPet);
			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}

		if (IsMySkinRefitEffect){
			//8龙皮肤专属超级喷
			const MySkinRefitEffectsInfo& MySkinRefit = it->second;

			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len

			Write32(pPhysInfo, MySkinRefit.PID);
			Write32(pPhysInfo, MySkinRefit.AffectID);
			Write32(pPhysInfo, MySkinRefit.Param);
			Write32(pPhysInfo, MySkinRefit.LifeTime);

			Write8(pPhysInfo, 10);//RefitItemCount
			for (size_t i = 0; i < 10; i++) {
				Write32(pPhysInfo, MySkinRefit.RefitItem[i]);
			}

			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;

		}
	}
	//{ //紫色超级氮气
	//	BYTE* pPhysInfo = pKartPhysParam;
	//	Write16(pPhysInfo, 0); //len
	//	Write32(pPhysInfo, 34);
	//	Write32(pPhysInfo, 100);
	//	Write32(pPhysInfo, SuperN2ORate + JetWeightPet);
	//	Write32(pPhysInfo, SuperN2OTime + JetWeightPet);
	//	len = pPhysInfo - pKartPhysParam;
	//	Set16(pKartPhysParam, (WORD)len);
	//	pKartPhysParam += len;
	//}
	


	//printf("落后补偿:%f", CompensateParamPet);
	YAML::Node CompensateParam = config["CompensateParam"];//落后补偿 //技能id：1
	Write8(pKartPhysParam, (BYTE)CompensateParam.size()); //CompensateParamCount
	YAML::Node CompensateParamParam;
	for (size_t i = 0; i < CompensateParam.size(); i++)
	{
		CompensateParamParam = CompensateParam[i];
		{ //CompensateParam
			BYTE* pCompensateParam = pKartPhysParam;
			Write16(pCompensateParam, 0); //len

			Write32(pCompensateParam, CompensateParamParam["Percent"].as<int>());
			Write32(pCompensateParam, CompensateParamParam["Value"].as<int>() * CompensateParamPet);

			len = pCompensateParam - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		CompensateParamParam.reset();
	}
	CompensateParam.reset();
	{ //CollisionBoxParam
		YAML::Node CollisionBoxParam = config["CollisionBoxParam"];
		BYTE* pCollisionBoxParam = pKartPhysParam;
		Write16(pCollisionBoxParam, 0); //len

		Write32(pCollisionBoxParam, CollisionBoxParam["BoxLength"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["BoxWidth"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["BoxHeight"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["AdjustOffset"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["AdjustPickGap"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["AdjustRemoteOffset"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["AdjustBevelOffset"].as<int>());
		Write32(pCollisionBoxParam, CollisionBoxParam["ControllerOffset"].as<int>());

		len = pCollisionBoxParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
		CollisionBoxParam.reset();
	}

	{ //CarToCarCollisionParam
		YAML::Node CarToCarCollisionParam = config["CarToCarCollisionParam"];
		BYTE* pCarToCarCollisionParam = pKartPhysParam;
		Write16(pCarToCarCollisionParam, 0); //len

		Write32(pCarToCarCollisionParam, CarToCarCollisionParam["CollisionRadius"].as<int>());
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam["CollisionLength"].as<int>());
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam["CollisionWidth"].as<int>());
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam["CollisionHeight"].as<int>());
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam["CollisionLostCtrlTime"].as<int>());

		len = pCarToCarCollisionParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
		CarToCarCollisionParam.reset();
	}

	Write32(pKartPhysParam, config["BaseTurnRate"].as<int>());
	Write32(pKartPhysParam, config["VolatileTurnRate"].as<int>());
	Write32(pKartPhysParam, config["MaxTurnSpeed"].as<int>());
	Write32(pKartPhysParam, config["MinTurnSpeed"].as<int>());
	Write32(pKartPhysParam, config["MaxAccuTime"].as<int>());
	Write32(pKartPhysParam, config["BaseAccuRate"].as<int>());
	Write32(pKartPhysParam, config["MaxAffectSpeed"].as<int>());
	Write32(pKartPhysParam, config["Gravity"].as<int>() + (10 * WWeight)); //TODO: 悬挂; 未限制最大值!
	Write32(pKartPhysParam, config["AdditionalLocalZSpeed"].as<int>() - (10 * AdditionalZSpeedWeight));// 平衡
	Write32(pKartPhysParam, config["StartVec"].as<int>() + DriftVecWeight);//离合
	Write32(pKartPhysParam, config["EndVecFist"].as<int>() + DriftVecWeight);
	Write32(pKartPhysParam, config["EndVecSecon"].as<int>() + DriftVecWeight);
	Write32(pKartPhysParam, config["DirKeyForce"].as<int>());
	Write32(pKartPhysParam, config["DirKeyTwist"].as<int>());
	Write32(pKartPhysParam, config["BannerTwist"].as<int>());
	Write32(pKartPhysParam, config["BannerKeyTwist"].as<int>());
	Write32(pKartPhysParam, config["BannerVecForce"].as<int>());
	Write32(pKartPhysParam, config["BannerHeadForce"].as<int>());
	Write32(pKartPhysParam, config["SlidFricForce"].as<int>());
	Write32(pKartPhysParam, config["RollFricForce"].as<int>());
	Write32(pKartPhysParam, config["StartWec"].as<int>());
	Write32(pKartPhysParam, config["MaxWec"].as<int>());
	Write32(pKartPhysParam, config["SuaiJianTwist"].as<int>());
	Write32(pKartPhysParam, config["DirUpKeyForce"].as<int>());

	YAML::Node AccelStatus = config["AccelStatus"];
	Write8(pKartPhysParam, (BYTE)AccelStatus.size()); //AccelStatusCount
	YAML::Node AccelStatusParam;
	for (size_t i = 0; i < AccelStatus.size(); i++)
	{
		AccelStatusParam = AccelStatus[i];
		{ //m_astKartPhysParam[].m_aiAccelStatus[]
			Write32(pKartPhysParam, AccelStatusParam.as<int>());
		}
		AccelStatusParam.reset();
	}
	AccelStatus.reset();

	YAML::Node ForwardAccel = config["ForwardAccel"];
	Write8(pKartPhysParam, (BYTE)ForwardAccel.size()); //ForwardAccelNum
	YAML::Node ForwardAccelParam;
	for (size_t i = 0; i < ForwardAccel.size(); i++)
	{
		ForwardAccelParam = ForwardAccel[i];
		{ //ForwardAccel
			BYTE* pForwardAccel = pKartPhysParam;
			Write16(pForwardAccel, 0); //len

			int Key = ForwardAccelParam["Key"].as<int>();
			int Value = (ForwardAccelParam["Value"].as<int>() + SpeedWeightPet);
			if (i >= 7 && i <= 9)
			{
				//TODO: 引擎; 未限制最大值!
				Value += (35 * SpeedWeight + SpeedWeightPet);
				Value += 8 * Speed2Weight; // 推进
			}
			Write32(pForwardAccel, Key);
			Write32(pForwardAccel, Value);

			len = pForwardAccel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		ForwardAccelParam.reset();
	}
	ForwardAccel.reset();


	YAML::Node ForwardDecel = config["ForwardDecel"];
	Write8(pKartPhysParam, (BYTE)ForwardDecel.size()); //ForwardDecelNum
	YAML::Node ForwardDecelParam;
	for (size_t i = 0; i < ForwardDecel.size(); i++)
	{
		ForwardDecelParam = ForwardDecel[i];
		{ //ForwardDecel
			BYTE* pForwardDecel = pKartPhysParam;
			Write16(pForwardDecel, 0); //len

			Write32(pForwardDecel, ForwardDecelParam["Key"].as<int>());
			Write32(pForwardDecel, ForwardDecelParam["Value"].as<int>());

			len = pForwardDecel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		ForwardDecelParam.reset();
	}
	ForwardDecel.reset();

	YAML::Node BackwardAccel = config["BackwardAccel"];
	Write8(pKartPhysParam, (BYTE)BackwardAccel.size()); //BackwardAccelNum
	YAML::Node BackwardAccelParam;
	for (size_t i = 0; i < BackwardAccel.size(); i++)
	{
		BackwardAccelParam = BackwardAccel[i];
		{ //BackwardAccel
			BYTE* pBackwardAccel = pKartPhysParam;
			Write16(pBackwardAccel, 0); //len

			Write32(pBackwardAccel, BackwardAccelParam["Key"].as<int>());
			Write32(pBackwardAccel, BackwardAccelParam["Value"].as<int>());

			len = pBackwardAccel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		BackwardAccelParam.reset();
	}
	BackwardAccel.reset();

	YAML::Node BackwardDecel = config["BackwardDecel"];
	Write8(pKartPhysParam, (BYTE)BackwardDecel.size()); //BackwardDecelNum
	YAML::Node BackwardDecelParam;
	for (size_t i = 0; i < BackwardDecel.size(); i++)
	{
		BackwardDecelParam = BackwardDecel[i];
		{ //BackwardDecel
			BYTE* pBackwardDecel = pKartPhysParam;
			Write16(pBackwardDecel, 0); //len

			Write32(pBackwardDecel, BackwardDecelParam["Key"].as<int>());
			Write32(pBackwardDecel, BackwardDecelParam["Value"].as<int>());

			len = pBackwardDecel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
		BackwardDecelParam.reset();
	}
	BackwardDecel.reset();


	Write32(pKartPhysParam, CrashCompensatePowerPet); //CrashCompensatePower碰撞氮气保留 保留100=100*10 加个条件有宠物才加

	Write32(pKartPhysParam, 0); //DefenseRate
	Write32(pKartPhysParam, Uin); //Uin
	Write32(pKartPhysParam, 0xFFFFFFFF); //SpeedupCardGenRate组队模式下加速卡生产速率?
	Write8(pKartPhysParam, 0xFF);
	Write8(pKartPhysParam, 0xFF);
	Write8(pKartPhysParam, 0xFF);
	//Write8(pKartPhysParam, 0b00000111);//ExtraFuncFlag额外技能标志
	Write8(pKartPhysParam, 0xF8 | skillhide | skilln2o | skillview);// skillhide | skilln2o | skillview
	//最后一个二进制位生效蓝色氮气 倒数第3位是隐身 倒数第2位其他人氮气等道具数量可视

	Write8(pKartPhysParam, 0); //HasSkatePara
	/*
m_astKartPhysParam[].m_hasSkatePara[].m_iTrackSpeed
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_AirBigJet
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_Jump
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_AirJetPoint
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_MaxForce
m_astKartPhysParam[].m_hasSkatePara[].m_iOntrackAccRef
m_astKartPhysParam[].m_hasSkatePara[].m_iTrackAccRef
m_astKartPhysParam[].m_hasSkatePara[].m_iDashSkill
		*/

		//m_b->bool 单字节?
		//m_sh 有符号short 2字节
		//m_i 有符号 int 4字节
		//m_uch 无符号char
	Write8(pKartPhysParam, 0); //HasBattleModeSkillInfoList
	for (size_t i = 0; i < 0; i++)
	{ //BattleModeSkillInfoList
		BYTE* pBattleModeSkillInfoList = pKartPhysParam;
		Write16(pBattleModeSkillInfoList, 0); //len

		Write8(pBattleModeSkillInfoList, 0); //SkillNum
		for (size_t i = 0; i < 0; i++)
		{ //SkillInfo
			BYTE* pSkillInfo = pBattleModeSkillInfoList;
			Write16(pSkillInfo, 0); //len

			Write16(pSkillInfo, 0); //SkillId
			Write8(pSkillInfo, 0); //SkillLevel

			len = pSkillInfo - pBattleModeSkillInfoList;
			Set16(pBattleModeSkillInfoList, (WORD)len);
			pBattleModeSkillInfoList += len;
		}

		len = pBattleModeSkillInfoList - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}

#ifndef ZingSpeed
	//Write32(pKartPhysParam, 0x000000FF); //EnergyConvert 能量转换?
	// 漂移时为隐身技能提供能量
	//0x0000FFFF漂移直接集满?
	Write8(pKartPhysParam, 0x00);
	Write8(pKartPhysParam, 0x00);
	Write8(pKartPhysParam, 0x00);
	//Write8(pKartPhysParam, 0b11111111);
	Write8(pKartPhysParam, convertspeed);//convertspeed
	Write16(pKartPhysParam, 0xFFFF); //SuperN2ORate 超级氮气生效标志? 
	Write16(pKartPhysParam, AntiCollisionWeight * 5); //CollisionLoseRate 碰撞损失速率
	Write8(pKartPhysParam, 0); //NotInterruptDrift 不断漂移

	Write8(pKartPhysParam, 0); //AddWeightNum

	Write8(pKartPhysParam, 0); //WeightNum

	Write8(pKartPhysParam, 0); //HasAntiCollisionCfg 碰撞保护配置
	/*
m_astKartPhysParam[].m_astAntiCollistionCfg[].m_uchNum
m_astKartPhysParam[].m_astAntiCollistionCfg[].m_aiPosition[]
		*/
		//YAML::Node BoatParam = config["BoatParam"];
	Write8(pKartPhysParam, 1); //HasBoatParam 开船图必须写开船物理性能 否则卡死
	for (size_t i = 0; i < 1; i++)
	{ //BoatParam
		BYTE* pBoatParam = pKartPhysParam;
		Write16(pBoatParam, 0); //len

		Write32(pBoatParam, 0); //DirKeyForceParamC
		Write32(pBoatParam, 0); //DirKeyForceParamD
		Write32(pBoatParam, 0); //DTFLimitAngle
		Write32(pBoatParam, 0); //DTFRatio
		Write32(pBoatParam, 10000); //UpKeyVecForce
		Write32(pBoatParam, 2000); //UpKeyVecForceParamA
		Write32(pBoatParam, -800); //UpKeyVecForceParamB
		Write32(pBoatParam, 0); //LRKeyVecForce
		Write32(pBoatParam, 2000); //LRKeyVecForceParamA
		Write32(pBoatParam, 70); //LRKeyVecForceParamB
		Write32(pBoatParam, 1000); //VecForce
		Write32(pBoatParam, 0); //VecForceParamA
		Write32(pBoatParam, 300); //VecForceParamB
		Write32(pBoatParam, 250); //BoatShape[]
		Write32(pBoatParam, 250); //BoatShape[]
		Write32(pBoatParam, 1000); //BoatShape[]
		Write32(pBoatParam, 3100); //WecEffect
		Write32(pBoatParam, 4500); //BannerKeyTwist
		Write32(pBoatParam, 0); //BannerKeyTwistParamA
		Write32(pBoatParam, 1000); //BannerKeyTwistParamB
		Write32(pBoatParam, 5000); //SuaiJianTwist
		Write32(pBoatParam, 600); //BoatHeighRatio
		Write32(pBoatParam, 5200); //BannerTwist
		Write32(pBoatParam, 1300); //BannerTwistParamA
		Write32(pBoatParam, 4000); //DirUpKeyForce
		Write32(pBoatParam, 3500); //DirUpKeyForceParamA
		Write32(pBoatParam, 0); //DirUpKeyForceParamB
		Write32(pBoatParam, 0); //DirKeyForce
		Write32(pBoatParam, 0); //DirKeyForceParamA
		Write32(pBoatParam, 1000000); //DirKeyForceParamB
		Write32(pBoatParam, 350000); //AddNO2PerSec
		Write32(pBoatParam, 375); //BoatAirValue
		Write32(pBoatParam, 3000); //ifSlidFricForce

		len = pBoatParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	//YAML::Node BoatForwardAccel = config["BoatForwardAccel"];
	Write8(pKartPhysParam, 13); //BoatForwardAccelNum
	//for (size_t i = 0; i < 13; i++)
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 0);
		Write32(pBoatForwardAccel, 5100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 5000);
		Write32(pBoatForwardAccel, 5100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 5700);
		Write32(pBoatForwardAccel, 5600);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 9000);
		Write32(pBoatForwardAccel, 6100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 9300);
		Write32(pBoatForwardAccel, 6600);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 11000);
		Write32(pBoatForwardAccel, 7000);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 11800);
		Write32(pBoatForwardAccel, 7100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 15000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 16000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 20000);
		Write32(pBoatForwardAccel, 9350);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 25000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 30000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 35000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	Write32(pKartPhysParam, 0); //DirUpKeyForceParamA
	Write32(pKartPhysParam, 0); //DirUpKeyForceParamB
#endif

	len = pKartPhysParam - p;
	Set16(p, len);
	p += len;
}





void WriteMemoryKartPhysParam(BYTE*& p, UINT Uin, UINT KartID, ClientNode* Client)
{
	//写赛车物理性能 客户端根据这个决定赛车的性能
	WORD len;
	BYTE* pKartPhysParam = p;
	Write16(pKartPhysParam, 0); //len

	UINT curskill1, curskill2, curskill3;
	UINT curskillv1, curskillv2, curskillv3;
	UINT skilln2o, skillhide, skillview,convertspeed;
	UINT PetID = 0;
	UINT status = 0;
	UINT level = 0;
	UINT strenglevel = 0;
	skilln2o = skillhide = skillview = convertspeed = 0;
	char* petname;
	UINT SuperN2ORate=0, SuperN2OTime = 0;
	Client->SuperN2O = 0;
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
	char peton = 0;
	//float CompensateParamPet = 1.0;
	int CrashCompensatePowerPet = 0;
	int JetWeightPet = 0;
	int SJetWeightPet = 0;
	int AccuWeightPet = 0;
	int SpeedWeightPet = 0;
	if (Uin > 10000) //Not NPC
	{
	
		RefitCout = Client->ClientKartRefitItemInfo.RefitCout;
		WWeight = Client->ClientKartRefitItemInfo.WWeight;
		SpeedWeight = Client->ClientKartRefitItemInfo.SpeedWeight;
		JetWeight = Client->ClientKartRefitItemInfo.JetWeight;
		SJetWeight = Client->ClientKartRefitItemInfo.SJetWeight;
		AccuWeight = Client->ClientKartRefitItemInfo.AccuWeight;
		AntiCollisionWeight = Client->ClientKartRefitItemInfo.AntiCollisionWeight;
		Speed2Weight = Client->ClientKartRefitItemInfo.Speed2Weight;
		DriftVecWeight = Client->ClientKartRefitItemInfo.DriftVecWeight;
		AdditionalZSpeedWeight = Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight;
		RefitCout = Client->ClientKartRefitItemInfo.RefitCout;
		ShapeRefitCount= Client->ClientKartRefitItemInfo.ShapeRefitCount;
	//查询是否装备有改装加成卡120258
	if (Client->GlobalAddcard == 1)
	{
		//如果有改装加成卡 全车29
		AntiCollisionWeight=SpeedWeight = JetWeight = SJetWeight = AccuWeight = 29;
	}
	
	
	if (Client->PetID != 0)
	{
		peton = 1;
		PETITEM* PetItem = GetPetItem(Client->PetID);
		if (PetItem)
		{
			curskill1 = PetItem->SkillID1;
			curskillv1 = PetItem->SkillValue1;
			curskill2 = PetItem->SkillID2;
			curskillv2 = PetItem->SkillValue2;
			curskill3 = PetItem->SkillID3;
			curskillv3 = PetItem->SkillValue3;
		}
	}

	

	//查询赛车技能
	KARTSKILL* KartSkill = NULL;
	KartSkill = GetKartSkill(KartID);
	if (KartSkill != NULL)
	{
		Client->SuperN2O = KartSkill->SuperN2O1;
		skilln2o = KartSkill->SuperN2O2;
		skillhide = KartSkill->SkillHide;
		skillview = KartSkill->SkillView;
		convertspeed = KartSkill->ConvertSpeed;
		SuperN2ORate = KartSkill->SuperN2ORate;
		SuperN2OTime = KartSkill->SuperN2OTime;
	}
	if (skilln2o != 0)
		skilln2o = 1;
	if (skillhide != 0)
		skillhide = 4;
	if (skillview != 0)
		skillview = 2;
	}
	KARTPHYSINFO* KartPhysInfo = NULL;
	UINT KartPhyID = 0;
	if (Client->KartSkinID != 0)
	{
		KartPhysInfo=GetKartPhysInfo(Client->KartSkinID);
		KartPhyID = Client->KartSkinID;
	}
	else
	{
		KartPhysInfo = GetKartPhysInfo(Client->KartID);
		KartPhyID = Client->KartID;
	}
	if (!KartPhysInfo)
	{

		printf("赛车数据不存在请配置:%d!\n", KartPhyID);
		return;//不存在
	}
	Write32(pKartPhysParam, KartID);

	PHYSINFO *PhysInfo = KartPhysInfo->PhysInfo;
	UINT PhysInfosize = PhysInfo->Size+1;
	if (Client->KartSkinID == 127616||Client->KartSkinID == 144521)
		PhysInfosize += 1;
	Write8(pKartPhysParam, (BYTE)PhysInfosize); //PhysInfoCount
	for (size_t i = 0; i < PhysInfo->Size; i++)
	{
		{ //PhysInfo
			BYTE* pPhysInfo = pKartPhysParam;
			Write16(pPhysInfo, 0); //len

			int PID = PhysInfo[i].PID;
			int AffectID = PhysInfo[i].AffectID;
			int Param = PhysInfo[i].Param;
			int LifeTime = PhysInfo[i].LifeTime;
			//TODO: 应该限制最大值, 但懒得做限制, 因为不同赛车等级是不同的, 留给后人去折腾吧!
			switch (PID)//增强kart车辆部分性能
			{
			case 1: //燃料
				Param += 10 * JetWeight;
				LifeTime += 8 * JetWeight;
				break;
			case 2001: //点火
				Param += 10 * SJetWeight;
				LifeTime += 4 * SJetWeight;//点火时长
				break;
			case 99999: //进气
				Param += 300 * AccuWeight;
				break;
			default:
				break;
			}

			Write32(pPhysInfo, PID);
			Write32(pPhysInfo, AffectID);
			Write32(pPhysInfo, Param);
			Write32(pPhysInfo, LifeTime);

			len = pPhysInfo - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	}

	if(Client->KartSkinID== 127616 || Client->KartSkinID == 144521  || Client->KartSkinID == 135166)//127616
	{ //紫色超级氮气
		BYTE* pPhysInfo = pKartPhysParam;
		Write16(pPhysInfo, 0); //len
		Write32(pPhysInfo, 777);//玉麒麟专属超级喷 必须写入这个数据才能显示专属氮气条 
		Write32(pPhysInfo, 100);
		Write32(pPhysInfo, SuperN2ORate);
		Write32(pPhysInfo, SuperN2OTime);
		len = pPhysInfo - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	
	{ //紫色超级氮气
		BYTE* pPhysInfo = pKartPhysParam;
		Write16(pPhysInfo, 0); //len
		Write32(pPhysInfo, 34);
		Write32(pPhysInfo, 100);
		Write32(pPhysInfo, SuperN2ORate);
		Write32(pPhysInfo, SuperN2OTime);
		len = pPhysInfo - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	Client->SuperJet = 0;
	Client->SuperJetKartFuelInc = 0;
	Client->CurrentAccelerateFuel = 0;
	Client->PropID = 0;
	float CompensateParamPet = 1.0;
	if (peton == 1)
	{
		if (curskill1 == 1)
		{
			CompensateParamPet=curskillv1 / 100; //落后补偿技能生效
		}
		else if (curskill2 == 1)
		{
			CompensateParamPet = curskillv2 / 100;
		}
		else if (curskill3 == 1)
		{
			CompensateParamPet = curskillv3 / 100;
		}
		else
		{
			CompensateParamPet = 1.0;//如果宠物技能没有落后补偿
		}
	}
	//printf("落后补偿:%f", CompensateParamPet);
	COMPENSATEPARAM *CompensateParam = KartPhysInfo->CompensateParam;//落后补偿 //技能id：1
	Write8(pKartPhysParam, CompensateParam->Size); //CompensateParamCount
	for (size_t i = 0; i < CompensateParam->Size; i++)
	{
		{ //CompensateParam
			BYTE* pCompensateParam = pKartPhysParam;
			Write16(pCompensateParam, 0); //len

			Write32(pCompensateParam, CompensateParam[i].Percent);
			Write32(pCompensateParam, CompensateParam[i].Value* CompensateParamPet);

			len = pCompensateParam - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	
	}
	{ //CollisionBoxParam
		COLLISIONBOXPARAM *CollisionBoxParam = KartPhysInfo->CollisionBoxParam;
		BYTE* pCollisionBoxParam = pKartPhysParam;
		Write16(pCollisionBoxParam, 0); //len

		Write32(pCollisionBoxParam, CollisionBoxParam->BoxLength);
		Write32(pCollisionBoxParam, CollisionBoxParam->BoxWidth);
		Write32(pCollisionBoxParam, CollisionBoxParam->BoxHeight);
		Write32(pCollisionBoxParam, CollisionBoxParam->AdjustOffset);
		Write32(pCollisionBoxParam, CollisionBoxParam->AdjustPickGap);
		Write32(pCollisionBoxParam, CollisionBoxParam->AdjustRemoteOffset);
		Write32(pCollisionBoxParam, CollisionBoxParam->AdjustBevelOffset);
		Write32(pCollisionBoxParam, CollisionBoxParam->ControllerOffset);

		len = pCollisionBoxParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	
	{ //CarToCarCollisionParam
		CARTOCARCOLLSIONPARAM* CarToCarCollisionParam = KartPhysInfo->CarToCarCollisionParam;
		BYTE* pCarToCarCollisionParam = pKartPhysParam;
		Write16(pCarToCarCollisionParam, 0); //len

		Write32(pCarToCarCollisionParam, CarToCarCollisionParam->CollisionRadius);
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam->CollisionLength);
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam->CollisionWidth);
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam->CollisionHeight);
		Write32(pCarToCarCollisionParam, CarToCarCollisionParam->CollisionLostCtrlTime);

		len = pCarToCarCollisionParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}

	Write32(pKartPhysParam, KartPhysInfo->BaseTurnRate);
	Write32(pKartPhysParam, KartPhysInfo->VolatileTurnRate);
	Write32(pKartPhysParam,KartPhysInfo->MaxTurnSpeed);
	Write32(pKartPhysParam, KartPhysInfo->MinTurnSpeed);
	Write32(pKartPhysParam, KartPhysInfo->MaxAccuTime);
	Write32(pKartPhysParam, KartPhysInfo->BaseAccuRate);
	Write32(pKartPhysParam, KartPhysInfo->MaxAffectSpeed);
	Write32(pKartPhysParam, KartPhysInfo->Gravity + (10 * WWeight)); //TODO: 悬挂; 未限制最大值!
	Write32(pKartPhysParam, KartPhysInfo->AdditionalLocalZSpeed);
	Write32(pKartPhysParam, KartPhysInfo->StartVec);
	Write32(pKartPhysParam, KartPhysInfo->EndVecFist);
	Write32(pKartPhysParam, KartPhysInfo->EndVecSecon);
	Write32(pKartPhysParam, KartPhysInfo->DirKeyForce);
	Write32(pKartPhysParam, KartPhysInfo->DirKeyTwist);
	Write32(pKartPhysParam, KartPhysInfo->BannerTwist);
	Write32(pKartPhysParam, KartPhysInfo->BannerKeyTwist);
	Write32(pKartPhysParam, KartPhysInfo->BannerVecForce);

	Write32(pKartPhysParam, KartPhysInfo->BannerHeadForce);
	Write32(pKartPhysParam, KartPhysInfo->SlidFricForce);
	Write32(pKartPhysParam, KartPhysInfo->RollFricForce);
	Write32(pKartPhysParam, KartPhysInfo->StartWec);
	Write32(pKartPhysParam, KartPhysInfo->MaxWec);

	Write32(pKartPhysParam, KartPhysInfo->SuaiJianTwist);
	Write32(pKartPhysParam, KartPhysInfo->DirUpKeyForce);




	ACCELSTATUS* AccelStatus = KartPhysInfo->AccelStatus;
	Write8(pKartPhysParam, AccelStatus->Size); //AccelStatusCount
	for (size_t i = 0; i < AccelStatus->Size; i++)
	{
		{ //m_astKartPhysParam[].m_aiAccelStatus[]
			Write32(pKartPhysParam, AccelStatus[i].Status);
		}
	}


	FORWARDACCEL* ForwardAccel = KartPhysInfo->ForwardAccel;
	Write8(pKartPhysParam, ForwardAccel->Size); //ForwardAccelNum
	for (size_t i = 0; i < ForwardAccel->Size; i++)
	{
		{ //ForwardAccel
			BYTE* pForwardAccel = pKartPhysParam;
			Write16(pForwardAccel, 0); //len

			int Key = ForwardAccel[i].Key;
			int Value = ForwardAccel[i].Value;
			if (i >= 7 && i <= 9)
			{
				//TODO: 引擎; 未限制最大值!
				Value += 35 * SpeedWeight;
			}
			Write32(pForwardAccel, Key);
			Write32(pForwardAccel, Value);

			len = pForwardAccel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	}


	FORWARDECEL* ForwardDecel = KartPhysInfo->ForwardDecel;
	Write8(pKartPhysParam, ForwardDecel->Size); //ForwardDecelNum

	for (size_t i = 0; i < ForwardDecel->Size; i++)
	{
		{ //ForwardDecel
			BYTE* pForwardDecel = pKartPhysParam;
			Write16(pForwardDecel, 0); //len

			Write32(pForwardDecel, ForwardDecel[i].Key);
			Write32(pForwardDecel, ForwardDecel[i].Value);

			len = pForwardDecel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	}

	BACKWARDACCEL* BackwardAccel = KartPhysInfo->BackwardAccel;
	Write8(pKartPhysParam, BackwardAccel->Size); //BackwardAccelNum
	for (size_t i = 0; i < BackwardAccel->Size; i++)
	{
		{ //BackwardAccel
			BYTE* pBackwardAccel = pKartPhysParam;
			Write16(pBackwardAccel, 0); //len

			Write32(pBackwardAccel, BackwardAccel[i].Key);
			Write32(pBackwardAccel, BackwardAccel[i].Value);

			len = pBackwardAccel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	}

	BACKWARDECEL* BackwardDecel = KartPhysInfo->BackwardDecel;
	Write8(pKartPhysParam, BackwardDecel->Size); //BackwardDecelNum
	
	for (size_t i = 0; i < BackwardDecel->Size; i++)
	{
		{ //BackwardDecel
			BYTE* pBackwardDecel = pKartPhysParam;
			Write16(pBackwardDecel, 0); //len

			Write32(pBackwardDecel, BackwardDecel[i].Key);
			Write32(pBackwardDecel, BackwardDecel[i].Value);

			len = pBackwardDecel - pKartPhysParam;
			Set16(pKartPhysParam, (WORD)len);
			pKartPhysParam += len;
		}
	}
	if (peton==1)
	{
		if (curskill1 == 2)
		{
			Write32(pKartPhysParam, curskillv1); //CrashCompensatePower碰撞氮气保留 保留100=100*10 加个条件有宠物才加
		}
		else if (curskill2 == 2)
		{
			Write32(pKartPhysParam, curskillv2);
		}
		else if (curskill3 == 2)
		{
			Write32(pKartPhysParam, curskillv3);
		}
		else
		{
			Write32(pKartPhysParam, 0);//如果宠物技能没有碰撞保护
		}
	}
	else//如果没装备宠物
	{
		Write32(pKartPhysParam, 0);
	}
	Write32(pKartPhysParam, 0); //DefenseRate
	Write32(pKartPhysParam, Uin); //Uin
	Write32(pKartPhysParam, 0xFFFFFFFF); //SpeedupCardGenRate组队模式下加速卡生产速率?
	Write8(pKartPhysParam, 0xFF);
	Write8(pKartPhysParam, 0xFF);
	Write8(pKartPhysParam, 0xFF);  
	//Write8(pKartPhysParam, 0b00000111);//ExtraFuncFlag额外技能标志
	Write8(pKartPhysParam, 0xF8|skillhide | skilln2o | skillview);// skillhide | skilln2o | skillview
	//最后一个二进制位生效蓝色氮气 倒数第3位是隐身 倒数第2位其他人氮气等道具数量可视
	
	Write8(pKartPhysParam, 0); //HasSkatePara
	/*
m_astKartPhysParam[].m_hasSkatePara[].m_iTrackSpeed
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_AirBigJet
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_Jump
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_AirJetPoint
m_astKartPhysParam[].m_hasSkatePara[].m_iSkateSpeedCoef_MaxForce
m_astKartPhysParam[].m_hasSkatePara[].m_iOntrackAccRef
m_astKartPhysParam[].m_hasSkatePara[].m_iTrackAccRef
m_astKartPhysParam[].m_hasSkatePara[].m_iDashSkill
		*/

	//m_b->bool 单字节?
	//m_sh 有符号short 2字节
	//m_i 有符号 int 4字节
	//m_uch 无符号char
	Write8(pKartPhysParam, 0); //HasBattleModeSkillInfoList
	for (size_t i = 0; i < 0; i++)
	{ //BattleModeSkillInfoList
		BYTE* pBattleModeSkillInfoList = pKartPhysParam;
		Write16(pBattleModeSkillInfoList, 0); //len

		Write8(pBattleModeSkillInfoList, 0); //SkillNum
		for (size_t i = 0; i < 0; i++)
		{ //SkillInfo
			BYTE* pSkillInfo = pBattleModeSkillInfoList;
			Write16(pSkillInfo, 0); //len

			Write16(pSkillInfo, 0); //SkillId
			Write8(pSkillInfo, 0); //SkillLevel

			len = pSkillInfo - pBattleModeSkillInfoList;
			Set16(pBattleModeSkillInfoList, (WORD)len);
			pBattleModeSkillInfoList += len;
		}

		len = pBattleModeSkillInfoList - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}

#ifndef ZingSpeed
	//Write32(pKartPhysParam, 0x000000FF); //EnergyConvert 能量转换?
	// 漂移时为隐身技能提供能量
	//0x0000FFFF漂移直接集满?
	Write8(pKartPhysParam, 0x00);
	Write8(pKartPhysParam, 0x00);
	Write8(pKartPhysParam, 0x00);
	//Write8(pKartPhysParam, 0b11111111);
	Write8(pKartPhysParam, convertspeed);//convertspeed
	Write16(pKartPhysParam, 0xFFFF); //SuperN2ORate 超级氮气生效标志? 
	Write16(pKartPhysParam, AntiCollisionWeight * 5); // CollisionLoseRate 防护
	Write8(pKartPhysParam, 0); //NotInterruptDrift 不断漂移

	Write8(pKartPhysParam, 0); //AddWeightNum

	Write8(pKartPhysParam, 0); //WeightNum

	Write8(pKartPhysParam, 0); //HasAntiCollisionCfg 碰撞保护配置
	/*
m_astKartPhysParam[].m_astAntiCollistionCfg[].m_uchNum
m_astKartPhysParam[].m_astAntiCollistionCfg[].m_aiPosition[]
		*/
	Write8(pKartPhysParam, 1); //HasBoatParam 开船图必须写开船物理性能 否则卡死
	for (size_t i = 0; i < 1; i++)
	{ //BoatParam
		BYTE* pBoatParam = pKartPhysParam;
		Write16(pBoatParam, 0); //len

		Write32(pBoatParam, 0); //DirKeyForceParamC
		Write32(pBoatParam, 0); //DirKeyForceParamD
		Write32(pBoatParam, 0); //DTFLimitAngle
		Write32(pBoatParam, 0); //DTFRatio
		Write32(pBoatParam, 10000); //UpKeyVecForce
		Write32(pBoatParam, 2000); //UpKeyVecForceParamA
		Write32(pBoatParam,-800); //UpKeyVecForceParamB
		Write32(pBoatParam, 0); //LRKeyVecForce
		Write32(pBoatParam, 2000); //LRKeyVecForceParamA
		Write32(pBoatParam,70); //LRKeyVecForceParamB
		Write32(pBoatParam, 1000); //VecForce
		Write32(pBoatParam, 0); //VecForceParamA
		Write32(pBoatParam, 300); //VecForceParamB
		Write32(pBoatParam, 250); //BoatShape[]
		Write32(pBoatParam, 250); //BoatShape[]
		Write32(pBoatParam, 1000); //BoatShape[]
		Write32(pBoatParam, 3100); //WecEffect
		Write32(pBoatParam,4500); //BannerKeyTwist
		Write32(pBoatParam, 0); //BannerKeyTwistParamA
		Write32(pBoatParam, 1000); //BannerKeyTwistParamB
		Write32(pBoatParam,5000); //SuaiJianTwist
		Write32(pBoatParam, 600); //BoatHeighRatio
		Write32(pBoatParam, 5200); //BannerTwist
		Write32(pBoatParam, 1300); //BannerTwistParamA
		Write32(pBoatParam, 4000); //DirUpKeyForce
		Write32(pBoatParam, 3500); //DirUpKeyForceParamA
		Write32(pBoatParam, 0); //DirUpKeyForceParamB
		Write32(pBoatParam, 0); //DirKeyForce
		Write32(pBoatParam,0); //DirKeyForceParamA
		Write32(pBoatParam, 1000000); //DirKeyForceParamB
		Write32(pBoatParam, 350000); //AddNO2PerSec
		Write32(pBoatParam, 375); //BoatAirValue
		Write32(pBoatParam, 3000); //ifSlidFricForce

		len = pBoatParam - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	Write8(pKartPhysParam,13); //BoatForwardAccelNum
	//for (size_t i = 0; i < 13; i++)
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 0);
		Write32(pBoatForwardAccel, 5100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 5000);
		Write32(pBoatForwardAccel, 5100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 5700);
		Write32(pBoatForwardAccel, 5600);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 9000);
		Write32(pBoatForwardAccel, 6100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 9300);
		Write32(pBoatForwardAccel, 6600);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 11000);
		Write32(pBoatForwardAccel, 7000);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 11800);
		Write32(pBoatForwardAccel, 7100);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 15000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 16000);
		Write32(pBoatForwardAccel,9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 20000);
		Write32(pBoatForwardAccel, 9350);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 25000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 30000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	{ //BoatForwardAccel
		BYTE* pBoatForwardAccel = pKartPhysParam;
		Write16(pBoatForwardAccel, 0); //len
		Write32(pBoatForwardAccel, 35000);
		Write32(pBoatForwardAccel, 9300);

		len = pBoatForwardAccel - pKartPhysParam;
		Set16(pKartPhysParam, (WORD)len);
		pKartPhysParam += len;
	}
	Write32(pKartPhysParam, 0); //DirUpKeyForceParamA
	Write32(pKartPhysParam, 0); //DirUpKeyForceParamB
#endif

	len = pKartPhysParam - p;
	Set16(p, len);
	p += len;
}


void WINAPI OnBegin(RoomNode* Room)
{
	Room->dwStart = GetTickCount();
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			NotifyRaceBegin(RoomClient);
		}
	}
}

void WINAPI OnCountDown3(RoomNode* Room)
{
	
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			
			RoomClient->ReadyState = 0;//准备状态设置 防止卡准备
			RoomClient->IsReady = FALSE;
			RoomClient->IsFinish = FALSE;
			NotifyGameOver(RoomClient, 0, 0, NULL);
			if (Room->openjingsai1 == 1)
			{
				NotifyGenGameEndBoxAward1(RoomClient, Room);

			}
			if (Room->openjingsai == 1 )
			{
				NotifyGenGameEndBoxAward2(RoomClient, Room);
				
			}
			if (Room->openjingsai6 == 1)
			{
				NotifyGenGameEndBoxAward3(RoomClient, Room);

			}
			if (Room->ws == 1) 
			{
				ProcessBetResult(RoomClient, Room); 
			}
			for (char i = 0; i < 6; i++)
			{
				ClientNode* OtherClient = Room->Player[i];
				

				if (OtherClient && OtherClient != RoomClient && RoomClient->ConnID != Room->RoomOwnerID)  //通知其他人自己的准备状态为未准备，自己不通知，房主无需通知自己的准备状态
				{
					NotifyChangeReadyState(OtherClient, RoomClient->Uin, 1);
				}

				if (OtherClient && (Room->Israce == 1 || Room->Israce == 2)&& OtherClient != RoomClient) //比赛模式，对局结束后通知其他客户端自己装备的赛车模型
				{
					NotifyChangeItemStatus3(RoomClient, OtherClient);
				}
			}

			
			if (Room->ChatRoomType == 6)
			{
				//进入3d房间
				ResponseCreateRoom(RoomClient, Room, 6);
				RequestEnter3DRoom(RoomClient);
				NotifyChangeRoomOwner(RoomClient, Room);
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient2 = Room->Player[j];
					if (RoomClient2 && RoomClient2 != RoomClient)
					{
					  NotifyEnterRoom(RoomClient, Room, RoomClient2, RoomClient2->SeatID);
					}
				}
			}
		}
	}


	Room->Callback = NULL;//设置回调
	Room->Status = 1;
	//===============================================
	if (Room) {
		if (Room->GameType == 112) {//组队排位
			for (auto& RoomClient: Room->Player){
				if (RoomClient){
					RoomClient->PlayerRoom = nullptr;
				}
			}

			//std::lock_guard<std::recursive_mutex> lg(Mutex);
			Rooms.erase(Room->ID);

			delete Room;
			Room = nullptr;
			return;
		}


	}

}


void WINAPI OnCountDown2(RoomNode* Room)
{
	bool first = true;
	if (Room)
	
	{
		
		if (Room->GameType == 112){//组队排位
			NotifyRaceOverNew_RankedMatch(Room);
			UINT uTimeout = 25000;
			CreateRoomTimer(Room, uTimeout, OnCountDown3);
			return;
		}


	}


	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{

			//NotifyRaceOver(RoomClient,Room);
			NotifyRaceOverNew(RoomClient, Room, first);
			NotifyGenGameEndBoxAward(RoomClient);
			first = false;
		}
	}
	CreateRoomTimer(Room, GameOverTime, OnCountDown3);//退出结算界面
}
void WINAPI OnCountDown(RoomNode* Room)
{
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			NotifyRaceShow(RoomClient);
		}
	}
	CreateRoomTimer(Room, 3000, OnCountDown2);//进入结算界面
	
	//CreateRoomTimer(Room, 1000, OnCountDown3);//直接退出 不结算
}

void WINAPI OnBorderCountDown2(RoomNode* Room)
{
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			SendToClient(RoomClient, 514, (const BYTE*)"\x00\x00\x00\x00", 4, RoomClient->GameID, FE_GAMELOGIC, RoomClient->ConnID, Notify);
			LeaveBorderRoom(RoomClient, 0);
		}
	}
}

int GetRankAddScore(USHORT Rank)
{
	switch (Rank) {
	case 1:
		return 5;
	case 2:
	case 3:
		return 4;
	case 4:
	case 5:
		return -3;
	case 6:
		return -4;
	default:
		// 如果Rank不在1到6的范围内，可以返回一个默认值或者错误码
		return 0; // 或者其他你认为合适的值
	}
}
void PlayerDB_SetRankedInfo(ClientNode* Client)
{
	//return;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE RankInfo SET GradeLevel=?,ChildLevel=?,GradeScore=?,TotalScore=?,PromotionMatch=?,CurrentPromotionRoundNums=?,CurrentPromotionWinRoundNums=?,CurrentPromotionLoseRoundNums=?,PromotionRecordTag=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->GradeLevel);
		sqlite3_bind_int(stmt, 2, Client->ChildLevel);
		sqlite3_bind_int(stmt, 3, Client->GradeScore);
		sqlite3_bind_int(stmt, 4, Client->TotalScore);
		sqlite3_bind_int(stmt, 5, Client->PromotionMatch);
		sqlite3_bind_int(stmt, 6, Client->CurrentPromotionRoundNums);
		sqlite3_bind_int(stmt, 7, Client->CurrentPromotionWinRoundNums);
		sqlite3_bind_int(stmt, 8, Client->CurrentPromotionLoseRoundNums);
		sqlite3_bind_int(stmt, 9, Client->PromotionRecordTag);
		sqlite3_bind_int(stmt, 10, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

}
void RankLevel(ClientNode* Client)
{
	if (RankGradeLevel[Client->GradeLevel] <= 25) {//车神以下
		Client->GradeScore = Client->GradeScore - getMaxScorce(RankGradeLevel[Client->GradeLevel]-1);
	}
	if (Client->GradeLevel == 0) {//青铜
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 3;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 1) {//白银
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 4;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 2) {//黄金
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 5;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 3) {//铂金
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 5;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 4) {//钻石
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 5;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 5) {//星耀
		if (Client->ChildLevel == 1) {//大段位升级
			Client->GradeLevel += 1;
			Client->ChildLevel = 1;
		}
		else {//小段位升级
			Client->ChildLevel -= 1;
		}
	}
	else if (Client->GradeLevel == 6) {//车神
		Client->GradeLevel += 1;
		Client->ChildLevel = 1;
	}
}
void RankLevel2(ClientNode* Client)
{
	if (Client->GradeLevel == 0) {//青铜
		if (Client->ChildLevel == 3) {//大段位掉落
			Client->GradeLevel = 0;
			Client->ChildLevel = 3;
		}
		else {//小段位掉落
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel]) + Client->GradeScore;
	}
	else if (Client->GradeLevel == 1) {//白银
		if (Client->ChildLevel == 3) {//大段位掉落
			Client->GradeLevel -= 1;
			Client->ChildLevel = 3;
		}
		else {//小段位掉落
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel]-1) + Client->GradeScore;
	}
	else if (Client->GradeLevel == 2) {//黄金
		if (Client->ChildLevel == 4) {//大段位升级
			Client->GradeLevel -= 1;
			Client->ChildLevel = 3;
		}
		else {//小段位升级
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;

	}
	else if (Client->GradeLevel == 3) {//铂金
		if (Client->ChildLevel == 5) {//大段位升级
			Client->GradeLevel -= 1;
			Client->ChildLevel = 4;
		}
		else {//小段位升级
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;
	}
	else if (Client->GradeLevel == 4) {//钻石
		if (Client->ChildLevel == 5) {//大段位升级
			Client->GradeLevel -= 1;
			Client->ChildLevel = 5;
		}
		else {//小段位升级
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;
	}
	else if (Client->GradeLevel == 5) {//星耀
		if (Client->ChildLevel == 5) {//大段位升级
			Client->GradeLevel -= 1;
			Client->ChildLevel = 5;
		}
		else {//小段位升级
			Client->ChildLevel += 1;
		}
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;
	}
	else if (Client->GradeLevel == 6) {//车神
		Client->GradeLevel -= 1;
		Client->ChildLevel = 5;
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;

	}
	else if (Client->GradeLevel == 7) {//车神
		Client->GradeLevel -= 1;
		Client->ChildLevel = 1;
		Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel] - 1) + Client->GradeScore;

	}
}
int RankRaceFunc(ClientNode* Client, SHORT RankAddScore,UINT Rank)
{
	if (Client->PromotionMatch == 1) {//进入晋级赛阶段

		Client->CurrentPromotionRoundNums += 1;
		if (Rank <= 3) {
			Client->CurrentPromotionWinRoundNums += 1;
			if (Client->PromotionRecordTag == 2) {
				Client->PromotionRecordTag = 1;
			}
			else {
				Client->PromotionRecordTag = Client->PromotionRecordTag*10+1;
			}
			
		}
		else {
			Client->CurrentPromotionLoseRoundNums += 1;
			if (Client->PromotionRecordTag == 2) {
				Client->PromotionRecordTag = 0;
			}
			else {
				Client->PromotionRecordTag = Client->PromotionRecordTag*10;
			}
		}
		//PlayerDB_SetRankedInfo(Client);
		if (Client->CurrentPromotionWinRoundNums == 3) {//晋级成功
			Client->GradeScore += 12;
			Client->TotalScore += 12;
			RankLevel(Client);
			return 1;

		}
		else if (Client->CurrentPromotionLoseRoundNums == 3) {//晋级失败
			Client->GradeScore -= 4;
			Client->TotalScore -= 4;
			RankLevel2(Client);
			return 1;

		}
		return 1;

	}
	int RankType = 0;//0 普通 1 晋级赛
	if (Client->GradeScore == 9999999 && RankAddScore >= 0) {//判定超过分数上限
		return 0;
	}
	else if (Client->GradeLevel == 20 && Client->ChildLevel == 3 && Client->GradeScore + RankAddScore < 0) {//判断查过分数下限
		RankAddScore = Client->GradeScore * -1;//判断查过分数下限
	}
	Client->GradeScore += RankAddScore;
	Client->TotalScore += RankAddScore;
	if (Client->GradeScore > 9999999) {
		Client->TotalScore += Client->GradeScore - 9999999;
		Client->GradeScore = 9999999;
	}
	if (Client->GradeScore >= getMaxScorce(RankGradeLevel[Client->GradeLevel]-1) && RankAddScore > 0) {//升段 晋级赛
		if (Client->GradeLevel >= 6) {//车神直接升段传奇
			RankLevel(Client);
		}
		else {
			RankType = 1;
			Client->PromotionMatch = 1;
			Client->TotalScore -= Client->GradeScore - getMaxScorce(RankGradeLevel[Client->GradeLevel]);
			Client->GradeScore = getMaxScorce(RankGradeLevel[Client->GradeLevel]);
		}
		
		//RankLevel(Client->RankInfos);
	}
	else if (Client->GradeScore < 0) {//掉段
		RankLevel2(Client);
	}
	//PlayerDB_SetRankedInfo(Client);
	//_beginthread(PlayerDB_SetRankedInfo,0,Client);
	return RankType;
}
UINT GetPromotionRecordTag(UINT PromotionRecordTag, UINT CurrentPromotionRoundNums)
{


	switch (CurrentPromotionRoundNums)
	{
	case 1:
		if (PromotionRecordTag == 0) {
			return 0;
		}
		else if (PromotionRecordTag == 1) {
			return 1;
		}
		return 0;
	case 2:
		if (PromotionRecordTag == 00) {
			return 0;
		}
		else if (PromotionRecordTag == 10) {
			return 1;
		}
		else if (PromotionRecordTag == 01) {
			return 2;
		}
		else if (PromotionRecordTag == 11) {
			return 3;
		}
		return 0;
	case 3:
		if (PromotionRecordTag == 000) {
			return 0;
		}
		else if (PromotionRecordTag == 100) {
			return 1;
		}
		else if (PromotionRecordTag == 010) {
			return 2;
		}
		else if (PromotionRecordTag == 110) {
			return 3;
		}
		else if (PromotionRecordTag == 001) {
			return 4;
		}
		else if (PromotionRecordTag == 101) {
			return 5;
		}
		else if (PromotionRecordTag == 011) {
			return 6;
		}
		else if (PromotionRecordTag == 111) {
			return 7;
		}
		return 0;
	case 4:
		if (PromotionRecordTag == 0000) {
			return 0;
		}
		else if (PromotionRecordTag == 1000) {
			return 1;
		}
		else if (PromotionRecordTag == 0100) {
			return 2;
		}
		else if (PromotionRecordTag == 1100) {
			return 3;
		}
		else if (PromotionRecordTag == 0010) {
			return 4;
		}
		else if (PromotionRecordTag == 1010) {
			return 5;
		}
		else if (PromotionRecordTag == 0110) {
			return 6;
		}
		else if (PromotionRecordTag == 1110) {
			return 7;
		}
		else if (PromotionRecordTag == 0001) {
			return 8;
		}
		else if (PromotionRecordTag == 1001) {
			return 9;
		}
		else if (PromotionRecordTag == 0101) {
			return 10;
		}
		else if (PromotionRecordTag == 1101) {
			return 11;
		}
		else if (PromotionRecordTag == 0011) {
			return 12;
		}
		else if (PromotionRecordTag == 1011) {
			return 13;
		}
		else if (PromotionRecordTag == 0111) {
			return 14;
		}
		else if (PromotionRecordTag == 1111) {
			return 15;
		}
		return 0;
	case 5:
		if (PromotionRecordTag == 00000) {
			return 0;
		}
		else if (PromotionRecordTag == 10000) {
			return 1;
		}
		else if (PromotionRecordTag == 01000) {
			return 2;
		}
		else if (PromotionRecordTag == 11000) {
			return 3;
		}
		else if (PromotionRecordTag == 00100) {
			return 4;
		}
		else if (PromotionRecordTag == 10100) {
			return 5;
		}
		else if (PromotionRecordTag == 01100) {
			return 6;
		}
		else if (PromotionRecordTag == 11100) {
			return 7;
		}
		else if (PromotionRecordTag == 00010) {
			return 8;
		}
		else if (PromotionRecordTag == 10010) {
			return 9;
		}
		else if (PromotionRecordTag == 01010) {
			return 10;
		}
		else if (PromotionRecordTag == 11010) {
			return 11;
		}
		else if (PromotionRecordTag == 00110) {
			return 12;
		}
		else if (PromotionRecordTag == 10110) {
			return 13;
		}
		else if (PromotionRecordTag == 01110) {
			return 14;
		}
		else if (PromotionRecordTag == 11110) {
			return 15;
		}
		else if (PromotionRecordTag == 00001) {
			return 16;
		}
		else if (PromotionRecordTag == 10001) {
			return 17;
		}
		else if (PromotionRecordTag == 01001) {
			return 18;
		}
		else if (PromotionRecordTag == 11001) {
			return 19;
		}
		else if (PromotionRecordTag == 00101) {
			return 20;
		}
		else if (PromotionRecordTag == 10101) {
			return 21;
		}
		else if (PromotionRecordTag == 01101) {
			return 22;
		}
		else if (PromotionRecordTag == 11101) {
			return 23;
		}
		else if (PromotionRecordTag == 00011) {
			return 24;
		}
		else if (PromotionRecordTag == 10011) {
			return 25;
		}
		else if (PromotionRecordTag == 01011) {
			return 26;
		}
		else if (PromotionRecordTag == 11011) {
			return 27;
		}
		else if (PromotionRecordTag == 00111) {
			return 28;
		}
		else if (PromotionRecordTag == 10111) {
			return 29;
		}
		else if (PromotionRecordTag == 01111) {
			return 30;
		}
		else if (PromotionRecordTag == 11111) {
			return 31;
		}
		return 0;
	default:
		return 0;
	}
	return 0;
}
//排位结算
void NotifyRankedRaceOver(ClientNode* Client, RoomNode* Room,bool first)
{
	UINT PlayerNum = 0;
	int Honor = 0;
	int SpeedCoin = 0;
	//mMySQL msql;

	PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	//PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	for (int i = 0; i < 6; i++)
	{
		PlayerRaceInfo tmp{};
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo[i].Uin = Room->Player[i]->Uin;
			//ArrPlayerRaceInfo[i].Round = room->Player[i]->Round;
			ArrPlayerRaceInfo[i].FinishTime = Room->Player[i]->FinishTime;
			ArrPlayerRaceInfo[i].kartid = Room->Player[i]->KartSkinID > 0 ? Room->Player[i]->KartSkinID : Room->Player[i]->KartID;

			ArrPlayerRaceInfo[i].HighestSpeed = Room->Player[i]->HighestSpeed;
			ArrPlayerRaceInfo[i].CollisionCount = Room->Player[i]->CollisionCount;
			ArrPlayerRaceInfo[i].N2OGatherCount = Room->Player[i]->N2OGatherCount;
			ArrPlayerRaceInfo[i].DriftCount = Room->Player[i]->DriftCount;
			ArrPlayerRaceInfo[i].SmallJetCount = Room->Player[i]->SmallJetCount;
			ArrPlayerRaceInfo[i].DoubleJetCount = Room->Player[i]->DoubleJetCount;
			ArrPlayerRaceInfo[i].FallJetCount = Room->Player[i]->FallJetCount;
			ArrPlayerRaceInfo[i].FlyJetCount = Room->Player[i]->FlyJetCount;
			ArrPlayerRaceInfo[i].RankGradeLevel = RankGradeLevel[Room->Player[i]->GradeLevel];
			PlayerNum++;
		}
	}
	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);
	//std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);

	if (first) {
		InsertBattleRecord(ArrPlayerRaceInfo, Room->MapID, 4);
	}
	BYTE* buf = new BYTE[8192]; if (!buf) { return; }
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result = 0;
	int TotalExp = 0;
	Write8(p, PlayerNum); //CurrentPlayerNum
	for (int i = 0; i < PlayerNum; i++)
	{ //RaceScore

		BYTE* pRaceScore = p;
		Write16(pRaceScore, 0); //len

		Write32(pRaceScore, ArrPlayerRaceInfo[i].Uin); //Uin
		Write32(pRaceScore, ArrPlayerRaceInfo[i].FinishTime); //FinTime
		Write32(pRaceScore, 0); //TP
		Write32(pRaceScore, 0); //MoneyInc		增加酷币
		Write32(pRaceScore, 0); //TotalMoney
		Write32(pRaceScore, 60 + 60 / (i + 1)); //ExpInc			增加经验

		Write32(pRaceScore, Client->Experience); //TotalExp

		Write8(pRaceScore, 10); // AwardNum
		// m_iSpecialAward[]
		//Write32(pRaceScore, 1); // m_iSpecialAward QQ网吧
		//Write32(pRaceScore, 2); // m_iSpecialAward 双倍经验
		Write32(pRaceScore, 3); // m_iSpecialAward 紫钻55
		//Write32(pRaceScore, 4); // m_iSpecialAward 好友加成
		//Write32(pRaceScore, 5); // m_iSpecialAward 装备加成
		Write32(pRaceScore, 6); // m_iSpecialAward 宠物加成
		Write32(pRaceScore, 7); // m_iSpecialAward 刷新纪录
		Write32(pRaceScore, 8); // m_iSpecialAward 金牌网吧
		//Write32(pRaceScore, 9); // m_iSpecialAward 蓝钻20
		//Write32(pRaceScore, 10); // m_iSpecialAward 雪球
		//Write32(pRaceScore, 11); // m_iSpecialAward 经验减半
		//Write32(pRaceScore, 12); // m_iSpecialAward 双倍酷比
		//Write32(pRaceScore, 13); // m_iSpecialAward 车队加成
		//Write32(pRaceScore, 14); // m_iSpecialAward 师徒加成
		//Write32(pRaceScore, 15); // m_iSpecialAward 挑战加成
		Write32(pRaceScore, 16); // m_iSpecialAward 活跃加成
		//Write32(pRaceScore, 17); // m_iSpecialAward 舞蹈加成
		//Write32(pRaceScore, 18); // m_iSpecialAward 网吧5
		//Write32(pRaceScore, 19); // m_iSpecialAward 网吧10
		//Write32(pRaceScore, 20); // m_iSpecialAward 网吧15
		//Write32(pRaceScore, 21); // m_iSpecialAward 网吧20
		//Write32(pRaceScore, 22); // m_iSpecialAward 会员20
		//Write32(pRaceScore, 23); // m_iSpecialAward 车队福利
		//Write32(pRaceScore, 24); // m_iSpecialAward 连续登录
		//Write32(pRaceScore, 26); // m_iSpecialAward 宠物经验
		Write32(pRaceScore, 26); // m_iSpecialAward 伴侣加成
		//Write32(pRaceScore, 28); // m_iSpecialAward 管家20
		//Write32(pRaceScore, 29); // m_iSpecialAward 黄钻加成
		Write32(pRaceScore, 30); // m_iSpecialAward 车神加成
		Write32(pRaceScore, 31); // m_iSpecialAward 皇族加成
		//Write32(pRaceScore, 32); // m_iSpecialAward 四倍经验
		//Write32(pRaceScore, 33); // m_iSpecialAward 精灵技能
		Write32(pRaceScore, 34); // m_iSpecialAward 车队贵族
		Write32(pRaceScore, 35); // m_iSpecialAward 情侣贵族
		//Write32(pRaceScore, 36); // m_iSpecialAward 金币加成
		//Write32(pRaceScore, 37); // m_iSpecialAward 天天升级
		//Write32(pRaceScore, 38); // m_iSpecialAward 勋章加成
		//Write32(pRaceScore, 39); // m_iSpecialAward 经验三倍
		//Write32(pRaceScore, 40); // m_iSpecialAward 经验四倍
		//Write32(pRaceScore, 41); // m_iSpecialAward 经验6倍
		//Write32(pRaceScore, 42); // m_iSpecialAward 经验8倍
		//Write32(pRaceScore, 48); // m_iSpecialAward 经验10倍
		//Write32(pRaceScore, 49); // m_iSpecialAward 经验12倍
		//Write32(pRaceScore, 50); // m_iSpecialAward 经验15倍

		Write32(pRaceScore, 0); //TeamWorkExpInc
		Write32(pRaceScore, 0); //PropPoint
		Write32(pRaceScore, 0); //PropPointAddExp
		Write32(pRaceScore, 0); //LuckyMatchPointInc
		Write32(pRaceScore, 0); //LuckyMatchPointTotal
		Write32(pRaceScore, 0); //LuckyMatchScoreInc
		Write32(pRaceScore, 0); //LuckyMatchScoreTotal
		Write32(pRaceScore, 0); //LuckMoneyInc
		Write32(pRaceScore, 0); //LuckMoneyTotal
		Write32(pRaceScore, 0); //GuildScoreInc

		Write8(pRaceScore, 0); //CrazyPropAchieveNum
		//m_aiCrazyPropAchieve[]

		Write32(pRaceScore, 0); //IncWlMatchScore
		Write32(pRaceScore, 0); //IncWlDegree
		Write8(pRaceScore, 0); //IncItemNumByWl


		Write32(pRaceScore, 0); //WlMutiplyCard
		Write32(pRaceScore, 0); //SkateCoinInc
		Write32(pRaceScore, 0); //SkateCoinTotal
		Write32(pRaceScore, 0); //SkateCoinHistoryTotal
		Write32(pRaceScore, 0); //TotalCoupons


		Write8(pRaceScore, 0); //ChallengeCheer


		Write32(pRaceScore, 0); //LoveValue
		Write32(pRaceScore, 0); //SkateCoinEmperorBonus
		Write32(pRaceScore, 0); //DetailRecordID

		Write8(pRaceScore, 0); //HasGangsterResult

		{ // EquippedActiveKartInfo
			BYTE* pEquippedActiveKartInfo = pRaceScore;
			Write16(pEquippedActiveKartInfo, 0); // len

			Write8(pEquippedActiveKartInfo, 1);	 // HaveActiveInfo
			Write32(pEquippedActiveKartInfo, Client->KartID); // KartID
			Write32(pEquippedActiveKartInfo, 10); // ActiveLevel

			len = pEquippedActiveKartInfo - pRaceScore;
			Set16(pRaceScore, (WORD)len);
			pRaceScore += len;
		}


		Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo


		Write8(pRaceScore, 0); //HaveSkatePropRaceInfo


		Write8(pRaceScore, 0); //IsNewBox


		Write8(pRaceScore, 0); //HaveArrestScoreInfo

		if (Client->TaskID == 0xFFFC && ArrPlayerRaceInfo[i].Uin == Client->Uin) {
			Write8(pRaceScore, 1); //HasRankedMatchInfo
			//for (size_t i = 0; i < 1; i++)
			{ //RankedMatchScore
				BYTE* pRankedMatchScore = pRaceScore;
				Write16(pRankedMatchScore, 0); //len

				{ //RankedMatchLastGradeInfo
					BYTE* pRankedMatchLastGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchLastGradeInfo, 0); //len

					Write32(pRankedMatchLastGradeInfo, RankGradeLevel[Client->GradeLevel]); //GradeLevel
					Write32(pRankedMatchLastGradeInfo, Client->ChildLevel); //ChildLevel
					Write32(pRankedMatchLastGradeInfo, Client->GradeScore); //GradeScore
					Write32(pRankedMatchLastGradeInfo, getMaxScorce(RankGradeLevel[Client->GradeLevel])); //MaxGradeScore
					Write32(pRankedMatchLastGradeInfo, 0); //TotalScore

					len = pRankedMatchLastGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				//处理排位增加分
				int RankAddScore = GetRankAddScore(i + 1);
				int FinishAddScore = 0;
				int GradeProtectAddScore = 0;
				int KillAllAddScore = 0;
				if (Client->FinishTime > 0) {
					//如果玩家完成比赛
					FinishAddScore = 1;
					int MyRankAdd = GetEquipedItemAdvanced(ArrPlayerRaceInfo[i].Uin);
					RankAddScore += MyRankAdd;

					//printf("________排位结算装备加成分数:%d\n", MyRankAdd);

				}
				if (Client->GradeLevel == 20 || Client->GradeLevel == 21 || Client->GradeLevel == 22) {
					if (RankAddScore + FinishAddScore < 0) {
						GradeProtectAddScore -= RankAddScore + FinishAddScore;
					}
				}
				int RankType = RankRaceFunc(Client, RankAddScore + FinishAddScore + GradeProtectAddScore + KillAllAddScore, i + 1);
				{ //RankedMatchGradeInfo
					BYTE* pRankedMatchGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchGradeInfo, 0); //len

					Write32(pRankedMatchGradeInfo, RankGradeLevel[Client->GradeLevel]); //GradeLevel
					Write32(pRankedMatchGradeInfo, Client->ChildLevel); //ChildLevel
					Write32(pRankedMatchGradeInfo, Client->GradeScore); //GradeScore
					Write32(pRankedMatchGradeInfo, getMaxScorce(RankGradeLevel[Client->GradeLevel])); //MaxGradeScore
					Write32(pRankedMatchGradeInfo, 0); //TotalScore

					len = pRankedMatchGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				{ //RankedMatchPromoInfo
					BYTE* pRankedMatchPromoInfo = pRankedMatchScore;
					Write16(pRankedMatchPromoInfo, 0); //len
					if (Client->CurrentPromotionRoundNums == 0) {
						Write8(pRankedMatchPromoInfo, 0); //PromotionMatch
					}
					else {
						Write8(pRankedMatchPromoInfo, RankType); //PromotionMatch
					}

					Write32(pRankedMatchPromoInfo, 5); //PromotionRoundNums
					Write32(pRankedMatchPromoInfo, 3); //PromotionSuccessRoundNums
					if (Client->CurrentPromotionWinRoundNums == 3) {
						Write32(pRankedMatchPromoInfo, 3); //PromotionAlreadySuccessRoundNums
					}
					else {
						Write32(pRankedMatchPromoInfo, 0); //PromotionAlreadySuccessRoundNums
					}


					Write32(pRankedMatchPromoInfo, GetPromotionRecordTag(Client->PromotionRecordTag, Client->CurrentPromotionRoundNums)); //PromotionRecordTag
					Write32(pRankedMatchPromoInfo, Client->CurrentPromotionRoundNums); //CurrentPromotionRoundNums
					if (Client->CurrentPromotionWinRoundNums == 3) {
						Write32(pRankedMatchPromoInfo, 0); //PromoFailedMinusScore
						Write32(pRankedMatchPromoInfo, 12); //PromoSuccAddScore
					}
					else {
						Write32(pRankedMatchPromoInfo, -4); //PromoFailedMinusScore
						//Write32(pRankedMatchPromoInfo, 12); //PromoSuccAddScore
					}

					Write8(pRankedMatchPromoInfo, 0); //PromoDirectly
					Write8(pRankedMatchPromoInfo, 0); //GradeNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //RankedMemoryNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //PromotionExtraScore
					Write8(pRankedMatchPromoInfo, 0); //PromtRaceFailedDefendFlag

					len = pRankedMatchPromoInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				if (Client->CurrentPromotionWinRoundNums == 3) {//晋级成功


					Client->PromotionRecordTag = 2;
					Client->PromotionMatch = 0;
					Client->CurrentPromotionRoundNums = 0;
					Client->CurrentPromotionWinRoundNums = 0;
					Client->CurrentPromotionLoseRoundNums = 0;
					RankAddScore = 0;
					FinishAddScore = 0;
					KillAllAddScore = 0;
					GradeProtectAddScore = 0;
					//PlayerDB_SetRankedInfo(Client);



				}
				else if (Client->CurrentPromotionLoseRoundNums == 3) {//晋级失败

					Client->PromotionRecordTag = 2;
					Client->PromotionMatch = 0;
					Client->CurrentPromotionRoundNums = 0;
					Client->CurrentPromotionWinRoundNums = 0;
					Client->CurrentPromotionLoseRoundNums = 0;
					RankAddScore = 0;
					FinishAddScore = 0;
					KillAllAddScore = 0;
					GradeProtectAddScore = 0;
					//PlayerDB_SetRankedInfo(Client);


				}
				{ //RankedMatchComputeInfo
					BYTE* pRankedMatchComputeInfo = pRankedMatchScore;
					Write16(pRankedMatchComputeInfo, 0); //len

					Write32(pRankedMatchComputeInfo, RankAddScore); //RankAddScore
					Write32(pRankedMatchComputeInfo, FinishAddScore); //FinishAddScore
					Write32(pRankedMatchComputeInfo, KillAllAddScore); //KillAllAddScore
					Write32(pRankedMatchComputeInfo, GradeProtectAddScore); //GradeProtectAddScore
					Write32(pRankedMatchComputeInfo, RankAddScore + FinishAddScore + GradeProtectAddScore + KillAllAddScore); //GradeAddScore
					Write32(pRankedMatchComputeInfo, 0); //ProtectAddScoreGradeLimit
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinLimit
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByFinish
					Write32(pRankedMatchComputeInfo, 0); //BanMapExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //TeamRankAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTeamRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTask
					Write8(pRankedMatchComputeInfo, 0); //UseDoubleScoreItem
					Write8(pRankedMatchComputeInfo, 0); //UserNotDecreaseItem
					Write8(pRankedMatchComputeInfo, 0); //FinishSeasonChallengeTaskOrNot
					Write32(pRankedMatchComputeInfo, 0); //FinishedSeasonChallengeTaskIndex
					Write32(pRankedMatchComputeInfo, 0); //SeasonChallengeTaskProtectAddScore
					Write8(pRankedMatchComputeInfo, 0); //NotDecreaseReason
					Write8(pRankedMatchComputeInfo, 0); //HaveSpeedKingInfo
					for (size_t i = 0; i < 0; i++)
					{ //RankedMatchSpeedKingInfos
						BYTE* pRankedMatchSpeedKingInfos = pRankedMatchComputeInfo;
						Write16(pRankedMatchSpeedKingInfos, 0); //len

						Write8(pRankedMatchSpeedKingInfos, 0); //WinOrNot
						Write32(pRankedMatchSpeedKingInfos, 0); //UiAwardSpeedKingEnergyItemNums
						Write32(pRankedMatchSpeedKingInfos, 0); //WeeklyAwardSpeedKingEnergyItemNums
						Write32(pRankedMatchSpeedKingInfos, 0); //WeeklyAwardSpeedKingEnergyItemLimitNums

						len = pRankedMatchSpeedKingInfos - pRankedMatchComputeInfo;
						Set16(pRankedMatchComputeInfo, (WORD)len);
						pRankedMatchComputeInfo += len;
					}
					Write8(pRankedMatchComputeInfo, 0); //HaveExtraComputeInfo
					for (size_t i = 0; i < 0; i++)
					{ //RankedMatchExtracComputeInfos
						BYTE* pRankedMatchExtracComputeInfos = pRankedMatchComputeInfo;
						Write16(pRankedMatchExtracComputeInfos, 0); //len

						Write32(pRankedMatchExtracComputeInfos, 0); //ExtraComputeType
						Write32(pRankedMatchExtracComputeInfos, 0); //AwardItemNums
						Write32(pRankedMatchExtracComputeInfos, 0); //WeekylyAwardItemNums
						Write32(pRankedMatchExtracComputeInfos, 0); //WeeklyAwardItemLimitNums
						Write8(pRankedMatchExtracComputeInfos, 0); //HaveGameLogicTask
						for (size_t i = 0; i < 0; i++)
						{ //RakedMatchGamelogicTaskInfo
							BYTE* pRakedMatchGamelogicTaskInfo = pRankedMatchExtracComputeInfos;
							Write16(pRakedMatchGamelogicTaskInfo, 0); //len

							Write32(pRakedMatchGamelogicTaskInfo, 0); //GameLogicTaskType
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValue
							Write8(pRakedMatchGamelogicTaskInfo, 0); //JudgeRule
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScore
							Write8(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRangeNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //FinishTask
							Write32(pRakedMatchGamelogicTaskInfo, 0); //ExtraFinishTaskAddScore

							len = pRakedMatchGamelogicTaskInfo - pRankedMatchExtracComputeInfos;
							Set16(pRankedMatchExtracComputeInfos, (WORD)len);
							pRankedMatchExtracComputeInfos += len;
						}
						Write8(pRankedMatchExtracComputeInfos, 0); //Win
						Write8(pRankedMatchExtracComputeInfos, 0); //NormalPlayerOrNot
						Write8(pRankedMatchExtracComputeInfos, 0); //LeadRolePlayerNums

						len = pRankedMatchExtracComputeInfos - pRankedMatchComputeInfo;
						Set16(pRankedMatchComputeInfo, (WORD)len);
						pRankedMatchComputeInfo += len;
					}
					Write32(pRankedMatchComputeInfo, 0); //SeasonNewMapAddScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeBaseScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeContiWinExtrScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeRegretDefeatScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeRespectableOpponentScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddCoin
					Write8(pRankedMatchComputeInfo, 0); //SpeedFlashAddFactoryCoin
					Write8(pRankedMatchComputeInfo, 0); //PinnacleBattleAddScore
					Write8(pRankedMatchComputeInfo, 0); //PromotionExtraScore
					Write32(pRankedMatchComputeInfo, 0); //SavedExtraScore
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraTaskID
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeType
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveEffectID

					len = pRankedMatchComputeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				Write8(pRankedMatchScore, 0); //HavePromotionExtraScoreInfo
				for (size_t i = 0; i < 0; i++)
				{ //PromotionExtraScoreInfo
					BYTE* pPromotionExtraScoreInfo = pRankedMatchScore;
					Write16(pPromotionExtraScoreInfo, 0); //len

					Write8(pPromotionExtraScoreInfo, 0); //PromotionMatch
					Write32(pPromotionExtraScoreInfo, 0); //PromotionRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionSuccessRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionAlreadySuccessRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionRecordTag
					Write32(pPromotionExtraScoreInfo, 0); //CurrentPromotionRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromoFailedMinusScore
					Write32(pPromotionExtraScoreInfo, 0); //PromoSuccAddScore
					Write8(pPromotionExtraScoreInfo, 0); //PromoDirectly
					Write8(pPromotionExtraScoreInfo, 0); //GradeNoNeedPromo
					Write8(pPromotionExtraScoreInfo, 0); //RankedMemoryNoNeedPromo
					Write8(pPromotionExtraScoreInfo, 0); //PromotionExtraScore
					Write8(pPromotionExtraScoreInfo, 0); //PromtRaceFailedDefendFlag

					len = pPromotionExtraScoreInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}

				len = pRankedMatchScore - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}
		}
		else {
			Write8(pRaceScore, 0); //HasRankedMatchInfo
			for (size_t i = 0; i < 0; i++)
			{ //RankedMatchScore
				BYTE* pRankedMatchScore = pRaceScore;
				Write16(pRankedMatchScore, 0); //len

				{ //RankedMatchLastGradeInfo
					BYTE* pRankedMatchLastGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchLastGradeInfo, 0); //len

					Write32(pRankedMatchLastGradeInfo, 0); //GradeLevel
					Write32(pRankedMatchLastGradeInfo, 0); //ChildLevel
					Write32(pRankedMatchLastGradeInfo, 0); //GradeScore
					Write32(pRankedMatchLastGradeInfo, 0); //MaxGradeScore
					Write32(pRankedMatchLastGradeInfo, 0); //TotalScore

					len = pRankedMatchLastGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				{ //RankedMatchGradeInfo
					BYTE* pRankedMatchGradeInfo = pRankedMatchScore;
					Write16(pRankedMatchGradeInfo, 0); //len

					Write32(pRankedMatchGradeInfo, 0); //GradeLevel
					Write32(pRankedMatchGradeInfo, 0); //ChildLevel
					Write32(pRankedMatchGradeInfo, 0); //GradeScore
					Write32(pRankedMatchGradeInfo, 0); //MaxGradeScore
					Write32(pRankedMatchGradeInfo, 0); //TotalScore

					len = pRankedMatchGradeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				{ //RankedMatchPromoInfo
					BYTE* pRankedMatchPromoInfo = pRankedMatchScore;
					Write16(pRankedMatchPromoInfo, 0); //len

					Write8(pRankedMatchPromoInfo, 0); //PromotionMatch
					Write32(pRankedMatchPromoInfo, 0); //PromotionRoundNums
					Write32(pRankedMatchPromoInfo, 0); //PromotionSuccessRoundNums
					Write32(pRankedMatchPromoInfo, 0); //PromotionAlreadySuccessRoundNums
					Write32(pRankedMatchPromoInfo, 0); //PromotionRecordTag
					Write32(pRankedMatchPromoInfo, 0); //CurrentPromotionRoundNums
					Write32(pRankedMatchPromoInfo, 0); //PromoFailedMinusScore
					Write32(pRankedMatchPromoInfo, 0); //PromoSuccAddScore
					Write8(pRankedMatchPromoInfo, 0); //PromoDirectly
					Write8(pRankedMatchPromoInfo, 0); //GradeNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //RankedMemoryNoNeedPromo
					Write8(pRankedMatchPromoInfo, 0); //PromotionExtraScore
					Write8(pRankedMatchPromoInfo, 0); //PromtRaceFailedDefendFlag

					len = pRankedMatchPromoInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				{ //RankedMatchComputeInfo
					BYTE* pRankedMatchComputeInfo = pRankedMatchScore;
					Write16(pRankedMatchComputeInfo, 0); //len

					Write32(pRankedMatchComputeInfo, 0); //RankAddScore
					Write32(pRankedMatchComputeInfo, 0); //FinishAddScore
					Write32(pRankedMatchComputeInfo, 0); //KillAllAddScore
					Write32(pRankedMatchComputeInfo, 0); //GradeProtectAddScore
					Write32(pRankedMatchComputeInfo, 0); //GradeAddScore
					Write32(pRankedMatchComputeInfo, 0); //ProtectAddScoreGradeLimit
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinNums
					Write32(pRankedMatchComputeInfo, 0); //WeeklyAwardRankCoinLimit
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByFinish
					Write32(pRankedMatchComputeInfo, 0); //BanMapExtraAddScore
					Write32(pRankedMatchComputeInfo, 0); //TeamRankAddScore
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTeamRank
					Write32(pRankedMatchComputeInfo, 0); //AwardRankCoinNumsByTask
					Write8(pRankedMatchComputeInfo, 0); //UseDoubleScoreItem
					Write8(pRankedMatchComputeInfo, 0); //UserNotDecreaseItem
					Write8(pRankedMatchComputeInfo, 0); //FinishSeasonChallengeTaskOrNot
					Write32(pRankedMatchComputeInfo, 0); //FinishedSeasonChallengeTaskIndex
					Write32(pRankedMatchComputeInfo, 0); //SeasonChallengeTaskProtectAddScore
					Write8(pRankedMatchComputeInfo, 0); //NotDecreaseReason
					Write8(pRankedMatchComputeInfo, 0); //HaveSpeedKingInfo
					for (size_t i = 0; i < 0; i++)
					{ //RankedMatchSpeedKingInfos
						BYTE* pRankedMatchSpeedKingInfos = pRankedMatchComputeInfo;
						Write16(pRankedMatchSpeedKingInfos, 0); //len

						Write8(pRankedMatchSpeedKingInfos, 0); //WinOrNot
						Write32(pRankedMatchSpeedKingInfos, 0); //UiAwardSpeedKingEnergyItemNums
						Write32(pRankedMatchSpeedKingInfos, 0); //WeeklyAwardSpeedKingEnergyItemNums
						Write32(pRankedMatchSpeedKingInfos, 0); //WeeklyAwardSpeedKingEnergyItemLimitNums

						len = pRankedMatchSpeedKingInfos - pRankedMatchComputeInfo;
						Set16(pRankedMatchComputeInfo, (WORD)len);
						pRankedMatchComputeInfo += len;
					}
					Write8(pRankedMatchComputeInfo, 0); //HaveExtraComputeInfo
					for (size_t i = 0; i < 0; i++)
					{ //RankedMatchExtracComputeInfos
						BYTE* pRankedMatchExtracComputeInfos = pRankedMatchComputeInfo;
						Write16(pRankedMatchExtracComputeInfos, 0); //len

						Write32(pRankedMatchExtracComputeInfos, 0); //ExtraComputeType
						Write32(pRankedMatchExtracComputeInfos, 0); //AwardItemNums
						Write32(pRankedMatchExtracComputeInfos, 0); //WeekylyAwardItemNums
						Write32(pRankedMatchExtracComputeInfos, 0); //WeeklyAwardItemLimitNums
						Write8(pRankedMatchExtracComputeInfos, 0); //HaveGameLogicTask
						for (size_t i = 0; i < 0; i++)
						{ //RakedMatchGamelogicTaskInfo
							BYTE* pRakedMatchGamelogicTaskInfo = pRankedMatchExtracComputeInfos;
							Write16(pRakedMatchGamelogicTaskInfo, 0); //len

							Write32(pRakedMatchGamelogicTaskInfo, 0); //GameLogicTaskType
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValue
							Write8(pRakedMatchGamelogicTaskInfo, 0); //JudgeRule
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScore
							Write8(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRangeNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreNum
							Write32(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreRange[]
							Write8(pRakedMatchGamelogicTaskInfo, 0); //FinishTask
							Write32(pRakedMatchGamelogicTaskInfo, 0); //ExtraFinishTaskAddScore

							len = pRakedMatchGamelogicTaskInfo - pRankedMatchExtracComputeInfos;
							Set16(pRankedMatchExtracComputeInfos, (WORD)len);
							pRankedMatchExtracComputeInfos += len;
						}
						Write8(pRankedMatchExtracComputeInfos, 0); //Win
						Write8(pRankedMatchExtracComputeInfos, 0); //NormalPlayerOrNot
						Write8(pRankedMatchExtracComputeInfos, 0); //LeadRolePlayerNums

						len = pRankedMatchExtracComputeInfos - pRankedMatchComputeInfo;
						Set16(pRankedMatchComputeInfo, (WORD)len);
						pRankedMatchComputeInfo += len;
					}
					Write32(pRankedMatchComputeInfo, 0); //SeasonNewMapAddScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeBaseScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeContiWinExtrScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeRegretDefeatScore
					Write8(pRankedMatchComputeInfo, 0); //SeasonChallengeRespectableOpponentScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeAddCoin
					Write8(pRankedMatchComputeInfo, 0); //SpeedFlashAddFactoryCoin
					Write8(pRankedMatchComputeInfo, 0); //PinnacleBattleAddScore
					Write8(pRankedMatchComputeInfo, 0); //PromotionExtraScore
					Write32(pRankedMatchComputeInfo, 0); //SavedExtraScore
					Write32(pRankedMatchComputeInfo, 0); //DailyExtraTaskID
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveAddScore
					Write8(pRankedMatchComputeInfo, 0); //SpeedGodChallengeType
					Write8(pRankedMatchComputeInfo, 0); //SuitActiveEffectID

					len = pRankedMatchComputeInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}
				Write8(pRankedMatchScore, 0); //HavePromotionExtraScoreInfo
				for (size_t i = 0; i < 0; i++)
				{ //PromotionExtraScoreInfo
					BYTE* pPromotionExtraScoreInfo = pRankedMatchScore;
					Write16(pPromotionExtraScoreInfo, 0); //len

					Write8(pPromotionExtraScoreInfo, 0); //PromotionMatch
					Write32(pPromotionExtraScoreInfo, 0); //PromotionRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionSuccessRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionAlreadySuccessRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromotionRecordTag
					Write32(pPromotionExtraScoreInfo, 0); //CurrentPromotionRoundNums
					Write32(pPromotionExtraScoreInfo, 0); //PromoFailedMinusScore
					Write32(pPromotionExtraScoreInfo, 0); //PromoSuccAddScore
					Write8(pPromotionExtraScoreInfo, 0); //PromoDirectly
					Write8(pPromotionExtraScoreInfo, 0); //GradeNoNeedPromo
					Write8(pPromotionExtraScoreInfo, 0); //RankedMemoryNoNeedPromo
					Write8(pPromotionExtraScoreInfo, 0); //PromotionExtraScore
					Write8(pPromotionExtraScoreInfo, 0); //PromtRaceFailedDefendFlag

					len = pPromotionExtraScoreInfo - pRankedMatchScore;
					Set16(pRankedMatchScore, (WORD)len);
					pRankedMatchScore += len;
				}

				len = pRankedMatchScore - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}
		}


		Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo

		Write8(pRaceScore, 0); //TeamID

		Write8(pRaceScore, 0); //HasRankedMatchArenaInfo


		Write32(pRaceScore, 0); //DistanceToEnd
		Write8(pRaceScore, 0); //ShortDistancWinPoint
		Write8(pRaceScore, 0); //Status


		Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo



		Write8(pRaceScore, 0); //ProfessionLicenseAwardNum


		{ //RaceResult
			BYTE* pRaceResult = pRaceScore;
			Write16(pRaceResult, 0); //len

			Write8(pRaceResult, 0); //PLExpPowerValid
			Write8(pRaceResult, 0); //PLHonorPowerValid
			Write8(pRaceResult, 0); //ExpMultiNum
			Write8(pRaceResult, 0); //HonorMultiNum

			len = pRaceResult - pRaceScore;
			Set16(pRaceScore, (WORD)len);
			pRaceScore += len;
		}

		Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo


		Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData


		len = pRaceScore - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //WinTeamID
	Write32(p, 0); //WinType
	Write32(p, 0); //AwardTime
	Write8(p, 0); //LuckyMatchResult
	Write8(p, 0); //LuckyMatchType


	Write8(p, 1); //PlayerNumber
	{ //HideTaskResult
		BYTE* pHideTaskResult = p;
		Write16(pHideTaskResult, 0); //len

		Write32(pHideTaskResult, Client->Uin); //Uin
		Write32(pHideTaskResult, 1000); //TaskId
		Write8(pHideTaskResult, 1); //HideTaskFinishResult

		len = pHideTaskResult - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //HasLadderMatchResult


	Write8(p, 0); //NeedFreshTutor
	Write8(p, 0); //hasMedalGameInfo
	//m_medalGameInfo[].m_curMedal

#ifndef ZingSpeed
	Write8(p, 0); //KickOffPlayerNumber


	Write8(p, 0); //EliminatedRacerNum


	Write8(p, 0); //TeamNum
	

	Write8(p, 0); //NPCRacerNum
	

	Write8(p, 0); //hasGameFrameInfo


	Write8(p, 0); //hasDesperateEscapeTrophyInfo
	

	Write8(p, 0); //HasGameStageInfo

#endif

	len = p - buf;
	SendToClient(Client, 513, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}
void NotifyFeedBackData(ClientNode* Client) //车手评价？
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	int A = 0;
	int B = 0;
	int C = 0;
	int D = 0;
	A = Client->DriftCount;
	B = Client->N2OGatherCount;
	C = Client->CollisionCount;
	D = (A * 4 + B * 5 + C * 8) / (4);
	if (D > 100)D = 100;
	{ //FeedBack
		BYTE* pFeedBack = p;
		Write16(pFeedBack, 0); //len

		Write32(pFeedBack, 1); //Rank
		Write8(pFeedBack, 1); //Level
		{ //CurRecord
			BYTE* pCurRecord = pFeedBack;
			Write16(pCurRecord, 0); //len

			Write32(pCurRecord, Client->MapID); //MapID
			Write32(pCurRecord, Client->FinishTime); //FinTime
			Write32(pCurRecord, Client->HighestSpeed); //HighestSpeed//最高速度
			Write32(pCurRecord, Client->DriftCount); //DriftCount//漂移次数
			Write32(pCurRecord, Client->N2OGatherCount); //N2OGatherCount//N2O收割次数
			Write32(pCurRecord, Client->CollisionCount); //CollisionCount //碰撞次数

			len = pCurRecord - pFeedBack;
			Set16(pFeedBack, (WORD)len);
			pFeedBack += len;
		}
		{ //BestRecord
			BYTE* pBestRecord = pFeedBack;
			Write16(pBestRecord, 0); //len

			Write32(pBestRecord, 0); //MapID
			Write32(pBestRecord, 0); //FinTime
			Write32(pBestRecord, 0); //HighestSpeed
			Write32(pBestRecord, 0); //DriftCount
			Write32(pBestRecord, 0); //N2OGatherCount
			Write32(pBestRecord, 0); //CollisionCount

			len = pBestRecord - pFeedBack;
			Set16(pFeedBack, (WORD)len);
			pFeedBack += len;
		}
		Write32(pFeedBack, 100); //GameEvaluation
		Write32(pFeedBack, D); //PlayerEvaluation //跑完图的得分
		Write32(pFeedBack, 100); //KartEvaluation
		Write32(pFeedBack, 0); //RefitTryOutIncTime
		Write8(pFeedBack, 0); //WeightNum
		Write32(pFeedBack, Client->Uin); //Uin
		Write32(pFeedBack, 1); //Rank
		Write8(pFeedBack, 0); //HaveGameLogicTask
		for (size_t i = 0; i < 0; i++)
		{ //RakedMatchGamelogicTaskInfo
			BYTE* pRakedMatchGamelogicTaskInfo = pFeedBack;
			Write16(pRakedMatchGamelogicTaskInfo, 0); //len

			Write32(pRakedMatchGamelogicTaskInfo, 0); //GameLogicTaskType
			Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValue
			Write8(pRakedMatchGamelogicTaskInfo, 0); //JudgeRule
			Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScore
			Write8(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRangeNum
			Write32(pRakedMatchGamelogicTaskInfo, 0); //GradeScoreRange[]
			Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueNum
			Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskFinishCondValueRange[]
			Write8(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreNum
			Write32(pRakedMatchGamelogicTaskInfo, 0); //TaskAddGradeScoreRange[]
			Write8(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreNum
			Write32(pRakedMatchGamelogicTaskInfo, 0); //FailedAddGradeScoreRange[]
			Write8(pRakedMatchGamelogicTaskInfo, 0); //FinishTask
			Write32(pRakedMatchGamelogicTaskInfo, 0); //ExtraFinishTaskAddScore

			len = pRakedMatchGamelogicTaskInfo - pFeedBack;
			Set16(pFeedBack, (WORD)len);
			pFeedBack += len;
		}

		len = pFeedBack - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //MapChallengeInfoNum
	for (size_t i = 0; i < 0; i++)
	{ //MapChallengeInfo
		BYTE* pMapChallengeInfo = p;
		Write16(pMapChallengeInfo, 0); //len

		Write8(pMapChallengeInfo, 0); //StarInfoNum
		for (size_t i = 0; i < 0; i++)
		{ //MapChallengeStarInfo
			BYTE* pMapChallengeStarInfo = pMapChallengeInfo;
			Write16(pMapChallengeStarInfo, 0); //len

			Write32(pMapChallengeStarInfo, 0); //Time
			Write8(pMapChallengeStarInfo, 0); //Status

			len = pMapChallengeStarInfo - pMapChallengeInfo;
			Set16(pMapChallengeInfo, (WORD)len);
			pMapChallengeInfo += len;
		}
		{ //AssessInfo
			BYTE* pAssessInfo = pMapChallengeInfo;
			Write16(pAssessInfo, 0); //len

			{ //MapChallenge_AssessInfo
				BYTE* pMapChallenge_AssessInfo = pAssessInfo;
				Write16(pMapChallenge_AssessInfo, 0); //len

				Write8(pMapChallenge_AssessInfo, 0); //Type
				Write16(pMapChallenge_AssessInfo, 0); //Count

				len = pMapChallenge_AssessInfo - pAssessInfo;
				Set16(pAssessInfo, (WORD)len);
				pAssessInfo += len;
			}
			Write8(pAssessInfo, 0); //Status
			Write16(pAssessInfo, 0); //MsgLen

			len = pAssessInfo - pMapChallengeInfo;
			Set16(pMapChallengeInfo, (WORD)len);
			pMapChallengeInfo += len;
		}
		Write32(pMapChallengeInfo, 0); //MapID

		len = pMapChallengeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 935, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

int begin_time;
int end_time;
bool istime() {
	// 获取当前时间
	std::time_t currentTime = std::time(nullptr);
	std::tm* currentTm = std::localtime(&currentTime);

	
	if (currentTm->tm_hour >= begin_time  && currentTm->tm_hour <= end_time) {
		return true;
	}

	return false;
}

//边境结算
void NotifyBorderRaceOver(ClientNode* Client, RoomNode* Room,bool first)
{
	PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	//PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	for (int i = 0; i < 6; i++)
	{
		PlayerRaceInfo tmp{};
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo[i].Uin = Room->Player[i]->Uin;
			//ArrPlayerRaceInfo[i].Round = room->Player[i]->Round;
			ArrPlayerRaceInfo[i].FinishTime = Room->Player[i]->FinishTime;

			ArrPlayerRaceInfo[i].kartid = Room->Player[i]->KartSkinID > 0 ? Room->Player[i]->KartSkinID : Room->Player[i]->KartID;

			ArrPlayerRaceInfo[i].HighestSpeed = Room->Player[i]->HighestSpeed;
			ArrPlayerRaceInfo[i].CollisionCount = Room->Player[i]->CollisionCount;
			ArrPlayerRaceInfo[i].N2OGatherCount = Room->Player[i]->N2OGatherCount;
			ArrPlayerRaceInfo[i].DriftCount = Room->Player[i]->DriftCount;
			ArrPlayerRaceInfo[i].SmallJetCount = Room->Player[i]->SmallJetCount;
			ArrPlayerRaceInfo[i].DoubleJetCount = Room->Player[i]->DoubleJetCount;
			ArrPlayerRaceInfo[i].FlyJetCount = Room->Player[i]->FlyJetCount;
			ArrPlayerRaceInfo[i].FallJetCount = Room->Player[i]->FallJetCount;
			ArrPlayerRaceInfo[i].RankGradeLevel = RankGradeLevel[Room->Player[i]->GradeLevel];
		}
	}

	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);

	if (first) {
		InsertBattleRecord(ArrPlayerRaceInfo, Room->MapID, 2);
	}
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int DoubleExperience = 1;
	int SuperMoneyCard1 = 0;
	int SuperMoneyCard2 = 0;
	int SuperMoneyCard3 = 0;
	int SuperMoneyCardMax = 0;
	int SuperMoneyCardID = 0;
	int GuildAdd = 1;
	int GuildVipAdd = 0;
	int NobleAdd = 0;
	int EmperorAdd = 0;
	int LoverVipAdd = 0;
	int EngageAdd = 0;
	int EngageAddSuperMoney = 0;

	int GardenAdd = 0;
	int GardenAddSuperMoney = 0;
	int GardenAddHonor = 0;
	if (Client->EngageUin != 0)
	{
		EngageAdd += 6;
		EngageAddSuperMoney += 500;
	}
	if (Client->GuildID != 0)
	{
		GuildAdd += 2;
	}
	if (Client->GuildVipPoint >= 30000)
	{
		GuildVipAdd += 6;
		if (Client->GuildVipPoint >= 60000)
		{
			GuildAdd += 2;
		}
	}
	if (Client->NoblePoint >= 30000)
	{
		NobleAdd += 500;
		if (Client->NoblePoint >= 60000)
		{
			NobleAdd += 500;
		}
	}
	if (Client->EmperorPoint >= 30000)
	{
		EmperorAdd += 1000;
		if (Client->EmperorPoint >= 60000)
		{
			EmperorAdd += 1000;
		}
	}
	if (Client->LoverVipPoint >= 60000)
	{
		LoverVipAdd += 1000;
	}
	if (Client->GardenPoint >= 30000)
	{
		GardenAdd += 6;
		if (Client->GardenPoint >= 60000)
		{
			GardenAddSuperMoney += 1000;
			GardenAddHonor += 10000;
		}
	}
	//查看是否有超级点券卡
	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[0].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard1 = SuperMoneyCard[0].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[1].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard2 = SuperMoneyCard[1].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[2].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard3 = SuperMoneyCard[2].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//取最大值
	SuperMoneyCardMax = SuperMoneyCard1 > SuperMoneyCard2 ? SuperMoneyCard1 : SuperMoneyCard2;
	SuperMoneyCardMax = SuperMoneyCardMax > SuperMoneyCard3 ? SuperMoneyCardMax : SuperMoneyCard3;
	if (SuperMoneyCardMax == SuperMoneyCard1)
	{
		SuperMoneyCardID = SuperMoneyCard[0].ItemID;

	}
	else if (SuperMoneyCardMax == SuperMoneyCard2)
	{
		SuperMoneyCardID = SuperMoneyCard[1].ItemID;

	}
	else if (SuperMoneyCardMax == SuperMoneyCard3)
	{
		SuperMoneyCardID = SuperMoneyCard[2].ItemID;
	}

	if (Client->DoubleExperience)
		DoubleExperience = 2;


	//先查防止内存数据出问题
	sql = "SELECT Experience,SuperMoney,TotalHonor FROM BaseInfo WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			Client->Experience = sqlite3_column_int(stmt, 0);
			Client->SuperMoney = sqlite3_column_int(stmt, 1);
			Client->TotalHonor = sqlite3_column_int(stmt, 2);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	if (Client->IsFinish == TRUE)
	{
		Client->Experience += (borderset[2] * DoubleExperience);//经验
		Client->SuperMoney += (borderset[3] + SuperMoneyCardMax + NobleAdd + EmperorAdd + LoverVipAdd + EngageAddSuperMoney + GardenAddSuperMoney);
		Client->TotalHonor += (borderset[1] * GuildAdd + GardenAddHonor);//荣誉 
		sql = "UPDATE BaseInfo SET Experience=?,SuperMoney=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Experience);
			sqlite3_bind_int(stmt, 2, Client->SuperMoney);
			sqlite3_bind_int(stmt, 3, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (SuperMoneyCardID)
		{
			NotifyUseItemResult2(Client, SuperMoneyCardID, 1);
		}

		if (Client->GuildID)
		{
			sql = "UPDATE GuildList SET Score=Score+?,Prosperity=Prosperity+? WHERE ID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 2, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 3, Client->GuildID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;

			sql = "UPDATE GuildInfo SET MemProsperity=MemProsperity+? WHERE Uin=? and GuildID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 2, Client->Uin);
				sqlite3_bind_int(stmt, 3, Client->GuildID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}

	}
	else
	{
		Client->TotalHonor += ((borderset[1] / 2) * GuildAdd + GardenAddHonor);
	}
	sql = "UPDATE BaseInfo SET TotalHonor=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->TotalHonor);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	 


	for (char i = 0; i < Room->CurrentPlayerNum; i++)
	{
		for (char i2 = 0; i2 < 6; i2++)
		{
			ClientNode* RoomClient = Room->Player[i2];
			if (RoomClient)
			{
				if (RoomClient->ranknumber == i && RoomClient->IsFinish == TRUE)
				{

					BYTE* pp = BorderOver;
					pp += 2;
					Write32(pp, RoomClient->Uin);
					Write32(pp, RoomClient->FinishTime); //FinTime
					pp += 4;
					Write32(pp, borderset[2] * DoubleExperience); //ExpInc
					Write32(pp, RoomClient->Experience); //TotalExp
					Write32(pp, borderset[3] + SuperMoneyCardMax + NobleAdd + EmperorAdd + LoverVipAdd + EngageAddSuperMoney + GardenAddSuperMoney); //SuperMoneyInc
					Write32(pp, RoomClient->SuperMoney); //TotalSuperMoney
					if (istime()) {
						Write32(pp, (borderset[1] * GuildAdd + GardenAddHonor) * 2); //PersonalHonor
					}
					else
						Write32(pp, borderset[1] * GuildAdd + GardenAddHonor);
					Write32(pp, RoomClient->TotalHonor); //TotalPersonalHonor
					Write32(pp, 0); //NationalHonor
					Write32(pp, 0); //TotalNationalHonor
					memcpy(p, BorderOver, 177);
					p += 177;

					break;
				}
				else
				{

					BYTE* pp = BorderOver;
					pp += 2;
					Write32(pp, RoomClient->Uin);
					Write32(pp, RoomClient->FinishTime); //FinTime
					pp += 4;
					Write32(pp, borderset[2] * DoubleExperience); //ExpInc
					Write32(pp, RoomClient->Experience); //TotalExp
					Write32(pp, borderset[3] + SuperMoneyCardMax + NobleAdd + EmperorAdd + LoverVipAdd + EngageAddSuperMoney + GardenAddSuperMoney); //SuperMoneyInc
					Write32(pp, RoomClient->SuperMoney); //TotalSuperMoney
					Write32(pp, borderset[1] * GuildAdd + GardenAddHonor); //PersonalHonor
					Write32(pp, RoomClient->TotalHonor); //TotalPersonalHonor
					Write32(pp, 0); //NationalHonor
					Write32(pp, 0); //TotalNationalHonor
					memcpy(p, BorderOver, 177);
					p += 177;

					break;
				}
			}
		}
	}
	memcpy(p, "\x00\x00\x42\x68\x00\x04\x00\x00\x00\x00", 10);
	p += 10;
	len = p - buf;
	SendToClient(Client, 542, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void NotifyBorderRaceOverNpc(ClientNode* Client, RoomNode* Room, bool first)
{
	PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	//PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	for (int i = 0; i < 6; i++)
	{
		PlayerRaceInfo tmp{};
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo[i].Uin = Room->Player[i]->Uin;
			//ArrPlayerRaceInfo[i].Round = room->Player[i]->Round;
			ArrPlayerRaceInfo[i].FinishTime = Room->Player[i]->FinishTime;

			ArrPlayerRaceInfo[i].kartid = Room->Player[i]->KartSkinID > 0 ? Room->Player[i]->KartSkinID : Room->Player[i]->KartID;

			ArrPlayerRaceInfo[i].HighestSpeed = Room->Player[i]->HighestSpeed;
			ArrPlayerRaceInfo[i].CollisionCount = Room->Player[i]->CollisionCount;
			ArrPlayerRaceInfo[i].N2OGatherCount = Room->Player[i]->N2OGatherCount;
			ArrPlayerRaceInfo[i].DriftCount = Room->Player[i]->DriftCount;
			ArrPlayerRaceInfo[i].SmallJetCount = Room->Player[i]->SmallJetCount;
			ArrPlayerRaceInfo[i].DoubleJetCount = Room->Player[i]->DoubleJetCount;
			ArrPlayerRaceInfo[i].FlyJetCount = Room->Player[i]->FlyJetCount;
			ArrPlayerRaceInfo[i].FallJetCount = Room->Player[i]->FallJetCount;
			ArrPlayerRaceInfo[i].RankGradeLevel = RankGradeLevel[Room->Player[i]->GradeLevel];
		}
	}

	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);

	if (first) {
		InsertBattleRecord(ArrPlayerRaceInfo, Room->MapID, 2);
	}
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int DoubleExperience = 1;
	int SuperMoneyCard1 = 0;
	int SuperMoneyCard2 = 0;
	int SuperMoneyCard3 = 0;
	int SuperMoneyCardMax = 0;
	int SuperMoneyCardID = 0;
	int GuildAdd = 1;
	int GuildVipAdd = 0;
	int NobleAdd = 0;
	int EmperorAdd = 0;
	int LoverVipAdd = 0;
	int EngageAdd = 0;
	int EngageAddSuperMoney = 0;

	int GardenAdd = 0;
	int GardenAddSuperMoney = 0;
	int GardenAddHonor = 0;
	if (Client->EngageUin != 0)
	{
		EngageAdd += 6;
		EngageAddSuperMoney += 500;
	}
	if (Client->GuildID != 0)
	{
		GuildAdd += 2;
	}
	if (Client->GuildVipPoint >= 30000)
	{
		GuildVipAdd += 6;
		if (Client->GuildVipPoint >= 60000)
		{
			GuildAdd += 2;
		}
	}
	if (Client->NoblePoint >= 30000)
	{
		NobleAdd += 500;
		if (Client->NoblePoint >= 60000)
		{
			NobleAdd += 500;
		}
	}
	if (Client->EmperorPoint >= 30000)
	{
		EmperorAdd += 1000;
		if (Client->EmperorPoint >= 60000)
		{
			EmperorAdd += 1000;
		}
	}
	if (Client->LoverVipPoint >= 60000)
	{
		LoverVipAdd += 1000;
	}
	if (Client->GardenPoint >= 30000)
	{
		GardenAdd += 6;
		if (Client->GardenPoint >= 60000)
		{
			GardenAddSuperMoney += 1000;
			GardenAddHonor += 10000;
		}
	}
	//查看是否有超级点券卡
	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[0].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard1 = SuperMoneyCard[0].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[1].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard2 = SuperMoneyCard[1].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperMoneyCard[2].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperMoneyCard3 = SuperMoneyCard[2].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//取最大值
	SuperMoneyCardMax = SuperMoneyCard1 > SuperMoneyCard2 ? SuperMoneyCard1 : SuperMoneyCard2;
	SuperMoneyCardMax = SuperMoneyCardMax > SuperMoneyCard3 ? SuperMoneyCardMax : SuperMoneyCard3;
	if (SuperMoneyCardMax == SuperMoneyCard1)
	{
		SuperMoneyCardID = SuperMoneyCard[0].ItemID;

	}
	else if (SuperMoneyCardMax == SuperMoneyCard2)
	{
		SuperMoneyCardID = SuperMoneyCard[1].ItemID;

	}
	else if (SuperMoneyCardMax == SuperMoneyCard3)
	{
		SuperMoneyCardID = SuperMoneyCard[2].ItemID;
	}

	if (Client->DoubleExperience)
		DoubleExperience = 2;
	//边境结算

	//先查防止内存数据出问题
	sql = "SELECT Experience,SuperMoney,TotalHonor FROM BaseInfo WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			Client->Experience = sqlite3_column_int(stmt, 0);
			Client->SuperMoney = sqlite3_column_int(stmt, 1);
			Client->TotalHonor = sqlite3_column_int(stmt, 2);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	if (Client->IsFinish == TRUE)
	{
		Client->Experience += (borderset[2] * DoubleExperience);//经验
		Client->SuperMoney += (borderset[3] + SuperMoneyCardMax + NobleAdd + EmperorAdd + LoverVipAdd + EngageAddSuperMoney + GardenAddSuperMoney);
		Client->TotalHonor += (borderset[1] * GuildAdd + GardenAddHonor);//荣誉 
		sql = "UPDATE BaseInfo SET Experience=?,SuperMoney=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Experience);
			sqlite3_bind_int(stmt, 2, Client->SuperMoney);
			sqlite3_bind_int(stmt, 3, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (SuperMoneyCardID)
		{
			NotifyUseItemResult2(Client, SuperMoneyCardID, 1);
		}

		if (Client->GuildID)
		{
			sql = "UPDATE GuildList SET Score=Score+?,Prosperity=Prosperity+? WHERE ID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 2, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 3, Client->GuildID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;

			sql = "UPDATE GuildInfo SET MemProsperity=MemProsperity+? WHERE Uin=? and GuildID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, EngageAdd + GuildVipAdd + GardenAdd + 6);
				sqlite3_bind_int(stmt, 2, Client->Uin);
				sqlite3_bind_int(stmt, 3, Client->GuildID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}

	}
	else
	{
		Client->TotalHonor += ((borderset[1] / 2) * GuildAdd + GardenAddHonor);
	}
	sql = "UPDATE BaseInfo SET TotalHonor=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->TotalHonor);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

	for (char i2 = 0; i2 < 1; i2++)
	{
		ClientNode* RoomClient = Room->Player[i2];
		if (RoomClient) {
			BYTE* pp = BorderOver;
			pp += 2;
			Write32(pp, RoomClient->Uin);
			Write32(pp, RoomClient->FinishTime); //FinTime
			pp += 4;
			Write32(pp, borderset[2] * DoubleExperience); //ExpInc
			Write32(pp, RoomClient->Experience); //TotalExp
			Write32(pp, borderset[3] + SuperMoneyCardMax + NobleAdd + EmperorAdd + LoverVipAdd + EngageAddSuperMoney + GardenAddSuperMoney); //SuperMoneyInc
			Write32(pp, RoomClient->SuperMoney); //TotalSuperMoney
			Write32(pp, borderset[1] * GuildAdd + GardenAddHonor); //PersonalHonor
			Write32(pp, RoomClient->TotalHonor); //TotalPersonalHonor
			Write32(pp, 0); //NationalHonor
			Write32(pp, 0); //TotalNationalHonor
			memcpy(p, BorderOver, 177);
			p += 177;
		}
	}

	for (char i = 0; i < 1; i++)
	{
		//ClientNode* RoomClient = Room->Player[i];
		if (Client)
		{
			if (Client->IsFinish == FALSE)
			{
				BYTE* pp = BorderOver;
				pp += 2;
				Write32(pp, Client->Uin);
				Write32(pp, -1); //FinTime
				pp += 4;
				Write32(pp, 0); //ExpInc
				Write32(pp, Client->Experience); //TotalExp
				Write32(pp, 0); //SuperMoneyInc
				Write32(pp, Client->SuperMoney); //TotalSuperMoney
				Write32(pp, 0); //PersonalHonor
				Write32(pp, Client->TotalHonor); //TotalPersonalHonor
				Write32(pp, 0); //NationalHonor
				Write32(pp, 0); //TotalNationalHonor
				memcpy(p, BorderOver, 177);
				p += 177;
			}
		}
	}
	memcpy(p, "\x00\x00\x42\x68\x00\x04\x00\x00\x00\x00", 10);
	p += 10;
	len = p - buf;
	SendToClient(Client, 542, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


//人机结算
void NotifyRaceOverAndNpc(ClientNode* Client, RoomNode*Room,bool first)
{
	PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	//PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	for (int i = 0; i < 6; i++)
	{
		PlayerRaceInfo tmp{};
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo[i].Uin = Room->Player[i]->Uin;
			//ArrPlayerRaceInfo[i].Round = room->Player[i]->Round;
			ArrPlayerRaceInfo[i].FinishTime = Room->Player[i]->FinishTime;

			ArrPlayerRaceInfo[i].kartid = Room->Player[i]->KartSkinID > 0 ? Room->Player[i]->KartSkinID : Room->Player[i]->KartID;

			ArrPlayerRaceInfo[i].HighestSpeed = Room->Player[i]->HighestSpeed;
			ArrPlayerRaceInfo[i].CollisionCount = Room->Player[i]->CollisionCount;
			ArrPlayerRaceInfo[i].N2OGatherCount = Room->Player[i]->N2OGatherCount;
			ArrPlayerRaceInfo[i].DriftCount = Room->Player[i]->DriftCount;
			ArrPlayerRaceInfo[i].SmallJetCount = Room->Player[i]->SmallJetCount;
			ArrPlayerRaceInfo[i].DoubleJetCount = Room->Player[i]->DoubleJetCount;
			ArrPlayerRaceInfo[i].FlyJetCount = Room->Player[i]->FlyJetCount;
			ArrPlayerRaceInfo[i].FallJetCount = Room->Player[i]->FallJetCount;
			ArrPlayerRaceInfo[i].RankGradeLevel = RankGradeLevel[Room->Player[i]->GradeLevel];
		}
	}

	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);

	if (first) {
		InsertBattleRecord(ArrPlayerRaceInfo, Room->MapID, 0);
	}

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	Client->Experience += 25000;//+10000经验
	Client->Money += 1000;//+1000酷比
	sql = "UPDATE BaseInfo SET Experience=?,Money=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Experience);
		sqlite3_bind_int(stmt, 2, Client->Money);
		sqlite3_bind_int(stmt, 3, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//人机没有计时，不能用FinishTime排名
	Client->NpcFinishInfo[0].FinishTime = Client->FinishTime;
	Client->NpcFinishInfo[0].IsFinish = Client->IsFinish;
	Client->NpcFinishInfo[0].ranknumber = Client->ranknumber;
	Client->NpcFinishInfo[0].NpcID = Client->Uin;
	Client->NpcFinishInfo[0].Experience = Client->Experience;
	Client->NpcFinishInfo[0].Money = Client->Money;
	char playernum = 0;
	BYTE* PlayerNum = p;
	Write8(p, 0); //CurrentPlayerNum
	for (char i = 0; i < 6; i++)
	{
		for (char i2 = 0; i2 < 6; i2++)
		{
			NpcRacerFinishInfo NpcRacer = Client->NpcFinishInfo[i2];
			if (NpcRacer.ranknumber == i && NpcRacer.IsFinish == TRUE)//完成 
			{ //RaceScore
				playernum++;
				BYTE* pRaceScore = p;
				Write16(pRaceScore, 0); //len

				Write32(pRaceScore, NpcRacer.NpcID); //Uin
				Write32(pRaceScore, NpcRacer.FinishTime); //FinTime
				Write32(pRaceScore, 0); //TP
				Write32(pRaceScore, 1000); //MoneyInc
				Write32(pRaceScore, NpcRacer.Money); //TotalMoney
				Write32(pRaceScore, 10000); //ExpInc
				Write32(pRaceScore, NpcRacer.Experience); //TotalExp

				//Write8(pRaceScore, 0); //AwardNum
				//m_iSpecialAward[]
				memcpy(pRaceScore, "\x0a\x00\x00\x00\x03\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x08\x00\x00\x00\x10\x00\x00\x00\x1a\x00\x00\x00\x1e\x00\x00\x00\x1f\x00\x00\x00\x22\x00\x00\x00\x23", 41);
				pRaceScore += 41;
				Write32(pRaceScore, 0); //TeamWorkExpInc
				Write32(pRaceScore, 0); //PropPoint
				Write32(pRaceScore, 0); //PropPointAddExp
				Write32(pRaceScore, 0); //LuckyMatchPointInc
				Write32(pRaceScore, 0); //LuckyMatchPointTotal
				Write32(pRaceScore, 0); //LuckyMatchScoreInc
				Write32(pRaceScore, 0); //LuckyMatchScoreTotal
				Write32(pRaceScore, 0); //LuckMoneyInc
				Write32(pRaceScore, 0); //LuckMoneyTotal
				Write32(pRaceScore, 0); //GuildScoreInc

				Write8(pRaceScore, 0); //CrazyPropAchieveNum
				//m_aiCrazyPropAchieve[]

				Write32(pRaceScore, 0); //IncWlMatchScore
				Write32(pRaceScore, 0); //IncWlDegree
				Write8(pRaceScore, 0); //IncItemNumByWl


				Write32(pRaceScore, 0); //WlMutiplyCard
				Write32(pRaceScore, 0); //SkateCoinInc
				Write32(pRaceScore, 0); //SkateCoinTotal
				Write32(pRaceScore, 0); //SkateCoinHistoryTotal
				Write32(pRaceScore, 0); //TotalCoupons


				Write8(pRaceScore, 0); //ChallengeCheer


				Write32(pRaceScore, 0); //LoveValue
				Write32(pRaceScore, 0); //SkateCoinEmperorBonus
				Write32(pRaceScore, 0); //DetailRecordID

				Write8(pRaceScore, 0); //HasGangsterResult


				{ //EquippedActiveKartInfo
					BYTE* pEquippedActiveKartInfo = pRaceScore;
					Write16(pEquippedActiveKartInfo, 0); //len

					Write8(pEquippedActiveKartInfo, 0); //HaveActiveInfo
					Write32(pEquippedActiveKartInfo, 0); //KartID
					Write32(pEquippedActiveKartInfo, 0); //ActiveLevel

					len = pEquippedActiveKartInfo - pRaceScore;
					Set16(pRaceScore, (WORD)len);
					pRaceScore += len;
				}


				Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo

				Write8(pRaceScore, 0); //HaveSkatePropRaceInfo


				Write8(pRaceScore, 0); //IsNewBox


				Write8(pRaceScore, 0); //HaveArrestScoreInfo

				Write8(pRaceScore, 0); //HasRankedMatchInfo


				Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo

				Write8(pRaceScore, 0); //TeamID

				Write8(pRaceScore, 0); //HasRankedMatchArenaInfo



				Write32(pRaceScore, 0); //DistanceToEnd
				Write8(pRaceScore, 0); //ShortDistancWinPoint
				Write8(pRaceScore, 0); //Status


				Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo



				Write8(pRaceScore, 1); //ProfessionLicenseAwardNum 职业生涯增长


				{ //RaceResult
					BYTE* pRaceResult = pRaceScore;
					Write16(pRaceResult, 0); //len

					Write8(pRaceResult, 0); //PLExpPowerValid
					Write8(pRaceResult, 0); //PLHonorPowerValid
					Write8(pRaceResult, 0); //ExpMultiNum
					Write8(pRaceResult, 0); //HonorMultiNum

					len = pRaceResult - pRaceScore;
					Set16(pRaceScore, (WORD)len);
					pRaceScore += len;
				}

				Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo


				Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData


				len = pRaceScore - p;
				Set16(p, (WORD)len);
				p += len;
				break;
			}
		}
	}
	for (char i = 0; i < 6; i++)
	{
		NpcRacerFinishInfo NpcRacer = Client->NpcFinishInfo[i];
		if (NpcRacer.IsFinish == FALSE)//未完成
		{ //RaceScore
			playernum++;
			BYTE* pRaceScore = p;
			Write16(pRaceScore, 0); //len

			Write32(pRaceScore, NpcRacer.NpcID); //Uin
			Write32(pRaceScore, -1); //FinTime
			Write32(pRaceScore, 0); //TP
			Write32(pRaceScore, 1000); //MoneyInc
			Write32(pRaceScore, NpcRacer.Money); //TotalMoney
			Write32(pRaceScore, 10000); //ExpInc
			Write32(pRaceScore, NpcRacer.Experience); //TotalExp

			//Write8(pRaceScore, 0); //AwardNum
			//m_iSpecialAward[]
			memcpy(pRaceScore, "\x0a\x00\x00\x00\x03\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x08\x00\x00\x00\x10\x00\x00\x00\x1a\x00\x00\x00\x1e\x00\x00\x00\x1f\x00\x00\x00\x22\x00\x00\x00\x23", 41);
			pRaceScore += 41;
			Write32(pRaceScore, 0); //TeamWorkExpInc
			Write32(pRaceScore, 0); //PropPoint
			Write32(pRaceScore, 0); //PropPointAddExp
			Write32(pRaceScore, 0); //LuckyMatchPointInc
			Write32(pRaceScore, 0); //LuckyMatchPointTotal
			Write32(pRaceScore, 0); //LuckyMatchScoreInc
			Write32(pRaceScore, 0); //LuckyMatchScoreTotal
			Write32(pRaceScore, 0); //LuckMoneyInc
			Write32(pRaceScore, 0); //LuckMoneyTotal
			Write32(pRaceScore, 0); //GuildScoreInc

			Write8(pRaceScore, 0); //CrazyPropAchieveNum
			//m_aiCrazyPropAchieve[]

			Write32(pRaceScore, 0); //IncWlMatchScore
			Write32(pRaceScore, 0); //IncWlDegree
			Write8(pRaceScore, 0); //IncItemNumByWl


			Write32(pRaceScore, 0); //WlMutiplyCard
			Write32(pRaceScore, 0); //SkateCoinInc
			Write32(pRaceScore, 0); //SkateCoinTotal
			Write32(pRaceScore, 0); //SkateCoinHistoryTotal
			Write32(pRaceScore, 0); //TotalCoupons


			Write8(pRaceScore, 0); //ChallengeCheer


			Write32(pRaceScore, 0); //LoveValue
			Write32(pRaceScore, 0); //SkateCoinEmperorBonus
			Write32(pRaceScore, 0); //DetailRecordID

			Write8(pRaceScore, 0); //HasGangsterResult


			{ //EquippedActiveKartInfo
				BYTE* pEquippedActiveKartInfo = pRaceScore;
				Write16(pEquippedActiveKartInfo, 0); //len

				Write8(pEquippedActiveKartInfo, 0); //HaveActiveInfo
				Write32(pEquippedActiveKartInfo, 0); //KartID
				Write32(pEquippedActiveKartInfo, 0); //ActiveLevel

				len = pEquippedActiveKartInfo - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}


			Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo

			Write8(pRaceScore, 0); //HaveSkatePropRaceInfo


			Write8(pRaceScore, 0); //IsNewBox


			Write8(pRaceScore, 0); //HaveArrestScoreInfo

			Write8(pRaceScore, 0); //HasRankedMatchInfo


			Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo

			Write8(pRaceScore, 0); //TeamID

			Write8(pRaceScore, 0); //HasRankedMatchArenaInfo



			Write32(pRaceScore, 0); //DistanceToEnd
			Write8(pRaceScore, 0); //ShortDistancWinPoint
			Write8(pRaceScore, 0); //Status


			Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo



			Write8(pRaceScore, 0); //ProfessionLicenseAwardNum 职业生涯增长


			{ //RaceResult
				BYTE* pRaceResult = pRaceScore;
				Write16(pRaceResult, 0); //len

				Write8(pRaceResult, 0); //PLExpPowerValid
				Write8(pRaceResult, 0); //PLHonorPowerValid
				Write8(pRaceResult, 0); //ExpMultiNum
				Write8(pRaceResult, 0); //HonorMultiNum

				len = pRaceResult - pRaceScore;
				Set16(pRaceScore, (WORD)len);
				pRaceScore += len;
			}

			Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo


			Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData


			len = pRaceScore - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	Set8(PlayerNum, playernum);
	Write8(p, 0); //WinTeamID
	Write32(p, 0); //WinType
	Write32(p, 0); //AwardTime
	Write8(p, 0); //LuckyMatchResult
	Write8(p, 0); //LuckyMatchType


	Write8(p, 1); //PlayerNumber
	{ //HideTaskResult
		BYTE* pHideTaskResult = p;
		Write16(pHideTaskResult, 0); //len

		Write32(pHideTaskResult, Client->Uin); //Uin
		Write32(pHideTaskResult, 0); //TaskId
		Write8(pHideTaskResult, 0); //HideTaskFinishResult

		len = pHideTaskResult - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //HasLadderMatchResult
	Write8(p, 0); //NeedFreshTutor
	Write8(p, 0); //hasMedalGameInfo


#ifndef ZingSpeed
	Write8(p, 0); //KickOffPlayerNumber
	Write8(p, 0); //EliminatedRacerNum
	Write8(p, 0); //TeamNum
	Write8(p, 0); //NPCRacerNum

	Write8(p, 0); //hasGameFrameInfo
	Write8(p, 0); //hasDesperateEscapeTrophyInfo
	Write8(p, 0); //HasGameStageInfo
#endif

	len = p - buf;
	SendToClient(Client, 513, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);


}

void WINAPI OnBorderCountDown(RoomNode* Room)
{
	bool first = true;
	for (char i = 0; i < 6; i++)
	{
		
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient->TaskID == 0xFFFD && Borderset[0] == 1 && Borderset[1] == 1) 
			{  
				NotifyBorderRaceOverNpc(RoomClient, Room, first); //边境人机结算 
				//NotifyBorderRaceOver(RoomClient, Room, first); 
			}
			else if (RoomClient->TaskID == 0xFFFD)
			{
				NotifyBorderRaceOver(RoomClient, Room, first);

			}
			else if (RoomClient->TaskID == 0xFFFC)
			{
				NotifyRankedRaceOver(RoomClient, Room, first);
				PlayerDB_SetRankedInfo(RoomClient); 
				NotifyRankedMatchSeasonInfo(RoomClient, RoomClient->Uin);//通知排位等级
			}
			else if (RoomClient->TaskID == 0xFFFB)
			{
				NotifyRaceOverAndNpc(RoomClient,Room,first);//人机匹配
			}
			//NotifyRaceOverAndNpc(RoomClient);
			first = false;
		}
	}
	CreateRoomTimer(Room, 16000, OnBorderCountDown2);
}


std::mt19937 globalGen(static_cast<unsigned int>(std::time(nullptr)));
std::uniform_int_distribution<DWORD> globalDis(0, LoadedItemIDs2.size() - 1);

void initGlobalRandomGenerator(int minRange = 0, int maxRange = -1) {
	// 使用当前时间（以秒为单位自1970年1月1日以来的时间）作为种子
	unsigned int seed = static_cast<unsigned int>(std::time(nullptr));
	globalGen.seed(seed); 
	if (maxRange == -1) { 
		// 如果没传入合适的最大范围参数，自动根据 LoadedItemIDs 大小设置范围
		maxRange = LoadedItemIDs2.size() - 1;
	}
	globalDis = std::uniform_int_distribution<DWORD>(minRange, maxRange); 
}

//char NPCFlag = 0;
//房间加载
int carid;
void NotifyGameBegin(ClientNode* Client, ClientNode* Player[], RoomNode* Room)
{
	char FilePath[MAX_PATH];


	ClientNode* Players[6];
	char CurrentPlayers = 0;
	if (Player)
	{
		for (char i = 0; i < 6; i++)
		{
			if (Player[i])
			{
				Players[CurrentPlayers] = Player[i];
				CurrentPlayers++;
			}
		}
	}
	else
	{
		Players[0] = Client;
		CurrentPlayers = 1;
	}

	BYTE buf[81920]; BYTE* p = buf; size_t len;

	//Write32(p, 8000); //NormalLoadTime
	Write32(p, 8000); //NormalLoadTime 设置大一点防止有些模型加载不出来
	Write32(p, Client->MapID); //MapID
	//MapHash[]
	memset(p, 0, 32);
	p += 32;

	Write32(p, Client->GameID); //GameID
	Write32(p, (DWORD)time(nullptr)); //Seed

	Write8(p, CurrentPlayers);
	//m_aunRaceTrackOrders[MAX_MUCH_SEATNUMINROOM]
	int* aRaceTrackOrders = (int*)p;
	for (char i = 0; i < MAX_MUCH_SEATNUMINROOM; i++)
	{
		Write32(p, 0);
	}
	//起跑线并排的玩家
	int index[] = { 2,3,1,4,0,5 };
	for (char i = 0; i < CurrentPlayers; i++)
	{
		Set32((BYTE*)&aRaceTrackOrders[index[i]], Players[i]->Uin);
	}


	Write16(p, Client->TotalRound); //TotalMapRound
	Write32(p, 0); //PropUpdateInterval
	Write32(p, PlayerDB_GetMapRecord(Client->Uin, Client->MapID, Client)); //Record


	Write8(p, 0); //NianShouTypeNum


	Write8(p, CurrentPlayers); //SyncCarNum


	for (char i = 0; i < CurrentPlayers; i++)
	{
		BYTE* pSyncCar = p;
		Write16(pSyncCar, 0); // len

		Write32(pSyncCar, Players[i]->Uin); // PlayerUin

		if (Room->Israce == 2) //随机赛车
		{
			if (Room->RaceMode2PlayerCarIDs.size() < CurrentPlayers) {  
				
				auto randomIndex = globalDis(globalGen) % LoadedItemIDs2.size();
				DWORD randomCarID = LoadedItemIDs2[randomIndex];
				Room->RaceMode2PlayerCarIDs.push_back(randomCarID); 
			}
		
			Write32(pSyncCar, Room->RaceMode2PlayerCarIDs[i]);
		}
		else if (Players[i] == Client)
		{
			Write32(pSyncCar, Players[i]->KartID);
		}
		else 
			if (Room->Israce == 0) 
			{
				if (Players[i]->KartSkinID != 0)
				{
					Write32(pSyncCar, Players[i]->KartSkinID);
				}
				else
				{
					Write32(pSyncCar, Players[i]->KartID);
				}
			}
			else // 比赛模式，将玩家赛车写为板车 新手赛车
			{
				Write32(pSyncCar, carid);
			}
	

		Write8(pSyncCar, 0); // HasStoneInfo  

		len = pSyncCar - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 1); //ReportDataFlag

	typedef struct MapCheckDivInfo // MapCheckDivInfo
	{
		USHORT BeginIdx;
		USHORT EndIdx;
	}*LPREFITITEMWEIGHTTYPE;
	const static MapCheckDivInfo MapCheckDivInfoCfg[] =
	{
		//MapCheckDivInfo 地图检查分区信息
		{1,10},
		{11,18},
		{31,35},
		{46,49},
		{61,68},
	};

	constexpr unsigned char CheckDataNum = sizeof(MapCheckDivInfoCfg) / sizeof(MapCheckDivInfoCfg[0]); //
	Write8(p, CheckDataNum); //CheckDataNum

	for (UCHAR i = 0; i < CheckDataNum; i++)
	{ //MapCheckDiv
		BYTE* pMapCheckDiv = p;
		Write16(pMapCheckDiv, 0); //len

		Write16(pMapCheckDiv, MapCheckDivInfoCfg[i].BeginIdx); //BeginIdx
		Write16(pMapCheckDiv, MapCheckDivInfoCfg[i].EndIdx); //EndIdx

		len = pMapCheckDiv - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //P2PMode
	Write8(p, 0); //TcpFrequence

	const static unsigned char acMultiInfo[] = {
		0,0,0,0,102,11,206,123,101,1,244,2,1,1,1,102,11,206,123,18,253,16,172,6,0,97,
		244,130,96,16,1,79,4,252,184,73,221,128,57,18,14,224,70,49,42,70,7,33,200,169
	};
	constexpr unsigned char MultiInfoLen = sizeof(acMultiInfo) / sizeof(acMultiInfo[0]); //

	Write8(p, MultiInfoLen); //MultiInfoLen
	memset(p, 0, MultiInfoLen);
	memcpy(p, acMultiInfo, MultiInfoLen);
	p += MultiInfoLen;

	Write8(p, 1); //FeedBackEnabled 启用反馈  这里是玩家双喷 什么技巧的提示 1是开启 0是关闭


	const static USHORT SpeedSectionLowerBoundCfg[] =
	{

		295,306,317,328,339,350,360,375,
	};
	constexpr unsigned char SpeedSectionNum = sizeof(SpeedSectionLowerBoundCfg) / sizeof(SpeedSectionLowerBoundCfg[0]); //

	Write8(p, SpeedSectionNum); //SpeedSectionNum

	for (UCHAR i = 0; i < SpeedSectionNum; i++) {
		Write16(p, SpeedSectionLowerBoundCfg[i]); //SpeedSectionLowerBound[]
	}

	const static USHORT NormalSpeedSectionLowerBoundCfg[] =
	{

		200,220,240,260,280,300,320,340,
	};
	constexpr unsigned char NormalSpeedSectionNum = sizeof(NormalSpeedSectionLowerBoundCfg) / sizeof(NormalSpeedSectionLowerBoundCfg[0]); //

	Write8(p, NormalSpeedSectionNum); //NormalSpeedSectionNum

	for (UCHAR i = 0; i < NormalSpeedSectionNum; i++) {
		Write16(p, NormalSpeedSectionLowerBoundCfg[i]); //NormalSpeedSectionLowerBound[]
	}

	Write8(p, 0); //MemCheckInfoNum


	Write8(p, 4); //ExtraInfoInterval
	Write16(p, -1); //OffsetThreshold
	Write32(p, 200); //SpeedRatioThreshold1
	Write32(p, 200); //SpeedRatioThreshold2
	Write32(p, 0); //HideTaskId
	Write8(p, 0); //HideTaskType
	Write32(p, 0); //HideTaskParam1

	Write8(p, 0); //ForceReportCPNum


	Write8(p, 0); //CliReserveFlag


	Write8(p, 0); //EnableAntiDriftCheat

	Write8(p, 0); //HasCrashModePara


	Write32(p, 0); //FizzStarTaskId
	Write8(p, 0); //FizzStarTaskType
	Write32(p, 0); //FizzStarTaskParam1
	Write32(p, 0); //LDMRecordID
	Write32(p, 3925099); //GameSeq

	Write8(p, CurrentPlayers); //PlayerNums
	for (UCHAR i = 0; i < CurrentPlayers; i++)
	{ //GameBeginPlayerInfo
		BYTE* pGameBeginPlayerInfo = p;
		Write16(pGameBeginPlayerInfo, 0); //len

		Write32(pGameBeginPlayerInfo, Players[i]->Uin); //Uin
		Write32(pGameBeginPlayerInfo, 0); //ChumCircleID

		Write8(pGameBeginPlayerInfo, 0); //SkillNums


		Write32(pGameBeginPlayerInfo, 0); //WorldEscapeTaskID

		{ //ProfessionLicenseInfo
			BYTE* pProfessionLicenseInfo = pGameBeginPlayerInfo;
			Write16(pProfessionLicenseInfo, 0); //len


			Write8(pProfessionLicenseInfo, 5); //BigLevel
			Write8(pProfessionLicenseInfo, 5); //SmallLevel


			len = pProfessionLicenseInfo - pGameBeginPlayerInfo;
			Set16(pGameBeginPlayerInfo, (WORD)len);
			pGameBeginPlayerInfo += len;
		}

		Write8(pGameBeginPlayerInfo, 0); //ParaNum


		Write32(pGameBeginPlayerInfo, 0); //StarsFightingStar
		Write8(pGameBeginPlayerInfo, 0); //ParaNum

		Write32(pGameBeginPlayerInfo, 0);//EquipSkillId
		if (YXBJ.count(Players[i]->Uin)) {
			//可以根据Players[i]->Uin来判断是否拥有
			Write8(pGameBeginPlayerInfo, 3);//GLSpeclEffectNum 
			for (size_t i = 0; i < 3; i++)
			{//GLSpeclEffectInfo
				BYTE* pGLSpeclEffectInfo = pGameBeginPlayerInfo;
				Write16(pGLSpeclEffectInfo, 0);//len

				Write32(pGLSpeclEffectInfo, i + 1);//SpeclEffectType
				Write32(pGLSpeclEffectInfo, 0);//Para0

				len = (WORD)(pGLSpeclEffectInfo - pGameBeginPlayerInfo);
				Set16(pGameBeginPlayerInfo, len);
				pGameBeginPlayerInfo += len;
			}
		}
		else {
			Write8(pGameBeginPlayerInfo, 0);//GLSpeclEffectNum
		}

		len = pGameBeginPlayerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}


	Write8(p, 0); //PlayeCheerNums
	Write8(p, 0); //MapNum
	Write32(p, 0); //SpecialMapId
	char NPCFlag = 0;
	if (Client->TaskID == 0)
	{
		NPCFlag = 0;
	}
	else if (Client->TaskID == 0xFFFC && Rankset[1] == 0)
	{
		NPCFlag = 0;
	}
	else if (Client->TaskID == 0xFFFC && Rankset[1] == 1)
	{
		NPCFlag = 1;
	}
	else if (Client->TaskID == 0xFFFD && Borderset[1] == 0)
	{
		NPCFlag = 0;
	}
	else if (Client->TaskID == 0xFFFD && Borderset[1] == 1)
	{
		NPCFlag = 1;
	}
	else
	{
		NPCFlag = 1;
	}

	if (!NPCFlag)
	{
		Write8(p, 0);//NPCNum
	}
	else
	{
		Write8(p, 5); //NPCNum
		for (size_t i = 0; i < 5; i++)
		{
			//NPCInfo
			BYTE* pNPCInfo = p;
			Write16(pNPCInfo, 0); //len

			Write32(pNPCInfo, NpcListInfos[i].NpcID); //NpcID
			memset(pNPCInfo, 0, 17);
			memcpy(pNPCInfo, NpcListInfos[i].RoomName, 17);
			pNPCInfo += 17;
			memset(pNPCInfo, 0, 17);//GuildName[]
			pNPCInfo += 17;
			{ //NpcItemInfo
				BYTE* pNpcItemInfo = pNPCInfo;
				Write16(pNpcItemInfo, 0); //len

				Write32(pNpcItemInfo, NpcListInfos[i].RoleID); //RoleID
				Write32(pNpcItemInfo, NpcListInfos[i].HairID); //HairID
				Write32(pNpcItemInfo, NpcListInfos[i].FaceID); //FaceID
				Write32(pNpcItemInfo, NpcListInfos[i].GlassID); //GlassID
				Write32(pNpcItemInfo, NpcListInfos[i].CoatID); //CoatID
				Write32(pNpcItemInfo, NpcListInfos[i].GloveID); //GloveID
				Write32(pNpcItemInfo, NpcListInfos[i].TrousersID); //TrousersID
				Write32(pNpcItemInfo, NpcListInfos[i].PersonarID); //PersonarID
				Write32(pNpcItemInfo, NpcListInfos[i].TattooID); //TattooID
				Write32(pNpcItemInfo, NpcListInfos[i].WingID); //WingID
				Write32(pNpcItemInfo, NpcListInfos[i].DecoratorID); //DecoratorID
				Write32(pNpcItemInfo, NpcListInfos[i].KartID); //KartID
				Write32(pNpcItemInfo, NpcListInfos[i].ColorID); //ColorID
				Write32(pNpcItemInfo, NpcListInfos[i].TrackID); //TrackID
				Write32(pNpcItemInfo, NpcListInfos[i].EffectID); //EffectID
				Write32(pNpcItemInfo, NpcListInfos[i].BrandID); //BrandID
				Write32(pNpcItemInfo, NpcListInfos[i].TailID); //TailID

				len = pNpcItemInfo - pNPCInfo;
				Set16(pNPCInfo, (WORD)len);
				pNPCInfo += len;
			}

			memcpy(pNPCInfo, "\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c", 252);
			pNPCInfo += 252;
			Write16(pNPCInfo, NpcListInfos[i].MaxLevel); //NPCAILevel
			Write16(pNPCInfo, 0); //TeamID

			len = pNPCInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}


	}
	//npc数据
	//"\x05\x01\x6e\x00\x00\x00\x01\xcd\xe1\xb1\xf3\xc7\xfa\xcc\xab\xe0\xcb\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x63\x00\x01\xfe\x89\x00\x00\x00\x00\x00\x01\xf0\xbf\x00\x00\x27\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\xf2\x80\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x0a\x00\x00\x01\x6e\x00\x00\x00\x02\xd0\xa1\xe9\xd9\xd7\xd3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x22\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\xe6\x6b\x00\x00\x27\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x88\x23\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x0a\x00\x00\x01\x6e\x00\x00\x00\x03\xcd\xe1\xb1\xf3\xc7\xfa\xcc\xab\xe0\xcb\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x63\x00\x01\xfe\x89\x00\x00\x00\x00\x00\x01\xf0\xbf\x00\x00\x27\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\xf2\x80\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x08\x00\x00\x01\x6e\x00\x00\x00\x04\xc2\xed\xc5\xa3\xb1\xc6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x00\x00\x00\x00\x5a\x00\x00\x00\x00\x00\x00\x01\xd2\x03\x00\x00\x27\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\xf1\xcd\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x0a\x00\x00\x01\x6e\x00\x00\x00\x05\x57\x6f\x6c\x76\x65\x73\x2e\x4e\x69\x6e\x67\x51\x69\x6e\x67\x00\x0f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x00\x00\x00\x01\xfe\x89\x00\x00\x00\x00\x00\x01\xcb\xdf\x00\x00\x27\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xf7\xc5\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x22\x00\x00\x04\xe2\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x00\x00\x03\xe8\x00\x00\x02\x58\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x09\x00\x00";
	Write8(p, 0); //MapNum
	int* aNPCRaceTrackOrders = (int*)p;
	for (size_t i = 0; i < MAXNPCNUMINROOM; i++)
	{
		//m_aunNPCTrackOrders[]
		Write32(p, 0);
	}

	if (Client->TaskID != 0)
	{
		for (char i = 0; i < 5; i++)
		{
			Set32((BYTE*)&aNPCRaceTrackOrders[i], i + 1);
		}
	}

	Write8(p, 0); //PlayerNum
	Write8(p, 0); //HasTowerInfo
	Write8(p, 0); //HasWeRelayGameBeginInfo

	Write8(p, 1); //ChangeCar
	Write32(p, 0x01F0D892); //GameSeqIDHigh	12345678
	Write32(p, 0x3325F51C); //GameSeqIDLow	87654321
	Write32(p, 0); //KubiBigCoinReplaceItem
	Write32(p, 0); //TimerChallengeJumpLevel
	Write8(p, 0); //ShadowRunDelay
	Write16(p, 0); //ShadowCatchUpContinuesTime

	Write8(p, 0); //ArrestPlayerNums


	Write16(p, 12); //MonitorCheckPointBegin
	Write16(p, 13); //MonitorCheckPointEnd

	Write8(p, 1); //MonitorLapCnt
	Write8(p, 0); //GameType
	Write16(p, 0); //PointID
	Write16(p, 1); //BaseMode
	Write16(p, 1); //SubMode
	Write8(p, 0); //GameType
	Write16(p, 0); //ReportPosSpan

	Write16(p, 0); //PropID
	Write32(p, 0); //PropIndex
	Write16(p, 0); //PropNum


	Write8(p, 1); //BaseGameModeEx
	Write8(p, 0); //ParaNum

	Write8(p, 0); //MapCheckpointFileIndex

	Write8(p, 0); //HasTimerChallenge2ndGameBeginInfo


	Write8(p, 0); //HasGameStageInfo


	Write8(p, 0); //CarCollectInfoNum


	Write16(p, 2560); //ReportAntiCollisionDataTime 报告防冲突数据时间
	Write32(p, 0); //Duration
	Write32(p, 0); //BeginCDTime
	Write32(p, 0); //PropInteval
	Write32(p, 0x00000f00); //MoveFreq

	Write8(p, 0); //HaveGameLogicTask


	Write16(p, 0); //RankedMatchBegainTipInfoType

	Write16(p, 0); //BegainTipLen

	Write8(p, 0); //BuffBum


	Write8(p, 0); //MapChallengeInfoNum


	Write8(p, 0); //IsChangeCar

	Write8(p, 0); //AnonymousMode

	Write8(p, 0); //IsTimeShuttleGen

	Write8(p, 0); //HalloweenDdventureInfoNum


	Write8(p, 0); //MaxPropEffectNum
	Write8(p, 0); //IsCrossNoCollision	交叉没有碰撞

	typedef struct CheckConditionInfo // CheckConditionInfo
	{
		USHORT CheckType;
		UCHAR CheckParaNum;
		UINT IntParas[11];
	}*LPCheckConditionInfo;
	typedef struct RecordCheckCondInfo // RecordCheckCondInfo
	{
		USHORT CheckRelation;
		UCHAR ConditionNum;
		CheckConditionInfo CheckCondition[11];
	}*LPRecordCheckCondInfo;
	const static RecordCheckCondInfo RecordCheckCondCfg[] =
	{
		//RecordCheckCondInfo
		{0,2,{{0,5,{600,-1,-1,-1,3000}},{0,5,{300,-1,0,1000,1000}}}},
		{1,2,{{0,5,{0,50,-1,-1,0}},{1,6,{0,40000,-1,-1,10000,0}}}},
		{0,1,{{2,0}}},
	};
	constexpr unsigned char RecordCheckCondNum = sizeof(RecordCheckCondCfg) / sizeof(RecordCheckCondCfg[0]); //

	Write8(p, RecordCheckCondNum); //RecordCheckCondNum
	for (UCHAR j = 0; j < RecordCheckCondNum; j++) { //RecordCheckConds
		BYTE* pRecordCheckConds = p;
		Write16(pRecordCheckConds, 0); //len

		Write16(pRecordCheckConds, RecordCheckCondCfg[j].CheckRelation); //CheckRelation
		Write8(pRecordCheckConds, RecordCheckCondCfg[j].ConditionNum); //ConditionNum
		for (UCHAR i = 0; i < RecordCheckCondCfg[j].ConditionNum; i++) { //CheckConditions
			BYTE* pCheckConditions = pRecordCheckConds;
			Write16(pCheckConditions, 0); //len

			Write16(pCheckConditions, RecordCheckCondCfg[j].CheckCondition[i].CheckType); //CheckType
			Write8(pCheckConditions, RecordCheckCondCfg[j].CheckCondition[i].CheckParaNum); //CheckParaNum
			for (size_t x = 0; x < RecordCheckCondCfg[j].CheckCondition[i].CheckParaNum; x++) {
				Write32(pCheckConditions, RecordCheckCondCfg[j].CheckCondition[i].IntParas[x]); //IntParas[]
			}

			len = pCheckConditions - pRecordCheckConds;
			Set16(pRecordCheckConds, (WORD)len);
			pRecordCheckConds += len;
		}

		len = pRecordCheckConds - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 1971); //GameBeginSwitchFlag 1971		947
	Write8(p, 0); //TriggerVeggieDogTask
	Write8(p, 0); //HasQSpeedCrystalInfo
	Write16(p, 0);//BorderRaceType

	constexpr static unsigned int RaceSyncParaList[] = { 200 ,1000 ,3000 ,200 };
	constexpr unsigned char RaceSyncParaNum = sizeof(RaceSyncParaList) / sizeof(RaceSyncParaList[0]); //

	Write8(p, RaceSyncParaNum);//RaceSyncParaNum
	for (const auto& RaceSyncPara : RaceSyncParaList) {
		Write32(p, RaceSyncPara);//RaceSyncParaList[]
	}

	Write8(p, 0);//QingHuaMysteryGroundDataNum
	Write32(p, 14);//SpeclEffectSwitchFlag  特效开启标志
	Write32(p, 15);
	len = p - buf;
	SendToClient(Client, 509, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

void LoadKartConfig(void* param) {
	{//加密的赛车性能
		EncryptKartItems.clear();
		std::filesystem::path path(".\\EncryptKart");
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
						auto path = PathInfo.string();
						const YAML::Node uKartItem = YAML::LoadFile(path);
						if (uKartItem["Data"]) {
							char* KartData = (char*)malloc(uKartItem["Data"].size() * sizeof(char));
							UINT KartID;
							KartID = atof(PathInfo.filename().string().c_str());
							for (size_t i = 0; i < uKartItem["Data"].size(); i++) {
								KartData[i] = (char)uKartItem["Data"][i].as<INT>();
							}
							EncryptKartItem* KartInfo = new EncryptKartItem;
							KartInfo->EncryptData = KartData;
							KartInfo->len = uKartItem["Data"].size();
							EncryptKartItems[KartID] = KartInfo;

						}

					}
				}
			}
		}
		
	}
}
void NotifyEncryptedMsg(ClientNode* Client)
{
	/*if (KartMode == 2) {
		return;
	}*/

	Client->SuperN2O = 0;
	Client->SuperJet = 0;
	//Client->getPropNum = 0;
	Client->SuperJetKartFuelInc = 0;
	Client->CurrentAccelerateFuel = 0;
	Client->PropID = 0;

	

	BYTE* buf = new BYTE[8192]; if (!buf) { return; }
	BYTE* p = buf; WORD len;
	UINT LoadID = Client->KartID;
	//UINT PhysInfosize;
	bool IsMySkinRefitEffect = false;
	auto it = MySkinRefitEffectInfoMap.find(Client->KartSkinID);
	if (it != MySkinRefitEffectInfoMap.end()) {
		//判断是否为特殊皮肤
		IsMySkinRefitEffect = true;
	}
	if (Client->Uin > 10000) {
		if (Client->KartSkinID == 127616 || Client->KartSkinID ==144521) {
			//PhysInfosize += 1;
			Client->IsRefitItem = true;
		}
		if (IsMySkinRefitEffect) {
			//++PhysInfosize;
			Client->IsRefitItem = true;
		}
	}
	//赛车结构
	{
		Write32(p, Client->Uin);//Uin
		Write32(p, (DWORD)time(nullptr));//Time
		Write16(p, 551);//MsgID
		//下面的数据就是加密的了
		{
			
			if (Client->KartSkinID > 0) {
				LoadID = Client->KartSkinID;
			}
			if (EncryptKartItems[LoadID]) {//根据赛车id寻找加密性能
				memcpy(p, EncryptKartItems[LoadID]->EncryptData, EncryptKartItems[LoadID]->len);
				p += EncryptKartItems[LoadID]->len;
			}
			else if (Client->KartID == 10020) {//判断新手赛车
				memcpy(p, EncryptKartItems[10020]->EncryptData, EncryptKartItems[10020]->len);
				p += EncryptKartItems[10020]->len;
			}
			else {//没有就加载默认 后面可根据不同类型车加载不同的赛车性能
				memcpy(p, EncryptKartItems[0]->EncryptData, EncryptKartItems[0]->len);
				p += EncryptKartItems[0]->len;
			}
		}

	}


	len = (WORD)(p - buf);
	SendToClient(Client, 28346, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	delete[]buf;
}
void NotifyKartPhysParam(ClientNode* Client, ClientNode* Player[])
{
	
	ClientNode* Players[6];
	char CurrentPlayers = 0;
	if (Player)
	{
		for (char i = 0; i < 6; i++)
		{
			if (Player[i])
			{
				Players[CurrentPlayers] = Player[i];
				CurrentPlayers++;
			}
		}
	}
	else
	{
		Players[0] = Client;
		CurrentPlayers = 1;
	}
	

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	int erri{};
	
	try {
		Write16(p, CurrentPlayers); //KartNum
		for (char i = 0; i < CurrentPlayers; i++){ //KartPhysParam
		
			//printf("Uin:%u KartID:%u KartSkinID:%u\n",Players[i]->Uin, Players[i]->KartID,Client->KartSkinID);
			erri = i;
			WriteKartPhysParam(p, Players[i]->Uin, Players[i]->KartID, Players[i]);
		}
	}
	catch (...){
		
		auto ServerLogger = spdlog::get("SpeedServer_logger");
		//ServerLogger->info("[赛车文件异常][Uin:{:d}][ConnID:{:d}][MapID:{:d}]", Players[erri]->Uin, Players[erri]->KartID, Players[erri]->KartSkinID);
		ServerLogger->info("[赛车文件异常][Uin:{:d}][KartID:{:d}][KartSkinID:{:d}]", Client->Uin, Client->KartID, Client->KartSkinID);

		printf("赛车文件异常1!!!\n");


	}
	Write16(p, 0xFFFF); //SuperN2ORate
	
	len = p - buf;
	SendToClient(Client, 551, buf, len, Client->GameID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestPrepareReady(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
#ifndef ZingSpeed
	//int MapID = Read32(Body);
	//char MapHash[32] = ReadString(Body);
	//UCHAR SingleGameRestartFlag = Read8(Body);
#endif
	
	Client->IsReady = TRUE;
	Client->IsFinish = FALSE;
	
	//等待所有人准备 并比较最大超时时间
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)return;
	Room->Status = 2;

	if (Client->GameMode == 1) {
		RoomNode* Room = (RoomNode*)Client->PlayerRoom;
		if (Room) {
			//printf("=====RequestPrepareReady Uin:%d IsRaceBegin:%d\n", Uin, Room->IsRaceBegin);
			int Timeout{ 3000 };
			if (Client->KartID == 127438) {//六道神尊 T3机甲赛车
				Timeout = 12000;
			}
			CreateRoomTimer(Room, Timeout, OnBegin);//9000
		}
		return;


	}


}

void NotifyRaceBegin(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 9000); //CountDownTime
	Write16(p, 0); //DelayTime
#ifndef ZingSpeed
	Write8(p, 0); //StageIndex
	Write32(p, 0); //RaceCountDownTime
	Write32(p, 0); //RaceCountDownDis
	Write8(p, 0); //UseNewCountDownTime
	Write32(p, 0); //NewCountDownTime
	Write32(p, 0); //ServerSecond
	Write32(p, 0); //ServerMicroSecond
#endif

	len = p - buf;
	SendToClient(Client, 511, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

void NotifyPlayerFinishRace(ClientNode* Client, UINT Uin,bool NewRecord, int FinTime)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write8(p, NewRecord); //NewRecord
	Write32(p, FinTime); //FinTime

	len = p - buf;
	SendToClient(Client, 522, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}



/*DWORD WINAPI OnSingleOver(PVOID Client)
{
	ClientNode* PClient = ((ClientNode*)Client);
	if (PClient->TaskID == 0xFFFE)
	{
		SendToClient(PClient, 24238, (const BYTE*)"\x00\x00\x27\x11\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x1e\x00\x00\x00\x00\x00\x00\x00\x0b\x00\x00\x00\x00\x00\x00\x00\x21\x00\x00\x00\x00\x00\x00\x00\x21\x00\x00\x00\x00\x00\x00", 72, PClient->ConnID, FE_PLAYER, PClient->ConnID, Notify);
		//Sleep(2000);//休眠2s注意后面验证空指针
		SendToClient(PClient, 514, (const BYTE*)"\x00\x00\x00\x00", 4, PClient->GameID, FE_GAMELOGIC, PClient->ConnID, Notify);
	}
	else if (PClient->TaskID == 0xFFFF )
	{
		const char* buf6 = "\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x52\x00\x20\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x1a\x60\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x2c\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x1a\x60\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x50\x75";
		SendToClient(PClient, 24255, (const BYTE*)buf6, 161, PClient->ConnID, FE_PLAYER, PClient->ConnID, Notify);
		//Sleep(2000);
		SendToClient(PClient, 514, (const BYTE*)"\x00\x00\x00\x00\x00\x00\x00\x00", 8, PClient->GameID, FE_GAMELOGIC, PClient->ConnID, Notify);
		const char* buf7 = "\x00\x00\x00\x01\x00\x2e\x00\x01\x06\x00\xb4\xf3\xbc\xd2\xd2\xbb\xc6\xf0\xcc\xf4\xd5\xbd\xbc\xab\xcf\xde\xa3\xa1\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x64\x70\x64\x1c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x08\x47\x7e\x1d\x00\x00\x00\x00\x01\x00\x11\x00\x00\x00\x00\x00\x04\x01\x01\x00\x08\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x0f\x24\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x0f\x24\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x17\x31\x2d\x31\x38\x37\x32\x34\x37\x33\x37\x36\x37\x2d\x31\x36\x38\x35\x30\x38\x37\x32\x36\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x72\x69";
		SendToClient(PClient, 103, (BYTE*)buf7, 207, PClient->ServerID, FE_GAMESVRD, PClient->ConnID, Response);
	}
	PClient->TaskID = 0;
	PClient->IsFinish = FALSE;
	LeaveRoom(PClient, 0);
	return 0;
}*/

/*DWORD WINAPI OnSingleJump(PVOID Client)
{
	ClientNode* PClient = ((ClientNode*)Client);
	while (1)
	{
		Sleep(30000);//模拟30秒跳一次
		if (PClient->TaskID == 0xFFFE && PClient->IsLogin)
		{
			BYTE* p = jump24238;
			Write32(p, PClient->Uin);
			SendToClient(PClient, 24238, jump24238, 91, PClient->ConnID, FE_PLAYER, PClient->ConnID, Notify);

		}
		if (PClient->TaskID == 0xFFFF && PClient->IsLogin)
		{
			//跳关
			SendToClient(PClient, 24255, jump24255, 91, PClient->ConnID, FE_PLAYER, PClient->ConnID, Notify);
		}
		if (PClient->TaskID == 0 || PClient->IsLogin == FALSE)
		{
			return 0;
		}
		
	}
}*/
void NotifyKickPlayer(ClientNode* Client, const char* Reason, UINT KickType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write16(p, 0);			 // ReasonID
	Write32(p, Client->Uin); // SrcUin
	len = strlen(Reason);
	Write8(p, len);			// ResourceLen
	memcpy(p, Reason, len); // Resource 
	p += len;
	Write8(p, KickType); // AntiCheatMode
	Write8(p, KickType); // KickType

	len = p - buf;
	SendToClient(Client, 900, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

int openban = 0;
void RequestReportCurrentInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	bool IsRankedMatchFinish = false;
	RoomNode* PlayerRoom = reinterpret_cast<RoomNode*>(Client->PlayerRoom);

	Body += 24;

	//fflush(stdout);
	BOOL IsFinish = FALSE;
	BYTE PassedCheckPointNum = Read8(Body);
	//printf("PassedCheckPointNum:%d\n", PassedCheckPointNum);
	for (size_t i = 0; i < PassedCheckPointNum; i++)
	{
		WORD PassedCheckPointID = Read16(Body);

	}

	UINT LapTime = Read32(Body);

	BYTE AccVerifyDataNum = Read8(Body);
	for (size_t i = 0; i < AccVerifyDataNum; i++)
	{

		Body += Get16(Body);
	}

	BYTE MsgSequence = Read8(Body);


	BYTE ExtraDataNum = Read8(Body);
	for (size_t i = 0; i < ExtraDataNum; i++)
	{

		Body += Get16(Body);
	}

	BYTE N2OChangeEventNum = Read8(Body);
	for (size_t i = 0; i < N2OChangeEventNum; i++)
	{

		Body += Get16(Body);
	}

	UINT Flag = Read32(Body);

#ifndef ZingSpeed
	BYTE HasCrashModeData = Read8(Body);
	if (HasCrashModeData)
	{
		//m_astCrashModeData[].m_u8CurEggNum
		Body += Get16(Body);
	}

	BYTE HasPointChallengeData = Read8(Body);
	if (HasPointChallengeData)
	{

		Body += Get16(Body);
	}

	UINT SkateCoinNum = Read32(Body);
	for (size_t i = 0; i < SkateCoinNum; i++)
	{

		Body += Get16(Body);
	}


	UINT SkateComboAwardCoinNum = Read32(Body);
	for (size_t i = 0; i < SkateComboAwardCoinNum; i++)
	{

		Body += Get16(Body);
	}

	UINT SkateDoubleJumpCount = Read32(Body);
	UINT CurrMapID = Read32(Body);


	bool HasGameDetailRecord = Read8(Body);
	if (HasGameDetailRecord)
	{
		BYTE* pGameDetailRecord = Body; WORD len;
		len = Read16(pGameDetailRecord);

		UINT Uin = Read32(pGameDetailRecord);
		char* NickName = ReadString(pGameDetailRecord, 17);
		int KartId = Read32(pGameDetailRecord);
		UINT FinTime = Read32(pGameDetailRecord);
		UINT HighestSpeed = Read32(pGameDetailRecord);
		UINT AverageSpeed = Read32(pGameDetailRecord);
		UINT CollisionCount = Read32(pGameDetailRecord);
		UINT N2OGatherCount = Read32(pGameDetailRecord);
		UINT JetTime = Read32(pGameDetailRecord);
		UINT ChaoJiQiBu = Read32(pGameDetailRecord);
		UINT ZhuangQiangDianPen = Read32(pGameDetailRecord);
		UINT DriftCount = Read32(pGameDetailRecord);
		UINT SmallJetCount = Read32(pGameDetailRecord);
		UINT DoubleJetCount = Read32(pGameDetailRecord);
		UINT FlyJetCount = Read32(pGameDetailRecord);
		UINT FallJetCount = Read32(pGameDetailRecord);
		UINT DuanWeiQiBu = Read32(pGameDetailRecord);
		UINT DuanWeiDoubleJetCount = Read32(pGameDetailRecord);
		UINT LinkJetCount = Read32(pGameDetailRecord);
		UINT WCJetCount = Read32(pGameDetailRecord);
		UINT CeShenDriftCount = Read32(pGameDetailRecord);
		UINT ShuaiWeiDriftCount = Read32(pGameDetailRecord);
		UINT CWWJetCount = Read32(pGameDetailRecord);
		UINT XiaoGuaCount = Read32(pGameDetailRecord);
		UINT teamID = Read32(pGameDetailRecord);
		UINT FastCornersNum = Read32(pGameDetailRecord);
		USHORT DiffCornerNum = Read16(pGameDetailRecord);
		UINT FastCornerDetailInfo = Read32(pGameDetailRecord);
		USHORT WSingleJetCount = Read16(pGameDetailRecord);
		USHORT WCWJetCount = Read16(pGameDetailRecord);
		USHORT CWWJetCount1 = Read16(pGameDetailRecord);
		USHORT CeShenJetCount = Read16(pGameDetailRecord);
		USHORT ShuaiWeiJetCount = Read16(pGameDetailRecord);
		short RankedMatchGrade = Read16(pGameDetailRecord);
		USHORT DuanWeiPiaoYi = Read16(pGameDetailRecord);
		USHORT DuanWeiJet = Read16(pGameDetailRecord);
		USHORT OutOfTurnQuickly = Read16(pGameDetailRecord);
		USHORT Launch = Read16(pGameDetailRecord);
		USHORT HitWaterDrift = Read16(pGameDetailRecord);
		USHORT OutWaterJet = Read16(pGameDetailRecord);
		USHORT N2DriftContinue = Read16(pGameDetailRecord);
		USHORT WaveFlyJet = Read16(pGameDetailRecord);
		USHORT WorldID = Read16(pGameDetailRecord);
		UCHAR Npc = Read8(pGameDetailRecord);
		UINT GameSeq = Read32(pGameDetailRecord);
		UINT Time = Read32(pGameDetailRecord);

		Body += len;
		Client->HighestSpeed = HighestSpeed;
		Client->CollisionCount = CollisionCount;
		Client->N2OGatherCount = N2OGatherCount;
		Client->DriftCount = DriftCount;
		Client->SmallJetCount = SmallJetCount;
		Client->DoubleJetCount = DoubleJetCount;
		Client->FlyJetCount = FlyJetCount;
		Client->FallJetCount = FallJetCount;
		if (FinTime != 0)
		{
			Client->FinTime = FinTime * 10;
		}

	}
	//========================================================================================
	if (IsRankedMatchFinish) {
		if (Client->GameMode == 1) {
			RoomNode* PlayerRoom = (RoomNode*)Client->PlayerRoom;
			if (PlayerRoom) {
				if (PlayerRoom->GameType == 112) {
					if (Client->TotalRound <= 0 && Client->FinishTime == 0) {
						{
							std::lock_guard<std::mutex> lock(NPCMutex);
							PlayerRoom->RankCount++;
							Client->Rank = PlayerRoom->RankCount;
							Client->FinishTime = Client->FinTime;
						}

						Client->NewRecord = PlayerDB_SetMapRecord(Client->Uin, Client->MapID, Client->FinishTime, Client);

						if (Client->FinishTime > 0) {
							//NotifyPlayerFinishRace(Client, Client->NewRecord, Client->FinishTime);
							//通知所有玩家这个玩家完成比赛
							NotifyPlayerFinishRaceNew(PlayerRoom, Client->Uin, Client->NewRecord, Client->FinishTime);
						}
						const int PlayerNum = PlayerRoom->CurrentPlayerNum;
						if (PlayerRoom->IsCountDown == false) {
							PlayerRoom->IsCountDown = true;

							//通知所有玩家倒计时
							NotifyCountDownNew(Client, Client->Uin, Client->NewRecord, Client->FinishTime);

							if (!PlayerRoom->Timer) {
								if (PlayerNum > 1) {
									//printf("RequestReportCurrentInfo  [7777772]\n");
									CreateRoomTimer(PlayerRoom, 10000, OnCountDown);
								}
								else
								{
									CreateRoomTimer(PlayerRoom, 3000, OnCountDown);
								}
							}

						}

					}
				}
			}
			return;
		}

	}
	//========================================================================================
	BYTE CurrentInfoFlag = Read8(Body);
	UINT TotalAccelerateFuel = Read32(Body);
	UINT DstNPCID = Read32(Body);
	UINT DistanceToEnd = Read32(Body);



	if (Client->IsFinish && DstNPCID == 0)
	{
		NotifyFeedBackData(Client);
		return;
	}

	if (Client->GameID == 2)
	{
		if (DstNPCID == 0)
		{
			if (Client->TaskID == 0 || Client->TaskID == 0xFFFD || Client->TaskID == 0xFFFC || Client->TaskID == 0xFFFB)
			{
				//if (CurrMapID != Client->MapID)
				//{
				//	NotifyKickPlayer(Client, "\xb7\xe2\xb0\xfc\xd2\xec\xb3\xa3\xc4\xe3\xd2\xd1\xb1\xbb\xb7\xe2\xba\xc5\x21", 1);
				//	UserDB_ban(Client->Uin);
				//	Client->Server->Disconnect(Client->ConnID);
				//	return;
				//}

				//if (MsgSequence != (Client->MsgSequence + 1))
				//{
				//	NotifyKickPlayer(Client, "\xb7\xe2\xb0\xfc\xd2\xec\xb3\xa3\xc4\xe3\xd2\xd1\xb1\xbb\xb7\xe2\xba\xc5\x21", 1);
				//	UserDB_ban(Client->Uin);
				//	Client->Server->Disconnect(Client->ConnID);
				//	return;
				//}
				if (MsgSequence == 255)
				{
					Client->MsgSequence = -1;
				}
				else
				{
					Client->MsgSequence = MsgSequence;
				}
			}
		}
	}
	else if (Client->GameID == 0)
	{
		if (DstNPCID == 0)
		{
			if (Client->RoomID != 0 || Client->BorderRoomID != 0)
			{
				if (Client->TaskID == 0 || Client->TaskID == 0xFFFD || Client->TaskID == 0xFFFC || Client->TaskID == 0xFFFB)
				{
					return;
				}
			}
		}
	}
	if (DstNPCID != 0)
	{
		return;//防止人机提前完成 
	}
	if (DistanceToEnd != 0)
	{
		//全部通过距离计算 防止终点不红
		//printf("DistanceToEnd:%d\n", DistanceToEnd);
		IsFinish = FALSE;
	}
	else
	{
		IsFinish = TRUE;
	}

#endif
#ifdef DEBUG
	printf("Round:%d\n", Client->Round);
#endif
	if (IsFinish)
	{
		//printf("IsFinish:%d\n", IsFinish);

		Client->IsFinish = TRUE;
		if (Client->TaskID == 0xFFFB || (Borderset[0] == 1 && Borderset[1] == 1)) //判断是否是人机匹配
			Client->FinishTime = Client->FinTime;
		else
			Client->FinishTime = LapTime * 10; //正常游戏结算
		int MapLimitTime = MapLimitTimes[Client->MapID];
		char kickon = 0;
		if (Client->RoomID != 0 && Client->TaskID == 0)
		{
			RoomNode* Room = GetRoom(Client->RoomID);
			if (!Room)
			{
				return;
			}
			Room->dwEnd = GetTickCount();
			//二次服务器验证
			if (MapLimitTime != 0)
			{
				if ((Room->dwEnd - Room->dwStart) < MapLimitTime)
					kickon = 1;
			}
			else
			{
				if ((Room->dwEnd - Room->dwStart) < AllMapLimitTime)
					kickon = 1;
			}
			if (kickon == 1 && openban == 1)
			{
				NotifyKickPlayer(Client, "时间异常你已被封号!", 1);
				UserDB_ban(Client->Uin);
				Client->IsLogin = FALSE;
				Client->Server->Disconnect(Client->ConnID);
				return;
			}



			bool	NewRecord = 123456;
			if (Client->FinishTime != 0)
				NewRecord = PlayerDB_SetMapRecord(Client->Uin, Client->MapID, Client->FinishTime, Client);

			int PlayerNum = 0;
			if (Room->CountDownFlag == 0)
			{
				Room->CountDownFlag = 1;
				Client->ranknumber = Room->ranknumber;
				Room->ranknumber++;
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient)
					{
						PlayerNum++;
						NotifyCountDown(RoomClient, Client->Uin, NewRecord, Client->FinishTime);
					}
				}
			}
			else
			{
				Client->ranknumber = Room->ranknumber;
				Room->ranknumber++;
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient)
					{
						NotifyPlayerFinishRace(RoomClient, Client->Uin, NewRecord, Client->FinishTime);
					}
				}
			}




			if (!Room->Timer)
			{
				CreateRoomTimer(Room, 10000, OnCountDown);
				//if (PlayerNum > 1)
				//{
				//	CreateRoomTimer(Room, 10000, OnCountDown);//如果玩家大于1等待10秒后进入结算界面
				//}
				//else
				//{
					//if (NewRecord)
					//{
						//CreateRoomTimer(Room, 3000, OnCountDown);
					//}
				//}

			}
		}
		/*else if (Client->TaskID == 0xFFFF || Client->TaskID == 0xFFFE)
		{
			//闯关
			HANDLE over = CreateThread(NULL, 0, OnSingleOver, Client, 0, NULL);
			if (over)
			{
				CloseHandle(over);
			}
		}*/


		else if (Client->BorderRoomID != 0 && Client->TaskID == 0xFFFD || Client->TaskID == 0xFFFC || Client->TaskID == 0xFFFB)
		{
			RoomNode* BorderRoom = GetBorderRoom(Client->BorderRoomID);
			if (!BorderRoom)
			{
				return;
			}
			BorderRoom->dwEnd = GetTickCount();
			//二次服务器验证
			if (MapLimitTime != 0)
			{
				if ((BorderRoom->dwEnd - BorderRoom->dwStart) < MapLimitTime)
					kickon = 1;
			}
			else
			{
				if ((BorderRoom->dwEnd - BorderRoom->dwStart) < AllMapLimitTime)
					kickon = 1;
			}
			if (kickon == 1 && openban == 1)
			{
				NotifyKickPlayer(Client, "时间异常你已被封号!", 1);
				UserDB_ban(Client->Uin);
				Client->IsLogin = FALSE;
				Client->Server->Disconnect(Client->ConnID);
				return;
			}

			bool NewRecord = false;
			if (Client->FinishTime != 0)
			{
				NewRecord = PlayerDB_SetMapRecord(Client->Uin, Client->MapID, Client->FinishTime, Client);
			}
			else
			{
				NewRecord = true;
			}

			int PlayerNum = 0;
			if (BorderRoom->CountDownFlag == 0)
			{
				BorderRoom->CountDownFlag = 1;
				Client->ranknumber = BorderRoom->ranknumber;
				BorderRoom->ranknumber++;
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = BorderRoom->Player[i];
					if (RoomClient)
					{
						PlayerNum++;
						NotifyCountDown(RoomClient, Client->Uin, NewRecord, Client->FinishTime); //人机快速匹配结算
					}
				}
			}
			else
			{
				Client->ranknumber = BorderRoom->ranknumber;
				BorderRoom->ranknumber++;
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = BorderRoom->Player[i];
					if (RoomClient)
					{
						//printf("边境人机匹配结算2\n");
						NotifyPlayerFinishRace(RoomClient, Client->Uin, NewRecord, Client->FinishTime);
					}
				}
			}

			if (!BorderRoom->Timer)
			{
				CreateRoomTimer(BorderRoom, 11000, OnBorderCountDown);
				/*if (PlayerNum > 1)
				{
					CreateRoomTimer(BorderRoom, 10000, OnBorderCountDown);//如果玩家大于1等待10秒后进入结算界面
				}
				else
				{
					CreateRoomTimer(BorderRoom, 3000, OnBorderCountDown);
				}*/

			}
		}
		else if (Client->TaskID == 0x06a5)
		{

			Client->OptNum = 0;
			Client->TaskID = 0;
			Client->IsFinish = FALSE;
		}
		else if (Client->TaskID != 0)//其他单人任务完成
		{

			SendToClient(Client, 532, (BYTE*)"\x00\x00", 2, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);

			BYTE* pp = taskaward;
			Write32(pp, Client->Uin);
			pp += 2;
			Write32(pp, Client->TaskID);
			Write8(pp, 0);
			pp += 18;
			Write32(pp, 0); //AwardMoney
			Write32(pp, Client->Money); //TotalMoney
			Write32(pp, 0); //AwardSuperMoney
			Write32(pp, Client->SuperMoney); //TotalSuperMoney
			Write32(pp, 0); //AwardExp
			Write32(pp, Client->Experience); //TotalExp
			SendToClient(Client, 533, taskaward, 127, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);

			SendToClient(Client, 534, (BYTE*)"\x00\x00", 2, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
			Client->TaskID = 0;
			Client->OptNum = 0;
			Client->IsFinish = FALSE;
		}

	}
	}
void NotifyCountDown(ClientNode* Client, UINT WinnerUin, bool WinnerNewRecord, UINT FinTime)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 10000); //CountDownTime
	Write32(p, WinnerUin); //WinnerUin
	Write8(p, WinnerNewRecord); //WinnerNewRecord
	Write32(p, FinTime); //FinTime

	len = p - buf;
	SendToClient(Client, 512, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

void NotifyRaceShow(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 0); //RaceShowTime
	Write8(p, 0); //HasFBInfo
	/*
m_stFBInfo[].m_bFBResult
m_stFBInfo[].m_uiKiller
	*/

#ifndef ZingSpeed
	Write8(p, 0); //WinTeamID
	Write32(p, 0); //EventID

	Write32(p, 0); //ParaNum
	//m_auiPara[]

#endif

	len = p - buf;
	SendToClient(Client, 515, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}
PlayerRaceInfo ArrPlayerRaceInfo2[6] = {};

//竞赛模式
void Jianglisai(ClientNode* Client, RoomNode* Room)
{

	UINT PlayerNum = 0;


	//mMySQL msql;



	for (int i = 0; i < Room->CurrentPlayerNum; i++)
	{
		PlayerRaceInfo tmp{};
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo2[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo2[i].Uin = Room->Player[i]->Uin;
			//ArrPlayerRaceInfo[i].Round = room->Player[i]->Round;
			ArrPlayerRaceInfo2[i].FinishTime = Room->Player[i]->FinishTime;

			PlayerNum++;
		}
	}
	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo2, ArrPlayerRaceInfo2 + Room->CurrentPlayerNum, cmp_PlayerRaceInfo);



	/*
	for (int i = 0; i < Room->CurrentPlayerNum; i++) {

		printf("ArrPlayerRaceInfo2[i].FinishTime=%d    i=%d\n", ArrPlayerRaceInfo2[i].FinishTime, i);
		printf("ArrPlayerRaceInfo2[i].Uin=%d    i=%d\n", ArrPlayerRaceInfo2[i].Uin, i);
		//printf("Client->Uin = % d    i = % d\n", Client->Uin, i);
	}
	*/

}
UINT  CostExchangeItemID=0;
UINT itemid1;
UINT num;
//四人赛
UINT itemiddd;
UINT numberdd1;
UINT numberdd2;
UINT numberdd3;
UINT numberdd4;   

//六人赛
UINT itemidddd;
UINT numberddd1;
UINT numberddd2;
UINT numberddd3;
UINT numberddd4;
UINT numberddd5;
UINT numberddd6;

//单挑
void NotifyGenGameEndBoxAward1(ClientNode* Client, RoomNode* Room)
{

	if (Room->CurrentPlayerNum == 2 && Room->openjingsai1 == 1)
	{

		if (Client->Uin == ArrPlayerRaceInfo2[0].Uin)
		{
			ItemInfo  itemadd;
			itemadd.ItemID = itemid1;
			itemadd.ItemNum = num;
			itemadd.AvailPeriod = 0;
			itemadd.ItemType = 0;
			// 第一名完成
			std::string strnumber = std::to_string(num);
			std::string NickName = Client->NickName;
			std::string itemname = GetItemName(itemid1);
			std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第一，获得【" + itemname + "】【" + strnumber + "】个";
			ResponseStartGame(Client, reason.c_str());
			PlayerDB_AddItem(Client, Client->Uin, itemid1, num, 0, false);
			NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
		}
		else if (Client->Uin == ArrPlayerRaceInfo2[1].Uin)
		{
			// 第二名完成
			std::string strnumber = std::to_string(num);
			std::string NickName = Client->NickName;
			std::string itemname = GetItemName(itemid1);
			std::string reason = "很遗憾，玩家【" + NickName + "】在竞赛模式中取得第二名，扣除【" + itemname + "】【" + strnumber + "】个";
			ResponseStartGame(Client, reason.c_str());
			NotifyUseItemResult2(Client, itemid1, num);
		}
	}
	else
	{
		// 这里可以添加对于房间人数不为4的其他处理逻辑，如果需要的话
		// 目前只是简单地输出提示信息，表示未处理这种情况
		std::string reason = "当前房间人数不是2，未进行相应道具奖励和扣除处理";
		ResponseStartGame(Client, reason.c_str());
	}


}
// 竞赛模式扣除道具
void NotifyGenGameEndBoxAward2(ClientNode* Client, RoomNode* Room)
{
	//四人赛
	if (Room->CurrentPlayerNum == 4 && Room->openjingsai == 1)
	{
		for (int i = 0; i < 4; ++i)
		{
			if (Client->Uin == ArrPlayerRaceInfo2[0].Uin)
			{
				ItemInfo  itemadd;
				itemadd.ItemID = itemiddd;
				itemadd.ItemNum = numberdd1;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第一名完成
				std::string strnumber = std::to_string(numberdd1);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemiddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第一，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemiddd, numberdd1, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[1].Uin && ArrPlayerRaceInfo2[1].FinishTime != -1)
			{
				ItemInfo  itemadd;
				itemadd.ItemID = itemiddd;
				itemadd.ItemNum = numberdd2;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第二名完成
				std::string strnumber = std::to_string(numberdd2);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemiddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第二名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemiddd, numberdd2, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具 
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[2].Uin && ArrPlayerRaceInfo2[2].FinishTime != -1)
			{
				ItemInfo  itemadd;
				itemadd.ItemID = itemiddd;
				itemadd.ItemNum = numberdd3;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第三名完成
				std::string strnumber = std::to_string(numberdd3);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemiddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第三名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemiddd, numberdd3, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[3].Uin)
			{

				std::string strnumber = std::to_string(numberdd4);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemiddd);
				std::string reason = "很遗憾【" + NickName + "】你在上局比赛未满足获奖条件，扣除【" + itemname + "】【" + strnumber + "】个!!";
				ResponseStartGame(Client, reason.c_str());
				NotifyUseItemResult2(Client, itemiddd, numberdd4);
			}
			else if (ArrPlayerRaceInfo2[i].FinishTime == -1)

			{

				std::string strnumber = std::to_string(numberdd4);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemiddd);
				std::string reason = "很遗憾【" + NickName + "】你在上局比赛未完成，扣除【" + itemname + "】【" + strnumber + "】个!!";
				ResponseStartGame(Client, reason.c_str());
				NotifyUseItemResult2(Client, itemiddd, numberdd4);
			}

		}
	}
	else
	{
		// 这里可以添加对于房间人数不为4的其他处理逻辑，如果需要的话
		// 目前只是简单地输出提示信息，表示未处理这种情况
		std::string reason = "当前房间人数不是4，未进行相应道具奖励和扣除处理";
		ResponseStartGame(Client, reason.c_str());
	}


}
void NotifyGenGameEndBoxAward3(ClientNode* Client, RoomNode* Room) {
	if (Room->CurrentPlayerNum == 6 && Room->openjingsai6 == 1) {
		
		for (int i = 0; i < 6; ++i)
		{
			// 第三步：根据玩家的排名和完成状态进行奖励或惩罚

			if (Client->Uin == ArrPlayerRaceInfo2[0].Uin) {
				ItemInfo  itemadd;
				itemadd.ItemID = itemidddd;
				itemadd.ItemNum = numberddd1;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第一名完成
				std::string strnumber = std::to_string(numberddd1);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第一，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemidddd, numberddd1, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[1].Uin && ArrPlayerRaceInfo2[1].FinishTime != -1) {
				ItemInfo  itemadd;
				itemadd.ItemID = itemidddd;
				itemadd.ItemNum = numberddd2;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第二名完成
				std::string strnumber = std::to_string(numberddd2);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第二名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemidddd, numberddd2, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[2].Uin && ArrPlayerRaceInfo2[2].FinishTime != -1) {
				ItemInfo  itemadd;
				itemadd.ItemID = itemidddd;
				itemadd.ItemNum = numberddd3;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第三名完成
				std::string strnumber = std::to_string(numberddd3);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第三名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemidddd, numberddd3, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[3].Uin && ArrPlayerRaceInfo2[3].FinishTime != -1) {
				ItemInfo  itemadd;
				itemadd.ItemID = itemidddd;
				itemadd.ItemNum = numberddd4;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第四名完成
				std::string strnumber = std::to_string(numberddd4);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第四名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemidddd, numberddd4, 0, false);

				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[4].Uin && ArrPlayerRaceInfo2[4].FinishTime != -1) {
				ItemInfo  itemadd;
				itemadd.ItemID = itemidddd;
				itemadd.ItemNum = numberddd5;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				// 第五名完成
				std::string strnumber = std::to_string(numberddd5);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "恭喜玩家【" + NickName + "】在竞赛模式中取得第五名，获得【" + itemname + "】【" + strnumber + "】个";
				ResponseStartGame(Client, reason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, itemidddd, numberddd5, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);//通知客户端添加道具
			}
			else if (Client->Uin == ArrPlayerRaceInfo2[5].Uin) {
				// 第六名完成
				std::string strnumber = std::to_string(numberddd6);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "很遗憾【" + NickName + "】你在上局比赛未满足获奖条件，扣除【" + itemname + "】【" + strnumber + "】个!!";
				ResponseStartGame(Client, reason.c_str());
				NotifyUseItemResult2(Client, itemidddd, numberddd6);
			}

			else if (ArrPlayerRaceInfo2[i].FinishTime==-1)
			{
				// 未完成
				std::string strnumber = std::to_string(numberddd6);
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(itemidddd);
				std::string reason = "很遗憾【" + NickName + "】你在上局比赛未完成，扣除【" + itemname + "】【" + strnumber + "】个!!";
				ResponseStartGame(Client, reason.c_str());
				NotifyUseItemResult2(Client, itemidddd, numberddd6);
			}

		}
	}
	else {
		// 这里可以添加对于房间人数不为6的其他处理逻辑，如果需要的话
		// 目前只是简单地输出提示信息，表示未处理这种情况
		std::string reason = "当前房间人数不是6，未进行相应道具奖励和扣除处理";
		ResponseStartGame(Client, reason.c_str());
	}
}
void ProcessBetResult(ClientNode* Client, RoomNode* Room) {
	int totalMilliseconds = ArrPlayerRaceInfo2[0].FinishTime;
	int milliseconds = totalMilliseconds % 1000;
	int seconds = (totalMilliseconds / 1000) % 60;
	int minutes = totalMilliseconds / (1000 * 60);

	std::stringstream ss;
	ss << std::setfill('0') << std::setw(2) << minutes << ":"
		<< std::setfill('0') << std::setw(2) << seconds << ":"
		<< std::setfill('0') << std::setw(2) << milliseconds / 10;
	//std::cout << ss.str() << std::endl;

	std::string str = ss.str();
	auto it = std::find_if(str.rbegin(), str.rend(), [](char c) { return std::isdigit(c); });
	//std::cout << *it << std::endl;    

	std::string result = (*it % 2 == 0) ? "双" : "单";

	// 遍历房间内所有玩家的下注信息
	for (const auto& betInfo : Room->betInfoVector) {
		if (betInfo.uin == Client->Uin) {
			if (betInfo.betType == result) {
				// 玩家猜对了
				ItemInfo itemadd;
				itemadd.ItemID = xiazhu;
				itemadd.ItemNum = betInfo.quantity;
				itemadd.AvailPeriod = 0;
				itemadd.ItemType = 0;
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(xiazhu);
				std::string winReason = "恭喜玩家【" + NickName + "】，你猜对了，获得【" + itemname + "】【" + std::to_string(betInfo.quantity) + "】个";
				ResponseStartGame(Client, winReason.c_str());
				PlayerDB_AddItem(Client, Client->Uin, xiazhu, betInfo.quantity, 0, false);
				NotifyClientAddItem(Client, 1, &itemadd);
			}
			else {
				// 玩家猜错了
				std::string NickName = Client->NickName;
				std::string itemname = GetItemName(xiazhu);
				std::string loseReason = "很遗憾【" + NickName + "】，你猜错了，扣除【" + itemname + "】【" + std::to_string(betInfo.quantity) + "】个";
				ResponseStartGame(Client, loseReason.c_str());
				NotifyUseItemResult2(Client, xiazhu, betInfo.quantity);
			}
			break;
		}
	}

}
MagicLampLight* MagicLampLight1 = NULL;
MagicCup* MagicCup1 = NULL;
MagicHouse2* MagicHouse4 = NULL;
CarTreasure2* CarTreasure1 = NULL;
void loadpz() {

	try
	{     
		YAML::Node config = YAML::LoadFile(".\\Config\\pz.yml"); 
		xiazhu = config["xiazhu"].as<int>();
		itemidnumber= config["itemidnumber"].as<int>();
		ccname= config["ccname"].as<std::string>();
		carid= config["carid"].as<int>();
		numbertype= config ["numbertype"].as<int>();
		Alltalktext = config["Alltalk"].as<std::string>();
		itemiddd = config["itemid"].as<UINT>(); 
		itemidddd = config["itemidd"].as<UINT>();
		numberdd1 = config["number1"].as<UINT>(); 
		numberdd2 = config["number2"].as<UINT>(); 
		numberdd3 = config["number3"].as<UINT>();  
		numberdd4 = config["number4"].as<UINT>(); 
		numberddd1 = config["numberd1"].as<UINT>();
		numberddd2 = config["numberd2"].as<UINT>();
		numberddd3 = config["numberd3"].as<UINT>();
		numberddd4 = config["numberd4"].as<UINT>();
		numberddd5=  config["numberd5"].as<UINT>(); 
		numberddd6 = config["numberd6"].as<UINT>(); 
		itemid1= config["itemid1"].as<UINT>();
		num= config["num"].as<UINT>();
		CostExchangeItemID= config["CostExchangeItemID"].as<DWORD>();
		MagicLampLight1 = new MagicLampLight();
		MagicCup1 = new MagicCup();
		MagicHouse4 = new MagicHouse2();
		CarTreasure1 = new CarTreasure2();
		if (MagicLampLight1)
		{
			YAML::Node MagicLampLight = config["MagicLampLight"];
			MagicLampLight1->LightItemID = MagicLampLight["LightItemID"].as<UINT>();
			MagicLampLight1->LightNum1 = MagicLampLight["LightNum1"].as<UINT>();
			MagicLampLight1->LightNum2 = MagicLampLight["LightNum2"].as<UINT>();
			MagicLampLight1->LightNum3 = MagicLampLight["LightNum3"].as<UINT>();
			MagicLampLight1->LightItemName = MagicLampLight["LightItemName"].as<std::string>();
		}
		if (MagicCup1)
		{
			YAML::Node MagicCup = config["MagicCup"];
			MagicCup1->CupItemID = MagicCup["CupItemID"].as<UINT>();
			MagicCup1->CupNum1 = MagicCup["CupNum1"].as<UINT>();
			MagicCup1->CupNum2 = MagicCup["CupNum2"].as<UINT>();
			MagicCup1->CupNum3 = MagicCup["CupNum3"].as<UINT>();
			MagicCup1->CupItemName = MagicCup["CupItemName"].as<std::string>();
		}
		if (MagicHouse4)
		{
			YAML::Node MagicHouse = config["MagicHouse"];
			MagicHouse4->MagicHouseItemID = MagicHouse["MagicHouseItemID"].as<UINT>();
			MagicHouse4->MagicHouseNum = MagicHouse["MagicHouseNum"].as<UINT>();
			MagicHouse4->MagicHouseItemName = MagicHouse["MagicHouseItemName"].as<std::string>();
		}
		if (CarTreasure1)
		{
			YAML::Node CarTreasure = config["CarTreasure"];
			CarTreasure1->CarTreasureItemID = CarTreasure["CarTreasureItemID"].as<UINT>();
			CarTreasure1->CarTreasureNum1 = CarTreasure["CarTreasureNum1"].as<UINT>();
			CarTreasure1->CarTreasureNum2 = CarTreasure["CarTreasureNum2"].as<UINT>();
			CarTreasure1->CarTreasureItemName = CarTreasure["CarTreasureItemName"].as<std::string>();
		}
	}
	catch (const std::exception&)
	{

		printf("load pz eroor\n");
		return;
		//exit(0);
	}
	printf("load pz success\n");
}
void NotifyRaceOver(ClientNode* Client, RoomNode* Room)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	char playernum = 0;
	BYTE* PlayerNum = p;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	Client->Experience += 25000;//+10000经验
	Client->Money += 1000;//+1000酷比
	sql = "UPDATE BaseInfo SET Experience=?,Money=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Experience);
		sqlite3_bind_int(stmt, 2, Client->Money);
		sqlite3_bind_int(stmt, 3, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	Write8(p, 0); //CurrentPlayerNum
	for (char i = 0; i < Room->CurrentPlayerNum; i++)
	{
		for (char i2 = 0; i2 < 6; i2++)
		{
			ClientNode* RoomClient = Room->Player[i2];
			if (RoomClient)
			{
				if (RoomClient->ranknumber == i && RoomClient->IsFinish == TRUE)
				{ //RaceScore
					playernum++;
					BYTE* pRaceScore = p;
					Write16(pRaceScore, 0); //len

					Write32(pRaceScore, RoomClient->Uin); //Uin
					Write32(pRaceScore, RoomClient->FinishTime); //FinTime
					Write32(pRaceScore, 0); //TP
					Write32(pRaceScore, 1000); //MoneyInc
					Write32(pRaceScore, RoomClient->Money); //TotalMoney
					Write32(pRaceScore, 25000); //ExpInc
					Write32(pRaceScore, RoomClient->Experience); //TotalExp

					//Write8(pRaceScore, 0xa); //AwardNum
					//m_iSpecialAward[]
					memcpy(pRaceScore, "\x0a\x00\x00\x00\x03\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x08\x00\x00\x00\x10\x00\x00\x00\x1a\x00\x00\x00\x1e\x00\x00\x00\x1f\x00\x00\x00\x22\x00\x00\x00\x23", 41);
					pRaceScore += 41;
					Write32(pRaceScore, 0); //TeamWorkExpInc
					Write32(pRaceScore, 0); //PropPoint
					Write32(pRaceScore, 0); //PropPointAddExp
					Write32(pRaceScore, 0); //LuckyMatchPointInc
					Write32(pRaceScore, 0); //LuckyMatchPointTotal
					Write32(pRaceScore, 0); //LuckyMatchScoreInc
					Write32(pRaceScore, 0); //LuckyMatchScoreTotal
					Write32(pRaceScore, 0); //LuckMoneyInc
					Write32(pRaceScore, 0); //LuckMoneyTotal
					Write32(pRaceScore, 0); //GuildScoreInc

					Write8(pRaceScore, 0); //CrazyPropAchieveNum
					//m_aiCrazyPropAchieve[]

					Write32(pRaceScore, 0); //IncWlMatchScore
					Write32(pRaceScore, 0); //IncWlDegree
					Write8(pRaceScore, 0); //IncItemNumByWl


					Write32(pRaceScore, 0); //WlMutiplyCard
					Write32(pRaceScore, 0); //SkateCoinInc
					Write32(pRaceScore, 0); //SkateCoinTotal
					Write32(pRaceScore, 0); //SkateCoinHistoryTotal
					Write32(pRaceScore, 0); //TotalCoupons


					Write8(pRaceScore, 0); //ChallengeCheer


					Write32(pRaceScore, 0); //LoveValue
					Write32(pRaceScore, 0); //SkateCoinEmperorBonus
					Write32(pRaceScore, 0); //DetailRecordID

					Write8(pRaceScore, 0); //HasGangsterResult


					{ //EquippedActiveKartInfo
						BYTE* pEquippedActiveKartInfo = pRaceScore;
						Write16(pEquippedActiveKartInfo, 0); //len

						Write8(pEquippedActiveKartInfo, 0); //HaveActiveInfo
						Write32(pEquippedActiveKartInfo, 0); //KartID
						Write32(pEquippedActiveKartInfo, 0); //ActiveLevel

						len = pEquippedActiveKartInfo - pRaceScore;
						Set16(pRaceScore, (WORD)len);
						pRaceScore += len;
					}


					Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo

					Write8(pRaceScore, 0); //HaveSkatePropRaceInfo


					Write8(pRaceScore, 0); //IsNewBox


					Write8(pRaceScore, 0); //HaveArrestScoreInfo

					Write8(pRaceScore, 0); //HasRankedMatchInfo


					Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo

					Write8(pRaceScore, 0); //TeamID

					Write8(pRaceScore, 0); //HasRankedMatchArenaInfo



					Write32(pRaceScore, 0); //DistanceToEnd
					Write8(pRaceScore, 0); //ShortDistancWinPoint
					Write8(pRaceScore, 0); //Status


					Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo



					Write8(pRaceScore, 0); //ProfessionLicenseAwardNum 职业生涯增长


					{ //RaceResult
						BYTE* pRaceResult = pRaceScore;
						Write16(pRaceResult, 0); //len

						Write8(pRaceResult, 0); //PLExpPowerValid
						Write8(pRaceResult, 0); //PLHonorPowerValid
						Write8(pRaceResult, 0); //ExpMultiNum
						Write8(pRaceResult, 0); //HonorMultiNum

						len = pRaceResult - pRaceScore;
						Set16(pRaceScore, (WORD)len);
						pRaceScore += len;
					}

					Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo


					Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData


					len = pRaceScore - p;
					Set16(p, (WORD)len);
					p += len;
					break;
				}
			}
		}
	}
	Set8(PlayerNum, playernum);
	Write8(p, 0); //WinTeamID
	Write32(p, 0); //WinType
	Write32(p, 0); //AwardTime
	Write8(p, 0); //LuckyMatchResult
	Write8(p, 0); //LuckyMatchType


	Write8(p, 1); //PlayerNumber
	{ //HideTaskResult
		BYTE* pHideTaskResult = p;
		Write16(pHideTaskResult, 0); //len

		Write32(pHideTaskResult, Client->Uin); //Uin
		Write32(pHideTaskResult, 0); //TaskId
		Write8(pHideTaskResult, 0); //HideTaskFinishResult

		len = pHideTaskResult - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //HasLadderMatchResult
	Write8(p, 0); //NeedFreshTutor
	Write8(p, 0); //hasMedalGameInfo


#ifndef ZingSpeed
	Write8(p, 0); //KickOffPlayerNumber
	Write8(p, 0); //EliminatedRacerNum
	Write8(p, 0); //TeamNum
	Write8(p, 0); //NPCRacerNum
	Write8(p, 0); //hasGameFrameInfo
	Write8(p, 0); //hasDesperateEscapeTrophyInfo
	Write8(p, 0); //HasGameStageInfo
#endif

	len = p - buf;
	SendToClient(Client, 513, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}
void NotifyRaceOverNew(ClientNode* Client, RoomNode* Room, bool First)
{
	/*RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room) {
		Room = GetBorderRoom(Client->BorderRoomID);
	}*/
	if (!Room) return;

	//Room->startStatus = 1;
	//struct PlayerRaceInfo
	//{
	//	UINT Uin;
	//	//UINT Round;
	//	UINT FinishTime;
	//	UINT Teamid;
	//};

	int Honor = 0;
	int SpeedCoin = 0;
	int RedTeam = 0;
	int BlueTeam = 0;
	int TeamScore = 10;
	int FirstTeam = 0;
	int WinTeam = 0;
	int mapid = Room->MapID;
	std::vector<BYTE> buf(819200); BYTE* p = buf.data();
	//BYTE* p = buf;
	size_t len;
	char playernum = 0;
	BYTE* PlayerNum = p;
	//PlayerRaceInfo ArrPlayerRaceInfo[12] = {};
	PlayerRaceInfo ArrPlayerRaceInfo[6] = {};
	for (int i = 0; i < 6; i++)
	{
		PlayerRaceInfo tmp;
		tmp.Uin = -1;
		tmp.FinishTime = -1;
		ArrPlayerRaceInfo[i] = tmp;

		if (Room->Player[i])
		{
			//完成时间如果是0还是会作为结算成绩进行排名
			//改为-1就是未完成了
			if (Room->Player[i]->FinishTime == 0)Room->Player[i]->FinishTime = -1;

			ArrPlayerRaceInfo[i].Uin = Room->Player[i]->Uin;
			ArrPlayerRaceInfo[i].FinishTime = Room->Player[i]->FinishTime;
			ArrPlayerRaceInfo[i].Teamid = Room->Player[i]->TeamID;
			ArrPlayerRaceInfo[i].kartid = Room->Player[i]->KartSkinID > 0 ? Room->Player[i]->KartSkinID : Room->Player[i]->KartID;

			ArrPlayerRaceInfo[i].HighestSpeed = Room->Player[i]->HighestSpeed;
			ArrPlayerRaceInfo[i].CollisionCount = Room->Player[i]->CollisionCount;
			ArrPlayerRaceInfo[i].N2OGatherCount = Room->Player[i]->N2OGatherCount;
			ArrPlayerRaceInfo[i].DriftCount = Room->Player[i]->DriftCount;
			ArrPlayerRaceInfo[i].SmallJetCount = Room->Player[i]->SmallJetCount; 
			ArrPlayerRaceInfo[i].DoubleJetCount = Room->Player[i]->DoubleJetCount;
			ArrPlayerRaceInfo[i].FlyJetCount = Room->Player[i]->FlyJetCount;
			ArrPlayerRaceInfo[i].FallJetCount = Room->Player[i]->FallJetCount;
			ArrPlayerRaceInfo[i].RankGradeLevel = RankGradeLevel[Room->Player[i]->GradeLevel];

			if (mapid < 100) {
				mapid = Room->Player[i]->MapID;
			}
			playernum++;
		}
	}

	auto cmp_PlayerRaceInfo = [](PlayerRaceInfo& a, PlayerRaceInfo& b) -> bool
		{
			if (a.FinishTime == b.FinishTime) {
				return  a.Uin < b.Uin;
			}
			else {
				return  a.FinishTime < b.FinishTime;
			}

		};

	//名次排序
	std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);
	//std::sort(ArrPlayerRaceInfo, ArrPlayerRaceInfo + 6, cmp_PlayerRaceInfo);

	if (First) {
		InsertBattleRecord(ArrPlayerRaceInfo, mapid, 0);
	}
		
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int TotalExp = 0;
	int Money = 0;
	Write8(p, playernum); //CurrentPlayerNum
	for (int i = 0; i < playernum; i++) {
		if (ArrPlayerRaceInfo[i].Uin == Client->Uin) {
			Client->Experience += 25000;//+10000经验
			Client->Money += 1000;//+1000酷比
			sql = "UPDATE BaseInfo SET Experience=?,Money=? WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Experience);
				sqlite3_bind_int(stmt, 2, Client->Money);
				sqlite3_bind_int(stmt, 3, Client->Uin);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;


		}

		sql = "SELECT Experience,SuperMoney,Money FROM BaseInfo  WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, ArrPlayerRaceInfo[i].Uin);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				Money = sqlite3_column_int(stmt, 2);
				TotalExp = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		if (i == 0) {
			FirstTeam = ArrPlayerRaceInfo[i].Teamid;
		}

		if (ArrPlayerRaceInfo[i].Teamid == 0 && ArrPlayerRaceInfo[i].FinishTime != -1) {
			RedTeam += TeamScore;
		}
		else if (ArrPlayerRaceInfo[i].Teamid == 1 && ArrPlayerRaceInfo[i].FinishTime != -1)
		{
			BlueTeam += TeamScore;
		}
		if (i == 5) {
			TeamScore = 1;
		}
		else {
			TeamScore -= 2;
		}


		BYTE* pRaceScore = p;
		Write16(pRaceScore, 0); //len

		Write32(pRaceScore, ArrPlayerRaceInfo[i].Uin); //Uin
		Write32(pRaceScore, ArrPlayerRaceInfo[i].FinishTime); //FinTime
		Write32(pRaceScore, 0); //TP
		Write32(pRaceScore, 1000); //MoneyInc
		Write32(pRaceScore, Money); //TotalMoney
		Write32(pRaceScore, 20000); //ExpInc
		Write32(pRaceScore, TotalExp); //TotalExp

		//Write8(pRaceScore, 0xa); //AwardNum
		//m_iSpecialAward[]
		memcpy(pRaceScore, "\x0a\x00\x00\x00\x03\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x08\x00\x00\x00\x10\x00\x00\x00\x1a\x00\x00\x00\x1e\x00\x00\x00\x1f\x00\x00\x00\x22\x00\x00\x00\x23", 41);
		pRaceScore += 41;
		Write32(pRaceScore, 0); //TeamWorkExpInc
		Write32(pRaceScore, 0); //PropPoint
		Write32(pRaceScore, 0); //PropPointAddExp
		Write32(pRaceScore, 0); //LuckyMatchPointInc
		Write32(pRaceScore, 0); //LuckyMatchPointTotal
		Write32(pRaceScore, 0); //LuckyMatchScoreInc
		Write32(pRaceScore, 0); //LuckyMatchScoreTotal
		Write32(pRaceScore, 0); //LuckMoneyInc
		Write32(pRaceScore, 0); //LuckMoneyTotal
		Write32(pRaceScore, 0); //GuildScoreInc

		Write8(pRaceScore, 0); //CrazyPropAchieveNum
		//m_aiCrazyPropAchieve[]

		Write32(pRaceScore, 0); //IncWlMatchScore
		Write32(pRaceScore, 0); //IncWlDegree
		Write8(pRaceScore, 0); //IncItemNumByWl


		Write32(pRaceScore, 0); //WlMutiplyCard
		Write32(pRaceScore, 0); //SkateCoinInc
		Write32(pRaceScore, 0); //SkateCoinTotal
		Write32(pRaceScore, 0); //SkateCoinHistoryTotal
		Write32(pRaceScore, 0); //TotalCoupons


		Write8(pRaceScore, 0); //ChallengeCheer


		Write32(pRaceScore, 0); //LoveValue
		Write32(pRaceScore, 0); //SkateCoinEmperorBonus
		Write32(pRaceScore, 0); //DetailRecordID

		Write8(pRaceScore, 0); //HasGangsterResult


		{ //EquippedActiveKartInfo
			BYTE* pEquippedActiveKartInfo = pRaceScore;
			Write16(pEquippedActiveKartInfo, 0); //len

			Write8(pEquippedActiveKartInfo, 0); //HaveActiveInfo
			Write32(pEquippedActiveKartInfo, 0); //KartID
			Write32(pEquippedActiveKartInfo, 0); //ActiveLevel

			len = pEquippedActiveKartInfo - pRaceScore;
			Set16(pRaceScore, (WORD)len);
			pRaceScore += len;
		}


		Write8(pRaceScore, 0); //HasWeRelayRaceOverInfo

		Write8(pRaceScore, 0); //HaveSkatePropRaceInfo


		Write8(pRaceScore, 0); //IsNewBox


		Write8(pRaceScore, 0); //HaveArrestScoreInfo

		Write8(pRaceScore, 0); //HasRankedMatchInfo


		Write8(pRaceScore, 0); //HaveCrazyChaseScoreInfo

		Write8(pRaceScore, Client->TeamID); //TeamID

		Write8(pRaceScore, 0); //HasRankedMatchArenaInfo



		Write32(pRaceScore, 0); //DistanceToEnd
		Write8(pRaceScore, 0); //ShortDistancWinPoint
		Write8(pRaceScore, 0); //Status


		Write8(pRaceScore, 0); //HaveRankedMatchSpeedKingInfo



		Write8(pRaceScore, 0); //ProfessionLicenseAwardNum 职业生涯增长


		{ //RaceResult
			BYTE* pRaceResult = pRaceScore;
			Write16(pRaceResult, 0); //len

			Write8(pRaceResult, 0); //PLExpPowerValid
			Write8(pRaceResult, 0); //PLHonorPowerValid
			Write8(pRaceResult, 0); //ExpMultiNum
			Write8(pRaceResult, 0); //HonorMultiNum

			len = pRaceResult - pRaceScore;
			Set16(pRaceScore, (WORD)len);
			pRaceScore += len;
		}

		Write8(pRaceScore, 0); //HaveRankedMatchExtraInfo


		Write8(pRaceScore, 0); //HasYuLeJiaNianHuaComputeData


		len = pRaceScore - p;
		Set16(p, (WORD)len);
		p += len;


	}
	Jianglisai(Client, Room);
	Set8(PlayerNum, playernum);

	if (RedTeam > BlueTeam) {
		WinTeam = 0;
	}
	else if (RedTeam < BlueTeam) {
		WinTeam = 1;
	}
	else {
		WinTeam = FirstTeam;
	}
	Write8(p, WinTeam); //WinTeamID
	Write32(p, 0); //WinType
	Write32(p, 0); //AwardTime
	Write8(p, 0); //LuckyMatchResult
	Write8(p, 0); //LuckyMatchType


	Write8(p, 1); //PlayerNumber
	{ //HideTaskResult
		BYTE* pHideTaskResult = p;
		Write16(pHideTaskResult, 0); //len

		Write32(pHideTaskResult, Client->Uin); //Uin
		Write32(pHideTaskResult, 0); //TaskId
		Write8(pHideTaskResult, 0); //HideTaskFinishResult

		len = pHideTaskResult - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //HasLadderMatchResult
	Write8(p, 0); //NeedFreshTutor
	Write8(p, 0); //hasMedalGameInfo


#ifndef ZingSpeed
	Write8(p, 0); //KickOffPlayerNumber
	Write8(p, 0); //EliminatedRacerNum
	Write8(p, 0); //TeamNum
	Write8(p, 0); //NPCRacerNum
	Write8(p, 0); //hasGameFrameInfo
	Write8(p, 0); //hasDesperateEscapeTrophyInfo
	Write8(p, 0); //HasGameStageInfo
#endif

	len = p - buf.data();
	SendToClient(Client, 513, buf.data(), len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

void NotifyGameOver(ClientNode* Client, USHORT LeaveGameType, BYTE ParaNum, int* ParaList)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	
	Write16(p, 0); //ResultID

#ifndef ZingSpeed
	Write8(p, 0); //StageIndex
	Write8(p, 0); //ReturnHall
	Write8(p, 0); //WaitEnterRoom
	Write16(p, LeaveGameType); //LeaveGameType
	Write8(p, ParaNum); //ParaNum
	for (size_t i = 0; i < ParaNum; i++)
	{
		//m_aiParaList[]
		Write32(p, ParaList[i]);
	}
#endif

	len = p - buf;
	SendToClient(Client, 514, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

void RequestTransferByTCPA(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	char Ver = Read8(Body);
	int Seq = Read32(Body);
	char DstNum = Read8(Body);
	
	struct DstInfo
	{
		USHORT PlayerID;
		UINT Uin;
	};
	DstInfo aDstInfo[6];
	for (char i = 0; i < DstNum; i++)
	{
		BYTE* pDstInfo = Body;
		USHORT len = Read16(pDstInfo);

		aDstInfo[i].PlayerID = Read16(pDstInfo);
		aDstInfo[i].Uin = Read32(pDstInfo);

		Body += len;
	}
	USHORT BuffLen = Read16(Body);
	RoomNode* Room = NULL;
	if (Client->RoomID != 0 && Client->TaskID == 0)
	{
		Room = GetRoom(Client->RoomID);
	}
	else
	{
		Room = GetBorderRoom(Client->BorderRoomID);
	}


	if (!Room)
	{
		return;
	}
	for (char i = 0; i < DstNum; i++)
	{
		for (char i2 = 0; i2 < 6; i2++)
		{
			ClientNode* RoomClient = Room->Player[i2];
			if (RoomClient)
			{
				if (RoomClient->Uin == aDstInfo[i].Uin)
				{
					if (RoomClient->IsReady)
					{
						NotifyTranferByTCP(RoomClient, Client->Uin, Client->ConnID, Seq, Body, BuffLen);
					}
					break;
				}
			}
		}
	}
}
void RequestTransferByTCP(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//DWORD dwStart = GetTickCount64();
	//对局方式为PVP时 Client指针指向为空 会导致Room为空
	//如果启动UDP服务器需要禁止该消息就不会走这个消息
	UINT Uin = Read32(Body);
	RoomNode* Room = NULL;
	if (Client->RoomID != 0)
	{
		Room = GetRoom(Client->RoomID);
	}
	else
	{
		Room = GetBorderRoom(Client->BorderRoomID);
	}
	if (!Room)
	{
		return;
	}
	UINT Time = Read32(Body);

	char Ver = Read8(Body);
	int Seq = Read32(Body);
	char DstNum = Read8(Body);
	//printf("ClientUin:%d Transfer\n", Client->Uin);
	//printf("Client->RoomID:%d\n", Client->RoomID);
	//printf("Client->BorderRoomID:%d\n", Client->BorderRoomID);
	//printf("ClientTaskID:%d\n", Client->TaskID);
	
	/*DstInfo aDstInfo[6] = {0};
	for (char i = 0; i < DstNum; i++)
	{
		BYTE* pDstInfo = Body;
		USHORT len = Read16(pDstInfo);

		aDstInfo[i].PlayerID = Read16(pDstInfo);
		aDstInfo[i].Uin = Read32(pDstInfo);
		//printf("TransferByTCP ClientUin:%d to DstUin:%d\n",Uin, aDstInfo[i].Uin);
		//fflush(stdout);
		Body += len;
	}*/
	Body += 8*DstNum;
	
	
	USHORT BuffLen = Read16(Body);
	
	for (char i2 = 0; i2 < 6; i2++)
	{
		ClientNode* RoomClient =Room->Player[i2];
		if (RoomClient&&RoomClient!=Client)
		{
			for (int i = 0; i < 6; i++)
			{
				NotifyTranferByTCP(RoomClient, Client->Uin, Client->ConnID, Seq, Body, BuffLen);
			}
		}
	}	
	//DWORD dwUsed = GetTickCount64() - dwStart; //计算该函数所消耗的时间
		//printf("lost:%d ms\n", dwUsed);
}
void NotifyTranferByTCP(ClientNode* Client, UINT SrcUin, USHORT SrcPlayerID, int Seq, BYTE* Buff, int Bufflen)
{
	
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, SrcUin);
	Write16(p, SrcPlayerID);
	Write8(p, 0); //Ver
	Write32(p, Seq);
	Write16(p, Bufflen);
	memcpy(p, Buff, Bufflen);
	p += Bufflen;


	len = p - buf;
	SendToClient(Client, 560, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void NotifyAddPropBySkillStone(ClientNode* Client, int StoneSkillType, short PropID, int PropIndex)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, StoneSkillType);
	Write16(p, PropID);
	Write32(p, PropIndex);

	len = p - buf;
	SendToClient(Client, 908, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
}

/*

｜No.1 荣耀战狮｜

赛车技能

在使用氮气或道具时有一定概率触发，接下来一段时间内 小喷动力提升以及 时间延长。

参考NotifyAddPropBySkillStone添加氮气道具

｜No.2 流影霸主｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个

赛车技能

通过在竞速模式中 积攒氮气获得 隐身技能，按空格键即可触发， 开局自带一个隐身技能。

｜No.3 蓝魔尊｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个

赛车技能

当玩家装备进行个人竞速模式游戏时，如道具格内 已有一个氮气，所获得的 下一个氮气将转化为 组队氮气，且 完成6人竞速赛获得经验+50％。

蓝魔鬼进阶版，蓝色和白色的车身尽显大气，可以装有3个竞速宝石槽和1个道具宝石槽，让你在赛场上驰聘纵横。

｜No.4 雷霆先锋｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个

赛车技能

装备后【个人竞速】模式中，如果 集满两个氮气，必定有且只有一个成为 蓝色氮气。

｜No.5 雷克｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个

赛车技能

集完 两个氮气后 再集一管，其中一个氮气的颜色会变成 紫色氮气，最多可以两个氮气都变成紫色。

参考NotifyAddPropBySkillStone添加氮气道具

｜No.6 时之沧影｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个


赛车技能

装备此赛车在进行比赛时，车尾带 个人记录 倒计时秒表特效。

参考RequestReportCurrentInfo消息处理获取比赛倒计时

｜No.7 亡灵剃刀｜

赛车等级： A丨喷口数量： 5个丨宝石槽数： 4个

赛车技能

当玩家装备亡灵剃刀在竞速模式或道具模式下游戏时，可以 查看到单局内 所有玩家的道具信息。

*/
//显示情侣超级氮气空格大招
void NotifyLM2CCooperInc(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write8(p, 0); //Reason
	Write16(p, 0); //CooperInc
	Write16(p, 0); //CurAccuCooper
	Write32(p, 0); //TotalCooper
	Write8(p, 0); //BeTriggerSuperJet
	Write8(p, 0); //SuperJetTime
	Write8(p, 0); //TriggerLoveTimeLimit
	Write32(p, 0); //NoCooperDistance
	Write32(p, Client->Uin); //Uin

	len = p - buf;
	SendToClient(Client, 11338, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseC2LMTriggerSuperJet(ClientNode* Client)
{//情侣超级氮气特效
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 0); //SkillID
	Write8(p, 0); //SkillType
	len = p - buf;
	SendToClient(Client, 11339, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyLM2CSuperJet(ClientNode* Client)
{//喷气显示情侣爱心
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p,Client->Uin); //SuperJetTeamMateUin
	Write8(p, 0); //SkillID
	Write8(p, 0); //SkillType
	Write8(p, 0); //IsAck
	len = p - buf;
	SendToClient(Client, 11340, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestReportDrift(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int DriftFlag = Read32(p);
	int AccelerateFuelInc = Read32(p);
	bool OnlyAccelSelfFue = Read8(p);
	UINT StartLapTime = Read32(p);
	UINT CurLapTime = Read32(p);

}

//添加超级氮气
void ResponseGetSuperN2O(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	int temp = 0;
	Write16(p, 0); //ResultID

	if (Client->SuperJetKartFuelInc >= 6000)
	{
		Write16(p, 777); //PropID玉麒麟超级氮气必须writekartphy写入777信息才生效
		Client->SuperJetKartFuelInc = 0;
		Client->CurrentAccelerateFuel = 0;
		temp = 100;
	}
	else
	{
		Write16(p, 0);
		Client->CurrentAccelerateFuel = 0;
		temp = 180;
		
	}
	Write32(p, 1); //PropIndex
	Write32(p, 0); //CurrentAccelerateFuel
	Write8(p, 0); //ReasonLen
	//printf("temp:%d\n", temp);

	Write32(p, temp); //SuperJetKartFuelInc 玉麒麟superjet进度条增长量

	len = p - buf;
	SendToClient(Client, 119, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	
	}
void NotifyUseProp(ClientNode* RoomClient,UINT DstUin, UINT Uin, UINT PropID)
{
	//通知别人使用道具效果 如氮气特效 导弹命中

	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, PropID); //PropID
	Write32(p, DstUin); //DstUin
	Write32(p, 0); //PropPosition
	Write32(p, 0); //PropPosition
	Write32(p, 0); //PropPosition
	Write32(p, 0); //PropIndex
	Write16(p, 0); //NewID
	Write32(p, 0); //ItemID
	Write32(p, 0); //StoneSkillType
	Write32(p, 0); //LapTime
	Write8(p, 0); //DstUinNum
	//Write32(p, 0); //DstUin[]
	Write8(p, 0); //PropUseMode
	Write8(p, 0); //QueryUinNum
	//Write32(p, 0); //QueryUin[]
	Write8(p, 0); //DstType
	Write8(p, 0); //Position
	Write8(p, 0); //ParaNum
	//Write32(p, 0); //ParaList[]
	Write8(p, 0); //Status
	Write8(p, 0); //PropPosIdx
	Write8(p, 0); //PropSecType
	Write8(p, 0); //PassedCheckPointNum
	//Write16(p, 0); //PassedCheckPointIDs[]
	Write16(p, 0); //SubPropID
	Write8(p, 0); //OtherPropPosNum
	len = p - buf;
	SendToClient(RoomClient, 517, buf, len, RoomClient->ConnID, FE_PLAYER, RoomClient->ConnID, Notify);
}
void RequestUseProp2(ClientNode* Client, BYTE* Body, size_t BodyLen)
{//使用道具时就会触发这个请求消息 如氮气 其他道具等
	if (Client->TaskID == 0xFFFC&&!rankstone)
	{
		return;
	}
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	short PropID = Read16(Body);
	Client->PropID = PropID;
	if (34 == PropID)
	{
		Client->SuperJet = 0;
	}
	UINT DstUin = Read32(Body);

	//m_aiCurrentPosition[3]
	Body += 3 * 4;

	int PropIndex = Read32(Body);
	short NewID = Read16(Body);
	char IsClearProp = Read8(Body);
	BYTE DstType = Read8(Body);
	int MyUseItemID = Read32(Body);
	int DstUseItemID = Read32(Body);
	BYTE IsConvertMode = Read8(Body);
	int StoneSkillType = Read32(Body);
	UINT LapTime = Read32(Body);
	BYTE DstUinNum = Read8(Body);
	//m_au32DstUin[]
	
	BYTE PropUseMode = Read8(Body);
	BYTE QueryUinNum = Read8(Body);
	//m_au32QueryUin[]
	
#ifndef ZingSpeed
	UCHAR CurrentSelfRank = Read8(Body);
	UCHAR CurrentTeammateRank = Read8(Body);
	UCHAR Position = Read8(Body);
	char PropSecType = Read8(Body);
	UCHAR PropPosIdx = Read8(Body);
	UINT NPCUin = Read32(Body);
	UCHAR UsePropProtoMode = Read8(Body);
	short SubPropID = Read16(Body);
	UCHAR OtherPropPosNum = Read8(Body);
#endif

#ifdef DEBUG
	printf("PropID:%d, DstUin:%d, PropIndex:%d, StoneSkillType:%d\n", PropID, DstUin, PropIndex, StoneSkillType);
#endif
	//printf("PropID:%d, DstUin:%d, PropIndex:%d, StoneSkillType:%d\n", PropID, DstUin, PropIndex, StoneSkillType);
	//int Prob = 380;//六级重生发动率
	//int Prob = 290;
	RoomNode* Room1 = reinterpret_cast<RoomNode*>(Client->PlayerRoom);
	if (Room1) {
		if (Room1->GameType == 112){
			return;
		}



	}

	

	if ((rand() % 1000) + Prob > 1000)
	{
		//重生发动 添加氮气道具 
		NotifyAddPropBySkillStone(Client, PropID, 1, PropIndex);
	}
	//ResponseGetSuperN2O(Client);
	RoomNode* Room = NULL;
	if (Client->RoomID != 0)
	{
		Room = GetRoom(Client->RoomID);//通知其他人看到道具效果
	}
	else 
	{
		Room = GetBorderRoom(Client->BorderRoomID);
	}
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
				NotifyUseProp(RoomClient, DstUin, Uin, PropID);
			}
		}
	}
	

}

void NotifyAddPropByxiaolv(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 34); //PropID
	Write32(p, 1); //PropIdx
	//Write32(p, 0); //ItemID
	//Write32(p, 0); //StoneSkillType

	len = p - buf;
	SendToClient(Client, 526, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
//添加超级氮气
void ResponseGetSuperN2O2(ClientNode* Client)
{
	if (Client->SuperJet == 0)
	{
		Client->SuperJet = 1;//超级喷未使用标志 使用后才继续生产
		BYTE buf[8192]; BYTE* p = buf; size_t len;
		Write16(p, 0); //ResultID
		Write32(p, Client->Uin); //Uin
		Write16(p, 34); //PropID
		//34 433紫色氮气 2002蓝色氮气 71火球 176 190其他氮气 555火焰氮气 
		//777玉麒麟专属超级氮气
		Write32(p, 1); //PropIndex
		Write8(p, 0); //GetPropType
		Write32(p, 0); //AwardItemID
		Write8(p, 0); //ReasonLen
		Write16(p, 1); //PropPositionNO
		Write32(p, 0); //ActIDForClient
#ifndef ZingSpeed
		Write8(p, 0); //GetPropSecType
		Write8(p, 1); //PropPosIdx
		Write32(p, 0); //NPCUin
		Write8(p, 0); //ParaNum
		//Write32(p, 0); //ParaList[]
#endif
		len = p - buf;
		SendToClient(Client, 124, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	}
}

void NotifySkillStoneKartInfo(ClientNode* Client, UINT ItemNum, KartStoneItemInfo* Items, bool HasMoreInfo)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); //Uin

	Write32(p, ItemNum); //StoneKartNum
	for (int i = 0; i < ItemNum; i++)
	{
		BYTE* pKartStoneGrooveInfo = p;
		Write16(pKartStoneGrooveInfo, 0); //len
		Write32(pKartStoneGrooveInfo, Items[i].KartId);
		BYTE* pStoneGrooveNum = pKartStoneGrooveInfo;
		Write32(pKartStoneGrooveInfo, 0); //StoneGrooveNum
		{
			int StoneGrooveNum = 0;
			const char* sql = NULL;
			sqlite3_stmt* stmt = NULL;
			int result;
			sql = "SELECT StoneUseOccaType,SkillStoneID  FROM KartStone WHERE ID = ?;";
			result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Items[i].StoneID);
				while (sqlite3_step(stmt) == SQLITE_ROW)
				{ //StoneGrooveInfo
					StoneGrooveNum++;

					BYTE* pStoneGrooveInfo = pKartStoneGrooveInfo;
					Write16(pStoneGrooveInfo, 0); //len

					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 0)); //StoneUseOccaType
					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 1)); //SkillStoneID

					len = pStoneGrooveInfo - pKartStoneGrooveInfo;
					Set16(pKartStoneGrooveInfo, (WORD)len);
					pKartStoneGrooveInfo += len;
				}
			}
			else
			{
				printf("%s\n", sqlite3_errmsg(Client->PlayerDB2));
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			Set32(pStoneGrooveNum, StoneGrooveNum);
		}
		len = pKartStoneGrooveInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, HasMoreInfo); //HasMoreInfo
	len = p - buf;
	SendToClient(Client, 228, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifySkillStoneKartMoreInfo(ClientNode* Client, UINT ItemNum, KartStoneItemInfo* Items, bool HasMoreInfo)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //uin
	Write32(p, ItemNum); //StoneKartNum
	for (int i = 0; i < ItemNum; i++)
	{
		BYTE* pKartStoneGrooveInfo = p;
		Write16(pKartStoneGrooveInfo, 0); //len
		Write32(pKartStoneGrooveInfo, Items[i].KartId);
		BYTE* pStoneGrooveNum = pKartStoneGrooveInfo;
		Write32(pKartStoneGrooveInfo, 0); //StoneGrooveNum
		{
			int StoneGrooveNum = 0;
			const char* sql = NULL;
			sqlite3_stmt* stmt = NULL;
			int result;
			sql = "SELECT StoneUseOccaType,SkillStoneID  FROM KartStone WHERE ID = ?;";
			result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Items[i].StoneID);
				while (sqlite3_step(stmt) == SQLITE_ROW)
				{ //StoneGrooveInfo
					StoneGrooveNum++;

					BYTE* pStoneGrooveInfo = pKartStoneGrooveInfo;
					Write16(pStoneGrooveInfo, 0); //len

					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 0)); //StoneUseOccaType
					Write32(pStoneGrooveInfo, sqlite3_column_int(stmt, 1)); //SkillStoneID

					len = pStoneGrooveInfo - pKartStoneGrooveInfo;
					Set16(pKartStoneGrooveInfo, (WORD)len);
					pKartStoneGrooveInfo += len;
				}
			}
			else
			{
				printf("%s\n", sqlite3_errmsg(Client->PlayerDB2));
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			Set32(pStoneGrooveNum, StoneGrooveNum);
		}
		len = pKartStoneGrooveInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	
	Write8(p, HasMoreInfo); //HasNext

	len = p - buf;
	SendToClient(Client, 28416, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestGetProp(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	if (Client->TaskID == 0xFFFF || Client->TaskID == 0xFFFE)
	{
		return;
	}
	BYTE* p = Body;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	short PropPositionNO = Read16(p);
	bool CurrentRank = Read8(p);
	//int CurrentPosition[3] = Read32(p);
	//int PreviousInterval = Read32(p);
	//char GetPropType = Read8(p);
	//bool TeammateRank = Read8(p);
	//char PointArrayIdx = Read8(p);
	//UINT LapTime = Read32(p);
#ifndef ZingSpeed
	//char GetPropSecType = Read8(p);
	//UCHAR PropPosIdx = Read8(p);
	//UINT NPCUin = Read32(p);
	//UCHAR ParaNum = Read8(p);
	//UINT ParaList[] = Read32(p);
#endif

	ResponseGetProp(Client);
}
void ResponseGetProp(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	static WORD PropIDs[] = { 1,2,3,4,5,6,7,8,9,10,15,16,18,21,25,27,41,43,44,45,46,47,49,50,51,53 };
	static int Index = 0;
	Index++;
	if (Index >= sizeof(PropIDs) / sizeof(WORD))
	{
		Index = 0;
	}
	//printf("%d\n", Index);

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write16(p, PropIDs[Index]); //PropID
	Write32(p, 0); //PropIndex
	Write8(p, 0); //GetPropType
	Write32(p, 0); //AwardItemID
	Write8(p, 0); //ReasonLen
	Write16(p, 0); //PropPositionNO
	Write32(p, 0); //ActIDForClient
#ifndef ZingSpeed
	Write8(p, 0); //GetPropSecType
	Write8(p, 0); //PropPosIdx
	Write32(p, 0); //NPCUin
	Write8(p, 0); //ParaNum
	Write32(p, 0); //ParaList[]
#endif


	len = p - buf;
	SendToClient(Client, 124, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void NotifyMsgBox(ClientNode* Client)
{
	BYTE buf[8192]; 
	BYTE* p = buf; 
	size_t len;

	Write8(p, 0); //MsgType
	{ //MsgBox
		BYTE* pMsgBox = p;
		Write16(pMsgBox, 0); //len

		{ //OnlineTaskMsg
			BYTE* pOnlineTaskMsg = pMsgBox;
			Write16(pOnlineTaskMsg, 0); //len

			Write8(pOnlineTaskMsg, 0); //MsgType
			Write32(pOnlineTaskMsg, 0); //OpenDate
			Write32(pOnlineTaskMsg, 0); //OpenTime
			Write32(pOnlineTaskMsg, 0); //CloseDate
			Write32(pOnlineTaskMsg, 0); //CloseTime
			Write8(pOnlineTaskMsg, 0); //IsToday
			Write8(pOnlineTaskMsg, 0); //URLLen
			Write8(pOnlineTaskMsg, 0); //WeekLimit

			len = pOnlineTaskMsg - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //VipPages
			BYTE* pVipPages = pMsgBox;
			Write16(pVipPages, 0); //len

			Write8(pVipPages, 0); //URLLen1
			Write8(pVipPages, 0); //URLLen2
			Write8(pVipPages, 0); //URLLen3

			len = pVipPages - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //ActivitiesAd
			BYTE* pActivitiesAd = pMsgBox;
			Write16(pActivitiesAd, 0); //len

			Write8(pActivitiesAd, 0); //URLLen

			len = pActivitiesAd - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //MatchSchedule
			BYTE* pMatchSchedule = pMsgBox;
			Write16(pMatchSchedule, 0); //len

			Write8(pMatchSchedule, 0); //URLLen

			len = pMatchSchedule - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //LoadingAd
			BYTE* pLoadingAd = pMsgBox;
			Write16(pLoadingAd, 0); //len

			Write8(pLoadingAd, 0); //Ver
			Write8(pLoadingAd, 0); //URLLen

			len = pLoadingAd - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //TaskAdvAd
			BYTE* pTaskAdvAd = pMsgBox;
			Write16(pTaskAdvAd, 0); //len

			Write8(pTaskAdvAd, 0); //URLLen

			len = pTaskAdvAd - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //LoginAd
			BYTE* pLoginAd = pMsgBox;
			Write16(pLoginAd, 0); //len

			Write8(pLoginAd, 0); //URLLen

			len = pLoginAd - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}
		{ //T3Ad
			BYTE* pT3Ad = pMsgBox;
			Write16(pT3Ad, 0); //len

			Write8(pT3Ad, 0); //URLLen1
			Write8(pT3Ad, 0); //URLLen2
			Write8(pT3Ad, 0); //URLLen3
			Write8(pT3Ad, 0); //URLLen4

			len = pT3Ad - pMsgBox;
			Set16(pMsgBox, (WORD)len);
			pMsgBox += len;
		}

		len = pMsgBox - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 596, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Notify);
}

void NotifySvrConfig(ClientNode* Client) //服务端配置
{

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	
	Write32(p, 5000); //GuildScoreThreshold

	{ //LuckyMatchCfg 
		BYTE* pLuckyMatchCfg = p;
		Write16(pLuckyMatchCfg, 0); //len

		const char Time[50] = "";
		memcpy(pLuckyMatchCfg, Time, 50);
		pLuckyMatchCfg += 50;

		const char Award[50] = "";
		memcpy(pLuckyMatchCfg, Award, 50);
		pLuckyMatchCfg += 50;

		const char StartCondition[50] = "";
		memcpy(pLuckyMatchCfg, StartCondition, 50);
		pLuckyMatchCfg += 50;

		Write32(pLuckyMatchCfg, 0); //LuckyMoney

		const char MatchTitle[50] = "";
		memcpy(pLuckyMatchCfg, MatchTitle, 50);
		pLuckyMatchCfg += 50;


		len = pLuckyMatchCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //MsgStoneSysCfg
		BYTE* pMsgStoneSysCfg = p;
		Write16(pMsgStoneSysCfg, 0); //len

		Write8(pMsgStoneSysCfg, 1); //StoneSkillTakeEffect

		{ //SkillStoneCfg
			BYTE* pSkillStoneCfg = pMsgStoneSysCfg;
			Write16(pSkillStoneCfg, 0); //len

			BYTE* pSkillStoneNum = pSkillStoneCfg;
			Write32(pSkillStoneCfg, 0); //SkillStoneNum
			size_t Num = MSingleSkillStoneCfg->Size;
			for (size_t i = 0; i < Num; i++)
			{
				//SingleSkillStoneCfg
				BYTE* pSingleSkillStoneCfg = pSkillStoneCfg;
				Write16(pSingleSkillStoneCfg, 0); //len

				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].StoneID);
				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].ActiveCondVal1);
				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].UseCountUpperlimit);
				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].ActiveSuccessProb);
				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].CoolTime);
				Write32(pSingleSkillStoneCfg, MSingleSkillStoneCfg->SkillStoneCfg[i].GenResultVal1);

				len = pSingleSkillStoneCfg - pSkillStoneCfg;
				Set16(pSkillStoneCfg, (WORD)len);
				pSkillStoneCfg += len;
			}
			Set32(pSkillStoneNum, Num);
				
			len = pSkillStoneCfg - pMsgStoneSysCfg;
			Set16(pMsgStoneSysCfg, (WORD)len);
			pMsgStoneSysCfg += len;
		}

		Write32(pMsgStoneSysCfg, 0); //Kart2StoneGrooveNum
		/*
m_stMsgStoneSysCfg.m_astKart2StoneGrooveCfg[].m_iKartID
m_stMsgStoneSysCfg.m_astKart2StoneGrooveCfg[].m_iInitStoneGrooveNum
m_stMsgStoneSysCfg.m_astKart2StoneGrooveCfg[].m_aiStoneUseOccasionType[MAX_KART_STONE_GROOVE_NUM]
		*/


		len = pMsgStoneSysCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}


	{ //UITitleDispInfo 标题显示设置
		BYTE* pUITitleDispInfo = p;
		Write16(pUITitleDispInfo, 0); //len

		struct
		{
			bool GameName : 1;
			bool Version : 1;
			bool WorldName : 1;
			bool Ad : 1;
			bool NickName : 1;
			bool Unknown1 : 1;
			bool Unknown2 : 1;
			bool Unknown3 : 1;
		} DisplayBitMap{ 1,0,1,1,1,0,0,0 };
		memcpy(pUITitleDispInfo, &DisplayBitMap, sizeof(DisplayBitMap));
		pUITitleDispInfo += sizeof(DisplayBitMap);

		{ //ADText
			BYTE* pADText = pUITitleDispInfo;
			Write16(pADText, 0); //len

			len = strlen(UITitleDispInfo_ADText.c_str());
			Write8(pADText, (BYTE)len); //TextLen
			memcpy(pADText, UITitleDispInfo_ADText.c_str(), len);
			pADText += len;

			len = pADText - pUITitleDispInfo;
			Set16(pUITitleDispInfo, (WORD)len);
			pUITitleDispInfo += len;
		}

		len = pUITitleDispInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //LoaderTipInfo 
		BYTE* pLoaderTipInfo = p;
		Write16(pLoaderTipInfo, 0); //len

		Write32(pLoaderTipInfo, 0); //Version
		Write8(pLoaderTipInfo, 0); //TipsNum
		//m_stLoaderTipInfo.m_astLoaderTipText[].m_u8TextLen


		len = pLoaderTipInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //MailSysAD
		BYTE* pMailSysAD = p;
		Write16(pMailSysAD, 0); //len

		const char* ADText = "MailSysAD";
		len = strlen(ADText);
		Write16(pMailSysAD, (WORD)len); //TextLen
		memcpy(pMailSysAD, ADText, len);
		pMailSysAD += len;


		len = pMailSysAD - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //CheatReportCfg 作弊报告配置
		BYTE* pCheatReportCfg = p;
		Write16(pCheatReportCfg, 0); //len

		Write8(pCheatReportCfg, 0); //ReplayDayNum
		Write8(pCheatReportCfg, 0); //IsReportCheatEnable

		len = pCheatReportCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //MaintainableKartNum
	//m_aiMaintainableKartID[]


	Write32(p, 0); //CommonBitSwitch
	Write8(p, 0); //QQKart2ButtonLen

	{ //GuildEnlistCfg 登记配置
		BYTE* pGuildEnlistCfg = p;
		Write16(pGuildEnlistCfg, 0); //len

		Write8(pGuildEnlistCfg, 0); //MinUnloginDay
		Write8(pGuildEnlistCfg, 0); //CdDay
		Write8(pGuildEnlistCfg, 0); //MaxAwardTimeOneDay 

		len = pGuildEnlistCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, true); //CloseQT
	Write32(p, 0); //QTCommonRoomID
	Write8(p, 0); //WlFetionDayLimit
	Write8(p, 0); //ShowShopIcon
	Write32(p, 0); //TiroRecommendMapNum
	//m_aiTiroRecommendMapIdList[]
	Write16(p, 0); //BoxMutiOpenLimit
	Write8(p, 0); //HallButtonShow
	Write8(p, 0); //HallButtonShowUrlLen
	Write32(p, 0); //EndlessModeBaseScorePerLevel
#ifndef ZingSpeed
	Write32(p, 0); //GetShopNonSaleInfoInterval
	{ //ShuttleRandMap
		BYTE* pShuttleRandMap = p;
		Write16(pShuttleRandMap, 0); //len

		Write16(pShuttleRandMap, 0); //BeginNum
		/*
		for (size_t i = 0; i < n; i++)
		{ //BeginMapList
			BYTE* pBeginMapList = pShuttleRandMap;
			Write16(pBeginMapList, 0); //len

			Write32(pBeginMapList, 0); //MapID
			Write16(pBeginMapList, 0); //BeginIdx
			Write16(pBeginMapList, 0); //EndIdx
			Write8(pBeginMapList, 0); //Reverse
			Write16(pBeginMapList, 0); //BeginCheckPointIdx

			len = pBeginMapList - pShuttleRandMap;
			Set16(pShuttleRandMap, (WORD)len);
			pShuttleRandMap += len;
		}
		*/
		Write16(pShuttleRandMap, 0); //MidNum
		/*
		for (size_t i = 0; i < n; i++)
		{ //MidMapList
			BYTE* pMidMapList = pShuttleRandMap;
			Write16(pMidMapList, 0); //len

			Write32(pMidMapList, 0); //MapID
			Write16(pMidMapList, 0); //BeginIdx
			Write16(pMidMapList, 0); //EndIdx
			Write8(pMidMapList, 0); //Reverse
			Write16(pMidMapList, 0); //BeginCheckPointIdx

			len = pMidMapList - pShuttleRandMap;
			Set16(pShuttleRandMap, (WORD)len);
			pShuttleRandMap += len;
		}
		*/
		Write16(pShuttleRandMap, 0); //EndNum
		/*
		for (size_t i = 0; i < n; i++)
		{ //EndMapList
			BYTE* pEndMapList = pShuttleRandMap;
			Write16(pEndMapList, 0); //len

			Write32(pEndMapList, 0); //MapID
			Write16(pEndMapList, 0); //BeginIdx
			Write16(pEndMapList, 0); //EndIdx
			Write8(pEndMapList, 0); //Reverse
			Write16(pEndMapList, 0); //BeginCheckPointIdx

			len = pEndMapList - pShuttleRandMap;
			Set16(pShuttleRandMap, (WORD)len);
			pShuttleRandMap += len;
		}
		*/
		len = pShuttleRandMap - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //HasWeeklyRecommendModeClientInfo
	/*
	for (size_t i = 0; i < n; i++)
	{ //WeeklyRecommendModeClientInfo
		BYTE* pWeeklyRecommendModeClientInfo = p;
		Write16(pWeeklyRecommendModeClientInfo, 0); //len

		Write32(pWeeklyRecommendModeClientInfo, 0); //OpenDate
		Write32(pWeeklyRecommendModeClientInfo, 0); //CloseDate
		Write32(pWeeklyRecommendModeClientInfo, 0); //OpenTime
		Write32(pWeeklyRecommendModeClientInfo, 0); //CloseTime
		Write8(pWeeklyRecommendModeClientInfo, 0); //WeekLimitNum
		Write8(pWeeklyRecommendModeClientInfo, 0); //WeekLimits[]
		Write32(pWeeklyRecommendModeClientInfo, 0); //DesktopSpecialShowFlag
		Write16(pWeeklyRecommendModeClientInfo, 0); //BaseMode
		Write16(pWeeklyRecommendModeClientInfo, 0); //SubMode
		Write32(pWeeklyRecommendModeClientInfo, 0); //SpecialFlag
		Write(pWeeklyRecommendModeClientInfo, 0); //AwardTriggerDesc[]
		Write8(pWeeklyRecommendModeClientInfo, 0); //AwardNum
		Write32(pWeeklyRecommendModeClientInfo, 0); //AwardItemID[]

		len = pWeeklyRecommendModeClientInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write32(p, 0); //ReportWeeklyRecommendModeTriggerInfoInterval
	Write32(p, 0); //MaxEnergy
	Write32(p, 0); //N2ORatio
	Write32(p, 0); //PlayerNumRatio[]
	Write32(p, 0); //IsOpenBuf
	Write8(p, 1); //CouponTreasureGameButtonShow
	Write8(p, 1); //NewYearFinancingShow 
	Write32(p, 0); //GuildTeamSignatureReportNumsLimit
	Write32(p, 0); //GetRelationItemMaxTimeout
	Write32(p, 1000); //ClientWaitGameBeginTimeout

#endif

	len = p - buf;
	SendToClient(Client, 800, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifySvrConfig2(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write8(p, 0); //HaveTopMapRecord
	/*
	{ //TopMapRecordConfig
		BYTE* pTopMapRecordConfig = p;
		Write16(pTopMapRecordConfig, 0); //len

		Write32(pTopMapRecordConfig, 0); //Version
		Write32(pTopMapRecordConfig, 0); //RecordDisplayLimit
		Write8(pTopMapRecordConfig, 0); //RecordNumber
		for (size_t i = 0; i < n; i++)
		{ //Record
			BYTE* pRecord = pTopMapRecordConfig;
			Write16(pRecord, 0); //len

			Write32(pRecord, 0); //MapId
			Write32(pRecord, 0); //Record
			Write32(pRecord, 0); //Uin
			Write8(pRecord, 0); //WorldId
			Write8(pRecord, 0); //NameLength
			Write8(pRecord, 0); //UrlLength

			len = pRecord - pTopMapRecordConfig;
			Set16(pTopMapRecordConfig, (WORD)len);
			pTopMapRecordConfig += len;
		}

		len = pTopMapRecordConfig - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //HaveKartRoomPushInfo
	/*
	{ //KartRoomPushInfo
		BYTE* pKartRoomPushInfo = p;
		Write16(pKartRoomPushInfo, 0); //len

		Write32(pKartRoomPushInfo, 0); //Version
		Write16(pKartRoomPushInfo, 0); //PushItemNumber
		for (size_t i = 0; i < n; i++)
		{ //PushItem
			BYTE* pPushItem = pKartRoomPushInfo;
			Write16(pPushItem, 0); //len

			Write32(pPushItem, 0); //KartId
			Write8(pPushItem, 0); //TextLength

			len = pPushItem - pKartRoomPushInfo;
			Set16(pKartRoomPushInfo, (WORD)len);
			pKartRoomPushInfo += len;
		}

		len = pKartRoomPushInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	{ //ClickStreamCfg
		BYTE* pClickStreamCfg = p;
		Write16(pClickStreamCfg, 0); //len

		Write8(pClickStreamCfg, 2); //ReportMode

		Write8(pClickStreamCfg, 3); //ContextNum
		Write8(pClickStreamCfg, 1);
		Write8(pClickStreamCfg, 2);
		Write8(pClickStreamCfg, 3);

		Write32(pClickStreamCfg, 100); //MaxNum

		len = pClickStreamCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 1); //IsGuildPKOpen
	Write8(p, 1); //IsEightYearsOpen
	Write8(p, 0); //HaveSkatePropGameLogicCfg滑冰道具游戏逻辑配置
	/*
	{ //SkatePropGameLogicCfg
		BYTE* pSkatePropGameLogicCfg = p;
		Write16(pSkatePropGameLogicCfg, 0); //len

		Write32(pSkatePropGameLogicCfg, 0); //PropAddN2ONum
		Write32(pSkatePropGameLogicCfg, 0); //N2OSpeed
		Write32(pSkatePropGameLogicCfg, 0); //ZanAddScoreNum
		Write32(pSkatePropGameLogicCfg, 0); //GetSpecialPropAddCoinNum
		Write32(pSkatePropGameLogicCfg, 0); //SkatePropHitCD
		Write32(pSkatePropGameLogicCfg, 0); //SkatePropHit_CoinSubNum
		Write32(pSkatePropGameLogicCfg, 0); //MaxOneGameLogicGetScoreNum

		len = pSkatePropGameLogicCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	Write16(p, 0); //SkatePropShoeNum
	//Write32(p, 0); //SkatePropShoeList[]

	Write16(p, 0); //SkatePropShoeNumForMultiGame
	//Write32(p, 0); //SkatePropShoeListForMultiGame[]

	Write32(p, 1); //AddAngleTime

	const int EMBM_MAX = 47;
	for (size_t i = 0; i < EMBM_MAX; i++)
	{ //ClassicMapInfo
		BYTE* pClassicMapInfo = p;
		Write16(pClassicMapInfo, 0); //len

		Write32(pClassicMapInfo, 0); //MapNums
		//Write32(pClassicMapInfo, 0); //MapIDS[]

		len = pClassicMapInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	
	Write8(p, 0); //OpenPopAds
	Write8(p, 0); //IsCloseSaveKeyTransInfo		是否关闭保存密钥TransInfo事务处理信息
	Write8(p, 0); //IsCloseSuperMoneySecondPsw	是否关闭二级密码
	
	struct CNewMapTipsCfgInfo{
		UINT MapID;
		std::string_view WordTxt;
	};
	const static CNewMapTipsCfgInfo NewMapTipsCfgInfoCfg[] =
	{
		{455,R"(本月4星新赛道：/C03【千年丝路】/C00
赛道任务：/C02【千年丝路】/C00)"},
		{456,R"(本月3星新赛道：/C03【泰坦之巅】/C00
赛道任务：/C02【泰坦之巅】/C00)"},

	};
	
	constexpr int NewMapNum = sizeof(NewMapTipsCfgInfoCfg) / sizeof(NewMapTipsCfgInfoCfg[0]); //

	Write32(p, NewMapNum); //NewMapNum
	for (size_t i = 0; i < NewMapNum; i++)
	{ //NewMapTipsCfg
		BYTE* pNewMapTipsCfg = p;
		Write16(pNewMapTipsCfg, 0); //len

		USHORT WordLen = NewMapTipsCfgInfoCfg[i].WordTxt.length();

		Write32(pNewMapTipsCfg, NewMapTipsCfgInfoCfg[i].MapID); //Mapid
		Write16(pNewMapTipsCfg, WordLen); //WordLen
		memcpy(pNewMapTipsCfg, NewMapTipsCfgInfoCfg[i].WordTxt.data(), WordLen);
		pNewMapTipsCfg += WordLen;

		len = pNewMapTipsCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}


	for(size_t i = 0; i < 16; i++)
	{
		Write8(p, 0); //ClientSwitch[]
	}

	Write8(p, 1); //OpenPwdRedEnvelop 口令红包打开标志
	Write8(p, 0); //IsUseTCLS
	Write8(p, 0); //IsPropTeamMatchShow

	Write32(p, 0); //CfgNums
	/*
	for (size_t i = 0; i < 1; i++)
	{ //CommonItemTopListInfos
		BYTE* pCommonItemTopListInfos = p;
		Write16(pCommonItemTopListInfos, 0); //len

		Write32(pCommonItemTopListInfos, 75827); //ItemID

		Write16(pCommonItemTopListInfos, 1); //ExtendInfoNums
		Write32(pCommonItemTopListInfos, 0); //ExtendInfoForItemGene[]

		Write16(pCommonItemTopListInfos, 1); //UpdateTopListNums
		Write32(pCommonItemTopListInfos, 0); //TopListID[]

		Write32(pCommonItemTopListInfos, 0); //ActiveDate
		Write32(pCommonItemTopListInfos, 0); //InActiveDate
		Write32(pCommonItemTopListInfos, 0); //ActiveTime
		Write32(pCommonItemTopListInfos, 0); //InActiveTime
		Write8(pCommonItemTopListInfos, 1); //UpdateTopList
		Write32(pCommonItemTopListInfos, 0); //ExtendInfoForLastUpdateTime
		Write32(pCommonItemTopListInfos, 0); //DailyTopListExtendInfoID
		Write32(pCommonItemTopListInfos, 0); //UpdateDate

		len = pCommonItemTopListInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //IsShowBoardAllareaBubble
	Write8(p, 0); //RemindClearSuperMoneyLeftDays
	Write8(p, 0); //RemindClearSuperMoneyLeftHours
	Write32(p, 0); //RemindClearSuperMoneyThreshold
	Write16(p, 0); //RemindClearSuperMoneyInterval
	Write32(p, 0); //HPJMaxAccFuel
	Write32(p, 0); //HPJWildStatusAccelParam
	Write8(p, 0); //SwitchNum
	Write8(p, 1); //UseSign3使用标志3
	Write8(p, 0); //OpenRankedMatchSpeedKing
	Write8(p, 0); //OpenLimitMapCollect
	Write8(p, 0); //HasMoreInfo

	len = p - buf;
	SendToClient(Client, 822, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifySvrConfig3(ClientNode* Client)
{
	BYTE *buf=new BYTE[16384]; 
	if (!buf)
	{
		return;
	}
	BYTE* p = buf; size_t len;

	try {
	WriteKartPhysParam(p, 0, 0,Client); //NPCKartPhysPara
	}
	catch (...)
	{
		printf("赛车文件异常2!!!\n");
	}
	for (size_t i = 0; i < MNPCKartAIPhysParaCfg->Level; i++)
	{ //NPCKartAIPhysPara
		BYTE* pNPCKartAIPhysPara = p;
		Write16(pNPCKartAIPhysPara, 0); //len

		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcN2OIntervalTime); //NpcN2OIntervalTime
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTriggerN2ORate); //NpcTriggerN2ORate
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRestCheckTime); //NpcRestCheckTime
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocity); //NpcFixVelocity
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocityRate); //NpcFixVelocityRate
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRunDisHulanThreshold); //NpcRunDisHulanThreshold
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcSJetRate); //NpcSJetRate
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTurnAjustDisHulanRate); //NpcTurnAjustDisHulanRate

		char Size = 0;
		Size = MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel->Size;
		Write8(pNPCKartAIPhysPara, Size); //ForwardAccelNum
		//printf("Num:%d", ForwardAccelNum);
		for (size_t j = 0; j < Size; j++)
		{ //ForwardAccel
			BYTE* pForwardAccel = pNPCKartAIPhysPara;
			Write16(pForwardAccel, 0); //len

			Write32(pForwardAccel, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Key); //Key
			Write32(pForwardAccel, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Value); //Value

			len = pForwardAccel - pNPCKartAIPhysPara;
			Set16(pNPCKartAIPhysPara, (WORD)len);
			pNPCKartAIPhysPara += len;
		}
		Size = MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel->Size;
		Write8(pNPCKartAIPhysPara, Size); //BackwardAccelNum
		for (size_t j = 0; j < Size; j++)
		{ //BackwardAccel
			BYTE* pBackwardAccel = pNPCKartAIPhysPara;
			Write16(pBackwardAccel, 0); //len

			Write32(pBackwardAccel, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Key); //Key
			Write32(pBackwardAccel, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Value); //Value

			len = pBackwardAccel - pNPCKartAIPhysPara;
			Set16(pNPCKartAIPhysPara, (WORD)len);
			pNPCKartAIPhysPara += len;
		}


		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].StraightLenThreshold); //StraightLenThreshold
		Write32(pNPCKartAIPhysPara, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcDriftRate); //NpcDriftRate

		Size = MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam->Size;
		Write8(pNPCKartAIPhysPara, Size); //CompensateParamCount

		for (size_t j = 0; j < Size; j++)
		{ //CompensateParam
			BYTE* pCompensateParam = pNPCKartAIPhysPara;
			Write16(pCompensateParam, 0); //len

			Write32(pCompensateParam, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Percent); //Percent
			Write32(pCompensateParam, MNPCKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Value); //Value

			len = pCompensateParam - pNPCKartAIPhysPara;
			Set16(pNPCKartAIPhysPara, (WORD)len);
			pNPCKartAIPhysPara += len;
		}

		len = pNPCKartAIPhysPara - p;
		Set16(p, (WORD)len);
		p += len;
	}
		
	

	try
	{
	WriteKartPhysParam(p, 0, 0,Client); //NPCKartPhysPara_NpcPlayer
	}
	catch (...)
	{
		printf("赛车文件异常3!!!\n");
	}


	Write8(p, MNPCPlayerKartAIPhysParaCfg->Level); //LevelNum
	for (size_t i = 0; i < MNPCPlayerKartAIPhysParaCfg->Level; i++)
	{ //NPCKartAIPhysPara
		BYTE* pNPCKartAIPhysPara_NpcPlayer = p;
		Write16(pNPCKartAIPhysPara_NpcPlayer, 0); //len
		{ //Param

			BYTE* pParam = pNPCKartAIPhysPara_NpcPlayer;
			Write16(pParam, 0); //len

			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcN2OIntervalTime); //NpcN2OIntervalTime
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTriggerN2ORate); //NpcTriggerN2ORate
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRestCheckTime); //NpcRestCheckTime
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocity); //NpcFixVelocity
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocityRate); //NpcFixVelocityRate
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRunDisHulanThreshold); //NpcRunDisHulanThreshold
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcSJetRate); //NpcSJetRate
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTurnAjustDisHulanRate); //NpcTurnAjustDisHulanRate


			size_t ForwardAccelNum = MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel->Size;
			Write8(pParam, ForwardAccelNum); //ForwardAccelNum

			for (size_t j = 0; j < ForwardAccelNum; j++)
			{ //ForwardAccel
				BYTE* pForwardAccel = pParam;
				Write16(pForwardAccel, 0); //len

				Write32(pForwardAccel, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Key); //Key
				Write32(pForwardAccel, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Value); //Value

				len = pForwardAccel - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}


			size_t BackwardAccelNum = MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel->Size;
			Write8(pParam, BackwardAccelNum); //BackwardAccelNum
			for (size_t j = 0; j < BackwardAccelNum; j++)
			{ //BackwardAccel
				BYTE* pBackwardAccel = pParam;
				Write16(pBackwardAccel, 0); //len

				Write32(pBackwardAccel, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Key); //Key
				Write32(pBackwardAccel, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Value); //Value

				len = pBackwardAccel - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}


			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].StraightLenThreshold); //StraightLenThreshold
			Write32(pParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcDriftRate); //NpcDriftRate


			size_t CompensateParamNum = MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam->Size;
			Write8(pParam, CompensateParamNum); //CompensateParamCount

			for (size_t j = 0; j < CompensateParamNum; j++)
			{ //CompensateParam
				BYTE* pCompensateParam = pParam;
				Write16(pCompensateParam, 0); //len

				Write32(pCompensateParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Percent); //Percent
				Write32(pCompensateParam, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Value); //Value

				len = pCompensateParam - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}
			len = pParam - pNPCKartAIPhysPara_NpcPlayer;
			Set16(pNPCKartAIPhysPara_NpcPlayer, (WORD)len);
			pNPCKartAIPhysPara_NpcPlayer += len;
		}
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].N2OStartTime); //N2OStartTime
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcN2OMaxCount); //NpcN2OMaxCount
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].Dis2FirstPlay); //Dis2FirstPlay
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostControlTime); //LostControlTime
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostInterval); //LostInterval
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCPlayerKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostControlCount); //LostControlCount

		len = pNPCKartAIPhysPara_NpcPlayer - p;
		Set16(p, (WORD)len);
		p += len;
	}
	

	try
	{
	WriteKartPhysParam(p, 0, 0,Client); //NPCKartPhysPara_RankedMatch
	}
	catch (...)
	{
		printf("赛车文件异常4!!!\n");
	}
	Write8(p, MNPCRankedMatchKartAIPhysParaCfg->Level); //NPCLevelNum_RankedMatch
	for (size_t i = 0; i < MNPCRankedMatchKartAIPhysParaCfg->Level; i++)
	{ //NPCKartAIPhysPara
		BYTE* pNPCKartAIPhysPara_NpcPlayer = p;
		Write16(pNPCKartAIPhysPara_NpcPlayer, 0); //len
		{ //Param

			BYTE* pParam = pNPCKartAIPhysPara_NpcPlayer;
			Write16(pParam, 0); //len

			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcN2OIntervalTime); //NpcN2OIntervalTime
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTriggerN2ORate); //NpcTriggerN2ORate
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRestCheckTime); //NpcRestCheckTime
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocity); //NpcFixVelocity
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcFixVelocityRate); //NpcFixVelocityRate
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcRunDisHulanThreshold); //NpcRunDisHulanThreshold
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcSJetRate); //NpcSJetRate
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcTurnAjustDisHulanRate); //NpcTurnAjustDisHulanRate


			size_t ForwardAccelNum = MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel->Size;
			Write8(pParam, ForwardAccelNum); //ForwardAccelNum

			for (size_t j = 0; j < ForwardAccelNum; j++)
			{ //ForwardAccel
				BYTE* pForwardAccel = pParam;
				Write16(pForwardAccel, 0); //len

				Write32(pForwardAccel, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Key); //Key
				Write32(pForwardAccel, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].ForwardAccel[j].Value); //Value

				len = pForwardAccel - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}


			size_t BackwardAccelNum = MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel->Size;
			Write8(pParam, BackwardAccelNum); //BackwardAccelNum
			for (size_t j = 0; j < BackwardAccelNum; j++)
			{ //BackwardAccel
				BYTE* pBackwardAccel = pParam;
				Write16(pBackwardAccel, 0); //len

				Write32(pBackwardAccel, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Key); //Key
				Write32(pBackwardAccel, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].BackwardAccel[j].Value); //Value

				len = pBackwardAccel - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}


			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].StraightLenThreshold); //StraightLenThreshold
			Write32(pParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcDriftRate); //NpcDriftRate


			size_t CompensateParamNum = MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam->Size;
			Write8(pParam, CompensateParamNum); //CompensateParamCount

			for (size_t j = 0; j < CompensateParamNum; j++)
			{ //CompensateParam
				BYTE* pCompensateParam = pParam;
				Write16(pCompensateParam, 0); //len

				Write32(pCompensateParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Percent); //Percent
				Write32(pCompensateParam, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].CompensateParam[j].Value); //Value

				len = pCompensateParam - pParam;
				Set16(pParam, (WORD)len);
				pParam += len;
			}
			len = pParam - pNPCKartAIPhysPara_NpcPlayer;
			Set16(pNPCKartAIPhysPara_NpcPlayer, (WORD)len);
			pNPCKartAIPhysPara_NpcPlayer += len;
		}
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].N2OStartTime); //N2OStartTime
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].NpcN2OMaxCount); //NpcN2OMaxCount
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].Dis2FirstPlay); //Dis2FirstPlay
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostControlTime); //LostControlTime
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostInterval); //LostInterval
		Write32(pNPCKartAIPhysPara_NpcPlayer, MNPCRankedMatchKartAIPhysParaCfg->NPCKartAIPhysPara[i].LostControlCount); //LostControlCount

		len = pNPCKartAIPhysPara_NpcPlayer - p;
		Set16(p, (WORD)len);
		p += len;
	}

	DWORD SwitchFlag1= 0x0003BC27;
	 
	//// 先查询数据库中对应Uin的fps值
	//int fpsFromDB = PlayerDB_SeleteBaseInfoFps(Client->Uin);    //这是60帧
	// //printf()
	//if (fpsFromDB == 1) {
	//	SwitchFlag1 = 0x0073bc8b;
	//	
	//	//printf("%d", fpsFromDB);
	//}
	//else {
	//	SwitchFlag1 = 0x0003BC27;
	//}
  
	Write32(p, SwitchFlag1); //SwitchFlag1 0x0003BC27	7584807
	Write16(p, 60); //MaxQuickLerpThrehold
	Write16(p, 10); //QuickLerpStepCnts
	Write16(p, 12); //LerpSynccpFrequence

	Write16(p, 0); //ClientItemOpenTypeNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //ClientItemOpenCfg
		BYTE* pClientItemOpenCfg = p;
		Write16(pClientItemOpenCfg, 0); //len

		Write16(pClientItemOpenCfg, 0); //OpenType
		Write8(pClientItemOpenCfg, 0); //ItemNum
		Write32(pClientItemOpenCfg, 0); //ItemList[]

		len = pClientItemOpenCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	Write8(p, 1); //OtherNum
	for (size_t i = 0; i < 1; i++)
	{ //CollisionPowerOtherInfo
		BYTE* pCollisionPowerOtherInfo = p;
		Write16(pCollisionPowerOtherInfo, 0); //len

		Write32(pCollisionPowerOtherInfo, 0); //Power
		Write32(pCollisionPowerOtherInfo, 100); //Ratio
		Write32(pCollisionPowerOtherInfo, 0); //Add

		len = pCollisionPowerOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 400); //CollisionMinPower	冲突最小功率
	Write32(p, 6000); //ItemExtendLimit		道具扩展上限
	Write32(p, 1); //ChattingTalkLevelLimit	聊天等级限制
	Write32(p, 0); //ChattingSpecialOp

	const static UINT ForbidMap[] = { 425,440,442,443,444,451 };

	Write8(p, sizeof(ForbidMap) / sizeof(ForbidMap[0])); //ForbidMapNum
	for (size_t i = 0; i < sizeof(ForbidMap) / sizeof(ForbidMap[0]); i++) {
		Write32(p, ForbidMap[i]); //ForbidMap[] 时光静域
	}


	Write32(p, 20000); //MaxBuySpeedNum

	Write8(p, 0); //ClientItemIconNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //ClientIconCfg
		BYTE* pClientIconCfg = p;
		Write16(pClientIconCfg, 0); //len

		Write32(pClientIconCfg, 0); //ItemID
		Write8(pClientIconCfg, 0); //IconPathLen

		len = pClientIconCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	Write8(p, 0); //TDCBlackCarNum
	//Write32(p, 0); //TDCBlackCar[]

	Write8(p, 0); //TDCBlackCarTypeNum
	//Write32(p, 0); //TDCBlackCarType[]

	Write8(p, 0); //TDCBlackCarType2ndNum
	//Write32(p, 0); //TDCBlackCarType2nd[]

	{ //ClientFrameRateCfg客户端帧率配置
		BYTE* pClientFrameRateCfg = p;
		Write16(pClientFrameRateCfg, 0); //len
		if (UnlockFPS != 0)
		{
			Write32(pClientFrameRateCfg, 40000); //MinFrameRate 改0生效45帧
		}
		else
		{
			Write32(pClientFrameRateCfg, 40000);//MinFrameRate 改0生效45帧
		}
		Write32(pClientFrameRateCfg, 60000); //MaxFrameRate
		Write32(pClientFrameRateCfg, 10); //FrameStep
		Write32(pClientFrameRateCfg, 40000); //CurrentFrameRate

		len = pClientFrameRateCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 16); //ReportFrameRateValue
	Write16(p, 10); //FrameOpSpan
	Write8(p, 0); //VideoSwitch

	Write8(p, 0); //KartRefitCardTypeNum
	Write16(p, 0x1988); //MaxHostSpeedAfterCollision
	
	//for (size_t i = 0; i < 1; i++)
	//{ //KartRefitCardCfg
	//	BYTE* pKartRefitCardCfg = p;
	//	Write16(pKartRefitCardCfg, 0); //len

	//	Write32(pKartRefitCardCfg, 0); //RefitCardID
	//	Write8(pKartRefitCardCfg, 1); //EffectNum
	//	for (size_t i = 0; i < 1; i++)
	//	{ //RefitCardEffect
	//		BYTE* pRefitCardEffect = pKartRefitCardCfg;
	//		Write16(pRefitCardEffect, 0); //len

	//		Write8(pRefitCardEffect, 0); //RefitID
	//		Write8(pRefitCardEffect, 0); //ModifyValue

	//		len = pRefitCardEffect - pKartRefitCardCfg;
	//		Set16(pKartRefitCardCfg, (WORD)len);
	//		pKartRefitCardCfg += len;
	//	}
	//	Write8(pKartRefitCardCfg, 0); //KartNum
	//	//Write32(pKartRefitCardCfg, 0); //KartList[]

	//	len = pKartRefitCardCfg - p;
	//	Set16(p, (WORD)len);
	//	p += len;
	//}
	//

	Write16(p, 6536);

	len = p - buf;
	SendToClient(Client, 25066, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	delete[] buf;
}


void NotifySpeed2Cfg(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //MapEffectMaskNum
	/*
	for (size_t i = 0; i < 0; i++)
	{ //MapEffectMask
		BYTE* pMapEffectMask = p;
		Write16(pMapEffectMask, 0); //len

		Write16(pMapEffectMask, 0); //MapID
		Write32(pMapEffectMask, 0); //EffectMask

		len = pMapEffectMask - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //Speed2ShopLimit
	Write32(p, 127); //OpenFlag

	len = p - buf;
	SendToClient(Client, 11358, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Notify);
}

void NotifyTopUIItemInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin

	Write16(p, 2); //Num
	for (size_t i = 0; i < 2; i++)
	{ //TopUIItemInfo
		BYTE* pTopUIItemInfo = p;
		Write16(pTopUIItemInfo, 0); //len

		Write8(pTopUIItemInfo, 0); //Type
		Write16(pTopUIItemInfo, 43); //ID
		Write16(pTopUIItemInfo, 0); //Tag
		Write16(pTopUIItemInfo, 0); //NameLen
		Write16(pTopUIItemInfo, 0); //PrompLen

		len = pTopUIItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //RecommendModeInfo
		BYTE* pRecommendModeInfo = p;
		Write16(pRecommendModeInfo, 0); //len

		Write16(pRecommendModeInfo, 0); //ModeNum
		/*
		for (size_t i = 0; i < n; i++)
		{ //ModeInfo
			BYTE* pModeInfo = pRecommendModeInfo;
			Write16(pModeInfo, 0); //len

			Write16(pModeInfo, 0); //ModeID
			Write16(pModeInfo, 0); //Status
			Write32(pModeInfo, 0); //Privige
			Write16(pModeInfo, 0); //PrompLen

			len = pModeInfo - pRecommendModeInfo;
			Set16(pRecommendModeInfo, (WORD)len);
			pRecommendModeInfo += len;
		}
		*/
		len = pRecommendModeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //Count
	/*
	for (size_t i = 0; i < n; i++)
	{ //EntryList
		BYTE* pEntryList = p;
		Write16(pEntryList, 0); //len

		Write8(pEntryList, 0); //Type
		Write8(pEntryList, 0); //Status
		Write16(pEntryList, 0); //PromptLen
		Write8(pEntryList, 0); //Tag
		Write8(pEntryList, 0); //Icon
		Write8(pEntryList, 0); //Kind
		Write8(pEntryList, 0); //Privilige
		Write8(pEntryList, 0); //IsTodayOpen
		Write8(pEntryList, 0); //SetType
		Write8(pEntryList, 0); //EmbedType
		Write8(pEntryList, 0); //LoginWindow

		len = pEntryList - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //SetNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //EntrySet
		BYTE* pEntrySet = p;
		Write16(pEntrySet, 0); //len

		Write8(pEntrySet, 0); //Count
		for (size_t i = 0; i < n; i++)
		{ //EntryList
			BYTE* pEntryList = pEntrySet;
			Write16(pEntryList, 0); //len

			Write8(pEntryList, 0); //Type
			Write8(pEntryList, 0); //Status
			Write16(pEntryList, 0); //PromptLen
			Write8(pEntryList, 0); //Tag
			Write8(pEntryList, 0); //Icon
			Write8(pEntryList, 0); //Kind
			Write8(pEntryList, 0); //Privilige
			Write8(pEntryList, 0); //IsTodayOpen
			Write8(pEntryList, 0); //SetType
			Write8(pEntryList, 0); //EmbedType
			Write8(pEntryList, 0); //LoginWindow

			len = pEntryList - pEntrySet;
			Set16(pEntrySet, (WORD)len);
			pEntrySet += len;
		}

		len = pEntrySet - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //MouseOverNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //MouseOverTipsCfg
		BYTE* pMouseOverTipsCfg = p;
		Write16(pMouseOverTipsCfg, 0); //len

		Write16(pMouseOverTipsCfg, 0); //ID
		Write16(pMouseOverTipsCfg, 0); //PrompLen

		len = pMouseOverTipsCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	len = p - buf;
	SendToClient(Client, 25116, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyTopUIItemInfoNew(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//CONST UINT TopUIID = ServerConfig["TopUIID"].as<UINT>();
	typedef struct CTOPUIITEMINFO //
	{
		UCHAR Type;
		USHORT ID;
		USHORT Tag;
		USHORT NameLen;
		CHAR Name[66];
		USHORT PrompLen;
		CHAR Promp[66];
	}*LPCTOPUIITEMINFO;
	typedef struct CRECOMMENDMODEINFO //
	{
		USHORT ModeID;
		USHORT Status;
		UINT Privige;
		USHORT PrompLen;
		CHAR Promp[66];
	}*LPCRECOMMENDMODEINFO;

	typedef struct CENTRYLISTINFO //
	{
		USHORT ID;
		UCHAR Status;
		USHORT PromptLen;
		CHAR Promp[66];
		UCHAR Tag;
		UCHAR Icon;
		UCHAR Kind;
		UCHAR Privilige;
		UCHAR IsTodayOpen;
		UCHAR SetType;
		UCHAR EmbedType;
		UCHAR LoginWindow;
	}*LPCENTRYLISTINFO;


	typedef struct CMOUSEOVERTIPSINFO //
	{
		USHORT ID;
		USHORT PrompLen;
		CHAR Promp[66];
	}*LPCMOUSEOVERTIPSINFO;

	const static CTOPUIITEMINFO TopUIItemInfoCfg[] =
	{
		//{0,303,1,8,"熔炉盛典",18,"命运豪赌，熔炉角斗"},
		//{0//,43,1,6,"排位赛",10,"荣耀排位赛"},
		{0,120,1,8,"冲刺大闯关",25,"飞跃疆域，冲刺闯关！"},
		//46 156
		{1,43,0,6,"排位赛",10,"荣耀排位赛"},
	};
	const static CRECOMMENDMODEINFO RecommendModeInfoCfg[] =
	{
		{19,2,8,9,"23:59结束"},
		{29,0,1,9,"09:00开始"},
	};



	const static CENTRYLISTINFO EntryListCfg[] =
	{
			{101,2,10,"奇妙珍品屋",0,1,1,1,0,0,2,0},
		{359,2,10,"黑客入侵",0,1,1,1,0,0,2,0},
		{295,2,10,"阿尔法之芯",0,1,1,1,0,0,2,0},
		{120,2,10,"冲刺大闯关",1,1,1,1,0,0,0,0},


		{245,2,8,"菜狗养成记D",0,0,2,1,0,0,0,0},
		{246,2,8,"春神的恩泽",0,0,2,1,0,0,0,0},
		{241,2,8,"樱之盛典",0,0,2,1,0,0,0,0},
		{238,2,8,"海滨盛典",0,0,2,1,0,0,0,0},
		{294,2,8,"长草颜团子",0,0,2,1,0,0,0,0},

	};
	const static CENTRYLISTINFO EntrySetCfg[] =
	{
		//奇妙珍品屋显示列表
		{27,2,8,"魔力圣杯",0,0,1,8,0,0,1,0},
		{283,2,8,"赛车夺宝",0,1,1,12,0,0,1,0},
		{68,2,8,"奇迹阁",0,1,1,16,0,0,1,0},
		{50,2,8,"小橘子神灯",0,0,1,8,0,0,1,0 },

	};

	const static CMOUSEOVERTIPSINFO MouseOverTipsCfg[] =
	{
		{171,8,"绝命车王"},
		{162,8,"星火长夜"},
	};







	Write32(p, Client->Uin); //Uin
	Write16(p, sizeof(TopUIItemInfoCfg) / sizeof(TopUIItemInfoCfg[0])); //Num
	for (USHORT i = 0; i < sizeof(TopUIItemInfoCfg) / sizeof(TopUIItemInfoCfg[0]); i++)
	{ //TopUIItemInfo
		BYTE* pTopUIItemInfo = p;
		Write16(pTopUIItemInfo, 0); //len

		Write8(pTopUIItemInfo, TopUIItemInfoCfg[i].Type); //Type
		Write16(pTopUIItemInfo, TopUIItemInfoCfg[i].ID); //ID
		Write16(pTopUIItemInfo, TopUIItemInfoCfg[i].Tag); //Tag
		Write16(pTopUIItemInfo, TopUIItemInfoCfg[i].NameLen); //NameLen
		memcpy(pTopUIItemInfo, TopUIItemInfoCfg[i].Name, TopUIItemInfoCfg[i].NameLen);
		pTopUIItemInfo += TopUIItemInfoCfg[i].NameLen;

		Write16(pTopUIItemInfo, TopUIItemInfoCfg[i].PrompLen); //PrompLen
		memcpy(pTopUIItemInfo, TopUIItemInfoCfg[i].Promp, TopUIItemInfoCfg[i].PrompLen);
		pTopUIItemInfo += TopUIItemInfoCfg[i].PrompLen;

		len = pTopUIItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //RecommendModeInfo
		BYTE* pRecommendModeInfo = p;
		Write16(pRecommendModeInfo, 0); //len

		Write16(pRecommendModeInfo, sizeof(RecommendModeInfoCfg) / sizeof(RecommendModeInfoCfg[0])); //ModeNum	
		for (size_t i = 0; i < sizeof(RecommendModeInfoCfg) / sizeof(RecommendModeInfoCfg[0]); i++)
		{ //ModeInfo
			BYTE* pModeInfo = pRecommendModeInfo;
			Write16(pModeInfo, 0); //len

			Write16(pModeInfo, RecommendModeInfoCfg[i].ModeID); //ModeID
			Write16(pModeInfo, RecommendModeInfoCfg[i].Status); //Status
			Write32(pModeInfo, RecommendModeInfoCfg[i].Privige); //Privige
			Write16(pModeInfo, RecommendModeInfoCfg[i].PrompLen); //PrompLen

			memcpy(pModeInfo, RecommendModeInfoCfg[i].Promp, RecommendModeInfoCfg[i].PrompLen);
			pModeInfo += RecommendModeInfoCfg[i].PrompLen;


			len = pModeInfo - pRecommendModeInfo;
			Set16(pRecommendModeInfo, (WORD)len);
			pRecommendModeInfo += len;
		}

		len = pRecommendModeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, sizeof(EntryListCfg) / sizeof(EntryListCfg[0])); //Count	
	for (UCHAR i = 0; i < sizeof(EntryListCfg) / sizeof(EntryListCfg[0]); i++)
	{ //EntryList
		BYTE* pEntryList = p;
		Write16(pEntryList, 0); //len

		Write16(pEntryList, EntryListCfg[i].ID); //Type
		Write8(pEntryList, EntryListCfg[i].Status); //Status
		Write16(pEntryList, EntryListCfg[i].PromptLen); //PromptLen

		memcpy(pEntryList, EntryListCfg[i].Promp, EntryListCfg[i].PromptLen);
		pEntryList += EntryListCfg[i].PromptLen;

		Write8(pEntryList, EntryListCfg[i].Tag); //Tag
		Write8(pEntryList, EntryListCfg[i].Icon); //Icon
		Write8(pEntryList, EntryListCfg[i].Kind); //Kind
		Write8(pEntryList, EntryListCfg[i].Privilige); //Privilige
		Write8(pEntryList, EntryListCfg[i].IsTodayOpen); //IsTodayOpen
		Write8(pEntryList, EntryListCfg[i].SetType); //SetType
		Write8(pEntryList, EntryListCfg[i].EmbedType); //EmbedType
		Write8(pEntryList, EntryListCfg[i].LoginWindow); //LoginWindow

		len = pEntryList - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 1); //SetNum	
	for (size_t i = 0; i < 1; i++)
	{ //EntrySet
		BYTE* pEntrySet = p;
		Write16(pEntrySet, 0); //len

		Write8(pEntrySet, sizeof(EntrySetCfg) / sizeof(EntrySetCfg[0])); //Count
		for (size_t j = 0; j < sizeof(EntrySetCfg) / sizeof(EntrySetCfg[0]); j++)
		{ //EntryList
			BYTE* pEntryList = pEntrySet;
			Write16(pEntryList, 0); //len

			Write16(pEntryList, EntrySetCfg[j].ID); //Type
			Write8(pEntryList, EntrySetCfg[j].Status); //Status
			Write16(pEntryList, EntrySetCfg[i].PromptLen); //PromptLen

			memcpy(pEntryList, EntrySetCfg[i].Promp, EntrySetCfg[i].PromptLen);
			pEntryList += EntrySetCfg[i].PromptLen;

			Write8(pEntryList, EntrySetCfg[j].Tag); //Tag
			Write8(pEntryList, EntrySetCfg[j].Icon); //Icon
			Write8(pEntryList, EntrySetCfg[j].Kind); //Kind
			Write8(pEntryList, EntrySetCfg[j].Privilige); //Privilige
			Write8(pEntryList, EntrySetCfg[j].IsTodayOpen); //IsTodayOpen
			Write8(pEntryList, EntrySetCfg[j].SetType); //SetType
			Write8(pEntryList, EntrySetCfg[j].EmbedType); //EmbedType
			Write8(pEntryList, EntrySetCfg[j].LoginWindow); //LoginWindow

			len = pEntryList - pEntrySet;
			Set16(pEntrySet, (WORD)len);
			pEntrySet += len;
		}

		len = pEntrySet - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, sizeof(MouseOverTipsCfg) / sizeof(MouseOverTipsCfg[0])); //MouseOverNum	
	for (USHORT i = 0; i < sizeof(MouseOverTipsCfg) / sizeof(MouseOverTipsCfg[0]); i++)
	{ //MouseOverTipsCfg
		BYTE* pMouseOverTipsCfg = p;
		Write16(pMouseOverTipsCfg, 0); //len

		Write16(pMouseOverTipsCfg, MouseOverTipsCfg[i].ID); //ID
		Write16(pMouseOverTipsCfg, MouseOverTipsCfg[i].PrompLen); //PrompLen
		memcpy(pMouseOverTipsCfg, MouseOverTipsCfg[i].Promp, MouseOverTipsCfg[i].PrompLen);
		pMouseOverTipsCfg += MouseOverTipsCfg[i].PrompLen;

		len = pMouseOverTipsCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}


	len = p - buf;
	SendToClient(Client, 25116, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyRedPointInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write8(p, 0); //RedPointNum
	
	for (size_t i = 0; i < 0; i++)
	{ //RedPointInfo
		BYTE* pRedPointInfo = p;
		Write16(pRedPointInfo, 0); //len

		Write8(pRedPointInfo, 0); //Type
		Write8(pRedPointInfo, 0); //Status

		len = pRedPointInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	
	Write8(p, 1); //All
	Write8(p, 0); //IsNeedPlayVideoGuid

	len = p - buf;
	SendToClient(Client, 25114, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}



void ResponseC2GSign3Operate(ClientNode* Client, UCHAR OperateType)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int SignNum = 0;
	char* SignTime = 0;
	char* NewSignTime = 0;
	char CurTm[27]{ 0 };
	BOOL HasNoResult = FALSE;
	BOOL CanSign = FALSE;
	int SignWeek = 0;
	BOOL FinalAward = FALSE;
	sql = "select SignNum,SignTime,SignWeek from Sign3Info where Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			SignNum = sqlite3_column_int(stmt, 0);
			SignTime = (char*)sqlite3_column_text(stmt, 1);
			NewSignTime = myutf8trans(SignTime);
			SignWeek = sqlite3_column_int(stmt, 2);
		}
		else
		{
			HasNoResult = TRUE;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (HasNoResult)
	{
		sql = "INSERT INTO Sign3Info(Uin) VALUES(?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	if (!SignTime)
	{
		CanSign = TRUE;
	}
	else
	{
		formatTimeStamp(GetSysTimeMicros(), CurTm);
		if (NewSignTime)
		{
			if (strcmp(NewSignTime, CurTm) != 0)
			{
				CanSign = TRUE;
			}
			delete[] NewSignTime;
		}
	}
	if (SignWeek >= 3)
	{
		FinalAward = TRUE;
	}
	if (OperateType == 2 && !FinalAward)
	{
		ResponseStartGame(Client, "印记不足,无法抽奖!");
		return;
	}
	if (OperateType == 1 && !CanSign)
	{
		ResponseStartGame(Client, "签到异常!");
		return;
	}
	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write8(p, OperateType); //OperateType
	Write8(p, 1); //HasSign3Info
	{ //Sign3Info
		BYTE* pSign3Info = p;
		Write16(pSign3Info, 0); //len

		Write32(pSign3Info, 0); //BeginDate
		Write32(pSign3Info, 0); //EndDate
		Write8(pSign3Info, SignNum); //SignNum 
		Write8(pSign3Info, CanSign); //CanSign 
		Write8(pSign3Info, 7); //AwardNum
		for (size_t i = 0; i < 7; i++)
		{ //Sign2Award
			BYTE* pSign2Award = pSign3Info;
			Write16(pSign2Award, 0); //len
			{ //Award
				BYTE* pAward = pSign2Award;
				Write16(pAward, 0); //len

				Write32(pAward, Sign3Awrad[i].Experience); //Exp
				Write32(pAward, 0); //Money
				Write32(pAward, Sign3Awrad[i].SuperMoney); //SuperMoney
				Write16(pAward, Sign3Awrad[i].ItemNum); //ItemNum
				for (size_t j = 0; j < Sign3Awrad[i].ItemNum; j++)
				{ //ItemInfo
					BYTE* pItemInfo = pAward;
					Write16(pItemInfo, 0); //len

					Write32(pItemInfo, Sign3Awrad[i].Items[j].ItemID); //ItemID
					Write32(pItemInfo, Sign3Awrad[i].Items[j].ItemNum); //ItemNum
					Write32(pItemInfo, Sign3Awrad[i].Items[j].AvailPeriod); //AvailPeriod
					Write8(pItemInfo, 0); //Status
					Write32(pItemInfo, 0); //ObtainTime
					Write32(pItemInfo, 0); //OtherAttribute
					Write16(pItemInfo, Sign3Awrad[i].Items[j].ItemType); //ItemType

					len = pItemInfo - pAward;
					Set16(pAward, (WORD)len);
					pAward += len;
				}
				Write32(pAward, 0); //Coupons 消费券 
				Write32(pAward, 0); //GuildPoint
				Write32(pAward, 0); //LuckMoney
				Write8(pAward, 0); //ExtendInfoNum
				Write32(pAward, 0); //SpeedCoin

				len = pAward - pSign2Award;
				Set16(pSign2Award, (WORD)len);
				pSign2Award += len;
			}
			Write16(pSign2Award, 0); //AwardTimes
			Write8(pSign2Award, 0); //HighGrade
			Write8(pSign2Award, 0); //FuncDes

			len = pSign2Award - pSign3Info;
			Set16(pSign3Info, (WORD)len);
			pSign3Info += len;
		}
		Write32(pSign3Info, 0); //SpecailAwardBeginDate
		Write32(pSign3Info, 0); //SpecailAwardEndDate
		{ //SpecialAward
			BYTE* pSpecialAward = pSign3Info;
			Write16(pSpecialAward, 0); //len

			Write32(pSpecialAward, 0); //Exp
			Write32(pSpecialAward, 0); //Money
			Write32(pSpecialAward, 0); //SuperMoney
			Write16(pSpecialAward, 0); //ItemNum
			for (size_t i = 0; i < 0; i++)
			{ //ItemInfo
				BYTE* pItemInfo = pSpecialAward;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, 0); //ItemID
				Write32(pItemInfo, 0); //ItemNum
				Write32(pItemInfo, 0); //AvailPeriod
				Write8(pItemInfo, 0); //Status
				Write32(pItemInfo, 0); //ObtainTime
				Write32(pItemInfo, 0); //OtherAttribute
				Write16(pItemInfo, 0); //ItemType

				len = pItemInfo - pSpecialAward;
				Set16(pSpecialAward, (WORD)len);
				pSpecialAward += len;
			}
			Write32(pSpecialAward, 0); //Coupons
			Write32(pSpecialAward, 0); //GuildPoint
			Write32(pSpecialAward, 0); //LuckMoney
			Write8(pSpecialAward, 0); //ExtendInfoNum
			Write32(pSpecialAward, 0); //SpeedCoin

			len = pSpecialAward - pSign3Info;
			Set16(pSign3Info, (WORD)len);
			pSign3Info += len;
		}
		Write8(pSign3Info, 0); //SpecialAwardState
		Write8(pSign3Info, 0); //IsSpecailAwardRemind
		Write8(pSign3Info, 0); //TipsLen
		Write32(pSign3Info, 0); //SpecialAwardID
		Write8(pSign3Info, 3); //LabelNum 
		Write8(pSign3Info, SignWeek); //GotLabelNum 
		Write8(pSign3Info, FinalAward); //FinalAwardState 
		{ //FinalAward
			BYTE* pFinalAward = pSign3Info;
			Write16(pFinalAward, 0); //len

			Write32(pFinalAward, Sign3Awrad[7].Experience); //Exp
			Write32(pFinalAward, 0); //Money
			Write32(pFinalAward, Sign3Awrad[7].SuperMoney); //SuperMoney
			Write16(pFinalAward, Sign3Awrad[7].ItemNum); //ItemNum
			for (size_t i = 0; i < Sign3Awrad[7].ItemNum; i++)
			{ //ItemInfo
				BYTE* pItemInfo = pFinalAward;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, Sign3Awrad[7].Items[i].ItemID); //ItemID
				Write32(pItemInfo, Sign3Awrad[7].Items[i].ItemNum); //ItemNum
				Write32(pItemInfo, Sign3Awrad[7].Items[i].AvailPeriod); //AvailPeriod
				Write8(pItemInfo, 0); //Status
				Write32(pItemInfo, 0); //ObtainTime
				Write32(pItemInfo, 0); //OtherAttribute
				Write16(pItemInfo, Sign3Awrad[7].Items[i].ItemType); //ItemType

				len = pItemInfo - pFinalAward;
				Set16(pFinalAward, (WORD)len);
				pFinalAward += len;
			}
			Write32(pFinalAward, 0); //Coupons
			Write32(pFinalAward, 0); //GuildPoint
			Write32(pFinalAward, 0); //LuckMoney
			Write8(pFinalAward, 0); //ExtendInfoNum
			Write32(pFinalAward, 0); //SpeedCoin

			len = pFinalAward - pSign3Info;
			Set16(pSign3Info, (WORD)len);
			pSign3Info += len;
		}
		Write32(pSign3Info, 0); //SeasonBeginDate
		Write32(pSign3Info, 0); //SeasonEndDate

		len = pSign3Info - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //SignNum
	if (OperateType == 0x1)
	{
		Write8(p, 1); //HasAward
		{ //Award
			BYTE* pAward = p;
			Write16(pAward, 0); //len

			Write32(pAward, Sign3Awrad[SignNum].Experience); //Exp
			Write32(pAward, 0); //Money
			Write32(pAward, Sign3Awrad[SignNum].SuperMoney); //SuperMoney
			Write16(pAward, Sign3Awrad[SignNum].ItemNum); //ItemNum
			for (int i = 0; i < Sign3Awrad[SignNum].ItemNum; i++)
			{ //ItemInfo
				BYTE* pItemInfo = pAward;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, Sign3Awrad[SignNum].Items[i].ItemID); //ItemID
				Write32(pItemInfo, Sign3Awrad[SignNum].Items[i].ItemNum); //ItemNum
				Write32(pItemInfo, Sign3Awrad[SignNum].Items[i].AvailPeriod); //AvailPeriod
				Write8(pItemInfo, 0); //Status
				Write32(pItemInfo, 0); //ObtainTime
				Write32(pItemInfo, 0); //OtherAttribute
				Write16(pItemInfo, Sign3Awrad[SignNum].Items[i].ItemType); //ItemType

				len = pItemInfo - pAward;
				Set16(pAward, (WORD)len);
				pAward += len;
			}
			Write32(pAward, 0); //Coupons
			Write32(pAward, 0); //GuildPoint
			Write32(pAward, 0); //LuckMoney
			Write8(pAward, 0); //ExtendInfoNum
			Write32(pAward, 0); //SpeedCoin

			len = pAward - p;
			Set16(p, (WORD)len);
			p += len;
		}
		//	CurTm = formatTimeStamp(GetSysTimeMicros());
		Client->Experience += Sign3Awrad[SignNum].Experience;
		Client->SuperMoney += Sign3Awrad[SignNum].SuperMoney;
		for (int i = 0; i < Sign3Awrad[SignNum].ItemNum; i++)
		{
			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			PlayerDB_AddItem(Client, Client->Uin, Sign3Awrad[SignNum].Items[i].ItemID, Sign3Awrad[SignNum].Items[i].ItemNum, -1, 0);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		}
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		sql = "UPDATE BaseInfo SET Experience=?,SuperMoney=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Experience);
			sqlite3_bind_int(stmt, 2, Client->SuperMoney);
			sqlite3_bind_int(stmt, 3, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		char NextSignDay = SignNum + 1;
		if (NextSignDay == 7)
		{
			NextSignDay = 0;
			SignWeek += 1;
		}
		sql = "UPDATE Sign3Info SET SignNum=?,SignTime=?,SignWeek=?  WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, NextSignDay);
			sqlite3_bind_text(stmt, 2, CurTm, strlen(CurTm), SQLITE_TRANSIENT);
			sqlite3_bind_int(stmt, 3, SignWeek);
			sqlite3_bind_int(stmt, 4, Client->Uin);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientUpdateMoneyExp(Client);
		NotifyClientAddItem(Client, Sign3Awrad[SignNum].ItemNum, Sign3Awrad[SignNum].Items);
	}
	else if (OperateType == 0x2)//抽奖
	{
		int ranindex = rand() % Sign3Awrad[7].ItemNum;//随机
		Write8(p, 1); //HasAward
		{ //Award
			BYTE* pAward = p;
			Write16(pAward, 0); //len

			Write32(pAward, Sign3Awrad[7].Experience); //Exp
			Write32(pAward, 0); //Money
			Write32(pAward, Sign3Awrad[7].SuperMoney); //SuperMoney
			Write16(pAward, 1); //ItemNum
			{ //ItemInfo
				BYTE* pItemInfo = pAward;
				Write16(pItemInfo, 0); //len

				Write32(pItemInfo, Sign3Awrad[7].Items[ranindex].ItemID); //ItemID
				Write32(pItemInfo, Sign3Awrad[7].Items[ranindex].ItemNum); //ItemNum
				Write32(pItemInfo, Sign3Awrad[7].Items[ranindex].AvailPeriod); //AvailPeriod
				Write8(pItemInfo, 0); //Status
				Write32(pItemInfo, 0); //ObtainTime
				Write32(pItemInfo, 0); //OtherAttribute
				Write16(pItemInfo, Sign3Awrad[7].Items[ranindex].ItemType); //ItemType

				len = pItemInfo - pAward;
				Set16(pAward, (WORD)len);
				pAward += len;
			}
			Write32(pAward, 0); //Coupons
			Write32(pAward, 0); //GuildPoint
			Write32(pAward, 0); //LuckMoney
			Write8(pAward, 0); //ExtendInfoNum
			Write32(pAward, 0); //SpeedCoin

			len = pAward - p;
			Set16(p, (WORD)len);
			p += len;
		}
		Client->Experience += Sign3Awrad[7].Experience;
		Client->SuperMoney += Sign3Awrad[7].SuperMoney;

		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		PlayerDB_AddItem(Client, Client->Uin, Sign3Awrad[7].Items[ranindex].ItemID, Sign3Awrad[7].Items[ranindex].ItemNum, -1, 0);
		sql = "UPDATE BaseInfo SET Experience=?,SuperMoney=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Experience);
			sqlite3_bind_int(stmt, 2, Client->SuperMoney);
			sqlite3_bind_int(stmt, 3, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		sql = "UPDATE Sign3Info SET SignWeek=0  WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientUpdateMoneyExp(Client);
		NotifyClientAddItem(Client, 1, &(Sign3Awrad[7].Items[ranindex]));
	}
	else
	{
		Write8(p, 0); //HasAward
	}

	Write8(p, 0); //LabelNum

	len = p - buf;
	SendToClient(Client, 1401, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}




void RequestC2GSign3Operate(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UCHAR OperateType = Read8(Body);
	ResponseC2GSign3Operate(Client, OperateType);


}

void RequestGetActivityCenterInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
}

void RequestHyperSpaceJumboGetCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UCHAR CfgType = Read8(Body);

	ResponseHyperSpaceJumboGetCfg(Client, CfgType);
}

void ResponseHyperSpaceJumboGetCfg(ClientNode* Client, UCHAR CfgType)
{
	const char* buf = "\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x03\xa9\x80\x00\x00\x00\x00\x6a\x63\x00\x00\x5e\x8e\x00\x00\x7b\x56\x00\x00\x7e\x97\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x11\x00\x00\x00\x00\x00\x11\x00\x00\x00\x10\x00\x00\x00\x06\x00\x00\x00\x10\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x00\x00\x22\x94\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x00\x00\x22\x94\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x69\x6e";
	SendToClient(Client, 24202, (BYTE*)buf, 230, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestTimerChallenge2ndMoreHallInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseTimerChallenge2ndMoreHallInfo(Client);
}

void ResponseTimerChallenge2ndMoreHallInfo(ClientNode* Client)
{
	const char* buf = "\x00\x00\x27\x11\x00\x00\x00\x0b\x00\x00\x00\x78\x00\x00\x00\x55\x00\x00\x00\x78\x00\x00\x27\x66\x00\x00\x00\x01\x00\x00\x00\x0f\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x78\x00\x14\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x05\x01\x00\x00\x00\x24\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x02\x00\x00\x00\x0a\x01\x00\x00\x00\x47\x00\x00\x14\x00\x00\x00\x0f\x00\x00\x00\x03\x00\x00\x00\x0f\x01\x00\x00\x00\x71\x00\x00\x14\x00\x00\x00\x14\x00\x00\x00\x02\x00\x00\x00\x14\x01\x00\x00\x00\x9a\x00\x00\x14\x00\x00\x00\x19\x00\x00\x00\x07\x00\x00\x00\x19\x01\x00\x00\x00\xc6\x00\x00\x14\x00\x00\x00\x1e\x00\x00\x00\x08\x00\x00\x00\x1e\x01\x00\x00\x00\xf7\x00\x00\x14\x00\x00\x00\x23\x00\x00\x00\x05\x00\x00\x00\x23\x01\x00\x00\x01\x29\x00\x00\x14\x00\x00\x00\x28\x00\x00\x00\x05\x00\x00\x00\x28\x01\x00\x00\x01\x50\x00\x00\x14\x00\x00\x00\x2d\x00\x00\x00\x05\x00\x00\x00\x2d\x01\x00\x00\x01\x85\x00\x00\x14\x00\x00\x00\x32\x00\x00\x00\x05\x00\x00\x00\x32\x01\x00\x00\x01\xb4\x00\x00\x14\x00\x00\x00\x37\x00\x00\x00\x05\x00\x00\x00\x37\x01\x00\x00\x01\xd7\x00\x00\x14\x00\x00\x00\x3c\x00\x00\x00\x05\x00\x00\x00\x3c\x01\x00\x00\x02\x0d\x00\x00\x14\x00\x00\x00\x41\x00\x00\x00\x05\x00\x00\x00\x41\x01\x00\x00\x02\x37\x00\x00\x14\x00\x00\x00\x46\x00\x00\x00\x05\x00\x00\x00\x46\x01\x00\x00\x02\x53\x00\x00\x14\x00\x00\x00\x4b\x00\x00\x00\x05\x00\x00\x00\x4b\x01\x00\x00\x02\x8a\x00\x00\x14\x00\x00\x00\x50\x00\x00\x00\x03\x00\x00\x00\x50\x01\x00\x00\x02\xae\x00\x00\x14\x00\x00\x00\x55\x00\x00\x00\x03\x00\x00\x00\x55\x01\x00\x00\x02\xcb\x00\x00\x14\x00\x00\x00\x5a\x00\x00\x00\x04\x00\x00\x00\x5a\x01\x00\x00\x02\xf3\x00\x00\x14\x00\x00\x00\x5f\x00\x00\x00\x04\x00\x00\x00\x5f\x01\x00\x00\x03\x19\x00\x00\x14\x00\x00\x00\x64\x00\x00\x00\x03\x00\x00\x00\x64\x01\x00\x00\x03\x38\x00\x00\x14\x00\x00\x00\x69\x00\x00\x00\x00\x00\x00\x00\x69\x01\x00\x00\x03\x62\x00\x00\x14\x00\x00\x00\x6e\x00\x00\x00\x00\x00\x00\x00\x6e\x01\x00\x00\x03\x88\x00\x00\x14\x00\x00\x00\x73\x00\x00\x00\x00\x00\x00\x00\x73\x01\x00\x00\x03\xa8\x00\x00\x14\x00\x00\x00\x78\x00\x00\x00\x00\x00\x00\x00\x78\x01\x00\x00\x03\xda\x00\x00\x14\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x05\x00\x00\x14\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x10\x00\x00\x14\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x18\x00\x00\x14\x00\x00\x00\x04\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x1e\x00\x00\x14\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x2b\x00\x00\x14\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x31\x00\x00\x14\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x3a\x00\x00\x14\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x41\x00\x00\x18\x00\x00\x00\x0b\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x4f\x00\x00\x03\xe2\x00\x00\x18\x00\x00\x00\x0c\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x57\x00\x00\x03\xea\x00\x00\x18\x00\x00\x00\x0d\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x60\x00\x00\x03\xf3\x00\x00\x18\x00\x00\x00\x0e\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x68\x00\x00\x03\xfb\x00\x00\x14\x00\x00\x00\x10\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x7a\x00\x00\x14\x00\x00\x00\x11\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x82\x00\x00\x14\x00\x00\x00\x12\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x8b\x00\x00\x14\x00\x00\x00\x13\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x91\x00\x00\x14\x00\x00\x00\x15\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\xa3\x00\x00\x14\x00\x00\x00\x16\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\xaa\x00\x00\x14\x00\x00\x00\x17\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\xb3\x00\x00\x14\x00\x00\x00\x18\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\xbf\x00\x00\x18\x00\x00\x00\x1a\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\xd2\x00\x00\x04\x0a\x00\x00\x18\x00\x00\x00\x1b\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\xde\x00\x00\x04\x15\x00\x00\x18\x00\x00\x00\x1c\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\xe8\x00\x00\x04\x20\x00\x00\x18\x00\x00\x00\x1d\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\xf3\x00\x00\x04\x2b\x00\x00\x14\x00\x00\x00\x1f\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x02\x00\x00\x14\x00\x00\x00\x20\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x0c\x00\x00\x14\x00\x00\x00\x21\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x13\x00\x00\x14\x00\x00\x00\x22\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x20\x00\x00\x14\x00\x00\x00\x24\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x30\x00\x00\x14\x00\x00\x00\x25\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x37\x00\x00\x14\x00\x00\x00\x26\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x3f\x00\x00\x14\x00\x00\x00\x27\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x48\x00\x00\x18\x00\x00\x00\x29\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\x59\x00\x00\x04\x36\x00\x00\x18\x00\x00\x00\x2a\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\x6c\x00\x00\x04\x49\x00\x00\x18\x00\x00\x00\x2b\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\x72\x00\x00\x04\x50\x00\x00\x18\x00\x00\x00\x2c\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\x7d\x00\x00\x04\x5b\x00\x00\x14\x00\x00\x00\x2e\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x8c\x00\x00\x14\x00\x00\x00\x2f\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x96\x00\x00\x14\x00\x00\x00\x30\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\x9d\x00\x00\x14\x00\x00\x00\x31\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\xa7\x00\x00\x14\x00\x00\x00\x33\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\xbd\x00\x00\x14\x00\x00\x00\x34\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\xc8\x00\x00\x14\x00\x00\x00\x35\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\xcd\x00\x00\x14\x00\x00\x00\x36\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x01\xd3\x00\x00\x18\x00\x00\x00\x38\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\xe1\x00\x00\x04\x69\x00\x00\x18\x00\x00\x00\x39\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\xed\x00\x00\x04\x74\x00\x00\x18\x00\x00\x00\x3a\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x01\xfa\x00\x00\x04\x81\x00\x00\x18\x00\x00\x00\x3b\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\x01\x00\x00\x04\x88\x00\x00\x14\x00\x00\x00\x3d\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x13\x00\x00\x14\x00\x00\x00\x3e\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x1b\x00\x00\x14\x00\x00\x00\x3f\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x25\x00\x00\x14\x00\x00\x00\x40\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x2f\x00\x00\x14\x00\x00\x00\x42\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x3c\x00\x00\x14\x00\x00\x00\x43\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x40\x00\x00\x14\x00\x00\x00\x44\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x46\x00\x00\x14\x00\x00\x00\x45\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x4f\x00\x00\x18\x00\x00\x00\x47\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\x61\x00\x00\x04\xa0\x00\x00\x18\x00\x00\x00\x48\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\x68\x00\x00\x04\xa5\x00\x00\x18\x00\x00\x00\x49\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\x77\x00\x00\x04\xb4\x00\x00\x18\x00\x00\x00\x4a\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\x80\x00\x00\x04\xbd\x00\x00\x14\x00\x00\x00\x4c\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x92\x00\x00\x14\x00\x00\x00\x4d\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\x9b\x00\x00\x14\x00\x00\x00\x4e\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xa2\x00\x00\x14\x00\x00\x00\x4f\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xa9\x00\x00\x14\x00\x00\x00\x51\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xb6\x00\x00\x14\x00\x00\x00\x52\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xba\x00\x00\x14\x00\x00\x00\x53\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xbf\x00\x00\x14\x00\x00\x00\x54\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xc7\x00\x00\x18\x00\x00\x00\x56\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\xd6\x00\x00\x04\xca\x00\x00\x18\x00\x00\x00\x57\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\xdb\x00\x00\x04\xd0\x00\x00\x18\x00\x00\x00\x58\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\xe4\x00\x00\x04\xd9\x00\x00\x18\x00\x00\x00\x59\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x02\xe9\x00\x00\x04\xde\x00\x00\x14\x00\x00\x00\x5b\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x02\xfa\x00\x00\x14\x00\x00\x00\x5c\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x04\x00\x00\x14\x00\x00\x00\x5d\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x09\x00\x00\x14\x00\x00\x00\x5e\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x13\x00\x00\x14\x00\x00\x00\x60\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x1d\x00\x00\x14\x00\x00\x00\x61\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x21\x00\x00\x14\x00\x00\x00\x62\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x2a\x00\x00\x14\x00\x00\x00\x63\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x33\x00\x00\x18\x00\x00\x00\x65\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\x43\x00\x00\x04\xef\x00\x00\x18\x00\x00\x00\x66\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\x4b\x00\x00\x04\xf7\x00\x00\x18\x00\x00\x00\x67\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\x53\x00\x00\x04\xff\x00\x00\x18\x00\x00\x00\x68\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\x5a\x00\x00\x05\x08\x00\x00\x14\x00\x00\x00\x6a\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x69\x00\x00\x14\x00\x00\x00\x6b\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x70\x00\x00\x14\x00\x00\x00\x6c\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x7b\x00\x00\x14\x00\x00\x00\x6d\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x7f\x00\x00\x14\x00\x00\x00\x6f\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x8c\x00\x00\x14\x00\x00\x00\x70\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x93\x00\x00\x14\x00\x00\x00\x71\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\x97\x00\x00\x14\x00\x00\x00\x72\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x03\xa0\x00\x00\x18\x00\x00\x00\x74\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\xb5\x00\x00\x05\x15\x00\x00\x18\x00\x00\x00\x75\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\xc4\x00\x00\x05\x26\x00\x00\x18\x00\x00\x00\x76\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\xcb\x00\x00\x05\x2d\x00\x00\x18\x00\x00\x00\x77\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x03\xd1\x00\x00\x05\x34\x00\x01\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\xc2\x20\x45\x39\x35\x30\x33\x42\x46\x39\x44\x31\x37\x30\x43\x31\x32\x42\x33\x45\x42\x44\x44\x33\x38\x37\x34\x30\x42\x41\x41\x45\x33\x45\x00\x42\x68\x74\x74\x70\x3a\x2f\x2f\x64\x6f\x77\x6e\x2e\x71\x71\x2e\x63\x6f\x6d\x2f\x71\x71\x6b\x61\x72\x74\x2f\x66\x75\x6c\x6c\x2f\x54\x69\x6d\x65\x72\x43\x68\x61\x6c\x6c\x65\x6e\x67\x65\x52\x65\x63\x6f\x72\x64\x5f\x70\x75\x74\x6f\x6e\x67\x5f\x6c\x6f\x77\x2e\x73\x70\x64\x01\x00\x46\x00\x00\x00\x00\x00\x00\x27\x3a\x00\x00\x27\x77\x00\x00\x00\x00\x00\x00\x27\x42\x00\x00\x27\x30\x00\x00\x27\x43\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\xc6\xd5\xcd\xa8\xa1\xa4\xbc\xab\xcf\xde\xcc\xf4\xd5\xbd\xd5\xdf\x00\x00\x00\xc3\x20\x36\x43\x37\x32\x33\x39\x31\x43\x35\x39\x30\x34\x30\x46\x45\x31\x46\x41\x41\x32\x45\x37\x42\x31\x30\x36\x31\x41\x31\x32\x39\x32\x00\x43\x68\x74\x74\x70\x3a\x2f\x2f\x64\x6f\x77\x6e\x2e\x71\x71\x2e\x63\x6f\x6d\x2f\x71\x71\x6b\x61\x72\x74\x2f\x66\x75\x6c\x6c\x2f\x54\x69\x6d\x65\x72\x43\x68\x61\x6c\x6c\x65\x6e\x67\x65\x52\x65\x63\x6f\x72\x64\x5f\x70\x75\x74\x6f\x6e\x67\x5f\x68\x69\x67\x68\x2e\x73\x70\x64\x01\x00\x46\x00\x00\x00\x00\x00\x00\x27\x3a\x00\x00\x27\x77\x00\x00\x00\x00\x00\x00\x27\x42\x00\x00\x27\x30\x00\x00\x27\x43\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\xc6\xd5\xcd\xa8\xa1\xa4\xbc\xab\xcf\xde\xcc\xf4\xd5\xbd\xd5\xdf\x00\x00\x00\xc3\x20\x37\x37\x34\x31\x39\x46\x38\x41\x44\x38\x42\x46\x44\x41\x44\x34\x42\x44\x37\x35\x30\x31\x42\x34\x34\x41\x46\x44\x37\x45\x31\x39\x00\x43\x68\x74\x74\x70\x3a\x2f\x2f\x64\x6f\x77\x6e\x2e\x71\x71\x2e\x63\x6f\x6d\x2f\x71\x71\x6b\x61\x72\x74\x2f\x66\x75\x6c\x6c\x2f\x54\x69\x6d\x65\x72\x43\x68\x61\x6c\x6c\x65\x6e\x67\x65\x52\x65\x63\x6f\x72\x64\x5f\x63\x68\x65\x73\x68\x65\x6e\x5f\x6c\x6f\x77\x2e\x73\x70\x64\x01\x00\x46\x00\x00\x00\x00\x00\x00\x27\x3a\x00\x00\x27\x77\x00\x00\x00\x00\x00\x00\x27\x42\x00\x00\x27\x30\x00\x00\x27\x43\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\xb3\xb5\xc9\xf1\xa1\xa4\xbc\xab\xcf\xde\xcc\xf4\xd5\xbd\xd5\xdf\x00\x00\x00\xc4\x20\x35\x46\x42\x39\x45\x30\x33\x46\x32\x33\x34\x37\x46\x34\x33\x30\x34\x32\x37\x44\x36\x46\x41\x30\x33\x36\x45\x45\x38\x31\x38\x35\x00\x44\x68\x74\x74\x70\x3a\x2f\x2f\x64\x6f\x77\x6e\x2e\x71\x71\x2e\x63\x6f\x6d\x2f\x71\x71\x6b\x61\x72\x74\x2f\x66\x75\x6c\x6c\x2f\x54\x69\x6d\x65\x72\x43\x68\x61\x6c\x6c\x65\x6e\x67\x65\x52\x65\x63\x6f\x72\x64\x5f\x63\x68\x65\x73\x68\x65\x6e\x5f\x68\x69\x67\x68\x2e\x73\x70\x64\x01\x00\x46\x00\x00\x27\x26\x00\x00\x27\x29\x00\x00\x27\x7a\x00\x00\x00\x00\x00\x00\x27\x3b\x00\x00\x27\x3d\x00\x00\x27\x3c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\xb3\xb5\xc9\xf1\xa1\xa4\xbc\xab\xcf\xde\xcc\xf4\xd5\xbd\xd5\xdf\x00\x00\x00\x00\x00\x00\x00\x00\x50\x0f\x01\x00\x06\x00\x00\x00\x00\x03\x03\x59\x04\x00\x84\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\x00\x42\xc1\xf7\xbb\xf0\xc1\xfa\xbe\xa7\xb8\xb3\xd3\xe8\xc8\xfc\xb3\xb5\xb7\xc9\xd0\xd0\xb5\xc4\xc4\xdc\xc1\xa6\xa3\xac\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x35\xc3\xeb\xa3\xac\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x31\x35\xc3\xeb\xa3\xac\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x09\x01\x00\x00\x00\x00\x00\x00\x00\x13\x88\x00\x00\x3a\x98\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\x4c\x76\x32\x00\x16\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\xb5\xc4\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x2d\x35\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x13\x88\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\x4c\x76\x33\x00\x16\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\xb5\xc4\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x2b\x32\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x1b\x58\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x04\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\x4c\x76\x34\x00\x16\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\xb5\xc4\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x2b\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x1b\x58\x00\x00\x27\x10\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x69\x00\x00\x00\xc0\x00\x00\x00\x00\x00\x00\x00\x00\x00\x69\x32\x00\x00\x00\x0a\x00\x08\xb8\xd6\xcc\xfa\xc0\xd7\xc5\xb5\x00\x27\xbf\xc9\xd7\xb0\xb1\xb8\xa1\xbe\xc2\xfa\xb8\xc4\xa1\xbf\x41\xbc\xb6\xc8\xfc\xb3\xb5\xb8\xd6\xcc\xfa\xc0\xd7\xc5\xb5\xbd\xf8\xd0\xd0\xb4\xf3\xb4\xb3\xb9\xd8\x01\x00\x00\x00\x00\x00\x00\x00\x09\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6c\x00\x00\x00\xc2\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc5\xf6\xd7\xb2\xbc\xaf\xc6\xf8\x00\x2a\xb7\xc7\xc6\xaf\xd2\xc6\xd7\xb4\xcc\xac\xcf\xc2\xa3\xac\xc3\xbf\xb4\xce\xd7\xb2\xc7\xbd\xa3\xac\x36\x30\x25\xb8\xc5\xc2\xca\xbb\xf1\xb5\xc3\x37\x30\x25\xbc\xaf\xc6\xf8\x01\x00\x00\x00\x00\x00\xc1\x00\x03\x00\x00\x00\x00\xc3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x84\x00\x00\x00\xc5\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0c\xc6\xf0\xb2\xbd\xb6\xee\xcd\xe2\xb5\xaa\xc6\xf8\x00\x3e\xc6\xf0\xb2\xbd\xc1\xa2\xbf\xcc\xbb\xf1\xb5\xc3\xd2\xbb\xb8\xf6\xb5\xaa\xc6\xf8\xa3\xac\xc7\xd2\x31\x30\xc3\xeb\xc4\xda\xb5\xaa\xc6\xf8\xd7\xee\xb8\xdf\xcb\xd9\xb6\xc8\x2b\x32\x2e\x35\x6b\x6d\x2f\x68\xa3\xac\xb5\xaa\xc6\xf8\xb6\xaf\xc1\xa6\x2b\x35\x01\x00\x00\x00\x00\x00\xc4\x00\x03\x00\x00\x00\x00\xc6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x67\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xb6\xaf\xc1\xa6\xcc\xe1\xc9\xfd\x00\x25\xc3\xbf\xb4\xce\xbd\xf8\xc8\xeb\xc6\xaf\xd2\xc6\xa3\xac\x35\x30\x25\xb8\xc5\xc2\xca\x37\xc3\xeb\xc4\xda\xb5\xaa\xc6\xf8\xb6\xaf\xc1\xa6\x2b\x31\x30\x01\x00\x00\x00\x00\x00\xc7\x00\x03\x00\x00\x00\x00\xc9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x58\x04\x00\xa3\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\x00\x61\xc1\xf7\xbb\xf0\xc1\xfa\xbe\xa7\xca\xb9\xc8\xfc\xb5\xc0\xc9\xcf\xc3\xc5\xb1\xe4\xb3\xc9\xcc\xd8\xca\xe2\xca\xb1\xd6\xd3\xc3\xc5\xa3\xac\xcd\xa8\xb9\xfd\xba\xf3\xb4\xb3\xb9\xd8\xca\xb1\xbc\xe4\xb6\xee\xcd\xe2\x2b\x31\x2e\x35\x73\xa3\xac\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x36\xc3\xeb\xa3\xac\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x31\x35\xc3\xeb\xa3\xac\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x17\x70\x00\x00\x3a\x98\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\x4c\x76\x32\x00\x16\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\xb5\xc4\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x2d\x35\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x17\x70\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\x4c\x76\x33\x00\x16\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\xb5\xc4\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x2b\x33\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x23\x28\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\x4c\x76\x34\x00\x16\xc4\xdc\xc1\xbf\xca\xb1\xd6\xd3\xb5\xc4\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x2b\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x23\x28\x00\x00\x27\x10\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x69\x00\x00\x00\xca\x00\x00\x00\x00\x00\x00\x00\x00\x00\xec\x0d\xff\xff\xff\xff\x00\x08\xca\xc9\xbb\xea\xbd\xf0\xbc\xd7\x00\x27\xbf\xc9\xd7\xb0\xb1\xb8\xa1\xbe\xc2\xfa\xb8\xc4\xa1\xbf\x54\xbc\xb6\xc8\xfc\xb3\xb5\xca\xc9\xbb\xea\xbd\xf0\xbc\xd7\xbd\xf8\xd0\xd0\xb4\xf3\xb4\xb3\xb9\xd8\x01\x00\x00\x00\x00\x00\x00\x00\x09\x01\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5a\x00\x00\x00\xcc\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xd6\xfa\xc1\xa6\xc6\xf0\xc5\xdc\x00\x18\xc3\xbf\xb0\xf4\xc6\xf0\xc5\xdc\xca\xb1\xa3\xac\xb4\xb3\xb9\xd8\xca\xb1\xbc\xe4\x2b\x31\xc3\xeb\x01\x00\x00\x00\x00\x00\xcb\x00\x03\x01\x00\x00\x00\xcd\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x79\x00\x00\x00\xcf\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc5\xe7\xc9\xe4\xbc\xd3\xb3\xc9\x00\x37\xca\xb9\xd3\xc3\xcb\xab\xc5\xe7\xa3\xa8\xba\xac\x63\x77\x77\xa1\xa2\x77\x63\x77\xa3\xa9\xba\xf3\xa3\xac\xb4\xb3\xb9\xd8\xca\xb1\xbc\xe4\x2b\x31\xc3\xeb\xa3\xac\xa3\xa8\xc3\xbf\xb0\xf4\xc9\xcf\xcf\xde\x32\xb4\xce\xa3\xa9\x01\x00\x00\x00\x00\x00\xce\x00\x03\x01\x00\x00\x00\xd0\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x64\x00\x00\x00\xd2\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xbc\xab\xcb\xd9\xcc\xe1\xc9\xfd\x00\x22\xc3\xbf\x33\xb4\xce\xca\xb9\xd3\xc3\xb5\xaa\xc6\xf8\xa3\xac\x38\xc3\xeb\xc4\xda\xc6\xbd\xc5\xdc\xbc\xab\xcb\xd9\xc4\xdc\xc1\xa6\x2b\x38\x01\x00\x00\x00\x00\x00\xd1\x00\x03\x01\x00\x00\x00\xd3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x33\x04\x00\x97\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\x00\x55\xc0\xa9\xb4\xf3\xb5\xc0\xbe\xdf\xca\xb0\xc8\xa1\xb7\xb6\xce\xa7\xb2\xa2\xc7\xd2\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\xc4\xda\xc3\xbf\xc3\xeb\xd4\xf6\xbc\xd3\x32\x30\x25\xb5\xaa\xc6\xf8\xa3\xac\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x36\xc3\xeb\xa3\xac\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x31\x35\xc3\xeb\xa3\xac\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x17\x70\x00\x00\x3a\x98\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\x4c\x76\x32\x00\x16\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\xb5\xc4\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x2d\x35\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x17\x70\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x0b\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\x4c\x76\x33\x00\x16\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\xb5\xc4\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x2b\x33\xc3\xeb\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x23\x28\x00\x00\x27\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5b\x00\x00\x00\x0c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\x4c\x76\x34\x00\x16\xc1\xfa\xbe\xa7\xb4\xc5\xce\xfc\xb5\xc4\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x2b\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x23\x28\x00\x00\x27\x10\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x5d\x00\x00\x00\xd4\x00\x00\x00\x00\x00\x00\x00\x00\x00\x43\xca\x00\x00\x00\x0a\x00\x06\xcc\xec\xbb\xfa\xcf\xdf\x00\x1d\xbf\xc9\xd7\xb0\xb1\xb8\x53\xbc\xb6\xc8\xfc\xb3\xb5\xcc\xec\xbb\xfa\xcf\xdf\xbd\xf8\xd0\xd0\xb4\xf3\xb4\xb3\xb9\xd8\x01\x00\x00\x00\x00\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x5e\x00\x00\x00\xd6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xbc\xaf\xc6\xf8\xd4\xf6\xc7\xbf\x00\x1c\xc3\xbf\xb4\xce\xbd\xf8\xc8\xeb\xc6\xaf\xd2\xc6\xa3\xac\xc1\xa2\xbf\xcc\xbb\xf1\xb5\xc3\x38\x25\xbc\xaf\xc6\xf8\x01\x00\x00\x00\x00\x00\xd5\x00\x03\x00\x00\x00\x00\xd7\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x58\x00\x00\x00\xd9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\x77\x63\x77\xbc\xab\xcb\xd9\x00\x17\xca\xb9\xd3\xc3\xb5\xaa\xc6\xf8\xbc\xb4\xbf\xc9\xb4\xef\xb5\xbd\x77\x63\x77\xcb\xd9\xb6\xc8\x01\x00\x00\x00\x00\x00\xd8\x00\x03\x00\x00\x00\x00\xda\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x74\x00\x00\x00\xdc\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xb5\xaa\xc6\xf8\xc7\xbf\xbb\xaf\x00\x32\xbb\xf1\xb5\xc3\xb5\xaa\xc6\xf8\xba\xf3\xa3\xac\x32\x35\x25\xb5\xc4\xb8\xc5\xc2\xca\xb5\xaa\xc6\xf8\xd7\xee\xb8\xdf\xcb\xd9\xb6\xc8\x2b\x32\x2e\x35\x6b\x6d\x2f\x68\xa3\xac\xb3\xd6\xd0\xf8\x36\xc3\xeb\x01\x00\x00\x00\x00\x00\xdb\x00\x03\x00\x00\x00\x00\xdd\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x02\x01\x00\x12\x00\x00\x00\x01\x00\x00\x00\x02\x00\x00\x00\x03\x00\x00\x00\x05\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x09\x00\x00\x00\x0a\x00\x00\x00\x0b\x00\x00\x00\x0d\x00\x00\x00\x0e\x00\x00\x00\x0f\x00\x00\x00\x12\x00\x00\x00\x13\x00\x00\x00\x11\x00\x00\x00\x16\x00\x00\x00\x17\x00\x00\x00\x18\x02\xa8\x00\x28\x00\x13\x00\x00\x00\x0a\x03\x00\x00\x00\x01\x00\x00\x00\x02\x00\x00\x00\x03\x00\x13\x00\x00\x00\x0b\x03\x00\x00\x00\x05\x00\x00\x00\x06\x00\x00\x00\x07\x00\x13\x00\x00\x00\x0c\x03\x00\x00\x00\x09\x00\x00\x00\x0a\x00\x00\x00\x0b\x00\x1f\x00\x00\x00\x0d\x06\x00\x00\x00\x0d\x00\x00\x00\x0e\x00\x00\x00\x0f\x00\x00\x00\x11\x00\x00\x00\x12\x00\x00\x00\x13\x00\x13\x00\x00\x00\x0e\x03\x00\x00\x00\x16\x00\x00\x00\x17\x00\x00\x00\x18\x00\x13\x00\x00\x00\x19\x03\x00\x00\x00\x19\x00\x00\x00\x1a\x00\x00\x00\x1b\x00\x1f\x00\x00\x00\x1a\x06\x00\x00\x00\x1d\x00\x00\x00\x1e\x00\x00\x00\x1f\x00\x00\x00\x21\x00\x00\x00\x22\x00\x00\x00\x23\x00\x13\x00\x00\x00\x1b\x03\x00\x00\x00\x25\x00\x00\x00\x26\x00\x00\x00\x27\x00\x13\x00\x00\x00\x1c\x03\x00\x00\x00\x2a\x00\x00\x00\x2b\x00\x00\x00\x2c\x00\x13\x00\x00\x00\x1d\x03\x00\x00\x00\x2e\x00\x00\x00\x2f\x00\x00\x00\x30\x00\x07\x00\x00\x00\x28\x00\x00\x1f\x00\x00\x00\x29\x06\x00\x00\x00\x32\x00\x00\x00\x33\x00\x00\x00\x34\x00\x00\x00\x37\x00\x00\x00\x38\x00\x00\x00\x39\x00\x13\x00\x00\x00\x2a\x03\x00\x00\x00\x3a\x00\x00\x00\x3b\x00\x00\x00\x3c\x00\x13\x00\x00\x00\x2b\x03\x00\x00\x00\x3e\x00\x00\x00\x3f\x00\x00\x00\x40\x00\x13\x00\x00\x00\x2c\x03\x00\x00\x00\x43\x00\x00\x00\x44\x00\x00\x00\x45\x00\x07\x00\x00\x00\x37\x00\x00\x13\x00\x00\x00\x38\x03\x00\x00\x00\x46\x00\x00\x00\x47\x00\x00\x00\x48\x00\x13\x00\x00\x00\x39\x03\x00\x00\x00\x49\x00\x00\x00\x4a\x00\x00\x00\x4b\x00\x13\x00\x00\x00\x3a\x03\x00\x00\x00\x4c\x00\x00\x00\x4d\x00\x00\x00\x4e\x00\x13\x00\x00\x00\x3b\x03\x00\x00\x00\x4f\x00\x00\x00\x50\x00\x00\x00\x51\x00\x07\x00\x00\x00\x46\x00\x00\x13\x00\x00\x00\x47\x03\x00\x00\x00\x5e\x00\x00\x00\x5f\x00\x00\x00\x60\x00\x13\x00\x00\x00\x48\x03\x00\x00\x00\x61\x00\x00\x00\x62\x00\x00\x00\x63\x00\x13\x00\x00\x00\x49\x03\x00\x00\x00\x64\x00\x00\x00\x65\x00\x00\x00\x66\x00\x13\x00\x00\x00\x4a\x03\x00\x00\x00\x67\x00\x00\x00\x68\x00\x00\x00\x69\x00\x13\x00\x00\x00\x55\x03\x00\x00\x00\x6a\x00\x00\x00\x6b\x00\x00\x00\x6c\x00\x07\x00\x00\x00\x56\x00\x00\x13\x00\x00\x00\x57\x03\x00\x00\x00\x6d\x00\x00\x00\x6e\x00\x00\x00\x6f\x00\x13\x00\x00\x00\x58\x03\x00\x00\x00\x70\x00\x00\x00\x71\x00\x00\x00\x72\x00\x13\x00\x00\x00\x59\x03\x00\x00\x00\x73\x00\x00\x00\x74\x00\x00\x00\x75\x00\x07\x00\x00\x00\x64\x00\x00\x13\x00\x00\x00\x65\x03\x00\x00\x00\x82\x00\x00\x00\x83\x00\x00\x00\x84\x00\x13\x00\x00\x00\x66\x03\x00\x00\x00\x85\x00\x00\x00\x86\x00\x00\x00\x87\x00\x07\x00\x00\x00\x67\x00\x00\x07\x00\x00\x00\x68\x00\x00\x0f\x00\x00\x00\x73\x02\x00\x00\x00\x88\x00\x00\x00\x91\x00\x0f\x00\x00\x00\x74\x02\x00\x00\x00\x92\x00\x00\x00\x93\x00\x07\x00\x00\x00\x75\x00\x00\x0f\x00\x00\x00\x76\x02\x00\x00\x00\x8f\x00\x00\x00\x90\x00\x07\x00\x00\x00\x77\x00\x09\x00\x00";
	SendToClient(Client, 24258, (BYTE*)buf, 6682, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

MIRACLECFG* MiracleCfg = NULL;
int MagicCupExchange[7] = { 0 };
void LoadMiracleCfg()
{
	int allitem;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\MiracleCfg.yml");
		YAML::Node MagicCupExchangeConfig = Config["MagicCupExchange"];
		MagicCupExchange[EAIT_CAR] = MagicCupExchangeConfig["EAIT_CAR"].as<int>();
		MagicCupExchange[EAIT_SKIN] = MagicCupExchangeConfig["EAIT_SKIN"].as<int>();
		MagicCupExchange[EAIT_CLOTHES] = MagicCupExchangeConfig["EAIT_CLOTHES"].as<int>();
		MagicCupExchange[EAIT_PROP] = MagicCupExchangeConfig["EAIT_PROP"].as<int>();
		MagicCupExchange[EAIT_PET] = MagicCupExchangeConfig["EAIT_PET"].as<int>();
		MagicCupExchange[EAIT_STONE] = MagicCupExchangeConfig["EAIT_STONE"].as<int>();
		printf("Load MagicCupExchangeConfig Success!\n");

		YAML::Node MiracleConfig = Config["MiracleCfg"];
		allitem = MiracleConfig.size();
		MiracleCfg = new MIRACLECFG;
		MiracleCfg->MiracleItems = new ItemInfo[allitem];
		MiracleCfg->Num = allitem;
		memset(MiracleCfg->MiracleItems, 0, sizeof(ItemInfo) * allitem);
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = MiracleConfig[j];//0开头
			MiracleCfg->MiracleItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MiracleCfg->MiracleItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MiracleCfg->MiracleItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MiracleCfg->MiracleItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			MiracleCfg->MiracleItems[j].ComsumeItemId = ItemCfg["ComsumeItemId"].as<int>();
			MiracleCfg->MiracleItems[j].ComsumeItemNum = ItemCfg["ComsumeItemNum"].as<int>();
			ItemCfg.reset();
		}
		printf("Load MiracleCfg Success!\n");
	}
	catch (const std::exception&)
	{
		printf("Load MiracleCfg Error!\n");
	}
}

void NotifyPreGetCommonBoxAwardMore(ClientNode* Client, BOOL HasMore, ItemInfo* MiracleItems, char MiracleItemNum, int index)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	{ //AwardCfgArray
		BYTE* pAwardCfgArray = p;
		Write16(pAwardCfgArray, 0); //len

		Write8(pAwardCfgArray, MiracleItemNum); //ScoreAwardNum 
		for (size_t i = 0; i < MiracleItemNum; i++)
		{ //ScoreAwardCfg
			BYTE* pScoreAwardCfg = pAwardCfgArray;
			Write16(pScoreAwardCfg, 0); //len

			Write8(pScoreAwardCfg, 0); //Type
			Write32(pScoreAwardCfg, 0); //StartScore
			{ //AwardInfo
				BYTE* pAwardInfo = pScoreAwardCfg;
				Write16(pAwardInfo, 0); //len

				Write32(pAwardInfo, 0); //Exp
				Write32(pAwardInfo, 0); //Money
				Write32(pAwardInfo, 0); //SuperMoney
				Write16(pAwardInfo, 1); //ItemNum
				//for (size_t i = 0; i < 1; i++)
				{ //ItemInfo
					BYTE* pItemInfo = pAwardInfo;
					Write16(pItemInfo, 0); //len

					Write32(pItemInfo, MiracleItems[i].ItemID); //ItemID
					Write32(pItemInfo, MiracleItems[i].ItemNum); //ItemNum
					Write32(pItemInfo, MiracleItems[i].AvailPeriod); //AvailPeriod
					Write8(pItemInfo, 0); //Status
					Write32(pItemInfo, 0); //ObtainTime
					Write32(pItemInfo, 0); //OtherAttribute
					Write16(pItemInfo, MiracleItems[i].ItemType); //ItemType

					len = pItemInfo - pAwardInfo;
					Set16(pAwardInfo, (WORD)len);
					pAwardInfo += len;
				}

				Write32(pAwardInfo, 0); //Coupons
				Write32(pAwardInfo, 0); //GuildPoint
				Write32(pAwardInfo, 0); //LuckMoney

				Write8(pAwardInfo, 0); //ExtendInfoNum


				Write32(pAwardInfo, 0); //SpeedCoin

				len = pAwardInfo - pScoreAwardCfg;
				Set16(pScoreAwardCfg, (WORD)len);
				pScoreAwardCfg += len;
			}
			Write8(pScoreAwardCfg, 1);
			Write16(pScoreAwardCfg, 0); //ResultID
			Write8(pScoreAwardCfg, 1); //HasMoreInfo 
			//for (size_t i = 0; i < 1; i++)
			{ //MoreInfo
				BYTE* pMoreInfo = pScoreAwardCfg;
				Write16(pMoreInfo, 0); //len

				Write16(pMoreInfo, 0); //AlreayGetNum
				Write16(pMoreInfo, 0); //MaxGetNum
				Write32(pMoreInfo, 0); //ItemID 
				Write32(pMoreInfo, 0); //TimeStart
				Write32(pMoreInfo, 0); //TimeEnd
				Write32(pMoreInfo, 0); //NextAddNumLeftTime
				Write8(pMoreInfo, 1); //Num
				//for (size_t i = 0; i < 1; i++)
				{ //ComsumeItemArray 
					BYTE* pComsumeItemArray = pMoreInfo;
					Write16(pComsumeItemArray, 0); //len

					Write32(pComsumeItemArray, MiracleItems[i].ComsumeItemId); //ItemID
					Write32(pComsumeItemArray, MiracleItems[i].ComsumeItemNum); //StartScore 
					Write32(pComsumeItemArray, 0); //DiscountStartScore

					len = pComsumeItemArray - pMoreInfo;
					Set16(pMoreInfo, (WORD)len);
					pMoreInfo += len;
				}
				Write8(pMoreInfo, 0); //ClientParaNum
				//Write32(pMoreInfo, 0); //ClientParas[]
				Write32(pMoreInfo, 0); //DiscountTimeStart
				Write32(pMoreInfo, 0); //DiscountTimeEnd
				Write8(pMoreInfo, 0); //DiscountStatus
				Write32(pMoreInfo, 0); //LimitPara
				Write8(pMoreInfo, 0); //ItemExchangeType
				Write8(pMoreInfo, 0); //ItemLabelType
				Write16(pMoreInfo, 0); //ShowPriority
				Write8(pMoreInfo, 0); //Para0
				Write32(pMoreInfo, 0); //LastUpdateTime

				len = pMoreInfo - pScoreAwardCfg;
				Set16(pScoreAwardCfg, (WORD)len);
				pScoreAwardCfg += len;
			}

			Write32(pScoreAwardCfg, 20 * index + i); //PosKey
			Write32(pScoreAwardCfg, 20 * index + i); //AwardIdx
			Write8(pScoreAwardCfg, 0); //LabelStatus
			Write8(pScoreAwardCfg, 0); //ExtraAwardNum
			//Write32(pScoreAwardCfg, 0); 

			len = pScoreAwardCfg - pAwardCfgArray;
			Set16(pAwardCfgArray, (WORD)len);
			pAwardCfgArray += len;
		}
		len = pAwardCfgArray - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, HasMore); //HasNext

	len = p - buf;
	SendToClient(Client, 25206, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
typedef struct CRDUIHUANCFG
{
	UINT ItemID;
	UINT ItemNum;
	UINT AvailPeriod;
} *LPCRDUIHUANCFG;
const static CRDUIHUANCFG DuihuanItemCfg[] =
{

	{129099, 1, -1},
	{12720, 1, 720},//夺宝配置兑换物品

};	
void RequestGetCommonBoxAward(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	USHORT Type = Read16(Body);
	int AwardID = Read32(Body);
	UCHAR IsShowAllAward = Read8(Body);
	int EchoClient = Read32(Body);
	//printf("Type:%d\n", Type);
	if (Type == 45)
	{
		BOOL HasMore = FALSE;
		int AllItemNum = MiracleCfg->Num;
		ItemInfo* Items = MiracleCfg->MiracleItems;
		AllItemNum -= 20;
		int index = 0;
		if (AllItemNum > 0)
		{
			HasMore = TRUE;
			RequestPreGetCommonBoxAward(Client, HasMore, Type, Items, 20);
		}
		else
		{
			RequestPreGetCommonBoxAward(Client, HasMore, Type, Items, AllItemNum + 20);
		}
		while (HasMore)
		{
			index++;
			HasMore = FALSE;
			AllItemNum -= 20;
			if (AllItemNum > 0)
			{
				HasMore = TRUE;
				Items += 20;
				NotifyPreGetCommonBoxAwardMore(Client, HasMore, Items, 20, index);
			}
			else
			{
				Items += 20;
				NotifyPreGetCommonBoxAwardMore(Client, HasMore, Items, AllItemNum + 20, index);
			}
		}
	}
	else if (Type == 312)
	{
		BYTE* buf = new BYTE[8192]; if (!buf) { return; } BYTE* p = buf; size_t len;

		Write32(p, Client->Uin); //Uin
		Write16(p, 0); //ResultID
		Write16(p, Type); //Type
		{ //AwardCfgArray
			BYTE* pAwardCfgArray = p;
			Write16(pAwardCfgArray, 0); //len
			Write8(pAwardCfgArray, CommonBoxAwards[Type].size()); //ScoreAwardNum
			for (size_t i = 0; i < CommonBoxAwards[Type].size(); i++)
			{ //ScoreAwardCfg
				CarTreasureInfo* CarTs = CommonBoxAwards[Type][i];
				BYTE* pScoreAwardCfg = pAwardCfgArray;
				Write16(pScoreAwardCfg, 0); //len

				Write8(pScoreAwardCfg, 0); //Type
				Write32(pScoreAwardCfg, CarTs->ExchangePieceNum); //StartScore
				{ //AwardInfo
					BYTE* pAwardInfo = pScoreAwardCfg;
					Write16(pAwardInfo, 0); //len

					Write32(pAwardInfo, 0); //Exp
					Write32(pAwardInfo, 0); //Money
					Write32(pAwardInfo, 0); //SuperMoney
					Write16(pAwardInfo, 1); //ItemNum
					for (size_t i = 0; i < 1; i++)
					{ //ItemInfo
						BYTE* pItemInfo = pAwardInfo;
						Write16(pItemInfo, 0); //len

						Write32(pItemInfo, CarTs->ItemId); //ItemID
						Write32(pItemInfo, CarTs->ItemNum); //ItemNum
						Write32(pItemInfo, CarTs->AvailPeriod); //AvailPeriod
						Write8(pItemInfo, 0); //Status
						Write32(pItemInfo, 0); //ObtainTime
						Write32(pItemInfo, 0); //OtherAttribute
						Write16(pItemInfo, 0); //ItemType

						len = pItemInfo - pAwardInfo;
						Set16(pAwardInfo, (WORD)len);
						pAwardInfo += len;
					}

					Write32(pAwardInfo, 0); //Coupons
					Write32(pAwardInfo, 0); //GuildPoint
					Write32(pAwardInfo, 0); //LuckMoney

					Write8(pAwardInfo, 0); //ExtendInfoNum
					for (size_t i = 0; i < 0; i++)
					{ //ExtendInfoAward
						BYTE* pExtendInfoAward = pAwardInfo;
						Write16(pExtendInfoAward, 0); //len

						Write16(pExtendInfoAward, 0); //Key
						Write32(pExtendInfoAward, 0); //AddValue
						Write32(pExtendInfoAward, 0); //TotalValue
						Write8(pExtendInfoAward, 0); //ShowPriority
						Write16(pExtendInfoAward, 0); //BuyNeedScore
						Write8(pExtendInfoAward, 0); //OneMatchMaxNum

						len = pExtendInfoAward - pAwardInfo;
						Set16(pAwardInfo, (WORD)len);
						pAwardInfo += len;
					}

					Write32(pAwardInfo, 0); //SpeedCoin

					len = pAwardInfo - pScoreAwardCfg;
					Set16(pScoreAwardCfg, (WORD)len);
					pScoreAwardCfg += len;
				}
				Write8(pScoreAwardCfg, 0); //Status
				Write16(pScoreAwardCfg, 11498); //ResultID
				Write8(pScoreAwardCfg, 1); //HasMoreInfo
				for (size_t i = 0; i < 1; i++)
				{ //MoreInfo
					BYTE* pMoreInfo = pScoreAwardCfg;
					Write16(pMoreInfo, 0); //len

					Write16(pMoreInfo, 0); //AlreayGetNum
					Write16(pMoreInfo, 0); //MaxGetNum
					Write32(pMoreInfo, 94480); //ItemID
					Write32(pMoreInfo, 1711900800); //TimeStart
					Write32(pMoreInfo, 1714492799); //TimeEnd
					Write32(pMoreInfo, 0); //NextAddNumLeftTime
					Write8(pMoreInfo, 0); //Num
					for (size_t i = 0; i < 0; i++)
					{ //ComsumeItemArray
						BYTE* pComsumeItemArray = pMoreInfo;
						Write16(pComsumeItemArray, 0); //len

						Write32(pComsumeItemArray, 0); //ItemID
						Write32(pComsumeItemArray, 0); //StartScore
						Write32(pComsumeItemArray, 0); //DiscountStartScore

						len = pComsumeItemArray - pMoreInfo;
						Set16(pMoreInfo, (WORD)len);
						pMoreInfo += len;
					}
					Write8(pMoreInfo, 0); //ClientParaNum
					//Write32(pMoreInfo, 0); //ClientParas[]
					Write32(pMoreInfo, 0); //DiscountTimeStart
					Write32(pMoreInfo, 0); //DiscountTimeEnd
					Write8(pMoreInfo, 0); //DiscountStatus
					Write32(pMoreInfo, 0); //LimitPara
					Write8(pMoreInfo, 0); //ItemExchangeType
					Write8(pMoreInfo, 0); //ItemLabelType
					Write16(pMoreInfo, 0); //ShowPriority
					Write8(pMoreInfo, 0); //Para0
					Write32(pMoreInfo, 0); //LastUpdateTime

					len = pMoreInfo - pScoreAwardCfg;
					Set16(pScoreAwardCfg, (WORD)len);
					pScoreAwardCfg += len;
				}


				Write32(pScoreAwardCfg, i); //PosKey
				Write8(pScoreAwardCfg, i); //AwardIdx
				Write8(pScoreAwardCfg, 0); //LabelStatus

				Write8(pScoreAwardCfg, 0); //ExtraAwardNum
				for (size_t i = 0; i < 0; i++)
				{ //ExtraAwardInfo
					BYTE* pExtraAwardInfo = pScoreAwardCfg;
					Write16(pExtraAwardInfo, 0); //len

					Write32(pExtraAwardInfo, 0); //Exp
					Write32(pExtraAwardInfo, 0); //Money
					Write32(pExtraAwardInfo, 0); //SuperMoney
					Write16(pExtraAwardInfo, 0); //ItemNum
					for (size_t i = 0; i < 0; i++)
					{ //ItemInfo
						BYTE* pItemInfo = pExtraAwardInfo;
						Write16(pItemInfo, 0); //len

						Write32(pItemInfo, 0); //ItemID
						Write32(pItemInfo, 0); //ItemNum
						Write32(pItemInfo, 0); //AvailPeriod
						Write8(pItemInfo, 0); //Status
						Write32(pItemInfo, 0); //ObtainTime
						Write32(pItemInfo, 0); //OtherAttribute
						Write16(pItemInfo, 0); //ItemType

						len = pItemInfo - pExtraAwardInfo;
						Set16(pExtraAwardInfo, (WORD)len);
						pExtraAwardInfo += len;
					}
					Write32(pExtraAwardInfo, 0); //Coupons
					Write32(pExtraAwardInfo, 0); //GuildPoint
					Write32(pExtraAwardInfo, 0); //LuckMoney

					Write8(pExtraAwardInfo, 0); //ExtendInfoNum
					for (size_t i = 0; i < 0; i++)
					{ //ExtendInfoAward
						BYTE* pExtendInfoAward = pExtraAwardInfo;
						Write16(pExtendInfoAward, 0); //len

						Write16(pExtendInfoAward, 0); //Key
						Write32(pExtendInfoAward, 0); //AddValue
						Write32(pExtendInfoAward, 0); //TotalValue
						Write8(pExtendInfoAward, 0); //ShowPriority
						Write16(pExtendInfoAward, 0); //BuyNeedScore
						Write8(pExtendInfoAward, 0); //OneMatchMaxNum

						len = pExtendInfoAward - pExtraAwardInfo;
						Set16(pExtraAwardInfo, (WORD)len);
						pExtraAwardInfo += len;
					}

					Write32(pExtraAwardInfo, 0); //SpeedCoin

					len = pExtraAwardInfo - pScoreAwardCfg;
					Set16(pScoreAwardCfg, (WORD)len);
					pScoreAwardCfg += len;
				}
				Write8(pScoreAwardCfg, 0);  //zhanwei1
				Write32(pScoreAwardCfg, 0);   //zhanwei2
				Write16(pScoreAwardCfg, 0);  //zhanwei3
				len = pScoreAwardCfg - pAwardCfgArray;
				Set16(pAwardCfgArray, (WORD)len);
				pAwardCfgArray += len;
			}
			len = pAwardCfgArray - p;
			Set16(p, (WORD)len);
			p += len;
		}
		Write32(p, 0); //AwardID
		Write32(p, 0); //NextClearLeftTime
		Write8(p, 0); //HasMoreInfo
		switch (Type)
		{
		case 312:
		{
			int ItemSpNum = PlayerDB_GetItemNum(Client->Uin, 94880);
			Write32(p, ItemSpNum); //Score 碎片数量
			break;
		}
		default:
			Write32(p, 0); //Score 碎片数量
			break;
		}

		Write16(p, 0); //LeftGetAwardNum
		Write8(p, 0); //Status
		Write8(p, 0); //EnableMergeSameItem
		Write32(p, 1711900800); //TimeStart
		Write32(p, 1714492799); //TimeEnd
		Write32(p, 0); //SCPara
		Write8(p, IsShowAllAward); //IsShowAllAward
		Write16(p, 0); //ValueNum
		//Write32(p, 0); //Values[]
		Write32(p, EchoClient); //EchoClient
		Write16(p, 0); //new
		len = p - buf;
		SendToClient(Client, 24465, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		delete[] buf;
	}
	/* {

			BYTE* buf = new BYTE[8192];if (!buf) { return; } BYTE* p = buf; size_t len;

			Write32(p, Client->Uin); //Uin
			Write16(p, 0); //ResultID
			Write16(p, Type); //Type
			{ //AwardCfgArray
				BYTE* pAwardCfgArray = p;
				Write16(pAwardCfgArray, 0); //len

				Write8(pAwardCfgArray, 2); //ScoreAwardNum
				for (size_t i = 0; i < 2; i++)
				{ //ScoreAwardCfg
					BYTE* pScoreAwardCfg = pAwardCfgArray;
					Write16(pScoreAwardCfg, 0); //len

					Write8(pScoreAwardCfg, 0); //Type
					Write32(pScoreAwardCfg, 1500); //StartScore
					{ //AwardInfo
						BYTE* pAwardInfo = pScoreAwardCfg;
						Write16(pAwardInfo, 0); //len

						Write32(pAwardInfo, 0); //Exp
						Write32(pAwardInfo, 0); //Money
						Write32(pAwardInfo, 0); //SuperMoney
						Write16(pAwardInfo, 1); //ItemNum
						{ //ItemInfo
							BYTE* pItemInfo = pAwardInfo;
							Write16(pItemInfo, 0); //len

							Write32(pItemInfo, DuihuanItemCfg[i].ItemID); //ItemID
							Write32(pItemInfo, DuihuanItemCfg[i].ItemNum); //ItemNum
							Write32(pItemInfo, DuihuanItemCfg[i].AvailPeriod); //AvailPeriod
							Write8(pItemInfo, 0); //Status
							Write32(pItemInfo, 0); //ObtainTime
							Write32(pItemInfo, 0); //OtherAttribute
							Write16(pItemInfo, 0); //ItemType

							len = pItemInfo - pAwardInfo;
							Set16(pAwardInfo, (WORD)len);
							pAwardInfo += len;
						}

						Write32(pAwardInfo, 0); //Coupons
						Write32(pAwardInfo, 0); //GuildPoint
						Write32(pAwardInfo, 0); //LuckMoney

						Write8(pAwardInfo, 0); //ExtendInfoNum
						for (size_t i = 0; i < 0; i++)
						{ //ExtendInfoAward
							BYTE* pExtendInfoAward = pAwardInfo;
							Write16(pExtendInfoAward, 0); //len

							Write16(pExtendInfoAward, 0); //Key
							Write32(pExtendInfoAward, 0); //AddValue
							Write32(pExtendInfoAward, 0); //TotalValue
							Write8(pExtendInfoAward, 0); //ShowPriority
							Write16(pExtendInfoAward, 0); //BuyNeedScore
							Write8(pExtendInfoAward, 0); //OneMatchMaxNum

							len = pExtendInfoAward - pAwardInfo;
							Set16(pAwardInfo, (WORD)len);
							pAwardInfo += len;
						}

						Write32(pAwardInfo, 0); //SpeedCoin

						len = pAwardInfo - pScoreAwardCfg;
						Set16(pScoreAwardCfg, (WORD)len);
						pScoreAwardCfg += len;
					}
					Write8(pScoreAwardCfg, 0); //Status
					Write16(pScoreAwardCfg, 0); //ResultID
					Write8(pScoreAwardCfg, 1); //HasMoreInfo
					for (size_t i = 0; i < 1; i++)
					{ //MoreInfo
						BYTE* pMoreInfo = pScoreAwardCfg;
						Write16(pMoreInfo, 0); //len

						Write16(pMoreInfo, 0); //AlreayGetNum
						Write16(pMoreInfo, 0); //MaxGetNum
						Write32(pMoreInfo, 94880); //ItemID
						Write32(pMoreInfo, 1711900800); //TimeStart
						Write32(pMoreInfo, 1714492799); //TimeEnd
						Write32(pMoreInfo, 0); //NextAddNumLeftTime
						Write8(pMoreInfo, 0); //Num
						for (size_t i = 0; i < 0; i++)
						{ //ComsumeItemArray
							BYTE* pComsumeItemArray = pMoreInfo;
							Write16(pComsumeItemArray, 0); //len

							Write32(pComsumeItemArray, 0); //ItemID
							Write32(pComsumeItemArray, 0); //StartScore
							Write32(pComsumeItemArray, 0); //DiscountStartScore

							len = pComsumeItemArray - pMoreInfo;
							Set16(pMoreInfo, (WORD)len);
							pMoreInfo += len;
						}
						Write8(pMoreInfo, 0); //ClientParaNum
						//Write32(pMoreInfo, 0); //ClientParas[]
						Write32(pMoreInfo, 0); //DiscountTimeStart
						Write32(pMoreInfo, 0); //DiscountTimeEnd
						Write8(pMoreInfo, 0); //DiscountStatus
						Write32(pMoreInfo, 0); //LimitPara
						Write8(pMoreInfo, 0); //ItemExchangeType
						Write8(pMoreInfo, 0); //ItemLabelType
						Write16(pMoreInfo, 0); //ShowPriority
						Write8(pMoreInfo, 0); //Para0
						Write32(pMoreInfo, 0); //LastUpdateTime

						len = pMoreInfo - pScoreAwardCfg;
						Set16(pScoreAwardCfg, (WORD)len);
						pScoreAwardCfg += len;
					}


					Write32(pScoreAwardCfg, i); //PosKey
					Write8(pScoreAwardCfg, 0); //AwardIdx
					Write8(pScoreAwardCfg, 0); //LabelStatus

					Write8(pScoreAwardCfg, 0); //ExtraAwardNum
					for (size_t i = 0; i < 0; i++)
					{ //ExtraAwardInfo
						BYTE* pExtraAwardInfo = pScoreAwardCfg;
						Write16(pExtraAwardInfo, 0); //len

						Write32(pExtraAwardInfo, 0); //Exp
						Write32(pExtraAwardInfo, 0); //Money
						Write32(pExtraAwardInfo, 0); //SuperMoney
						Write16(pExtraAwardInfo, 0); //ItemNum
						for (size_t i = 0; i < 0; i++)
						{ //ItemInfo
							BYTE* pItemInfo = pExtraAwardInfo;
							Write16(pItemInfo, 0); //len

							Write32(pItemInfo, 0); //ItemID
							Write32(pItemInfo, 0); //ItemNum
							Write32(pItemInfo, 0); //AvailPeriod
							Write8(pItemInfo, 0); //Status
							Write32(pItemInfo, 0); //ObtainTime
							Write32(pItemInfo, 0); //OtherAttribute
							Write16(pItemInfo, 0); //ItemType

							len = pItemInfo - pExtraAwardInfo;
							Set16(pExtraAwardInfo, (WORD)len);
							pExtraAwardInfo += len;
						}
						Write32(pExtraAwardInfo, 0); //Coupons
						Write32(pExtraAwardInfo, 0); //GuildPoint
						Write32(pExtraAwardInfo, 0); //LuckMoney

						Write8(pExtraAwardInfo, 0); //ExtendInfoNum
						for (size_t i = 0; i < 0; i++)
						{ //ExtendInfoAward
							BYTE* pExtendInfoAward = pExtraAwardInfo;
							Write16(pExtendInfoAward, 0); //len

							Write16(pExtendInfoAward, 0); //Key
							Write32(pExtendInfoAward, 0); //AddValue
							Write32(pExtendInfoAward, 0); //TotalValue
							Write8(pExtendInfoAward, 0); //ShowPriority
							Write16(pExtendInfoAward, 0); //BuyNeedScore
							Write8(pExtendInfoAward, 0); //OneMatchMaxNum

							len = pExtendInfoAward - pExtraAwardInfo;
							Set16(pExtraAwardInfo, (WORD)len);
							pExtraAwardInfo += len;
						}

						Write32(pExtraAwardInfo, 0); //SpeedCoin

						len = pExtraAwardInfo - pScoreAwardCfg;
						Set16(pScoreAwardCfg, (WORD)len);
						pScoreAwardCfg += len;
					}
					Write8(pScoreAwardCfg, 0);  //zhanwei1
					Write32(pScoreAwardCfg, 0);   //zhanwei2
					Write16(pScoreAwardCfg, 0);  //zhanwei3
					len = pScoreAwardCfg - pAwardCfgArray;
					Set16(pAwardCfgArray, (WORD)len);
					pAwardCfgArray += len;
				}
				len = pAwardCfgArray - p;
				Set16(p, (WORD)len);
				p += len;
			}
			Write32(p, 0); //AwardID
			Write32(p, 0); //NextClearLeftTime
			Write8(p, 0); //HasMoreInfo
			Write32(p, PlayerDB_GetItemNum(Client->Uin, 94880)); //Score 碎片数量
			Write16(p, 0); //LeftGetAwardNum
			Write8(p, 0); //Status
			Write8(p, 0); //EnableMergeSameItem
			Write32(p, 1711900800); //TimeStart
			Write32(p, 1714492799); //TimeEnd
			Write32(p, 0); //SCPara
			Write8(p, IsShowAllAward); //IsShowAllAward
			Write16(p, 0); //ValueNum
			//Write32(p, 0); //Values[]
			Write32(p, EchoClient); //EchoClient
			Write16(p, 0); //new
			len = p - buf;
			SendToClient(Client, 24465, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
			delete[] buf;
		}*/

}
void RequestPreGetCommonBoxAward(ClientNode* Client, BOOL HasMore, USHORT Type, ItemInfo* MiracleItems, char MiracleItemNum)
{
	BYTE buf[8192];
	BYTE* p = buf; size_t len;
	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write16(p, Type); //Type
	{ //AwardCfgArray
		BYTE* pAwardCfgArray = p;
		Write16(pAwardCfgArray, 0); //len

		Write8(pAwardCfgArray, MiracleItemNum); //ScoreAwardNum 
		for (size_t i = 0; i < MiracleItemNum; i++)
		{ //ScoreAwardCfg
			BYTE* pScoreAwardCfg = pAwardCfgArray;
			Write16(pScoreAwardCfg, 0); //len

			Write8(pScoreAwardCfg, 0); //Type
			Write32(pScoreAwardCfg, 0); //StartScore
			{ //AwardInfo
				BYTE* pAwardInfo = pScoreAwardCfg;
				Write16(pAwardInfo, 0); //len

				Write32(pAwardInfo, 0); //Exp
				Write32(pAwardInfo, 0); //Money
				Write32(pAwardInfo, 0); //SuperMoney
				Write16(pAwardInfo, 1); //ItemNum
				//for (size_t i = 0; i < 1; i++)
				{ //ItemInfo
					BYTE* pItemInfo = pAwardInfo;
					Write16(pItemInfo, 0); //len

					Write32(pItemInfo, MiracleItems[i].ItemID); //ItemID
					Write32(pItemInfo, MiracleItems[i].ItemNum); //ItemNum
					Write32(pItemInfo, MiracleItems[i].AvailPeriod); //AvailPeriod
					Write8(pItemInfo, 0); //Status
					Write32(pItemInfo, 0); //ObtainTime
					Write32(pItemInfo, 0); //OtherAttribute
					Write16(pItemInfo, MiracleItems[i].ItemType); //ItemType

					len = pItemInfo - pAwardInfo;
					Set16(pAwardInfo, (WORD)len);
					pAwardInfo += len;
				}

				Write32(pAwardInfo, 0); //Coupons
				Write32(pAwardInfo, 0); //GuildPoint
				Write32(pAwardInfo, 0); //LuckMoney

				Write8(pAwardInfo, 0); //ExtendInfoNum


				Write32(pAwardInfo, 0); //SpeedCoin

				len = pAwardInfo - pScoreAwardCfg;
				Set16(pScoreAwardCfg, (WORD)len);
				pScoreAwardCfg += len;
			}
			Write8(pScoreAwardCfg, 1);
			Write16(pScoreAwardCfg, 0); //ResultID
			Write8(pScoreAwardCfg, 1); //HasMoreInfo
			//for (size_t i = 0; i < 1; i++)
			{ //MoreInfo
				BYTE* pMoreInfo = pScoreAwardCfg;
				Write16(pMoreInfo, 0); //len

				if (MiracleItems[i].AvailPeriod == -1)
				{
					Write16(pMoreInfo, 0); //AlreayGetNum 已经打造的次数  这个数量影响打造次数
					Write16(pMoreInfo, 0); //MaxGetNum 最大允许打造次数  不能超过100
				}
				else
				{
					Write16(pMoreInfo, 0); //AlreayGetNum 已经打造的次数  这个数量影响打造次数   按道理这个值需要每次打造前查询一遍，以达到限量兑换的效果，但我懒得搞了
					Write16(pMoreInfo, 5); //MaxGetNum 最大允许打造次数  不能超过100

				}
				Write32(pMoreInfo, 0); //ItemID 
				Write32(pMoreInfo, 0); //TimeStart
				Write32(pMoreInfo, 0); //TimeEnd
				Write32(pMoreInfo, 0); //NextAddNumLeftTime
				Write8(pMoreInfo, 1); //Num
				//for (size_t i = 0; i < 1; i++)
				{ //ComsumeItemArray
					BYTE* pComsumeItemArray = pMoreInfo;
					Write16(pComsumeItemArray, 0); //len

					Write32(pComsumeItemArray, MiracleItems[i].ComsumeItemId); //ItemID
					Write32(pComsumeItemArray, MiracleItems[i].ComsumeItemNum); //StartScore 
					Write32(pComsumeItemArray, 0); //DiscountStartScore

					len = pComsumeItemArray - pMoreInfo;
					Set16(pMoreInfo, (WORD)len);
					pMoreInfo += len;
				}
				Write8(pMoreInfo, 0); //ClientParaNum
				//Write32(pMoreInfo, 0); //ClientParas[]
				Write32(pMoreInfo, 0); //DiscountTimeStart
				Write32(pMoreInfo, 0); //DiscountTimeEnd
				Write8(pMoreInfo, 0); //DiscountStatus
				Write32(pMoreInfo, 0); //LimitPara
				Write8(pMoreInfo, 0); //ItemExchangeType
				Write8(pMoreInfo, 0); //ItemLabelType
				Write16(pMoreInfo, 0); //ShowPriority
				Write8(pMoreInfo, 0); //Para0
				Write32(pMoreInfo, 0); //LastUpdateTime

				len = pMoreInfo - pScoreAwardCfg;
				Set16(pScoreAwardCfg, (WORD)len);
				pScoreAwardCfg += len;
			}

			Write32(pScoreAwardCfg, i); //PosKey
			Write32(pScoreAwardCfg, i); //AwardIdx
			Write8(pScoreAwardCfg, 0); //LabelStatus
			Write8(pScoreAwardCfg, 0); //ExtraAwardNum
			//Write32(pScoreAwardCfg, 0); 

			len = pScoreAwardCfg - pAwardCfgArray;
			Set16(pAwardCfgArray, (WORD)len);
			pAwardCfgArray += len;
		}
		len = pAwardCfgArray - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //AwardID
	Write32(p, 0); //NextClearLeftTime
	Write8(p, HasMore); //HasMoreInfo 
	Write32(p, 0); //Score
	Write16(p, 0); //LeftGetAwardNum
	Write8(p, 0); //Status
	Write8(p, 0); //EnableMergeSameItem
	Write32(p, 0); //TimeStart
	Write32(p, 0); //TimeEnd
	Write32(p, 0); //SCPara
	Write8(p, 0); //IsShowAllAward
	Write16(p, 0); //ValueNum
	//Write32(p, 0); //Values[]
	Write32(p, 0); //EchoClient

	len = p - buf;
	SendToClient(Client, 24465, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}
void ResponsePreGetCommonBoxAward(ClientNode* Client, UINT Uin, int AwardIdx, USHORT Type, int PosKey, int Cnum)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //ResultID
	Write32(p, AwardIdx); //AwardIdx
	Write16(p, Type); //Type
	{ //Award
		BYTE* pAward = p;
		Write16(pAward, 0); //len

		Write32(pAward, 0); //Exp
		Write32(pAward, 0); //Money
		Write32(pAward, 0); //SuperMoney
		Write16(pAward, 1); //ItemNum
		for (size_t i = 0; i < 1; i++)
		{ //ItemInfo
			BYTE* pItemInfo = pAward;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, MiracleCfg->MiracleItems[AwardIdx].ItemID); //ItemID
			Write32(pItemInfo, Cnum * MiracleCfg->MiracleItems[AwardIdx].ItemNum); //ItemNum
			Write32(pItemInfo, MiracleCfg->MiracleItems[AwardIdx].AvailPeriod); //AvailPeriod
			Write8(pItemInfo, 0); //Status
			Write32(pItemInfo, 0); //ObtainTime
			Write32(pItemInfo, 0); //OtherAttribute
			Write16(pItemInfo, MiracleCfg->MiracleItems[AwardIdx].ItemType); //ItemType

			len = pItemInfo - pAward;
			Set16(pAward, (WORD)len);
			pAward += len;
		}
		Write32(pAward, 0); //Coupons
		Write32(pAward, 0); //GuildPoint
		Write32(pAward, 0); //LuckMoney
		Write8(pAward, 0); //ExtendInfoNum
		Write32(pAward, 0); //SpeedCoin

		len = pAward - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, PosKey); //PosKey
	Write32(p, 0); //Score
	Write8(p, 0); //ParaNum
	//Write32(p, 0); //ParaList[]

	len = p - buf;
	SendToClient(Client, 24466, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseGetCommonBoxAward2(ClientNode* Client, BYTE* Body, size_t BodyLen) //奇迹阁数量兑换
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	p = p + 16;
	int AwardIdx = Read16(p);
	p = p + 6;
	//USHORT Type = Read16(p);
	int Cnum = Read32(p);
	int ItemNum = 0;

	//printf("Uin=%x\n", Uin);
	//printf("Time=%x\n", Time);
	//printf("AwardIdx=%x\n", AwardIdx);
	//printf("Type=%x\n", Type);
	//printf("Cnum=%x\n", Cnum);

	//if (Type == 45) //奇迹阁
	{
		sql = "select ItemNum from Item where Uin=? and ItemID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, MiracleCfg->MiracleItems[AwardIdx].ComsumeItemId);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				ItemNum = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		//printf("MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum=%d",MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum);
		//printf("ItemNum=%d", ItemNum);

		if (ItemNum >= MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum)
		{

			ResponsePreGetCommonBoxAward(Client, Uin, AwardIdx, 45, 2, Cnum);
			NotifyUseItemResult2(Client, MiracleCfg->MiracleItems[AwardIdx].ComsumeItemId, Cnum * MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum);
			ItemInfo TempItem = { 0 };
			TempItem.ItemID = MiracleCfg->MiracleItems[AwardIdx].ItemID;
			TempItem.ItemNum = Cnum * MiracleCfg->MiracleItems[AwardIdx].ItemNum;
			TempItem.ItemType = MiracleCfg->MiracleItems[AwardIdx].ItemType;
			TempItem.AvailPeriod = MiracleCfg->MiracleItems[AwardIdx].AvailPeriod;
			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			TempItem.ItemNum = PlayerDB_AddItem(Client, Client->Uin, TempItem.ItemID, TempItem.ItemNum, TempItem.AvailPeriod, 0);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			NotifyClientAddItem(Client, 1, &TempItem);

		}
		else
		{
			ResponseStartGame(Client, "缺少碎片!");
		}
	}
}

DWORD WINAPI OnSingleJump(PVOID Client)
{
	while (1)
	{
		Sleep(30000);//模拟30秒跳一次
		if (((ClientNode*)Client)->TaskID == 0xFFFE && ((ClientNode*)Client)->IsLogin)
		{
			BYTE* p = jump24238;
			Write32(p, ((ClientNode*)Client)->Uin);
			SendToClient((ClientNode*)Client, 24238, jump24238, 91, ((ClientNode*)Client)->ConnID, FE_PLAYER, ((ClientNode*)Client)->ConnID, Notify);

		}
		if (((ClientNode*)Client)->TaskID == 0xFFFF && ((ClientNode*)Client)->IsLogin)
		{
			//跳关
			SendToClient(((ClientNode*)Client), 24255, jump24255, 91, ((ClientNode*)Client)->ConnID, FE_PLAYER, ((ClientNode*)Client)->ConnID, Notify);
		}
		if (((ClientNode*)Client)->TaskID == 0)
		{
			((ClientNode*)Client)->JumpThread = 0;
			break;
		}
	}
	return 0;
}
void RequestAddToMatchQueue(ClientNode* Client, BYTE* Body, size_t BodyLen)
{//请求加入匹配队列？
	BYTE* p = Body;;

	UINT uin = Read32(p);
	UINT time = Read32(p);

	USHORT matchQueueType = Read16(p);
	UINT para1 = Read32(p);
	UCHAR IsAllArea = Read8(p);
	UCHAR paraNum = Read8(p);
	for (size_t i = 0; i < paraNum; i++)
	{
		UINT para = Read32(p);
	}
	int MapID = Read32(p);
}

void ResponseAddToMatchQueue(ClientNode* Client, USHORT matchQueueType)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //resultId
	Write8(p, 0); //reasonLen
	Write16(p, matchQueueType); //matchQueueType
	Write32(p, 0); //Para0
	Write8(p, 0); //IsAllArea
	Write32(p, 0); //MapID

	len = p - buf;
	SendToClient(Client, 20079, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyMatchResult(ClientNode* Client, USHORT matchQueueType)
{
	
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //resultId
	Write16(p, 0); //reasonLen
	Write8(p, matchQueueType); //matchQueueType 0xa是排位队列
	Write8(p, 0); //hasEnterInfo
	/*for (size_t i = 0; i < 1; i++)
	{ //enterInfo
		BYTE* penterInfo = p;
		Write16(penterInfo, 0); //len 0x42

		{ //addrInfo
			BYTE* paddrInfo = penterInfo;
			Write16(paddrInfo, 0); //len 0x3a

			Write16(paddrInfo, Client->ServerID); //svrId 
			Write32(paddrInfo, inet_addr(IP.c_str())); //svrIP 0xCE5C6C71(4字节整数形式转换ip 注意大小头)
			Write8(paddrInfo, 1); //tcpPortNum 0x3
			Write16(paddrInfo, TcpPort); //tcpPort[] 0x274a 0x274b 0x274c
			Write8(paddrInfo, 1); //udpPortNum 0x1
			Write16(paddrInfo, UdpPort); //udpPort[] 0x274a
			Write8(paddrInfo, 0); //HasMultiIPInfo 0x1
			for (size_t i = 0; i < 0; i++)
			{ //MultiIPInfo
				BYTE* pMultiIPInfo = paddrInfo;
				Write16(pMultiIPInfo, 0); //len 0x27

				Write8(pMultiIPInfo, 0); //IPCount 0x4
				Write32(pMultiIPInfo, 0); //ServerIP[]0xce 5c 6c 71 0xe4 36 f1 3d 0x9e 03 35 70 0x77 e8 f4 6d
				Write8(pMultiIPInfo, 0); //DomainLen 0x13
				//0x64 78 32 70 76 70 2e 73 70 65 65 64 2e 71 71 2e 63 6f 6d
				len = pMultiIPInfo - paddrInfo;
				Set16(paddrInfo, (WORD)len);
				paddrInfo += len;
			}

			len = paddrInfo - penterInfo;
			Set16(penterInfo, (WORD)len);
			penterInfo += len;
		}
		Write32(penterInfo, Client->BorderRoomID); //roomId 0x00 00 02 eb
		Write16(penterInfo, 0); //SceneID 0x0

		len = penterInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}*/
	//00 00 00 ff 00 01 00 00 01 2e 53 40 ce 01 10 9d 8a 04 64 b2 56 00 00 00 01 04 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 6b 61 
	Write32(p, 0); //mapID 0x00 00 00 ff
	Write16(p, 1); //MatchedRoomType 0x00 01
	Write16(p, 0); //TeamMatchType 0x00 00
	Write8(p, 0); //PVPType 0x01
	Write32(p, 0); //PVPKey 0x2e 53 40 ce
	Write32(p, 12345678); //GameSeqIDHigh 0x01 10 9d 8a
	Write32(p, 87654321); //GameSeqIDLow 0x04 64 b2 56
	Write16(p, 0); //ForceTransCount0x00 00
	//Write32(p, 0); //ForceTransMsgID[]
	Write16(p, 1); //PlayerMatchingType 0x00 01
	Write8(p, 4); //paraNum
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	//Write32(p, 0); //paraList[]

	len = p - buf;
	SendToClient(Client, 20081, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}





void RequestLeaveGame(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	
	//请求退出游戏
	UINT uin = Read32(Body);
	UINT time = Read32(Body);
	
	UINT GameSeqIDHigh = Read32(Body);
	UINT GameSeqIDLow = Read32(Body);
	USHORT LeaveGameType = Read16(Body);
	//UCHAR ParaNum = Read8(Body);
	//int[] ParaList[] = Read32(Body);
	//int ParaList[1];
	//ParaList[0] = Client->MapID;
	//ResponseLeaveGame(Client);
	NotifyGameOver(Client, 0, 0, 0);
	if (Client->RoomID != 0)
	{
		RoomNode* Room = GetRoom(Client->RoomID);
		if (Room)
		{
			if (Room->CurrentPlayerNum == 1 && Client->TaskID == 0)
			{//单人退出直接到房间
				if (Room->ChatRoomType == 6)
				{
					//进入3d房间
					ResponseCreateRoom(Client, Room, 6);
					RequestEnter3DRoom(Client);

					//NotifyChangeRoomOwner(Client, Room);
				}
				Room->Callback = NULL;
			}
			else
			{//多人退出到大厅
				if (Room->ChatRoomType == 6)
				{
					//退出3d房间
					ResponseCreateRoom(Client, Room, 0);
				}
				//LeaveOutdoor(Client);
				LeaveRoom(Client, 0);
			}
		}
	}
	else
	{
		LeaveBorderRoom(Client, 0);
	}
	Client->IsFinish = 0;
	Client->IsReady = 0;
}

void ResponseLeaveGame(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID

	len = p - buf;
	SendToClient(Client, 424, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Response);
}


void NotifyRandRoomNameList(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	const char* RandRoomNameList[] = { "RandRoomName A","RandRoomName B","RandRoomName C" };
	BYTE Count = sizeof(RandRoomNameList) / sizeof(RandRoomNameList[0]);
	Write8(p, Count);
	for (BYTE i = 0; i < Count; i++)
	{ //RoomNames
		BYTE* pRoomNames = p;
		Write16(pRoomNames, 0); //len

		len = strlen(RandRoomNameList[i]);
		Write8(pRoomNames, (BYTE)len); //NameLen
		memcpy(pRoomNames, RandRoomNameList[i], len);
		pRoomNames += len;

		for (size_t i = 0; i < 20; i++)
		{
			Write8(pRoomNames, 0); //BaseModes[]
		}

		len = pRoomNames - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 760, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}


void NotifyTopListDesc(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	USHORT Count = TopListDescs->Size;
	Write16(p, Count);
	for (USHORT i = 0; i < Count; i++)
	{ //Descs
		BYTE* pDescs = p;
		Write16(pDescs, 0); //len
		Write16(pDescs, TopListDescs[i].ID);

		memset(pDescs, 0, MaxNickName);
		memcpy(pDescs, TopListDescs[i].Name, MaxNickName);
		pDescs += MaxNickName;

		memset(pDescs, 0, MaxNickName);
		memcpy(pDescs, TopListDescs[i].ValueDesc, MaxNickName);
		pDescs += MaxNickName;

		memset(pDescs, 0, MaxNickName);
		memcpy(pDescs, TopListDescs[i].TitleName, MaxNickName);
		pDescs += MaxNickName;

		Write8(pDescs, 0); //HasOtherInfo
		/*
		{ //Other
			BYTE* pOther = pDescs;
			Write16(pOther, 0); //len

			//WriteString(pOther, 0); //IntParaDesc0[]
			//WriteString(pOther, 0); //IntParaDesc1[]
			//WriteString(pOther, 0); //StrParaDesc0[]
			//WriteString(pOther, 0); //StrParaDesc1[]

			len = pOther - pDescs;
			Set16(pDescs, (WORD)len);
			pDescs += len;
		}
		*/

		Write8(pDescs, TopListDescs[i].IsEnableSelfRank);
		len = pDescs - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 701, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseRankTopList(ClientNode* Client, USHORT ID)
{
	BYTE buf[8192];
	BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;



	int playercount = 0;
	char* NickName = NULL;
	char* newname = NULL;
	Write32(p, Client->Uin); //Uin
	Write16(p, ID); //ID

	BYTE* pPlayerCount = p;
	Write16(p, 0); //Count
	//多表联合查询
	sql = "SELECT R.Uin,R.TotalScore,B.NickName FROM RankInfo R join BaseInfo B on R.Uin=B.Uin order by R.GradeLevel DESC,R.ChildLevel ASC,R.GradeScore DESC limit 0,30;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			playercount++;
			NickName = (char*)sqlite3_column_text(stmt, 2);
			newname = myutf8trans(NickName);
			BYTE* pPlayer = p;
			Write16(pPlayer, 0); //len
			Write32(pPlayer, sqlite3_column_int(stmt, 0)); //Uin
			memset(pPlayer, 0, MaxNickName);
			if (newname)
			{
				memcpy(pPlayer, newname, strlen(newname));
				delete[] newname;
				newname = NULL;
			}
			pPlayer += MaxNickName;
			Write32(pPlayer, sqlite3_column_int(stmt, 1)); //Value

			Write8(pPlayer, 0); //HasOtherInfo
			Write8(pPlayer, 0); //AreaId
			Write8(pPlayer, 0); //ParaNum
			Write8(pPlayer, 0); //AnchorNum
			len = pPlayer - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Set16(pPlayerCount, playercount);
	Write32(p, 0); //SelfRank
	Write32(p, 0); //BeginRank
	Write32(p, 0); //UperPercentage

	len = p - buf;
	SendToClient(Client, 461, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}

void RequestTopList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	USHORT ID = Read16(p);
	UCHAR Type = Read8(p);
	//printf("ID:%d\n", ID);
	if (ID == 0x82)
	{
		//排位车神榜
		ResponseRankTopList(Client, ID);
	}
	else
	{
		ResponseTopList(Client, ID, Type);
	}
	
}

void ResponseTopList(ClientNode* Client, USHORT ID, UCHAR Type)
{
	BYTE buf[8192];
	BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;



	int playercount = 0;
	char* NickName = NULL;
	char* newname = NULL;

	Write32(p, Client->Uin); //Uin
	Write16(p, ID); //ID

	BYTE* pPlayerCount = p;
	Write16(p, 0); //Count
	if (ID == 3)//荣誉红人
	{
		sql = "SELECT Uin,NickName,TotalHonor FROM BaseInfo order by TotalHonor DESC limit 0,30;";
	}
	else if (ID == 177)//赛车红人
	{
		sql = "select I.Uin as Uin,B.NickName as NickName,count(I.ItemType) as KartNum  From Item I Join BaseInfo B on I.Uin=B.Uin where ItemType=1 group by I.Uin order by KartNum DESC limit 0,30;";
	}
	else if (ID == 1)//等级红人
	{
		sql = "SELECT Uin,NickName,Experience FROM BaseInfo order by Experience DESC limit 0,30;";
	}
	else if (ID == 10 || ID == 11)//喇叭红人
	{
		sql = "SELECT Uin,NickName,BugletTalk FROM BaseInfo order by BugletTalk DESC limit 0,30;";
	}
	else//魅力红人
	{
		sql = "SELECT Uin,NickName,Charm FROM BaseInfo order by Charm DESC limit 0,30;";
	}

	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			playercount++;
			NickName = (char*)sqlite3_column_text(stmt, 1);
			newname = myutf8trans(NickName);
			BYTE* pPlayer = p;
			Write16(pPlayer, 0); //len
			Write32(pPlayer, sqlite3_column_int(stmt, 0)); //Uin
			memset(pPlayer, 0, MaxNickName);
			if (newname)
			{
				memcpy(pPlayer, newname, strlen(newname));
				delete[] newname;
				newname = NULL;
			}
			pPlayer += MaxNickName;
			Write32(pPlayer, sqlite3_column_int(stmt, 2)); //Value

			Write8(pPlayer, 0); //HasOtherInfo
			Write8(pPlayer, 0); //AreaId
			Write8(pPlayer, 0); //ParaNum
			Write8(pPlayer, 0); //AnchorNum
			len = pPlayer - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Set16(pPlayerCount, playercount);
	Write32(p, 0); //SelfRank
	Write32(p, 0); //BeginRank
	Write32(p, 0); //UperPercentage

	len = p - buf;
	SendToClient(Client, 461, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}
void ResponsePointChallengeOpenMainBoard(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write32(p, 0); //TodayHighestTongGuanNum
	Write32(p, 0); //TodayHighestScore
	Write32(p, 0); //TotayTotalScore
	Write32(p, 5); //TiaoZhanNum
	Write32(p, 5); //TiaoZhanMaxNum
	Write32(p, 0); //GetTiaoZhanLeftSeconds
	Write32(p, 0); //HistoryHighestTongGuanNum
	Write32(p, 0); //HistoryHighestScore
	{ //AwardArray
		BYTE* pAwardArray = p;
		Write16(pAwardArray, 0); //len
		//道具key：586复活卡 588增时卡 590最后一搏
		Write8(pAwardArray, 3); //ExtendInfoNum
		{ //ExtendInfoAward
			BYTE* pExtendInfoAward = pAwardArray;
			Write16(pExtendInfoAward, 0); //len

			Write16(pExtendInfoAward, 586); //Key
			Write32(pExtendInfoAward, 90); //AddValue
			Write32(pExtendInfoAward, 90); //TotalValue
			Write8(pExtendInfoAward, 1); //ShowPriority
			Write16(pExtendInfoAward, 0); //BuyNeedScore
			Write8(pExtendInfoAward, 90); //OneMatchMaxNum

			len = pExtendInfoAward - pAwardArray;
			Set16(pAwardArray, (WORD)len);
			pAwardArray += len;
		}
		{ //ExtendInfoAward
			BYTE* pExtendInfoAward = pAwardArray;
			Write16(pExtendInfoAward, 0); //len

			Write16(pExtendInfoAward, 588); //Key
			Write32(pExtendInfoAward, 0); //AddValue
			Write32(pExtendInfoAward, 0); //TotalValue
			Write8(pExtendInfoAward, 0); //ShowPriority
			Write16(pExtendInfoAward, 0); //BuyNeedScore
			Write8(pExtendInfoAward, 0); //OneMatchMaxNum

			len = pExtendInfoAward - pAwardArray;
			Set16(pAwardArray, (WORD)len);
			pAwardArray += len;
		}
		{ //ExtendInfoAward
			BYTE* pExtendInfoAward = pAwardArray;
			Write16(pExtendInfoAward, 0); //len

			Write16(pExtendInfoAward, 590); //Key
			Write32(pExtendInfoAward, 0); //AddValue
			Write32(pExtendInfoAward, 0); //TotalValue
			Write8(pExtendInfoAward, 0); //ShowPriority
			Write16(pExtendInfoAward, 0); //BuyNeedScore
			Write8(pExtendInfoAward, 0); //OneMatchMaxNum

			len = pExtendInfoAward - pAwardArray;
			Set16(pAwardArray, (WORD)len);
			pAwardArray += len;
		}
		len = pAwardArray - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //WeekTotalScore
	Write32(p, 0); //TiaoZhanNum_TodayRecover
	Write32(p, 0); //TiaoZhanNum_MaxTodayRecoverNum
	Write32(p, 0); //GetTiaoZhanTotalSeconds

	len = p - buf;
	SendToClient(Client, 24754, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

/*void ResponseStartTimerChallenge(ClientNode* Client)
{
	Client->TaskID = 0xFFFE;
	Client->GameID = 2;
	Client->TotalRound = 1;
	Client->Loop = false;
	Client->FinishTime = 0;
	Client->Round = 0;
	Client->PassedCheckPoint = 0;
	Client->EndCheckPoint = 225;
	BYTE* p = StartTimerChallenge;
	p += 57;
	Write32(p, Client->Uin);
	p += 82;
	Write32(p, Client->Uin);
	Write32(p, Client->KartID);
	p += 104;
	Write32(p, Client->Uin);

	SendToClient(Client, 509, StartTimerChallenge, 589, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	NotifyKartPhysParam(Client, NULL);
	

	//NotifyTimerChallengeCommonInfo
	const char* buf1 = "\x01\xe5\x00\x00\x00\x03\x00\x0a\x00\x00\x02\x4a\x00\x00\x00\x63\x00\x0a\x00\x00\x02\x4c\x00\x00\x00\x00\x00\x0a\x00\x00\x02\x4e\x00\x00\x00\x00\x00\x00\x13\x88\x00\x00\x00\x03\x00\x26\x05\x00\x0c\x00\x0c\x00\x15\x00\x17\x00\x1b\x00\x31\x00\x32\x00\x33\x00\x3a\x00\x3b\x00\x4b\x00\x4c\x00\x4d\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x92\x0c\x00\x42\x00\x01\x00\x02\x00\x03\x00\x04\x00\x06\x00\x07\x00\x08\x00\x09\x00\x0e\x00\x0f\x00\x11\x00\x12\x00\x1d\x00\x1e\x00\x1f\x00\x20\x00\x25\x00\x26\x00\x27\x00\x29\x00\x2a\x00\x2b\x00\x2c\x00\x2d\x00\x2e\x00\x30\x00\x34\x00\x35\x00\x36\x00\x37\x00\x38\x00\x39\x00\x3c\x00\x3d\x00\x3e\x00\x40\x00\x41\x00\x42\x00\x43\x00\x45\x00\x47\x00\x48\x00\x49\x00\x4a\x00\x4e\x00\x4f\x00\x50\x00\x51\x00\x52\x00\x53\x00\x54\x00\x55\x00\x56\x00\x59\x00\x5a\x00\x5b\x00\x5c\x00\x5d\x00\x5e\x00\x5f\x00\x60\x00\x61\x00\x62\x00\x63\x00\x64\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x88\x0d\x00\x3d\x00\x05\x00\x06\x00\x07\x00\x08\x00\x0a\x00\x0b\x00\x0c\x00\x0d\x00\x0e\x00\x0f\x00\x10\x00\x11\x00\x13\x00\x14\x00\x15\x00\x18\x00\x1a\x00\x1b\x00\x1d\x00\x1f\x00\x20\x00\x21\x00\x22\x00\x23\x00\x24\x00\x25\x00\x26\x00\x27\x00\x28\x00\x2a\x00\x2b\x00\x2c\x00\x2e\x00\x30\x00\x31\x00\x34\x00\x35\x00\x38\x00\x39\x00\x3e\x00\x40\x00\x42\x00\x49\x00\x4a\x00\x53\x00\x56\x00\x59\x00\x5d\x00\x5f\x00\x67\x00\x68\x00\x6a\x00\x73\x00\x7a\x00\x7c\x00\x83\x00\x8c\x00\x92\x00\x93\x00\x9c\x00\xaf\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6d\x01\x00\x6a\x01\x00\x00\x00\x00\x00\x51\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x10\x02\x4e\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x10\x02\x4c\x00\x00\x00\x01\x00\x00\x00\x00\x01\x00\x00\x00\x00\x10\x02\x4a\x00\x00\x00\x63\x00\x00\x00\x63\x01\x00\x00\x63\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x03\x00\x00\x00\x03\x00\x00\x00\x00\x6c\x6f";

	SendToClient(Client, 24239, (BYTE*)buf1, 487, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	//NotifyTimerChallengeEvent 08

	const char* buf2 = "\x00\x00\x27\x11\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x10\x00\x0F\xFF\xFF\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";
	SendToClient(Client, 24238, (BYTE*)buf2, 42, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);

	NotifyRaceBegin(Client);

	const char* buf3 = "\x00\x00\x27\x11\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x0F\xFF\xFF\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";
	//NotifyTimerChallengeEvent 07
	SendToClient(Client, 24238, (BYTE*)buf3, 42, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	//通关全部
	if (Client->JumpThread == 0)
	{
		HANDLE jump = CreateThread(NULL, 0, OnSingleJump, Client, 0, NULL);
		if (jump)
		{
			Client->JumpThread = 1;
			CloseHandle(jump);
		}
	}
}*/
/*void ResponseStartTimerChallenge2(ClientNode* Client)
{
	Client->TaskID = 0xFFFF;
	Client->GameID = 2;
	Client->TotalRound = 1;
	Client->Loop = false;
	Client->FinishTime = 0;
	Client->Round = 0;
	Client->PassedCheckPoint = 0;
	Client->EndCheckPoint = 0xFFFF;//结束点暂未定义 可以根据24256消息
	BYTE* p = StartTimerChallenge2;
	p += 57;
	Write32(p, Client->Uin);
	p += 82;
	Write32(p, Client->Uin);
	Write32(p, Client->KartID);
	p += 104;
	Write32(p, Client->Uin);
	p += 196;
	Write32(p, Client->Uin);
	p += 20;
	Write32(p, Client->Uin);
	//ResponseAddToMatchQueue(Client, 0x8);
	//NotifyMatchResult(Client, 0x8);
	//NotifyTimerChallenge2ndCommonInfo
	const char* buf1 = "\x01\xc1\x00\x00\x00\x02\x00\xd4\x13\x00\x63\x00\x01\x00\x02\x00\x03\x00\x05\x00\x06\x00\x07\x00\x09\x00\x0a\x00\x0b\x00\x0d\x00\x0e\x00\x0f\x00\x11\x00\x12\x00\x13\x00\x16\x00\x17\x00\x18\x00\x19\x00\x1a\x00\x1b\x00\x1d\x00\x1e\x00\x1f\x00\x21\x00\x22\x00\x23\x00\x25\x00\x26\x00\x27\x00\x2a\x00\x2b\x00\x2c\x00\x2e\x00\x2f\x00\x30\x00\x32\x00\x33\x00\x34\x00\x37\x00\x38\x00\x39\x00\x3a\x00\x3b\x00\x3c\x00\x3e\x00\x3f\x00\x40\x00\x43\x00\x44\x00\x45\x00\x46\x00\x47\x00\x48\x00\x49\x00\x4a\x00\x4b\x00\x4c\x00\x4d\x00\x4e\x00\x4f\x00\x50\x00\x51\x00\x5e\x00\x5f\x00\x60\x00\x61\x00\x62\x00\x63\x00\x64\x00\x65\x00\x66\x00\x67\x00\x68\x00\x69\x00\x6a\x00\x6b\x00\x6c\x00\x6d\x00\x6e\x00\x6f\x00\x70\x00\x71\x00\x72\x00\x73\x00\x74\x00\x75\x00\x82\x00\x83\x00\x84\x00\x85\x00\x86\x00\x87\x00\x8e\x00\x8f\x00\x90\x00\x91\x00\x92\x00\x93\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6e\x11\x00\x30\x00\x04\x00\x08\x00\x0c\x00\x10\x00\x14\x00\x15\x00\x1c\x00\x20\x00\x24\x00\x28\x00\x29\x00\x2d\x00\x31\x00\x35\x00\x36\x00\x3d\x00\x41\x00\x42\x00\x52\x00\x53\x00\x54\x00\x55\x00\x56\x00\x57\x00\x58\x00\x59\x00\x5a\x00\x5b\x00\x5c\x00\x5d\x00\x76\x00\x77\x00\x78\x00\x79\x00\x7a\x00\x7b\x00\x7c\x00\x7d\x00\x7e\x00\x7f\x00\x80\x00\x81\x00\x88\x00\x89\x00\x8a\x00\x8b\x00\x8c\x00\x8d\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6d\x01\x00\x6a\x00\x00\x00\x00\x00\x00\x51\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x10\x02\x4d\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x02\x4d\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x02\x4e\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x1b\x58\x00\x00\x00\x01\x50\x0f\x01\x00\x00\x4e\x20\x00\x00\x00\x01\x00\x00\x00\x01\x00\x00\x23\x28\x01\x00\x53\x00\x00\x27\x11\x01\x00\x4c\x00\x12\x00\x00\x00\x01\x00\x00\x00\x02\x00\x00\x00\x03\x00\x00\x00\x05\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x09\x00\x00\x00\x0a\x00\x00\x00\x0b\x00\x00\x00\x0d\x00\x00\x00\x0e\x00\x00\x00\x0f\x00\x00\x00\x12\x00\x00\x00\x13\x00\x00\x00\x11\x00\x00\x00\x16\x00\x00\x00\x17\x00\x00\x00\x18\x01\x00\x01\x00\x00";

	//NotifyTimerChallenge2ndEvent
	const char* buf2 = "\x00\x00\x00\x07\x00\x00\x00\x06\x00\x00\x00\x00\x00\x01\x38\x80\x00\x01\x38\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00";
	//开始计时
	const char* buf3 = "\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x38\x80\x00\x01\x38\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x61\x6c";
	//技能显示在notifygamebegin
	SendToClient(Client, 509, StartTimerChallenge2, 816, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	NotifyKartPhysParam(Client, NULL);
	SendToClient(Client, 24256, (BYTE*)buf1, 565, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	SendToClient(Client, 24255, (BYTE*)buf2, 91, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);


	NotifyRaceBegin(Client);

	SendToClient(Client, 24255, (BYTE*)buf3, 91, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	if (Client->JumpThread == 0)
	{
		HANDLE jump = CreateThread(NULL, 0, OnSingleJump, Client, 0, NULL);
		if (jump)
		{
			Client->JumpThread = 1;
			CloseHandle(jump);
		}
	}
}*/



void RequestReportTimerChallengeEvent(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT EventID = Read32(p);
	//printf("ChallengeEvent:%d \n", EventID);
}
/*void RequestReportTimerChallenge2ndEvent(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT EventID = Read32(p);
	//printf("Challenge2ndEvent:%d \n", EventID);
	if (EventID == 19)//退出挑战
	{
		Client->IsFinish = TRUE;
		//结束
		HANDLE over = CreateThread(NULL, 0, OnSingleOver, Client, 0, NULL);
		if (over)
		{
			CloseHandle(over);
		}
	}
	if (EventID == 17)//使用飞行技能
	{
		const char* buf = "\x00\x00\x27\x11\x00\x00\x00\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";
		SendToClient(Client, 24254, (BYTE*)buf, 20, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	}
}*/
void NotifyBorderGameCondition(ClientNode* Client)
{
	const char* buf1 = "\x00\x0d\x00\x00\x27\x11\x64\x75\xda\xcf\x00\x00\x00\x00\xcf\x00\xcb\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x2a\x40\xfd\x00\x00\x00\xa9\xfa\x0c\x70\x6f\x77\x65\x72\x5f\x62\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfa\x04\x6e\x61\x6d\x65\xfa\x0c\xb1\xdf\xbe\xb3\xc8\xd9\xd3\xfe\xcc\xd8\xc8\xa8\xfa\x0b\x73\x69\x6d\x70\x6c\x65\x5f\x64\x65\x73\x63\xfa\x14\xb1\xdf\xbe\xb3\xb6\xd4\xbe\xd6\xbb\xf1\xb5\xc3\xb6\xee\xcd\xe2\xc8\xd9\xd3\xfe\xfa\x06\x73\x74\x61\x74\x75\x73\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfa\x04\x64\x65\x73\x63\xfa\x42\xc3\xbf\xbe\xd6\xb1\xdf\xbe\xb3\xb1\xc8\xc8\xfc\xbb\xf1\xb5\xc3\xb6\xee\xcd\xe2\xb5\xe3\xc8\xd9\xd3\xfe\xa3\xac\xcf\xed\xca\xdc\xb6\xe0\xb1\xb6\xbc\xd3\xb3\xc9\x28\xb3\xf5\xbc\xb6\x2b\x35\xa3\xac\xb8\xdf\xbc\xb6\x2b\x31\x30\xa3\xac\xd7\xa8\xd2\xb5\x2b\x31\x35\x29\x00\x00";
	const char* buf2 = "\x00\x18\x00\x00\x00\x00\x00\x0a\x00\x1e\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x00\x00\x00\x00\x00\x18\x00\x00\x00\x01\x00\x64\x00\x41\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x00\x00\x03\xe8\x00\x18\x00\x00\x00\x02\x00\x0a\x00\x1e\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x00\x00\x00\x00\x00\x18\x00\x00\x00\x03\x00\x64\x00\x41\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x00\x00\x03\xe8\x00\x18\x00\x00\x00\x04\x01\x2c\x00\x5a\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x4e\x20\x00\x18\x00\x00\x00\x05\x01\x2c\x00\x5a\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x4e\x20\x00\x00\x00\x00\x00\x00\x0e\x00\x00\x00\x00\x00\x0a\x00\x1e\x00\x00\x00\x00\x00\x0e\x00\x00\x00\x01\x00\x64\x00\x41\x00\x00\x03\xe8\x00\x0e\x00\x00\x00\x02\x00\x0a\x00\x1e\x00\x00\x00\x00\x00\x0e\x00\x00\x00\x03\x00\x64\x00\x41\x00\x00\x03\xe8\x00\x0e\x00\x00\x00\x04\x01\x2c\x00\x5a\x00\x00\x4e\x20\x00\x0e\x00\x00\x00\x05\x01\x2c\x00\x5a\x00\x00\x4e\x20\x00\x0a\x64\x5d\x11\x00\x64\xb6\xb6\xff\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x00\x00\x3c\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\xbb\x01\x00\x5c\x00\x0f\x00\x01\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x01\x00\x0f\x00\x01\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x01\x00\x0f\x00\x01\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x01\x00\x0f\x00\x01\x00\x0a\x00\x00\x00\x00\x00\x03\x99\xb7\x01\x00\x0f\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x0f\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x5c\x00\x0f\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x00\x0f\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x00\x0f\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x00\x0f\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x00\x0f\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x0f\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x00\x0e\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x0e\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x0e\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x0e\x00\x01\x00\x0a\x00\x01\xe0\x78\x00\x03\x67\x18\x00\x0e\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x0e\x00\x01\x00\x0a\x00\x02\x22\xe0\x00\x03\x34\x50\x00\x1e\x00\x1a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x2f\xe4\x00\x00\x2e\xb6\x00\x00\x33\xff\x00\x00\x3e\x74\x00\x00\x2f\x0a\x00\x00";
	SendToClient(Client, 24251, (BYTE*)buf1, 222, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	SendToClient(Client, 544, (BYTE*)buf2, 628, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);

}

void ResponseGetRankedMatchShowInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write32(p, 42); //SeasonID
	Write16(p, 2); //DailyOpenTimeInfoNums
	{ // OpenTimeInfos
		BYTE* pOpenTimeInfos = p;
		Write16(pOpenTimeInfos, 0); // len

		Write32(pOpenTimeInfos, 90000); // OpenTime
		Write32(pOpenTimeInfos, 240000); // CloseTime

		len = pOpenTimeInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // OpenTimeInfos
		BYTE* pOpenTimeInfos = p;
		Write16(pOpenTimeInfos, 0); // len

		Write32(pOpenTimeInfos, 0); // OpenTime
		Write32(pOpenTimeInfos, 20000); // CloseTime

		len = pOpenTimeInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 20240311); // SeasonOpenDate
	Write32(p, 20240428); // SeasonCloseDate
	{ //RankedMatchGradeInfo
		BYTE* pRankedMatchGradeInfo = p;
		Write16(pRankedMatchGradeInfo, 0); //len
		
		Write32(pRankedMatchGradeInfo, RankGradeLevel[Client->GradeLevel]); //GradeLevel
		Write32(pRankedMatchGradeInfo, Client->ChildLevel); //ChildLevel
		Write32(pRankedMatchGradeInfo, Client->GradeScore); //GradeScore
		Write32(pRankedMatchGradeInfo, getMaxScorce(RankGradeLevel[Client->GradeLevel])); //MaxGradeScore
		Write32(pRankedMatchGradeInfo, Client->TotalScore); //TotalScore

		len = pRankedMatchGradeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // NextLevelReceAwardInfo
		BYTE* pNextLevelReceAwardInfo = p;
		Write16(pNextLevelReceAwardInfo, 0); // len

		{ // AwardInfo
			BYTE* pAwardInfo = pNextLevelReceAwardInfo;
			Write16(pAwardInfo, 0); // len

			Write32(pAwardInfo, 0); // Exp
			Write32(pAwardInfo, 0); // Money
			Write32(pAwardInfo, 4000); // SuperMoney
			Write16(pAwardInfo, 1);	  // ItemNum
			{ // ItemInfo
				BYTE* pItemInfo = pAwardInfo;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, 138189); // ItemID
				Write32(pItemInfo, 1);	   // ItemNum
				Write32(pItemInfo, 4294967295);	   // AvailPeriod
				Write8(pItemInfo, 0);	   // Status
				Write32(pItemInfo, 1710475394);	   // ObtainTime
				Write32(pItemInfo, 0);	   // OtherAttribute
				Write16(pItemInfo, 0);	   // ItemType

				len = pItemInfo - pAwardInfo;
				Set16(pAwardInfo, (WORD)len);
				pAwardInfo += len;
			}
			Write32(pAwardInfo, 0);	  // Coupons
			Write32(pAwardInfo, 0); // GuildPoint
			Write32(pAwardInfo, 0);  // LuckMoney
			Write8(pAwardInfo, 0);	  // ExtendInfoNum
			for (size_t i = 0; i < 0; i++)
			{ // ExtendInfoAward
				BYTE* pExtendInfoAward = pAwardInfo;
				Write16(pExtendInfoAward, 0); // len

				Write16(pExtendInfoAward, 0); // Key
				Write32(pExtendInfoAward, 0); // AddValue
				Write32(pExtendInfoAward, 0); // TotalValue
				Write8(pExtendInfoAward, 0);  // ShowPriority
				Write16(pExtendInfoAward, 0); // BuyNeedScore
				Write8(pExtendInfoAward, 0);  // OneMatchMaxNum

				len = pExtendInfoAward - pAwardInfo;
				Set16(pAwardInfo, (WORD)len);
				pAwardInfo += len;
			}
			Write32(pAwardInfo, 0); // SpeedCoin

			len = pAwardInfo - pNextLevelReceAwardInfo;
			Set16(pNextLevelReceAwardInfo, (WORD)len);
			pNextLevelReceAwardInfo += len;
		}
		Write32(pNextLevelReceAwardInfo, 24);   // GradeLevel
		Write32(pNextLevelReceAwardInfo, 5);   // ChildLevel
		Write32(pNextLevelReceAwardInfo, 30); // FinishMatchNums

		len = pNextLevelReceAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //SeasonAwardInfo
		BYTE* pSeasonAwardInfo = p;
		Write16(pSeasonAwardInfo, 0); //len

		Write32(pSeasonAwardInfo, 0); //Exp
		Write32(pSeasonAwardInfo, 0); //Money
		Write32(pSeasonAwardInfo, 0); //SuperMoney
		Write16(pSeasonAwardInfo, 0); //ItemNum

		Write32(pSeasonAwardInfo, 0); //Coupons
		Write32(pSeasonAwardInfo, 0); //GuildPoint
		Write32(pSeasonAwardInfo, 0); //LuckMoney
		Write8(pSeasonAwardInfo, 0); //ExtendInfoNum

		Write32(pSeasonAwardInfo, 0); //SpeedCoin

		len = pSeasonAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // AnotherSeasonAwardInfo
		BYTE* pAnotherSeasonAwardInfo = p;
		Write16(pAnotherSeasonAwardInfo, 0); // len

		Write32(pAnotherSeasonAwardInfo, 0);  // Exp
		Write32(pAnotherSeasonAwardInfo, 0); // Money
		Write32(pAnotherSeasonAwardInfo, 0);  // SuperMoney
		Write16(pAnotherSeasonAwardInfo, 3);   // ItemNum
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 121997); // ItemID
			Write32(pItemInfo, 1);	   // ItemNum
			Write32(pItemInfo, 0);	   // AvailPeriod
			Write8(pItemInfo, 0);	   // Status
			Write32(pItemInfo, 1710475394);	   // ObtainTime
			Write32(pItemInfo, 0);	   // OtherAttribute
			Write16(pItemInfo, 0);	   // ItemType

			len = pItemInfo - pAnotherSeasonAwardInfo;
			Set16(pAnotherSeasonAwardInfo, (WORD)len);
			pAnotherSeasonAwardInfo += len;
		}
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 89803); // ItemID
			Write32(pItemInfo, 1);	   // ItemNum
			Write32(pItemInfo, 1080);	   // AvailPeriod
			Write8(pItemInfo, 0);	   // Status
			Write32(pItemInfo, 0);	   // ObtainTime
			Write32(pItemInfo, 1710475394);	   // OtherAttribute
			Write16(pItemInfo, 0);	   // ItemType

			len = pItemInfo - pAnotherSeasonAwardInfo;
			Set16(pAnotherSeasonAwardInfo, (WORD)len);
			pAnotherSeasonAwardInfo += len;
		}
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 89809); // ItemID
			Write32(pItemInfo, 1);	   // ItemNum
			Write32(pItemInfo, 1080);	   // AvailPeriod
			Write8(pItemInfo, 0);	   // Status
			Write32(pItemInfo, 1710475394);	   // ObtainTime
			Write32(pItemInfo, 0);	   // OtherAttribute
			Write16(pItemInfo, 0);	   // ItemType

			len = pItemInfo - pAnotherSeasonAwardInfo;
			Set16(pAnotherSeasonAwardInfo, (WORD)len);
			pAnotherSeasonAwardInfo += len;
		}
		Write32(pAnotherSeasonAwardInfo, 0); // Coupons
		Write32(pAnotherSeasonAwardInfo, 0); // GuildPoint
		Write32(pAnotherSeasonAwardInfo, 0); // LuckMoney
		Write8(pAnotherSeasonAwardInfo, 0);	 // ExtendInfoNum
		for (size_t i = 0; i < 0; i++)
		{ // ExtendInfoAward
			BYTE* pExtendInfoAward = pAnotherSeasonAwardInfo;
			Write16(pExtendInfoAward, 0); // len

			Write16(pExtendInfoAward, 0); // Key
			Write32(pExtendInfoAward, 0); // AddValue
			Write32(pExtendInfoAward, 0); // TotalValue
			Write8(pExtendInfoAward, 0);  // ShowPriority
			Write16(pExtendInfoAward, 0); // BuyNeedScore
			Write8(pExtendInfoAward, 0);  // OneMatchMaxNum

			len = pExtendInfoAward - pAnotherSeasonAwardInfo;
			Set16(pAnotherSeasonAwardInfo, (WORD)len);
			pAnotherSeasonAwardInfo += len;
		}
		Write32(pAnotherSeasonAwardInfo, 200); // SpeedCoin

		len = pAnotherSeasonAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //SeasonMapNums

	Write16(p, 0); //PlayerSeasonInfoNums

	{ //RankedMatchPromoInfo
		BYTE* pRankedMatchPromoInfo = p;
		Write16(pRankedMatchPromoInfo, 0); //len

		Write8(pRankedMatchPromoInfo, Client->PromotionMatch); //PromotionMatch
		Write32(pRankedMatchPromoInfo, 5); //PromotionRoundNums
		Write32(pRankedMatchPromoInfo, 3); //PromotionSuccessRoundNums
		Write32(pRankedMatchPromoInfo, 0); //PromotionAlreadySuccessRoundNums
		Write32(pRankedMatchPromoInfo, GetPromotionRecordTag(Client->PromotionRecordTag, Client->CurrentPromotionRoundNums)); //PromotionRecordTag
		Write32(pRankedMatchPromoInfo, Client->CurrentPromotionRoundNums); //CurrentPromotionRoundNums
		Write32(pRankedMatchPromoInfo, 0); //PromoFailedMinusScore
		Write32(pRankedMatchPromoInfo, 0); //PromoSuccAddScore
		Write8(pRankedMatchPromoInfo, 0); //PromoDirectly
		Write8(pRankedMatchPromoInfo, 0); //GradeNoNeedPromo
		Write8(pRankedMatchPromoInfo, 0); //RankedMemoryNoNeedPromo
		Write8(pRankedMatchPromoInfo, 0); //PromotionExtraScore
		Write8(pRankedMatchPromoInfo, 0); //PromtRaceFailedDefendFlag

		len = pRankedMatchPromoInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //InhertGradeTag
	{ //GradeInheritInfo
		BYTE* pGradeInheritInfo = p;
		Write16(pGradeInheritInfo, 0); //len

		Write16(pGradeInheritInfo, 0); //OriginalGradeLevel
		Write16(pGradeInheritInfo, 0); //OriginalChildLevel
		Write16(pGradeInheritInfo, 0); //InheritedGradeLevel
		Write16(pGradeInheritInfo, 0); //InheritedChildLevel
		Write16(pGradeInheritInfo, 0); //InheritedLowLimitGradeLevel
		Write16(pGradeInheritInfo, 0); //InheritedLowLimitChildLevel

		len = pGradeInheritInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //RewardSeasonAward
	{ //LastSeasonAwardInfo
		BYTE* pLastSeasonAwardInfo = p;
		Write16(pLastSeasonAwardInfo, 0); //len

		Write32(pLastSeasonAwardInfo, 0); //Exp
		Write32(pLastSeasonAwardInfo, 0); //Money
		Write32(pLastSeasonAwardInfo, 0); //SuperMoney
		Write16(pLastSeasonAwardInfo, 0); //ItemNum

		Write32(pLastSeasonAwardInfo, 0); //Coupons
		Write32(pLastSeasonAwardInfo, 0); //GuildPoint
		Write32(pLastSeasonAwardInfo, 0); //LuckMoney
		Write8(pLastSeasonAwardInfo, 0); //ExtendInfoNum

		Write32(pLastSeasonAwardInfo, 0); //SpeedCoin

		len = pLastSeasonAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // AnotherLastSeasonAwardInfo
		BYTE* pAnotherLastSeasonAwardInfo = p;
		Write16(pAnotherLastSeasonAwardInfo, 0); // len

		Write32(pAnotherLastSeasonAwardInfo, 0); // Exp
		Write32(pAnotherLastSeasonAwardInfo, 0); // Money
		Write32(pAnotherLastSeasonAwardInfo, 0); // SuperMoney
		Write16(pAnotherLastSeasonAwardInfo, 3); // ItemNum
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherLastSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 121997); // ItemID
			Write32(pItemInfo, 1); // ItemNum
			Write32(pItemInfo, 360); // AvailPeriod
			Write8(pItemInfo, 0);  // Status
			Write32(pItemInfo, 1710475394); // ObtainTime
			Write32(pItemInfo, 0); // OtherAttribute
			Write16(pItemInfo, 0); // ItemType

			len = pItemInfo - pAnotherLastSeasonAwardInfo;
			Set16(pAnotherLastSeasonAwardInfo, (WORD)len);
			pAnotherLastSeasonAwardInfo += len;
		}
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherLastSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 89803); // ItemID
			Write32(pItemInfo, 1); // ItemNum
			Write32(pItemInfo, 1080); // AvailPeriod
			Write8(pItemInfo, 0);  // Status
			Write32(pItemInfo, 1710475394); // ObtainTime
			Write32(pItemInfo, 0); // OtherAttribute
			Write16(pItemInfo, 0); // ItemType

			len = pItemInfo - pAnotherLastSeasonAwardInfo;
			Set16(pAnotherLastSeasonAwardInfo, (WORD)len);
			pAnotherLastSeasonAwardInfo += len;
		}
		{ // ItemInfo
			BYTE* pItemInfo = pAnotherLastSeasonAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 89809); // ItemID
			Write32(pItemInfo, 1); // ItemNum
			Write32(pItemInfo, 1080); // AvailPeriod
			Write8(pItemInfo, 0);  // Status
			Write32(pItemInfo, 1710475394); // ObtainTime
			Write32(pItemInfo, 0); // OtherAttribute
			Write16(pItemInfo, 0); // ItemType

			len = pItemInfo - pAnotherLastSeasonAwardInfo;
			Set16(pAnotherLastSeasonAwardInfo, (WORD)len);
			pAnotherLastSeasonAwardInfo += len;
		}
		Write32(pAnotherLastSeasonAwardInfo, 0); // Coupons
		Write32(pAnotherLastSeasonAwardInfo, 0); // GuildPoint
		Write32(pAnotherLastSeasonAwardInfo, 0); // LuckMoney
		Write8(pAnotherLastSeasonAwardInfo, 0);	 // ExtendInfoNum
		for (size_t i = 0; i < 0; i++)
		{ // ExtendInfoAward
			BYTE* pExtendInfoAward = pAnotherLastSeasonAwardInfo;
			Write16(pExtendInfoAward, 0); // len

			Write16(pExtendInfoAward, 0); // Key
			Write32(pExtendInfoAward, 0); // AddValue
			Write32(pExtendInfoAward, 0); // TotalValue
			Write8(pExtendInfoAward, 0);  // ShowPriority
			Write16(pExtendInfoAward, 0); // BuyNeedScore
			Write8(pExtendInfoAward, 0);  // OneMatchMaxNum

			len = pExtendInfoAward - pAnotherLastSeasonAwardInfo;
			Set16(pAnotherLastSeasonAwardInfo, (WORD)len);
			pAnotherLastSeasonAwardInfo += len;
		}
		Write32(pAnotherLastSeasonAwardInfo, 0); // SpeedCoin

		len = pAnotherLastSeasonAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // DailyAwardInfo
		BYTE* pDailyAwardInfo = p;
		Write16(pDailyAwardInfo, 0); // len

		Write16(pDailyAwardInfo, 3); // ScoreInc
		Write16(pDailyAwardInfo, 0); // DailyScoreInc
		Write8(pDailyAwardInfo, 0);	 // DailyAwardGot
		Write32(pDailyAwardInfo, 50); // SuperMoney
		Write32(pDailyAwardInfo, 50); // CouponMoney

		len = pDailyAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 1); //CreateRoom
	Write8(p, 0); //RemindLengnedSpeedGodTip
	Write8(p, 0); //DisableSwitchGameSvr
	Write8(p, 0); //InheritFromOldSysTag
	Write32(p, 0); //OldSysGrade
	Write32(p, 0); //WeeklyAwardRankCoinNums
	Write32(p, 400); //WeeklyAwardRankCoinLimit
	Write32(p, 0); //CurrentRankCoinNums
	Write32(p, 0); //RankTaskNum

	Write32(p, 37); // FeiShiDescLen
	memcpy(p, "铂金 30天 钻石 永久星耀解锁专属特效", 37); //NickName[]
	p += 37;

	Write32(p, 138190); //FeiShiID
	Write32(p, 2); // ShopItemNums
	{ // ShopItemInfos
		BYTE* pShopItemInfos = p;
		Write16(pShopItemInfos, 0); // len

		Write8(pShopItemInfos, 6);	// ItemLabelType
		Write32(pShopItemInfos, 138203); // ItemID

		len = pShopItemInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // ShopItemInfos
		BYTE* pShopItemInfos = p;
		Write16(pShopItemInfos, 0); // len

		Write8(pShopItemInfos, 5);	// ItemLabelType
		Write32(pShopItemInfos, 138154); // ItemID

		len = pShopItemInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}

	p += 20;
	Write32(p, 125); // BackgroundSceneId
	{ //RankedMatchSeasonChallengeInfo
		BYTE* pRankedMatchSeasonChallengeInfo = p;
		Write16(pRankedMatchSeasonChallengeInfo, 0); //len

		Write32(pRankedMatchSeasonChallengeInfo, 0); //SeasonStarNums
		Write32(pRankedMatchSeasonChallengeInfo, 0); //SeasonTaskNums

		{ //RankedMatchSeasonChallengeHonorDefendInfo
			BYTE* pRankedMatchSeasonChallengeHonorDefendInfo = pRankedMatchSeasonChallengeInfo;
			Write16(pRankedMatchSeasonChallengeHonorDefendInfo, 0); //len

			Write32(pRankedMatchSeasonChallengeHonorDefendInfo, 0); //NeedStarNums
			Write32(pRankedMatchSeasonChallengeHonorDefendInfo, 0); //AwardHonorDefendNums
			Write32(pRankedMatchSeasonChallengeHonorDefendInfo, 0); //DefendAddSocre

			len = pRankedMatchSeasonChallengeHonorDefendInfo - pRankedMatchSeasonChallengeInfo;
			Set16(pRankedMatchSeasonChallengeInfo, (WORD)len);
			pRankedMatchSeasonChallengeInfo += len;
		}
		Write8(pRankedMatchSeasonChallengeInfo, 0); //FinishNewTask
		Write32(pRankedMatchSeasonChallengeInfo, 0); //CurrentDefendHonorNums
		Write32(pRankedMatchSeasonChallengeInfo, 0); //UiDefendHonorLimitNums

		len = pRankedMatchSeasonChallengeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //RaceTipType
	Write8(p, 1); //NewSeasonBegain
	Write8(p, 0); //HaveSeasonMapChallengeInfo

	Write32(p, 0); //NewSeasonMapAddDate
	Write8(p, 0); //HaveTippedSuperRaceGuard
	Write16(p, 0); //PromoAwardNums

	Write16(p, 0); //SeasonAwardNums

	Write32(p, 0); //CurrentHighGradeLevel
	Write32(p, 0); //CurrentHighChildLevel
	Write16(p, 28); //SpecialTipInfoLen
	p += 28;
	Write16(p, 3); //SeasonNewMapNums
	Write32(p, 145); //SeasonNewMapID[]
	Write32(p, 420); //SeasonNewMapID[]
	Write32(p, 446); //SeasonNewMapID[]
	Write8(p, 1); //IsTriggerInheritedLowLimit
	Write8(p, 49); //InheritedLowLimitContentLens
	p += 49;
	Write8(p, 0); //IsInheritedLowLimitUpdate
	Write8(p, 0); //InheritedLowLimitUpdateContentLens
	Write8(p, 1); //RankedMatchMissionTaskNums
	{ // RankedMatchMissionTask
		BYTE* pRankedMatchMissionTask = p;
		Write16(pRankedMatchMissionTask, 0); // len

		Write32(pRankedMatchMissionTask, 42); // SeasonID
		Write8(pRankedMatchMissionTask, 2);	 // SeasonTaskNums
		Write32(pRankedMatchMissionTask, 4726); // SeasonTask[]
		Write32(pRankedMatchMissionTask, 4727); // SeasonTask[]
		Write8(pRankedMatchMissionTask, 3);	 // RankTaskNums
		Write32(pRankedMatchMissionTask, 4723); // RankTask[]
		Write32(pRankedMatchMissionTask, 4724); // RankTask[]
		Write32(pRankedMatchMissionTask, 4725); // RankTask[]

		len = pRankedMatchMissionTask - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 23); //RankedMatchSuperRacePartLevelLimit
	Write16(p, 6148); //NextGradeAndChildLevelSeasonTask
	Write16(p, 0); //CurrentSeasonTotalPartiNum
	Write8(p, 1); //SeasonMileStoneCfgNum
	{ // SeasonMileStoneCfg
		BYTE* pSeasonMileStoneCfg = p;
		Write16(pSeasonMileStoneCfg, 0); // len

		Write16(pSeasonMileStoneCfg, 42); // SeasonID
		Write16(pSeasonMileStoneCfg, 80); // TotalPartiNums
		Write16(pSeasonMileStoneCfg, 4); // IntervalNum
		Write8(pSeasonMileStoneCfg, 20);	 // AwardNumCfgNums
		Write16(pSeasonMileStoneCfg, 600); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 800); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 800); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 600); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 800); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 600); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 800); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 600); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 300); // AwardNumCfg[]
		Write16(pSeasonMileStoneCfg, 600); // AwardNumCfg[]

		len = pSeasonMileStoneCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //SeasonMileStoneAwardNum
	Write8(p, 1);  // TestDriveKartCfgNum
	{ // KartfactoryTestDriveCfg
		BYTE* pKartfactoryTestDriveCfg = p;
		Write16(pKartfactoryTestDriveCfg, 0); // len

		Write16(pKartfactoryTestDriveCfg, 42); // SeasonID
		Write32(pKartfactoryTestDriveCfg, 0); // TestDriveTaskID
		Write8(pKartfactoryTestDriveCfg, 13);  // TestDriveKartNum
		Write32(pKartfactoryTestDriveCfg, 88867); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 84870); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 23007); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 64881); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 32409); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 65110); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 34865); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 33261); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 13308); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 32824); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 30894); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 18768); // TestDirivekartID[]
		Write32(pKartfactoryTestDriveCfg, 32407); // TestDirivekartID[]
		Write8(pKartfactoryTestDriveCfg, 2);  // KartShowIntervalTime
		Write32(pKartfactoryTestDriveCfg, 32407); // PlayerTestKartItemID[]
		Write32(pKartfactoryTestDriveCfg, 32407); // PlayerTestKartItemID[]
		Write32(pKartfactoryTestDriveCfg, 32407); // PlayerTestKartItemID[]
		Write8(pKartfactoryTestDriveCfg, 0);  // TestKartRefitLevel
		Write16(pKartfactoryTestDriveCfg, 0); // UnLockSuitNum[]

		len = pKartfactoryTestDriveCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write16(p, 0); //TestDriveKartIdx
	Write32(p, 0); //TipContiUseTestKart
	Write8(p, 0); //MileStoneAddTip
	Write8(p, 0); //Type
	Write8(p, 0); //HasRankedMemoryData

	Write8(p, 0); //HasRankedSpeedFlashData

	Write8(p, 0); //CanPlayPinnacleBattle
	Write32(p, 0); //SavedExtraScore
	Write32(p, 0); //AnonymousModeStartScore
	Write16(p, 0); //SeasonHonerAwardNums

	Write32(p, 0); //LastSeasonTopHonerInfoIdx
	Write8(p, 0); //HasFengJianSunRenAwardData

	Write8(p, 0); //RankedCoinGradeCfgNum

	Write32(p, 0); //WeeklyAwardFactoryCoinLimit

	len = p - buf;
	SendToClient(Client, 25000, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyRankedMatchSeasonInfo(ClientNode* Client,UINT SrcUin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcUin); //Uin
	Write16(p, 1); //PlayerSeasonInfoNums
	for (size_t i = 0; i < 1; i++)
	{ //PlayerSeasonInfos
		BYTE* pPlayerSeasonInfos = p;
		Write16(pPlayerSeasonInfos, 0); //len

		Write16(pPlayerSeasonInfos, 1); //SeasonID
		Write16(pPlayerSeasonInfos, RankGradeLevel[Client->GradeLevel]); //GradeLevel
		Write8(pPlayerSeasonInfos, Client->ChildLevel); //ChildLevel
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

		len = pPlayerSeasonInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //RankedMatchSpeedGodNums
	Write8(p, 0); //LegendSpeedGod
	Write32(p, 0); //CurrentSeasonID

	len = p - buf;
	SendToClient(Client, 25005, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponsePVPLogin(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID

	len = p - buf;
	SendToClient(Client, 697, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Response);


}
void RequestPVPLogin(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT RandKey = Read32(p);
	ResponsePVPLogin(Client);
}



void ResponseChangeIdentity(ClientNode* Client, char SetOrUnset, char IsExRightFlag, UINT IdentityFlag)
{
	BYTE buf[39] = { 0 };
	/*BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, SetOrUnset); //SetOrUnset 0x0重置
	Write8(p, IsExRightFlag); //IsExRightFlag
	Write32(p, IdentityFlag); //IdentityFlag 0x78关小喷灯 0x02关宝石
	Write32(p, 0); //Identity
	Write8(p, 0); //ExRightFlag[]

	len = p - buf;*/
	if (SetOrUnset == 0)
	{
		Client->StoneOpenFlag = 0;//开启宝石
		memcpy(buf, "\x00\x00\x00\x01\x00\x00\x00\x78\x00\x50\x00\x01\x02\x00\x00\xa0\x00\x20\x80\x03\xa4\x01\x00\x40\x10\x00\x10\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 38);
	}
	else
	{
		if (IdentityFlag == 0x78)
		{
			Client->StoneOpenFlag = 0;//开启宝石 关闭小喷灯
			memcpy(buf, "\x00\x00\x01\x01\x00\x00\x00\x78\x00\x50\x00\x01\x02\x00\x00\xa0\x00\x20\x80\x03\xa4\x01\x00\x40\x10\x00\x10\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 38);
		}
		else if (IdentityFlag == 0x2)
		{
			Client->StoneOpenFlag = 1;//关闭宝石 
			memcpy(buf, "\x00\x00\x01\x01\x00\x00\x00\x02\x00\x50\x00\x01\x06\x00\x00\xa0\x00\x20\x80\x03\xa4\x01\x00\x40\x10\x00\x10\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 38);
		}
	}

	SendToClient(Client, 131, (BYTE*)buf, 38, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestChangeIdentity(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	char SetOrUnset = Read8(p);
	char IsExRightFlag = Read8(p);
	UINT IdentityFlag = Read32(p);
	//printf("SetOrUnset:%d IsExRightFlag:%d IdentityFlag:%d\n ", SetOrUnset, IsExRightFlag, IdentityFlag);
	//UINT BeginBit = Read32(p);
	//UINT EndBit = Read32(p);
	//UCHAR ExRightFlag[] = Read8(p);
	ResponseChangeIdentity(Client, SetOrUnset, IsExRightFlag, IdentityFlag);
}
void RequestReportCurrentOpt(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	short OptType = Read16(p);//紫钻退出0x4 树苗运输碰撞0x2
	int OptID = Read32(p);
	int SpecialValue = Read32(p);
}
void ResponseReportCurrentOpt(ClientNode* Client)
{
	BYTE buf[255]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write16(p, 0x2); //OptType
	Write32(p, Client->OptNum); //OptNum

	len = p - buf;
	SendToClient(Client, 139, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyGameNPCInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //HostUin
	Write8(p, 5); //NPCNum
	for (size_t i = 0; i < 5; i++)
	{
		//NPCInfo
		BYTE* pNPCPos = p;
		Write16(pNPCPos, 0); //len
		Write32(pNPCPos, NpcListInfos[i].NpcID); //NpcID
		Write16(pNPCPos, 0); //StartPos
		Write16(pNPCPos, NpcListInfos[i].MaxLevel); //NPCAILevel
		len = pNPCPos - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //StageIndex

	len = p - buf;
	SendToClient(Client, 784, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseGetNewHandCritBoxAwardCfg(UINT ItemId, ClientNode* Client)
{
	BYTE buf[4096]; BYTE* p = buf; size_t len;
	ItemInfo* Items = NULL;
	int allitem = 0;
	int alllist = 0;

	TREASUREBOX* TreasureBox = GetTreasureBox(ItemId);
	if (!TreasureBox)
	{
		return;
	}
	TreasureAward* TreasureAward = TreasureBox->TreasureAwards;
	if (!TreasureAward)
	{
		return;
	}

	Items = new ItemInfo[8];//最多显示8个
	memset(Items, 0, sizeof(ItemInfo) * 8);
	for (char j = 0; j < 8; j++)
	{
		if (j >= TreasureAward->TreasureAwardSize)
		{
			break;
		}
		Items[j].ItemID = TreasureAward->AwardItems[j].ItemID;
		Items[j].ItemNum = TreasureAward->AwardItems[j].ItemNum;
		Items[j].AvailPeriod = TreasureAward->AwardItems[j].AvailPeriod;
	}

	char ItemNum = 0;
	Write16(p, 0); //ResultId
	Write32(p, Client->Uin); //Uin
	BYTE* pItemNum = p;
	Write16(p, 0); //ItemNum
	for (size_t i = 0; i < 8; i++)
	{ //LottoryAwardItem
		BYTE* pLottoryAwardItem = p;
		if (Items[i].ItemID == 0)
		{
			break;
		}
		ItemNum++;
		Write16(pLottoryAwardItem, 0); //len
		Write32(pLottoryAwardItem, Items[i].ItemID); //ItemID
		Write32(pLottoryAwardItem, Items[i].ItemNum); //Num
		Write32(pLottoryAwardItem, Items[i].AvailPeriod); //Period
		//Write32(pLottoryAwardItem, 0xFFFFFFFF); //Period
		Write16(pLottoryAwardItem, 2); //ItemType

		len = pLottoryAwardItem - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Set16(pItemNum, ItemNum);
	{ //MultiExtraAwardItem
		BYTE* pMultiExtraAwardItem = p;
		Write16(pMultiExtraAwardItem, 0); //len

		Write32(pMultiExtraAwardItem, 0); //ItemID
		Write32(pMultiExtraAwardItem, 0); //Num
		Write32(pMultiExtraAwardItem, 0); //Period
		Write16(pMultiExtraAwardItem, 0); //ItemType

		len = pMultiExtraAwardItem - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0xa); //LuckValue
	Write32(p, 0x64); //MaxLuckValue
	Write32(p, ItemId); //ItemID

	len = p - buf;
	SendToClient(Client, 313, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

	delete[] Items;


}
void NotifyGenGameEndBoxAward(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	int SuperPropGetNum1 = 0;
	int SuperPropGetNum2 = 0;
	int SuperPropGetNum3 = 0;
	int SuperPropGetNumMax = 0;
	//查看是否有超级道具效果
	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperProp[0].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperPropGetNum1 = SuperProp[0].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperProp[1].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperPropGetNum2 = SuperProp[1].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "SELECT 1 FROM Item Where ItemId=? and Status=1 and Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, SuperProp[2].ItemID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			SuperPropGetNum3 = SuperProp[2].GetNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//取最大值
	SuperPropGetNumMax = SuperPropGetNum1 > SuperPropGetNum2 ? SuperPropGetNum1 : SuperPropGetNum2;
	SuperPropGetNumMax = SuperPropGetNumMax > SuperPropGetNum3 ? SuperPropGetNumMax : SuperPropGetNum3;
	




	ItemInfo Item = {0};
	int allitem = 0;
	int alllist = 0;
	int listindex = 0;
	int randindex = 0;
	
	alllist = GameEndBox->TreasureBoxSize;
	if (alllist == 0)
	{
		return;//无物品
	}
	TREASUREAWARD TreasureAward = GameEndBox->TreasureAwards[listindex];
	UINT Seed = (UINT)(rand() % 100) + 1;//取(0,100]
	UINT SeedTemp = TreasureAward.Seed;
	while (SeedTemp < Seed)
	{
		listindex++;
		if (listindex == alllist)
		{
			listindex = 0;//如果都不在范围 再重新计算随机值 直到有
			Seed = (UINT)(rand() % 100) + 1;//取(0,100]
			//Sleep(10);
		}
		TreasureAward = GameEndBox->TreasureAwards[listindex];
		SeedTemp = TreasureAward.Seed;
	}

	allitem = TreasureAward.TreasureAwardSize;
	if (allitem == 0)
	{
		return;//无物品
	}
	randindex = (UINT)(rand() % allitem);
	ItemInfo TreasureItems = TreasureAward.AwardItems[randindex];
	Item.ItemID = TreasureItems.ItemID;
	Item.ItemNum = TreasureItems.ItemNum+ SuperPropGetNumMax;
	
	if (Item.ItemID != 0 && Item.ItemNum != 0)
	{
		Write32(p, Client->Uin); //Uin
		Write16(p, 3); //ItemNum
		for (size_t i = 0; i < 3; i++)
		{ //ItemInfo
			BYTE* pItemInfo = p;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, Item.ItemID); //ItemID
			Write32(pItemInfo, Item.ItemNum); //ItemNum
			Write32(pItemInfo, 0); //AvailPeriod
			Write8(pItemInfo, 0); //Status
			Write32(pItemInfo, 0); //ObtainTime
			Write32(pItemInfo, 0); //OtherAttribute
			Write16(pItemInfo, 0); //ItemType

			len = pItemInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
		Write8(p, 0x62); //DescLen
		memcpy(p, "\xb9\xa7\xcf\xb2\xc4\xe3\xbb\xf1\xb5\xc3\xd0\xd2\xd4\xcb\xbf\xa8\xc5\xc6\x2f\x43\x30\x33\x33\xd1\xa1\x31\x2f\x43\x30\x30\xb5\xc4\xbb\xfa\xbb\xe1\xa3\xac\xb5\xe3\xbb\xf7\xbf\xa8\xc5\xc6\xbc\xb4\xbf\xc9\xc1\xec\xbd\xb1\x21\x00\x53\x45\x4c\x45\x43\x54\x20\x49\x74\x65\x6d\x49\x44\x2c\x49\x74\x65\x6d\x4e\x75\x6d\x2c\x41\x76\x61\x69\x6c\x50\x65\x72\x69\x6f\x64\x2c\x53\x74\x61\x74\x75\x73\x2c\x4f", 98);
		p += 98;
		len = p - buf;
		SendToClient(Client, 24755, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		Item.ItemNum = PlayerDB_AddItem(Client, Client->Uin, Item.ItemID, Item.ItemNum, 0, 0);
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientAddItem(Client, 1, &Item);
	}
}




void ResponseC2SGetKartAltasConfig(ClientNode* Client, UINT CfgVersion)
{
	BYTE* buf = new BYTE[25600];
	if (!buf)
	{
		return;
	}
	BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, CfgVersion); //CfgVersion
	Write8(p, 0); //Result

	BYTE* pKartAltasCfgNum = p;
	Write16(p, 0); //KartAltasCfgNum
	
	if (!MKartAltasList)
	{
		return;
	}
	KARTALTAS* KartAltas = MKartAltasList->KartAltas;
	size_t Num = MKartAltasList->Size;
	for (size_t i = 0; i < Num; i++)
	{
		BYTE* pKartAltasConfig = p;
		Write16(pKartAltasConfig, 0); //len

		Write32(pKartAltasConfig, KartAltas[i].ID); //ItemID
		Write32(pKartAltasConfig, 0); //KartAltasUrlLen
		Write32(pKartAltasConfig, KartAltas[i].KartJetNum); //KartJetNum

		len = pKartAltasConfig - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Set16(pKartAltasCfgNum, Num);
		
	
	len = p - buf;
	SendToClient(Client, 13710, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	delete[] buf;
}
//void RequestC2SGetKartAltasConfig(ClientNode* Client, BYTE* Body, size_t BodyLen)
//{
	//UINT Uin = Read32(Body);
	//UINT Time = Read32(Body);
	//UINT CfgVersion = Read32(Body);

	//ResponseC2SGetKartAltasConfig(Client, CfgVersion);
//}



NOINLINE void RequestAddToTeamMatchQueue(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	USHORT MatchQueueType = Read16(Body);//1 立即匹配 或者 指定赛道匹配  10立即排位
	UINT Para1 = Read32(Body);
	UCHAR IsAllArea = Read8(Body);
	USHORT RoomID = 1;

	RoomNode* PlayerRoom = reinterpret_cast<RoomNode*>(Client->PlayerRoom);
	if (PlayerRoom) {
		USHORT RoomID = PlayerRoom->ID;
		UCHAR CurPlayerNum = 0;//当前房间玩家数量
		UCHAR CurReadyPlayerNum = 0;//当前房间准备玩家数量
		//判断房间是否有最少2个人
		for (const auto& RoomPlayer: PlayerRoom->Player){
			if (RoomPlayer) {
				if (RoomPlayer->ReadyState == 0) {
					CurReadyPlayerNum++;
				}
			}
		}
		if (CurReadyPlayerNum < 2) {
			//如果小于2个人
			ResponseStartGame(Client, "看清楚是组队笨蛋，你一个人就想开吗？");
			return;
		}


		//先判断玩家是否准备
		/*for (size_t j = 0; j < 6; j++) {
			auto& RoomPlayer = PlayerRoom->Player[j];
			if (RoomPlayer) {
				if (RoomPlayer->ReadyState == 0) {
					CurReadyPlayerNum++;
				}
				CurPlayerNum++;
			}
		}*/

		for (auto RoomClient: PlayerRoom->Player){
			if (RoomClient){
				if (RoomClient->ReadyState == 1){
					ResponseStartGame(Client, "对不起，还有玩家没有准备，不能开始游戏！");
					return;
				}
			}
		}


		if (MatchQueueType == 10){//立即排位
			RequestAddToMatchQueue_MatchQueueType10ZD(Client, MatchQueueType, PlayerRoom);
			return;
		}
	}
}

NOINLINE void WINAPI OnMatchQueueType888(RoomNode* CRoom)
{
	//printf("________OnMatchQueueType888\n");
	if (CRoom) {
		CRoom->IsCountDown = false;
		for (auto& PlayerClient : CRoom->Player) {
			if (PlayerClient) {
				const int uMapID = PlayerClient->MatchMapID;
				const int TotalRound = RankedMatcMaps[uMapID]->Round;

				PlayerClient->GameMode = 1;//组队模式
				PlayerClient->GameID = 227;//85
				PlayerClient->IsReady = FALSE;
				PlayerClient->TotalRound = TotalRound;
				PlayerClient->MapID = uMapID;
				PlayerClient->FinishTime = 0;
				PlayerClient->Round = 0;
				PlayerClient->PlayerRoom = reinterpret_cast<DWORD*>(CRoom);
				PlayerClient->RoomID = CRoom->ID;

				
				NotifyBorderPlayerInfoNew(PlayerClient, CRoom);//通知排位比赛玩家信息
				NotifyGameBegin_RankedMatch(PlayerClient, CRoom->Player);//NotifyRaceBegin
				//NotifyKartPhysParam(PlayerClient, CRoom->Player);
				NotifyEncryptedMsg(PlayerClient);


			}
		}
	}
}

NOINLINE void WINAPI OnMatchQueueType10(RoomNode* CRoom)
{
	//printf("________OnMatchQueueType10\n");
	if (CRoom) {
		CMatchBanMapInfo* MatchBanMapInfo = CRoom->MatchBanMapInfo;
		for (const auto& RoomPlayer : CRoom->Player) {
			if (RoomPlayer) {
				const int MatchBanMapIndex = RoomPlayer->MatchBanMapIndex;
				if (MatchBanMapIndex != -1) {
					MatchBanMapInfo[MatchBanMapIndex].Status = 2;
				}

			}
		}

		srand(static_cast<unsigned int>(time(nullptr)));
		UINT MatchMapIex = 0;//

		do
		{
			MatchMapIex = rand() % 8;//

		} while (MatchBanMapInfo[MatchMapIex].Status == 2);

		MatchBanMapInfo[MatchMapIex].Status = 3;

		UINT MatchMapID = MatchBanMapInfo[MatchMapIex].MapID;//

		for (const auto& RoomPlayer : CRoom->Player) {
			if (RoomPlayer) {
				RoomPlayer->MatchMapID = MatchMapID;
				NotifyRankedMatchBanMapResult888(RoomPlayer, MatchBanMapInfo);
			}
		}

		if (MatchBanMapInfo) {
			delete[] MatchBanMapInfo;
			MatchBanMapInfo = nullptr;
		}

		CreateRoomTimer(CRoom, 4500, OnMatchQueueType888);

	}
}

NOINLINE void RequestAddToMatchQueue_MatchQueueType10ZD(ClientNode* Client, CONST USHORT MatchQueueType, RoomNode* PlayerRoom) 
{
	//立即排位匹配
	UINT Uin = Client->Uin;
	USHORT uRoomID = PlayerRoom->ID;
	USHORT uMatchQueueType = MatchQueueType;
	RoomNode* uPlayerRoom = PlayerRoom;
	//UINT uMapID = MapID;
	if (!uPlayerRoom) {
		return;
	}
	//通知添加到组队匹配队列 载入等待匹配界面

	CMatchBanMapInfo* uMatchBanMapInfo = new CMatchBanMapInfo[8]{0};
	std::vector<int> RandMapList = GenerateDiffNumber(0, RankedMatcMapList.size() - 1, 8);

	for (size_t j = 0; j < 8; j++) {
		uMatchBanMapInfo[j].MapID = RankedMatcMapList[RandMapList[j]];
		if (j >= 7) {
			uMatchBanMapInfo[j].Status = 1;//随机
		}
	}

	uPlayerRoom->MatchBanMapInfo = uMatchBanMapInfo;

	for (auto& RoomPlayer: uPlayerRoom->Player){
		if (RoomPlayer) {
			NotifyAddToTeamMatchQueue(RoomPlayer, uRoomID, uMatchQueueType, RoomPlayer->Uin);

			RoomPlayer->GameMode = 1;
			RoomPlayer->PlayerRoom = reinterpret_cast<DWORD*>(uPlayerRoom);
			RoomPlayer->IsBanMap = false;
			RoomPlayer->MatchMapID = 0;
			RoomPlayer->MatchBanMapIndex = -1;
			NotifyMatchResultNew(RoomPlayer, uMatchQueueType, 261);//通知匹配结果	395
			NotifyRankedMatchBanMapInfoNew(RoomPlayer, uMatchBanMapInfo, 10);

			



		}
	}

	//10秒禁图时间
	CreateRoomTimer(uPlayerRoom, 10000, OnMatchQueueType10);



}

NOINLINE void RequestRankedMatchDoBanMap(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT MapID = Read32(Body);
	UCHAR Type = Read8(Body);
	UCHAR CurrentRound = Read8(Body);//当前轮数
	auto& CurPlayer = Client;
	//[RequestRankedMatchDoBanMap][MapID:0][Type:0][CurrentRound:0] 放弃选图

	if (CurPlayer->IsBanMap == false)
	{
		if (MapID == 0) {//玩家放弃选图
			CurPlayer->IsBanMap = true;
		}
		else
		{
			//玩家禁图处理
			RoomNode* PlayerRoom = (RoomNode*)CurPlayer->PlayerRoom;
			if (PlayerRoom) {
				CMatchBanMapInfo* MatchBanMapInfo = PlayerRoom->MatchBanMapInfo;
				if (MatchBanMapInfo) {
					for (int j = 0; j < 8; j++) {
						if (MatchBanMapInfo[j].MapID == MapID) {
							CurPlayer->MatchBanMapIndex = j;
							break;
						}

					}
				}
			}
			ResponseRankedMatchDoBanMap(CurPlayer, Type);
		}

	}



}

void ResponseRankedMatchDoBanMap(ClientNode* Client, CONST UCHAR Type)
{

	UINT Uin = Client->Uin;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Uin); //Uin
	Write8(p, Type); //Type
	Write8(p, 0); //BuffNum
	/*
	for (size_t i = 0; i < 0; i++)
	{ //BuffIDListInfo
		BYTE* pBuffIDListInfo = p;
		Write16(pBuffIDListInfo, 0); //len

		Write32(pBuffIDListInfo, 0); //BuffID
		Write8(pBuffIDListInfo, 0); //Lev

		len = pBuffIDListInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	len = p - buf;
	SendToClient(Client, 25010, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

NOINLINE void RequestGameLogicCommonReport(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	USHORT ReportType = Read16(Body);
	UCHAR ParaNum = Read8(Body);
	for (size_t i = 0; i < ParaNum; i++) {
		//ParaList[i] = Read32(Body);
		Read32(Body);
	}
	bool HasScenePosition = Read8(Body);
	if (HasScenePosition)
	{//ScenePositionInfo
		BYTE* pScenePositionInfo = Body;
		USHORT ScenePositionInfolen = Read16(pScenePositionInfo);

		UINT SceneID = Read32(pScenePositionInfo);
		UCHAR PositionNum = Read8(pScenePositionInfo);
		for (UCHAR i = 0; i < PositionNum; i++)
		{ //Position
			BYTE* pPosition = pScenePositionInfo;
			USHORT Positionlen = Read16(pPosition);

			//UINT Idx = Read32(pPosition);
			//int[] Postion[] = Read32(pPosition);

			pScenePositionInfo += Positionlen;
		}
		Body += ScenePositionInfolen;
	}
	UINT NPCUin = Read32(Body);
	UINT DstUin = Read32(Body);
	UCHAR OtherPropPosNum = Read8(Body);
	for (size_t i = 0; i < OtherPropPosNum; i++)
	{ //OtherPropPos
		BYTE* pOtherPropPos = Body;
		USHORT OtherPropPoslen = Read16(pOtherPropPos);

		//UINT Idx = Read32(pOtherPropPos);
		//int[] Postion[] = Read32(pOtherPropPos);

		Body += OtherPropPoslen;
	}


	if (Client->GameMode == 1)//多人模式
	{
		//ReportType 10过圈  11 完成
		if (ReportType == 10 || ReportType == 11)
		{
			Client->TotalRound--;
		}

	}




}