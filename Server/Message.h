#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifdef _DEBUG
#define DEBUG
#endif

#include "HPSocket/HPSocket.h"
#include "sqlite/sqlite3.h"

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"
#include "spdlog/sinks/daily_file_sink.h"
#include "spdlog/async.h"

#pragma comment (lib,"sqlite3.lib")
#pragma comment (lib,"spdlog.lib")
#include "Utils.h"
#include <io.h>

#ifdef ZingSpeed
constexpr int MaxNickName = 51;
constexpr int MaxQQNickName = 60;
constexpr int MaxSignature = 128;

constexpr int MAX_MUCH_SEATNUMINROOM = 6;
constexpr int MAXNPCNUMINROOM = 6;
#else
constexpr int MaxNickName = 17;//飞车名字长度
constexpr int MaxQQNickName = 20;//qq名字长度
constexpr int MaxSignature = 64;//签名长度

constexpr int MAX_MUCH_SEATNUMINROOM = 20;
constexpr int MAXNPCNUMINROOM = 20;
constexpr int MaxQQHeadUrl = 105;

#endif

#define NOINLINE __declspec(noinline)

#define WORDSWAP(w)		(((w) >> 8) | \
						(((w) << 8) & 0xFF00))

#define DWORDSWAP(dw)	(((dw) >> 24) | \
						(((dw) >> 8) & 0x0000FF00) | \
						(((dw) << 8) & 0x00FF0000) | \
						(((dw) << 24) & 0xFF000000))


#pragma pack(push, 1)
typedef struct OpenBoxDef
{
	DWORD Uin;
	DWORD Time;
	DWORD BoxID;
	WORD BoxType;//BoxType
	DWORD ItemNum;
	WORD KeyType;//10
	DWORD KeyID;//KeyID
	DWORD KeyNum;//Num
}*LPOpenBoxDef;

typedef struct OpenBox2Def
{
	DWORD Uin;
	DWORD Time;
	DWORD BoxID;
	WORD BoxType;//BoxType
	DWORD KeyNum;
	WORD KeyType;//10
	BYTE tm1;
	DWORD ItemNum;//Num
}*LPOpenBox2Def;

#pragma pack(pop)

struct ShoppingCar
{
	int CommodityID;
	int PriceIdx;
	int DiscountCardID;
};

typedef struct DstInfo
{
	USHORT PlayerID;
	UINT Uin;
} DstInfo;

struct PlayerInfo
{
	std::string LastLoginTime;
	UINT Uin;
	UINT Index;
	UINT VipFlag;
	UINT NobleID;
	UINT NobleLevel;
	UINT NoblePoint;
	UINT GuildVipLevel;

	UINT GuildVipPoint;
	UINT LoverVipLevel;
	UINT LoverVipPoint;
	UINT EmperorLevel;
	UINT EmperorPoint;
	UINT GardenLevel;
	UINT GardenPoint;
	UINT UserHeads;
	UINT UserHeadsBox;
	UINT UserFloor;
	std::string qqNumber;
};

struct ItemStatus
{
	UINT ItemID;
	BYTE NewStatus;
};

struct ItemInfo
{
	UINT ItemID;
	int ItemNum;
	int AvailPeriod;
	bool Status;
	int ObtainTime;
	int OtherAttribute;
	int ItemType;
	UINT ComsumeItemId;
	UINT ComsumeItemNum;
	std::string Name;
};
struct KartRefitItemInfo
{
	UINT KartId;
	UINT RefitCout;
	UINT MaxFlags;
	UINT WWeight;
	UINT SpeedWeight;
	UINT JetWeight;
	UINT SJetWeight;
	UINT AccuWeight;
	UINT Speed2Weight;
	UINT DriftVecWeight;
	UINT AdditionalZSpeedWeight;
	UINT AntiCollisionWeight;
	UINT ShapeRefitCount;
	UINT KartHeadRefitItemID;
	UINT KartTailRefitItemID;
	UINT KartFlankRefitItemID;
	UINT KartTireRefitItemID;
	UINT ShapeSuitID;

	UINT LegendSuitLevel;
	UINT LegendSuitLevelChoice;
	UINT ShapeLegendSuitID;
	UINT SkinSuitID;
	UINT SecondRefitCount;
};
struct KartStoneItemInfo
{
	UINT KartId;
	UINT StoneID;
};
struct NpcRacerFinishInfo
{
	UINT NpcID;
	int FinishTime;
	UINT Experience;
	UINT SuperMoney;
	UINT TotalHonor;
	UINT Money;
	char ranknumber;
	BOOL IsFinish = 0;
};
struct ClientNode
{  
	int Ws;
	bool gmAlmostExpiredNotified;
	int clientId;
	int clientRankset[2] ;
	int clientBorderset[2];
	UINT bordernpc=0;
	int fps;
	int Openjingsai;
	int Openjingsai6;
	int Openjingsai1;
	int score;
	bool isObserving;
	UINT OBState = 0;
	ITcpServer* Server;
	LONG_PTR BufferPtr;
	LONG_PTR BufferSize;
	LONG_PTR BufferOffset;
	int ConnID;
	BOOL IsLogin;
	UINT ConnIDUin;
	DWORD Uin;
	BYTE Key[16];
	USHORT ServerID;
	UINT KartID;
	UINT SkinID = 0;;
	UINT OrgKartId = 0;;
	//Room
	DWORD* PlayerRoom;
	USHORT RoomID;
	USHORT GameID;
	BOOL IsReady;
	BOOL IsFinish = 0;
	//
	UINT MapID;
	UINT Rank;
	UINT FinTime;
	int FinishTime;
	int TotalRound;
	int Round;
	int PassedCheckPoint;
	int EndCheckPoint;
	bool Loop;
	bool MapCompatibilityMode;
	bool IsBanMap;
	bool NewRecord;
	//Dance
	int Scores;

	//Outdoor
	SHORT ChatRoomID = -1;

	UCHAR SuperN2O = 0;
	//SUPERJET
	UCHAR SuperJet;
	UINT SuperJetKartFuelInc = 0;
	USHORT CurrentAccelerateFuel = 0;
	USHORT PropID;
	UINT KartSkinID;
	UINT PetID;
	char PetStatus;
	//Other
	UINT TaskID = 0;
	UINT OptNum = 0;
	UINT OptIndex = 4;
	//UINT JumpThread = 0;
	HANDLE Timer;
	WAITORTIMERCALLBACK Callback;
	UINT BorderRoomID = 0;
	//char UDPState = 1;
	//UINT AllItemindex =0;
	char SeatID;
	char ReadyState = 1;
	char ranknumber = 0;
	char GlobalStone = 0;
	char GlobalAddcard = 0;
	//char OBState = 0;
	//char AutoLeave = 0;
	UINT GradeScore = 0;
	UINT GradeLevel = 0;
	UINT ChildLevel;
	UINT TotalScore = 0;
	//晋级赛
	UINT PromotionMatch = 0;
	UINT CurrentPromotionRoundNums = 0;
	UINT CurrentPromotionWinRoundNums = 0;
	UINT CurrentPromotionLoseRoundNums = 0;
	UINT PromotionRecordTag = 0;
	char NickName[17] = { 0 };

	int Charm = 0;
	int Experience;
	int SuperMoney;
	int TotalHonor;
	int Money;//酷币
	int BugletTalk;
	UINT WearAppellation = 0; //佩戴的称号
	UINT DanceExp;
	UINT EngageUin = 0;
	UINT OnlineTime = 0;
	UINT TotalOnlineTime = 0;
	KartRefitItemInfo ClientKartRefitItemInfo;
	sqlite3* PlayerDB2;
	char StoneOpenFlag;
	int LuckyValue;
	NpcRacerFinishInfo NpcFinishInfo[6];
	char LoverBaby1EquipStat;
	char LoverBaby2EquipStat;
	int MsgSequence;
	char Ip[24];
	char deleteflag;
	char GuildName[17];
	int GuildID;
	char GuildDuty;
	bool IsRefitItem;
	UINT TeamID = 0;;
	UINT matchQueueType = 0;
	UINT JumpThread = 0;
	UINT GameMode;
	UINT MatchMapID;
	UINT MatchBanMapIndex;
	int isRace = 0;
	int isUnder = 0;
	UINT DriftCount = 0;
	UINT HighestSpeed = 0;
	UINT CollisionCount = 0;
	UINT N2OGatherCount = 0;
	UINT SmallJetCount = 0; 
	UINT DoubleJetCount = 0;
	UINT FlyJetCount = 0;       
	UINT FallJetCount = 0 ;  
	//头像框
	UINT SetUseQQHead = 0; 
	UINT SetUseQQKuang = 0; 
	char QQHeadUrl[MaxQQHeadUrl] = {};
	UINT EquipBackPlateId = 0;//社交底板
	UINT NobleID; //钻皇
	USHORT VipFlag;
	UINT NobleLevel;
	UINT NoblePoint;
	UINT GuildVipLevel;
	UINT GuildVipPoint;
	UINT LoverVipLevel;
	UINT LoverVipPoint;
	UINT EmperorLevel;
	UINT EmperorPoint;
	UINT GardenLevel;
	UINT GardenPoint;//后花园
	char DoubleExperience = 0;
};

struct PlayerRaceInfo
{
	UINT Uin; 
	//UINT Round;
	UINT FinishTime; 
	UINT Teamid;
	UINT kartid;
	UINT DriftCount = 0;
	UINT HighestSpeed = 0;
	UINT CollisionCount = 0;
	UINT N2OGatherCount = 0;
	UINT RankGradeLevel = 0;
	UINT SmallJetCount = 0; 
	UINT DoubleJetCount = 0; 
	UINT FlyJetCount = 0; 
	UINT FallJetCount = 0; 
};
struct ChildInfo {
	int ChildLevel;
	std::string ChildName;
	int MaxScore;
};
struct GradeInfo {
	int GradeLevel;
	std::string GradeName;
	int ChildNum;
	std::vector<ChildInfo> Child;
};


class ItemName
{
public:
	UINT ItemID;  //����ID
	std::string Name;
};

//好友列表基础信息
struct FriendListBaseInfo
{
	DWORD Uin = 0;
	char NickName[MaxNickName];
	DWORD Gender = 0;
	DWORD Identity = 0;  //紫钻8？
	bool IsOnLine;
	UINT Experience = 0;
	DWORD License; //驾照
	DWORD TotalHonor;
	DWORD Charm; //魅力
	DWORD DanceExp;
	char Signature[MaxSignature]; //签名
};

struct AppellationInfo  //称号
{
	UINT Type = 0;
	UINT Level;
	UINT Difficulty;
	UINT MapId;
	UINT Value;
};
enum ServerType
{
	Game,
	Dance,
	Relax
};
typedef struct MapPool
{
	USHORT *MapID;
	UINT Size;
}MAPPOOL;

typedef struct PetShill {
	USHORT SkillID;
	USHORT SkillValue;
}PetSkill;

typedef struct PetItem
{
	UINT PetID;
	char PetName[17];
	USHORT Level;
	USHORT Status;
	USHORT StrengLevel;
	USHORT SkillID1;
	USHORT SkillValue1;
	USHORT SkillID2;
	USHORT SkillValue2;
	USHORT SkillID3;
	USHORT SkillValue3;
	PetSkill Skills[6];
	UINT NumSkills;
}PETITEM;

typedef struct TreasureAward
{
	UINT Seed;
	UINT ItemType;
	ItemInfo* AwardItems;
	UINT TreasureAwardSize;
}TREASUREAWARD;
typedef struct TreasureBox {
	TREASUREAWARD* TreasureAwards;
	int LuckyValue;
	UINT TreasureBoxSize;
	std::string Name;
	UINT BaoDiNum;
}TREASUREBOX;
TREASUREBOX* GetTreasureBox(long ID);

extern std::vector<std::string> g_newname;
//extern char* g_newname;

void LoadMapPool();
void LoadPetItem();
int LoadTreasureBox();
BOOL SendToClient(ClientNode* Client, short MsgID, const BYTE* Data, DWORD Length, short SrcID, char SrcFE, short DstID, short MsgType, char Encrypt = false);
void OnRecvFromClient(ClientNode* Client, USHORT MsgID, BYTE* Body, size_t BodyLen);
void OnFullReceive(ClientNode* Client, BYTE* Data, size_t Length);


void InitDirServer(const char* Name, UINT IP, USHORT TcpPort, USHORT UdpPort);
int GetServerType(int ServerID);


BOOL WritePlayerDBBaseInfo(BYTE*& p, UINT Uin, ClientNode* Client);
void WritePlayerGuildInfo(BYTE*& p, UINT Uin, ClientNode* Client);
UINT WriteEquipedItem(BYTE*& p, ClientNode* Client);
void WriteVisbleInfo(ClientNode* Client,BYTE*& p, UINT Uin, char SeatID, short PlayerID);
void RequestClientVerify_old(ClientNode* Client);
void RequestClientVerify(ClientNode* Client, BYTE* Body);

//封包
void RequestGetWorldInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetWorldInfo(ClientNode* Client, UINT ClientVersion, UINT MasterVersion, UINT SlaveVersion);
void RequestGetChatRoomList(ClientNode* Client, BYTE* Body, size_t BodyLen);

void Request_Beta87_ReqSelfHeadAndHeadShokInfo(ClientNode* Client, BYTE* Body);
void Beta87_ReqHeadAndHeadShokActiveItemCfg(ClientNode* Client, BYTE* Body);
void RequestGetCarTreasureNoSelfSelectCfg(ClientNode* Client, BYTE* Body);
void RequestGetCarTreasureNoSelfSelectAward(ClientNode* Client, BYTE* Body);
void Beta87_ReqHeadAndHeadShokAvatarCfg(ClientNode* Client, BYTE* Body);

void RequestRegister2(ClientNode* Client, BYTE* Body, size_t BodyLen);


void RequestLogin(ClientNode* Client, BYTE* Body, size_t BodyLen);

void RequestLogout(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseLogout(ClientNode* Client);

void NotifyLoginMoreInfo(ClientNode* Client, UINT ItemNum, ItemInfo* Items, bool HasNext);

#include "Room.h"


void RequestHello(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseHello(ClientNode* Client, UINT Uin, UINT Time);

void RequestPrepareReady(ClientNode* Client, BYTE* Body, size_t BodyLen);

void NotifyKartPhysParam(ClientNode* Client, ClientNode* Player[]);
void NotifyRaceBegin(ClientNode* Client);

void RequestReportCurrentInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);

void NotifyCountDown(ClientNode* Client, UINT WinnerUin, bool WinnerNewRecord, UINT FinTime);
void NotifyRaceShow(ClientNode* Client);


void NotifyClientAddItem1(ClientNode* Client, UINT ItemNum, ItemInfo* Items);
void RequestChangeItemStatus(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeItemStatus(ClientNode* Client, USHORT ItemNum, ItemStatus* ItemStatus);
void RequestGetLicenseInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetLicenseInfo(ClientNode* Client);

void RequestGetSystemTaskList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetSystemTaskList(ClientNode* Client, UINT TaskVersion);

void RequestChangeGender(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeGender(ClientNode* Client, BYTE NewGender, BYTE UseType);

void RequestSkipFreshTask(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseSkipFreshTask(ClientNode* Client);

void RequestStartShadowChallenge(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseStartShadowChallenge(ClientNode* Client);
void RequestEndShadowChallenge(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseEndShadowChallenge(ClientNode* Client, int ResultID);

void RequestFishLogin(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseFishLogin(ClientNode* Client);

void RequestGetPlayerEventCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetPlayerEventCfg(ClientNode* Client);
void RequestGetPlayerEvent(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetPlayerEvent(ClientNode* Client, BYTE TargetType, BYTE TimeType);

void NotifyMsgBox(ClientNode* Client);


void RequestTransferByTCP(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestTransferByTCPA(ClientNode* Client, BYTE* Body, size_t BodyLen);

void NotifyTranferByTCP(ClientNode* Client, UINT SrcUin, USHORT SrcPlayerID, int Seq, BYTE* Buff, int Bufflen);

void RequestGetTaskList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetTaskList(ClientNode* Client);

void RequestUseProp2(ClientNode* Client, BYTE* Body, size_t BodyLen);

void RequestChangeModel(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeModel(ClientNode* Client, BYTE NewModel);
void NotifyChangeModel(ClientNode* Client, UINT Uin, BYTE NewModel);

void NotifyClientVipFlag(ClientNode* Client);

void NotifySvrConfig(ClientNode* Client);
void NotifySvrConfig2(ClientNode* Client);
void NotifySvrConfig3(ClientNode* Client);
void ResponseStartTimerChallenge2(ClientNode* Client);





void RequestChangeUdpState(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestTransferUDPOK(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseTransferUDPOK(ClientNode* Client);

void RequestInlaySkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseInlaySkillStone(ClientNode* Client, int KartID, int StoneGrooveID, int SkillStoneID);

void RequestGetProp(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetProp(ClientNode* Client);

void NotifySpeed2Cfg(ClientNode* Client);

void RequestKartRefitInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseKartRefitInfo(ClientNode* Client, UINT ItemNum, KartRefitItemInfo* Items, bool HasMoreInfo);

void RequestNewGetFriendList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseNewGetFriendList(ClientNode* Client);

void RequestFizzInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseFizzInfo(ClientNode* Client);

void RequestGetShoppingCarItemList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetShoppingCarItemList(ClientNode* Client);

void RequestReplayOperate(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseReplayOperate(ClientNode* Client, UCHAR Cmd);

void RequestGetKeyTranslateInfoNew(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetKeyTranslateInfoNew(ClientNode* Client);


void RequestGetMaster(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetMaster(ClientNode* Client);

void RequestSSCOpenStatus(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseSSCOpenStatus(ClientNode* Client);

void RequestSwitchInterface(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseSwitchInterface(ClientNode* Client);

void RequestSecondGetKartRefitLimitCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseSecondGetKartRefitLimitCfg(ClientNode* Client);

void RequestGetPrivilegeIntroInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetPrivilegeIntroInfo(ClientNode* Client);

void RequestGetActivityCenterInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetActivityCenterInfo(ClientNode* Client);

void NotifyTopUIItemInfo(ClientNode* Client);
void NotifyTopUIItemInfoNew(ClientNode* Client);
void NotifyRedPointInfo(ClientNode* Client);

void RequestGetRandomTask(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetRandomTask(ClientNode* Client);

void RequestGetItemTimeLimtCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponsetGetItemTimeLimtCfg(ClientNode* Client, UINT UpdateTime);

void RequestGetShapeRefitCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetShapeRefitCfg(ClientNode* Client);
void ResponseGetShapeRefitCfgTest(ClientNode* Client);

void RequestWeRelayCommonCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseWeRelayCommonCfg(ClientNode* Client);

void RequestC2GSign3Operate(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseC2GSign3Operate(ClientNode* Client, UCHAR OperateType);

void NotifyClientAddItem(ClientNode* Client, UINT ItemNum, ItemInfo* Items);
void ResponseRegister(ClientNode* Client, const char* Nickname, BYTE  Gender, BYTE Country, UINT ItemNum, ItemInfo* Items);
void NotifyUpdateKartSkillStoneInfo(ClientNode* Client, int KartID);
void ResponseChooseAwardForDailyExtract(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestDeleteOneItem(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseDeleteOneItem(ClientNode* Client, int ItemID);
void ResponseDailyExtractInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetDailyExtractShowInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestRefitKart(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseRefitKart(ClientNode* Client, int KartItemId, const char* Reason, short inc_SJetWeight, short inc_AccuWeight, short inc_JetWeight, short inc_WWeight, short inc_SpeedWeight, short inc_AntiCollisionWeight);
void RequestHyperSpaceJumboGetCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseHyperSpaceJumboGetCfg(ClientNode* Client, UCHAR CfgType);

void RequestTimerChallenge2ndMoreHallInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseTimerChallenge2ndMoreHallInfo(ClientNode* Client);
void ResponseGetCommonBoxAward(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestPreGetCommonBoxAward(ClientNode* Client, BOOL HasMore, USHORT Type, ItemInfo* MiracleItems, char MiracleItemNum);
void ResponsePreGetCommonBoxAward(ClientNode* Client, UINT Uin, int AwardIdx, USHORT Type, int PosKey, int Cnum);

void RequestAddToMatchQueue(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseAddToMatchQueue(ClientNode* Client, USHORT matchQueueType);

void NotifyMatchResult(ClientNode* Client, USHORT matchQueueType);





void ResponseChangeOBState(ClientNode* Client, BOOL OBState);
void NotifyChangeOBState(ClientNode* Client, BOOL OBState, UINT Uin);

void RequestLeaveGame(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseLeaveGame(ClientNode* Client);

void RequestModifyPlayerSignature(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseModifyPlayerSignature(ClientNode* Client, char* Signature);

void RequestFindPlayerByQQ(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseFindPlayerByQQ(ClientNode* Client, UINT DstUin, char* NickName, UINT DstNobleID);


void RequestGetAchieveList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetAchieveList(ClientNode* Client, UINT DstUin);

void NotifyRandRoomNameList(ClientNode* Client);

void NotifyTopListDesc(ClientNode* Client);
void RequestTopList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseTopList(ClientNode* Client, USHORT ID, UCHAR Type);
void ResponseGetCommonBoxAward2(ClientNode* Client, BYTE* Body, size_t BodyLen);
void NotifyUseItemResult(ClientNode* Client, int ItemID, int UseItemNum, int CurrentItemNum);
void RequestRankedMatchDoBanMap(ClientNode* Client, BYTE* Body, size_t BodyLen);

#include "Room.h"
#include "Dance.h"
#include "Outdoor.h"

void RequestBuyCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseBuyCommodity(ClientNode* Client, UINT Uin, UINT Time, const char* Reason, int BuyCount, ShoppingCar* aShoppingCar);
char* myutf8trans(char* utf8str);
//GB2312到UTF-8的转换
char* G2U(const char* gb2312);
void NotifyChangeItemStatus(ClientNode* Client, ClientNode* MyClient, USHORT ItemNum, ItemStatus* ItemStatus);
void PrintfBody(ClientNode* Client, USHORT MsgID, BYTE* Body, size_t BodyLen);
void ResponseSkinChange(ClientNode* Client, int KartItemId, int SkinItemId, int karthead, int kartail, int karflank, int kartire);
#include<deque>
#include <mutex>
#include<map>
#include "sqlite/sqlite3.h"
#include<unordered_map>
#include <stdio.h>
typedef struct MatchQueue {
	ClientNode* Players[99];
	UINT CurrentPlayerNums;
}MATCHQUEUE;
void RequestCancelMatch(ClientNode* Client);

typedef struct CREFITITEMCFG //进阶改装配件信息
{
	UINT ItemID;
	UCHAR ItemType;
	UCHAR ItemWeightLevel;
	WORD Value;
	UINT FragmentItemID;
	UINT FragmentNumToOneItem;
	WORD IsItemOpen;
} *LPCREFITITEMCFG;
const static CREFITITEMCFG RefitItemCfg[] =
{
	/*
		ItemID 进阶改装配件ID
		ItemType	改装道具类型 5=推进 6=离合 7=平衡
		ItemWeightLevel	道具重量值	1=普通 2=精良	3=极致
		Value			改装增加值
		FragmentItemID	碎片道具ID
		FragmentNumToOneItem	碎片数量
		IsItemOpen 是否启用
	*/
	{65025, 5, 1, 1, 65037, 100, 1},
	{65026, 5, 2, 1, 65038, 100, 1},
	{65027, 5, 3, 1, 65039, 100, 1},
	{65028, 6, 1, 1, 65040, 100, 1},
	{65029, 6, 2, 1, 65041, 100, 1},
	{65030, 6, 3, 1, 65042, 100, 1},
	{65031, 7, 1, 1, 65043, 100, 1},
	{65032, 7, 2, 1, 65044, 100, 1},
	{65033, 7, 3, 1, 65045, 100, 1},
	{65034, 5, 1, -1, 0, 0, 1},
	{65035, 6, 1, -1, 0, 0, 1},
	{65036, 7, 1, -1, 0, 0, 1},
};


#include<random>

struct SUPERPROP {
	int ItemID;
	int GetNum;
};
extern void NotifyUseItemResult2(ClientNode* Client, int ItemID, int UseItemNum);
extern BOOL isDBtHasItem(ClientNode* Client, int ItemID, int count);
int64_t GetSysTimeMicros();
void formatTimeStamp(long long microTimestamp, char* temp);
void NotifyClientUpdateMoneyExp(ClientNode* Client);

extern void RequestEnter3DRoom(ClientNode* Client);
extern void NotifyChangeRoomOwner(ClientNode* Client, RoomNode* Room);


typedef struct AdvancedProp {
	UINT PropID;
	UINT Add;
}ADVCANCEDPROP;
typedef struct AdvancedCfg
{
	ADVCANCEDPROP* AdvancedProp;
	UCHAR Size;
}ADVANCEDCFG;
struct AuctionItemInfo
{
	UINT ItemID;
	int ItemNum;
	int AvailPeriod;
	int StartingPrice;
	int IncreasePrice;
	UCHAR CommodityId;
	std::string Time;
};
typedef struct MagicHousecfg {
	ItemInfo* MagicHouseItems;
	int Num;
}MagicHousecfg;
typedef struct MagicHouse2 {
	UINT MagicHouseItemID;
	UINT MagicHouseNum;
	std::string MagicHouseItemName;
}MagicHouse2;
typedef struct MagicLampLight {
	UINT LightItemID;
	UINT LightNum1;
	UINT LightNum2;
	UINT LightNum3;
	std::string LightItemName;
}MagicLampLight;
typedef struct MagicCup {
	UINT CupItemID;
	UINT CupNum1;
	UINT CupNum2;
	UINT CupNum3;
	std::string CupItemName;
}MagicCup;
typedef struct CarTreasure2 {
	UINT CarTreasureItemID;
	UINT CarTreasureNum1;
	UINT CarTreasureNum2;
	std::string CarTreasureItemName;
}CarTreasure2;
struct AuctionCfg
{
	char Open;
	int AuctionItemNum;
	AuctionItemInfo* AuctionItems;
	std::string Content;
};

typedef struct MiracleCfg {
	ItemInfo* MiracleItems;
	int Num;
}MIRACLECFG;

extern void NotifyKickPlayer(ClientNode* Client, const char* Reason, UINT KickType);
void NotifyBugletTalk(ClientNode* Client, const char* Content, short clength, char BugletType);
extern void gen_randomcdk(char* s, const int len);
extern std::mutex KeysMutex;
extern std::map<long, char*> Keys;
extern char* GetKey(long Uin);
void CheckDupUser(UINT Uin, ClientNode* Client);

extern void DisConnectUser(char* dstip, UINT ConnIDUin);
void RequestUseItem(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetGuildList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGuildDetail(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestCreateGuild(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestApplyJoinGuild(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestReplyJoinGuild(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestRemoveMember(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestFindGuild(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestSaveShapeRefitNew(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseSaveShapeRefitNew(ClientNode* Client, CONST UINT KartID, CONST UINT ShapeSuitID);
void NotifyChangeSuitItemStatus(ClientNode* Client, CONST UINT ShapeSuitID, CONST UINT KartID);
void ResponseShapeLegendOperate_OpType_0(ClientNode* Client);
void ResponseShapeLegendOperate_OpType_2(ClientNode* Client, CONST UINT ShapeID, CONST UINT NewShowChoice);
void ResponseShapeLegendOperate_OpType_Level(ClientNode* Client, CONST UINT ShapeID, CONST UINT NewShowChoice, CONST  UINT KartID, CONST  UINT ShapeSuitID);
void ResponseShapeLegendOperate_OpType_3(ClientNode* Client, CONST UINT ShapeID);
void RequestRankedMatchTopRaceOpt(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseRankedMatchTopRaceOpt(ClientNode* Client, short OptType, UINT Para0);
void PlayerDB_SetRankedInfo(ClientNode* Client);
void NotifyChangeItemStatus2(ClientNode* Client, UINT Uin, USHORT ItemNum, ItemStatus* ItemStatus);
void NotifyEncryptedMsg(ClientNode* Client);
void LoadKartConfig(void* param);
void NotifyPetStrengCfgInfo(ClientNode* Client); //20100
void NotifyPetHuanHuaCfgInfo(ClientNode* Client); //24073

void RequestGetAuctionCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetCurAuctionInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetAuctionList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetParticipateAuction(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestBidAuctionCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestPayAuctionCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetSingleAuctionInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestAddToTeamMatchQueue(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGameLogicCommonReport(ClientNode* Client, BYTE* Body, size_t BodyLen);
void Request_Power_GetStatus(ClientNode* Client, BYTE* Body);
void LoadUserAuthorityConfig();
void ResponseC2SReceiveTimesExperience(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseC2SGetTimesExperienceInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseC2SFrostThawTimesExperience(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetWizardHomeBaseInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetWizardHomeBaseInfo(ClientNode* Client);
//城邦
void RequestC2GCheckWonderLandName(ClientNode* Client, BYTE* Body, size_t BodyLen); // 895
void ResponseC2GCheckWonderLandName(ClientNode* Client);							// 895
void RequestC2GCreateWonderLand(ClientNode* Client, BYTE* Body, size_t BodyLen);	// 881
void ResponseC2GCreateWonderLand(ClientNode* Client, char* WonderLandName);			// 881
//车神
void RequestUpdateCustomMapList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseUpdateCustomMapList(ClientNode* Client);
//魔法阵
void ResponseMagicHouseCallOn(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetExchangeShopInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseDoShopExchange(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetMagicHouseInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);			 //24470
void RequestC2GGetPlayerStatus(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseC2GGetPlayerStatus(ClientNode* Client, USHORT Num, ItemStatus* aItemStatus);
char* ResponseOnlinePlayerList();
void ResponseRankedMatchPersonalPanelInfo(ClientNode* Client);
void RequestRankedMatchPersonalPanelInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseRankedMatchPersonalPanelInfo(ClientNode* Client);
void RequestRankedMatchPersonalPanelInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestWearAppellation(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseWearAppellation(ClientNode* Client, UCHAR Type);
void RequestUnwearAppellation(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseUnwearAppellation(ClientNode* Client, UCHAR Type);
void NotifyAppellationList(ClientNode* Client);
void NotifyChangeItemStatus3(ClientNode* Client, ClientNode* MyClient);
void MyRequestChangepassword(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestDropRandomNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetAchieveList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetAchieveList(ClientNode* Client, UINT DstUin);
void RequestBattleRecord(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestBattleRecordOne(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseBattleRecordOne(ClientNode* Client, UINT Recordid);
NOINLINE void Request_Beta87_ReqOpHeadAndHeadShok(ClientNode* Client, BYTE* Body);
NOINLINE void Request_Beta87_ReqOpHeadAndHeadShok(ClientNode* Client, BYTE* Body);
NOINLINE void Request_Beta87_ReqSetOrUnSetUseQQHead(ClientNode* Client, BYTE* Body);
NOINLINE void Request_Beta87_ReqBatchHeadAndHeadShokInfo(ClientNode* Client, BYTE* Body);
NOINLINE void Request_Beta87_ReqGetQQUrlHead(ClientNode* Client, BYTE* Body);
void convertTimeStamp2TimeStr(time_t timeStamp, char* temp);
void NotifyBroadcast17();
void NotifyBroadcast18();
void NotifyTalk5(ClientNode* Client, ClientNode* RoomClient, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content);