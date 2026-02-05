#include "Message.h"
#include "Database.h"
#include "LegendShape.h"
#include<stdlib.h>
#include <string>
#include <malloc.h>
#include<memory>
#include "Item.h"
#include "oicq/tea.h"
#include "yaml-cpp/yaml.h"
#include "ConmData.h"
#include <iostream>
#include <shared_mutex>
#include "z_debug.h"
#include <filesystem>
#include <yaml-cpp/yaml.h>;
#ifdef _DEBUG
#define DEBUG
#endif
extern int itemidnumber;
extern MagicLampLight* MagicLampLight1;
extern MagicCup* MagicCup1;
extern MagicHouse2* MagicHouse4;
extern CarTreasure2* CarTreasure1;
extern UINT CostExchangeItemID;
//#include "ConmData.h"
extern sqlite3* PlayerDB;
extern std::string GetItemName(UINT ItemID);
std::map<UINT, UINT> UinProcess;
BYTE StartTimerChallenge2[1024] = { 0 };
extern CarTreasure* CarTreasures;
std::set<int> AdminUinList;
extern DWORD WINAPI SetGameTime(PVOID Client);
std::set<int> NotKickUinList;
std::set<int> GetItemUinList;
std::set<int> PopMessageUinList;
std::set<int>JSQX;
//extern DWORD WINAPI OnSingleOver(PVOID Client);
//extern DWORD WINAPI OnSingleJump(PVOID Client);
extern std::map<long, ClientNode*> Clients;
extern void ResponseGetSuperN2O(ClientNode* Client);
extern void ResponseGetSuperN2O2(ClientNode* Client);
extern void StartSingleGame(ClientNode* Client, BYTE* Body);
extern DWORD WINAPI myThreadFunction(LPVOID lpParam);
extern DWORD WINAPI OnSingleJump(PVOID Client);
extern void ResponsePointChallengeOpenMainBoard(ClientNode* Client);
extern std::set<int> YXBJ;
extern std::set<int> liushizhen;
//template <typename T>
//T z_get(BYTE* b) {
//	return *(T*)(b);
//}
//template <typename T>
//void z_set(BYTE* b, T val) {
//	*(T*)(b) = val;
//}
YAML::Node ShapeRefitCfg = YAML::LoadFile(".\\Config\\ShapeRefitCfg.yml");
void virtualsend(ClientNode* Client, ItemInfo* Items, short count, UINT itemid);
void RequestGetSuperN2O(BYTE* Body, ClientNode* Client);
void MyRequestGetUin(ClientNode* Client, BYTE* Body, size_t BodyLen);
void MyRequestRegister(ClientNode* Client, BYTE* Body, size_t BodyLen);
void PrintfBody(ClientNode* Client, USHORT MsgID, BYTE* Body, size_t BodyLen);
void virtualsend(ClientNode* Client, ItemInfo* Items, short count, UINT itemid);
void changekartskin(BYTE* Body, USHORT MsgID, size_t BodyLen, ClientNode* Client);
void RequestDoBagItemShowOperate(ClientNode* Client, BYTE* Body, size_t BodyLen);
ItemInfo* GetRandItem(ClientNode* Client, UINT Itemid, short count);
std::map<UINT, ItemName*> PremiumNames; //极品道具名称配置
//extern std::map<UINT, ItemName*> PremiumNames; //极品道具名称
extern std::map<UINT, AppellationInfo*> Appellations; // 称号配置
UINT GetRandMap(short MapID);
void ResponseGetQuickRaceTimeRandMap(ClientNode* Client);
extern void ResponseStartBorderGame(ClientNode* Client, USHORT matchQueueType, UINT MapID);
extern void ResponseStartRankedGame(ClientNode* Client, USHORT matchQueueType, UINT MapID);
char registerflag = 1;
char propflag = 1;
char UnlockFPS = 1;
extern char TransferModel;//0 udp 1 tcp
extern void RequestChangeIdentity(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern void ResponseReportCurrentOpt(ClientNode* Client);
extern int begin_time;
extern int end_time;
extern ClientNode* GetClient(long Uin);
extern void NotifyBorderGameCondition(ClientNode* Client);
extern void ResponseGetRankedMatchShowInfo(ClientNode* Client);
extern void ResponseGetNewHandCritBoxAwardCfg(UINT ItemId, ClientNode* Client);

void RequestReportSkillStoneTakeEffect(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestAddFriend(ClientNode* Client, BYTE* Body, size_t BodyLen);
void AckBeAddedAsFriend(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestEngage(ClientNode* Client, BYTE* Body, size_t BodyLen);
void AckBeEngaged(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestCancelEngage(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern void RequestGetGroupFriendBaseInfo(ClientNode* Client);
void RequestAddCharm(ClientNode* Client, UINT ItemID, UINT count);
extern void ResponseGetGroupFriendBaseInfo(ClientNode* Client, UINT Uin, char* newname);
void RequestInvitePlayer(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseQuickRPC(ClientNode* Client, UINT Uin, UINT Time, UINT Temp);
void ResponseQuickRPC2(ClientNode* Client, UINT Uin, UINT Time, UINT Temp);
extern void RequestC2SSearchKartAltas(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestQuickRPC(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestQuickRPCABCD(ClientNode* Client, BYTE* Body, size_t BodyLen);

void RequestChangeOBState(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern void RequestC2SGetKartAltasConfig(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern void NotifyTaskAward(ClientNode* Client, UINT TaskID);
void RequestCancelMatch(ClientNode* Client);
extern void RequestShapeLegendOperate(ClientNode* Client, BYTE* Body, size_t BodyLen);
MAPPOOL* AllMap = NULL, * BorderMap = NULL, * EventMap = NULL, * RankMap = NULL;
std::unordered_map<long, PETITEM*> PetItems;//hashmap
int TopLevel = 0;
std::unordered_map<long, TREASUREBOX*> TreasureBoxs;//hashmap
TREASUREBOX* GameEndBox = NULL;
std::shared_mutex  RefitDataMutex; //
extern sqlite3* PlayerDB3;
//extern MATCHQUEUE RankedMatchQueue;
//extern MATCHQUEUE BorderMatchQueue;
extern std::deque<ClientNode*> RankedMatchQueue;
extern std::deque<ClientNode*> BorderMatchQueue;
extern std::recursive_mutex RankedQueueMutex;
extern std::recursive_mutex BorderQueueMutex;
extern void ResponseStartQuickMatchGame(ClientNode* Client, USHORT matchQueueType, UINT MapID);
extern void RequestEnterMatchRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestCheckName(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestRemoveSkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestCompositeSkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestRandomOneNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestReplaceNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestSecondRefitKart(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetWareHouseStatus(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetWareHouseItemList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestDoWareHouseOperation(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestDoWareHouseOperationBatch(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestRemoveSkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern int StoneLvSeed[3];
extern int Rankset[2];
extern int Borderset[2];
extern int LuckyLimit;
void RequestGetPwdRedEnvelopeContent(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestSendPwdRedEnvelope(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseOpenBox(ClientNode* Client, int TreasureBoxID, ItemInfo* aItemStatus, int itemNum, int ItemIDNum, int getNum, int getAvailPeriod);

extern sqlite3* CdkDB;
void RequestCheckName(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestBatchDeleteItem(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetShortCutSet(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetMagicLampCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestMagicLampLightOn(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetCfgFile(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern int MagicLamp[2];
void RequestGetLoveBabyInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestChangeLoverBabyEquipStatus(ClientNode* Client, BYTE* Body, size_t BodyLen);
extern void NotifyClientLoveBabyInfoWhenLogIn(ClientNode* Client);
void RequestDanceGetRoomList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestDanceEnterRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetMagicCupCfg(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetTempBoxItemInfo(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestMagicCupGetAward(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestMagicCupExchangePiece(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestGetCommonBoxAward(ClientNode* Client, BYTE* Body, size_t BodyLen);
void MyResponseQuickRPC(ClientNode* Client, BYTE* Msg, size_t MsgLen);

extern std::map<UINT, std::vector<CarTreasureInfo*>> CommonBoxAwards;

extern MIRACLECFG* MiracleCfg;
extern int MagicCupExchange[7];
extern ClientNode Sys;
extern std::recursive_mutex ClientMutex;
std::string qqurl = "https://q.qlogo.cn/headimg_dl?dst_uin=QQ号&spec=100&img_type=1";
static unsigned char acBeta87_ReqHeadAndHeadShokAvatarCfg[] = {
  0x00, 0x0D, 0x59, 0xFF, 0x5C, 0xC6, 0x65, 0xEF, 0x91, 0xDE, 0x00, 0x00, 0x00, 0x12, 0x87, 0x12, 0x83, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73, 0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xC0, 0x5D, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF9, 0xFD, 0x00, 0x00, 0x12, 0x4E, 0xFA, 0x0F, 0x6D, 0x5F, 0x73, 0x74, 0x48, 0x65, 0x61, 0x64,
  0x53, 0x68, 0x6F, 0x6B, 0x43, 0x66, 0x67, 0xFD, 0x00, 0x00, 0x0B, 0x78, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0x71, 0xFA, 0x16, 0x6D, 0x5F, 0x63, 0x68, 0x41, 0x63, 0x71, 0x75, 0x69, 0x73, 0x69, 0x74,
  0x69, 0x6F, 0x6E, 0x43, 0x68, 0x61, 0x6E, 0x6E, 0x65, 0x6C, 0xFA, 0x00, 0xFA, 0x0C, 0x6D, 0x5F, 0x75, 0x63, 0x68, 0x44, 0x65, 0x66, 0x61, 0x75, 0x6C, 0x74, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x08, 0x6D, 0x5F, 0x63,
  0x68, 0x44, 0x65, 0x73, 0x63, 0xFB, 0x02, 0xFA, 0x0B, 0x6D, 0x5F, 0x75, 0x73, 0x68, 0x48, 0x65, 0x61, 0x64, 0x49, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x0C, 0x6D, 0x5F, 0x63, 0x68, 0x48, 0x65, 0x61, 0x64, 0x4E,
  0x61, 0x6D, 0x65, 0xFA, 0x0E, 0xC8, 0xA1, 0xCF, 0xFB, 0xD7, 0xB0, 0xB1, 0xB8, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x7A, 0xFB, 0x01, 0xFA, 0x10, 0x31, 0x36, 0xD6,
  0xDC, 0xC4, 0xEA, 0xC7, 0xEC, 0xBB, 0xEE, 0xB6, 0xAF, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x3C, 0xB7, 0xDB, 0xD7, 0xCF, 0xB0, 0xAE, 0xD0, 0xC4, 0xD3, 0xDA, 0xB6, 0xA5,
  0xB6, 0xCB, 0xC9, 0xC1, 0xCB, 0xB8, 0xA3, 0xAC, 0xD2, 0xFD, 0xC8, 0xCB, 0xD7, 0xA2, 0xC4, 0xBF, 0xA3, 0xAC, 0xC8, 0xFC, 0xB2, 0xA9, 0xC5, 0xF3, 0xBF, 0xCB, 0xB7, 0xE7, 0xB5, 0xC4, 0xBB, 0xC3, 0xB2, 0xCA, 0xD4, 0xB2, 0xBB, 0xB7, 0xD4, 0xF6,
  0xCC, 0xED, 0xBB, 0xEE, 0xC1, 0xA6, 0xA3, 0xA1, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x06, 0xFA, 0x0C, 0x31, 0x36, 0xD6, 0xDC, 0xC4, 0xEA, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x08, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x86, 0xFB, 0x01, 0xFA, 0x12, 0xB2, 0xCE, 0xD3, 0xEB, 0xCD, 0xBF, 0xC4, 0xA8, 0xB4, 0xF3, 0xC2, 0xD2, 0xB6, 0xB7, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFB, 0x04, 0xFA, 0x42, 0xD1, 0xA4, 0xC0, 0xC3, 0xB5, 0xC4, 0xC9, 0xAB, 0xB2, 0xCA, 0xB2, 0xBB, 0xBE, 0xAD, 0xD2, 0xE2, 0xBD, 0xBB, 0xC8, 0xDA, 0xA3, 0xAC, 0xBF, 0xB4, 0xCB, 0xC6, 0xCB, 0xE6, 0xD2, 0xE2, 0xA3, 0xAC, 0xCA, 0xB5,
  0xD4, 0xF2, 0xB3, 0xE4, 0xC2, 0xFA, 0xD2, 0xD5, 0xCA, 0xF5, 0xB8, 0xD0, 0xA3, 0xAC, 0xC7, 0xE0, 0xB4, 0xBA, 0xC6, 0xF8, 0xCF, 0xA2, 0xC6, 0xCB, 0xC3, 0xE6, 0xB6, 0xF8, 0xC0, 0xB4, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x10, 0x40, 0xFB, 0x06, 0xFA, 0x10, 0xCD, 0xBF, 0xC4, 0xA8, 0xB4, 0xF3, 0xC2, 0xD2, 0xB6, 0xB7, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x84, 0xFB, 0x01, 0xFA,
  0x10, 0xE1, 0xDB, 0xB7, 0xE5, 0xC8, 0xFC, 0xBC, 0xBE, 0xBD, 0xE1, 0xCB, 0xE3, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x46, 0xEE, 0xD1, 0xD2, 0xF8, 0xC6, 0xB4, 0xBD, 0xD3,
  0xB4, 0xBF, 0xBD, 0xF0, 0xCD, 0xE2, 0xBF, 0xF2, 0xD5, 0xC3, 0xCF, 0xD4, 0xBB, 0xFA, 0xD0, 0xB5, 0xB8, 0xD0, 0xA3, 0xAC, 0xBA, 0xC3, 0xCB, 0xC6, 0xCD, 0xF5, 0xD5, 0xDF, 0xB5, 0xC7, 0xC1, 0xD9, 0xA3, 0xAC, 0xC1, 0xA2, 0xD3, 0xDA, 0xBC, 0xAB,
  0xCB, 0xD9, 0xD6, 0xAE, 0xE1, 0xDB, 0xA3, 0xAC, 0xB8, 0xFC, 0xCF, 0xD4, 0xD7, 0xF0, 0xB9, 0xF3, 0xB0, 0xD4, 0xC6, 0xF8, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFB, 0x06, 0xFA, 0x0C, 0xE1, 0xDB, 0xB7,
  0xE5, 0xC8, 0xFC, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xBC, 0xFB, 0x06, 0xFA, 0x0E, 0xC1, 0xFA, 0xD6, 0xAE, 0xB4, 0xAB, 0xC8, 0xCB, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF,
  0xF2, 0xFB, 0x01, 0xFA, 0x10, 0xB2, 0xCE, 0xD3, 0xEB, 0xB3, 0xB5, 0xCD, 0xF5, 0xCA, 0xD6, 0xB2, 0xE1, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x4E, 0xBA, 0xEC, 0xC9, 0xAB,
  0xC1, 0xFA, 0xCD, 0xB7, 0xCD, 0xFE, 0xC3, 0xCD, 0xCE, 0xDE, 0xB1, 0xC8, 0xA3, 0xAC, 0xC1, 0xFA, 0xC4, 0xBF, 0xC8, 0xE7, 0xD6, 0xE9, 0xCB, 0xC6, 0xD3, 0xF1, 0xA3, 0xAC, 0xCB, 0xE6, 0xB7, 0xE7, 0xC6, 0xAE, 0xB7, 0xC9, 0xB5, 0xC4, 0xBD, 0xF0,
  0xF7, 0xEB, 0xCF, 0xF3, 0xD5, 0xF7, 0xD5, 0xF4, 0xD5, 0xF4, 0xC8, 0xD5, 0xC9, 0xCF, 0xA3, 0xAC, 0xBC, 0xE1, 0xB6, 0xA8, 0xCA, 0xD8, 0xBB, 0xA4, 0xE3, 0xF3, 0xE3, 0xF3, 0xBB, 0xAA, 0xCF, 0xC4, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x18, 0x40, 0xFA, 0x15, 0x6D, 0x5F, 0x69, 0x4E, 0x65, 0x65, 0x64, 0x42, 0x65, 0x6C, 0x6F, 0x6E, 0x67, 0x49, 0x74, 0x65, 0x6D, 0x4C, 0x69, 0x73, 0x74, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x20, 0x80, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xA1, 0xFB, 0x06, 0xFA, 0x0E, 0xC7, 0xE0, 0xC1, 0xFA, 0xD5, 0xBC, 0xD0, 0xC7, 0xCD, 0xB7, 0xCF,
  0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFA, 0x10, 0xB2, 0xCE, 0xD3, 0xEB, 0xC9, 0xBD, 0xBA, 0xA3, 0xC9, 0xF1, 0xC1, 0xFA, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x48, 0xCC, 0xEC,
  0xB5, 0xD8, 0xD6, 0xAE, 0xC1, 0xE9, 0xBB, 0xE3, 0xBE, 0xDB, 0xA3, 0xAC, 0xC9, 0xF1, 0xC4, 0xBE, 0xD6, 0xF0, 0xBD, 0xA5, 0xC9, 0xFA, 0xB3, 0xA4, 0xA3, 0xAC, 0xB7, 0xE7, 0xD4, 0xC6, 0xB1, 0xE4, 0xBB, 0xC3, 0xA3, 0xAC, 0xC0, 0xD7, 0xB5, 0xE7,
  0xBD, 0xBB, 0xD6, 0xAF, 0xA3, 0xAC, 0xC9, 0xF1, 0xC1, 0xA6, 0xB9, 0xE0, 0xD7, 0xA2, 0xA3, 0xAC, 0xC9, 0xF1, 0xC1, 0xFA, 0xB5, 0xAE, 0xD3, 0xDA, 0xC9, 0xBD, 0xC1, 0xD6, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C,
  0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x8B,
  0xFB, 0x06, 0xFA, 0x0E, 0xD6, 0xF2, 0xC1, 0xFA, 0xC5, 0xAA, 0xD1, 0xE6, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFB, 0x16, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x42, 0xB3, 0xE3, 0xD1,
  0xE6, 0xD4, 0xDA, 0xC9, 0xF1, 0xC1, 0xA6, 0xB5, 0xC4, 0xBD, 0xBD, 0xB9, 0xE0, 0xCF, 0xC2, 0xCF, 0xD6, 0xB3, 0xF6, 0xC1, 0xFA, 0xD0, 0xCE, 0xA3, 0xAC, 0xD0, 0xD7, 0xC3, 0xCD, 0xB7, 0xC7, 0xB3, 0xA3, 0xA3, 0xAC, 0xD3, 0xC4, 0xC9, 0xAB, 0xD1,
  0xE6, 0xBB, 0xF0, 0xD2, 0xFE, 0xD2, 0xFE, 0xC8, 0xBC, 0xC9, 0xD5, 0xA3, 0xAC, 0xCE, 0xAA, 0xD6, 0xAE, 0xD0, 0xEE, 0xC1, 0xA6, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00,
  0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x8B, 0xFB, 0x06, 0xFA, 0x0E, 0xD3, 0xA6, 0xC1,
  0xFA, 0xD4, 0xA6, 0xB7, 0xE7, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFB, 0x16, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x42, 0xB7, 0xE7, 0xC6, 0xF0, 0xD4, 0xC6, 0xD3, 0xBF, 0xA3, 0xAC,
  0xD1, 0xB8, 0xCB, 0xD9, 0xBB, 0xE3, 0xBE, 0xDB, 0xD2, 0xBB, 0xB4, 0xA6, 0xBB, 0xC3, 0xD7, 0xF7, 0xC1, 0xFA, 0xD0, 0xCE, 0xA3, 0xAC, 0xD4, 0xCC, 0xBA, 0xAC, 0xC6, 0xE4, 0xD6, 0xD0, 0xB5, 0xC4, 0xC9, 0xF1, 0xC1, 0xA6, 0xD5, 0xA7, 0xCF, 0xD6,
  0xA3, 0xAC, 0xCF, 0xC6, 0xC6, 0xF0, 0xEC, 0xAB, 0xB7, 0xE7, 0xCB, 0xC6, 0xD1, 0xE6, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x87, 0xFB, 0x06, 0xFA, 0x0E, 0xB1, 0xF9, 0xD2, 0xC4, 0xCC, 0xA4, 0xC0, 0xCB, 0xCD, 0xB7,
  0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFB, 0x16, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x3E, 0xC0, 0xCB, 0xCC, 0xCE, 0xB7, 0xAD, 0xD3, 0xBF, 0xB3, 0xCA, 0xCF, 0xD6, 0xD2, 0xBB, 0xC6, 0xAC, 0xCF,
  0xE9, 0xC8, 0xF0, 0xD6, 0xAE, 0xCF, 0xF3, 0xA3, 0xAC, 0xC9, 0xF1, 0xC1, 0xFA, 0xE5, 0xDB, 0xD3, 0xCE, 0xC6, 0xE4, 0xD6, 0xD0, 0xCF, 0xC6, 0xC6, 0xF0, 0xB2, 0xE3, 0xB2, 0xE3, 0xC0, 0xCB, 0xBB, 0xA8, 0xA3, 0xAC, 0xBB, 0xDD, 0xD4, 0xF3, 0xCD,
  0xF2, 0xCE, 0xEF, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00,
  0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x9D, 0xFB, 0x06, 0xFA, 0x0E, 0xBC, 0xAB, 0xD0, 0xC7, 0xC4, 0xBE, 0xC0, 0xBC, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFA, 0x10, 0xB2, 0xCE, 0xD3,
  0xEB, 0xC4, 0xBE, 0xC0, 0xBC, 0xBB, 0xEE, 0xB6, 0xAF, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x44, 0xB3, 0xD6, 0xBD, 0xA3, 0xBF, 0xC9, 0xCE, 0xC0, 0xB9, 0xFA, 0xB1, 0xA3,
  0xBC, 0xD2, 0xA3, 0xAC, 0xB1, 0xF0, 0xF4, 0xA2, 0xBF, 0xC9, 0xCF, 0xCD, 0xBB, 0xDD, 0xB3, 0xD6, 0xBC, 0xD2, 0xA3, 0xAC, 0xD2, 0xD4, 0xD0, 0xA1, 0xD0, 0xA1, 0xC9, 0xED, 0xC7, 0xFB, 0xC6, 0xBE, 0xBD, 0xE8, 0xBC, 0xE1, 0xB6, 0xA8, 0xD2, 0xE2,
  0xD6, 0xBE, 0xB3, 0xC9, 0xBE, 0xCD, 0xD2, 0xBB, 0xB4, 0xFA, 0xB4, 0xAB, 0xC6, 0xE6, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xA8, 0xB0, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xA9, 0xFB, 0x06, 0xFA, 0x0E, 0xC0, 0xD7, 0xC5, 0xB5, 0xD6, 0xAE, 0xC1, 0xA6, 0xCD, 0xB7,
  0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFA, 0x16, 0xB2, 0xCE, 0xD3, 0xEB, 0xC0, 0xD7, 0xD2, 0xF2, 0xB5, 0xC4, 0xD7, 0xB0, 0xBC, 0xD7, 0xB3, 0xB5, 0xBC, 0xE4, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xFB, 0x04, 0xFA, 0x4A, 0xC0, 0xD7, 0xC5, 0xB5, 0xD6, 0xD8, 0xB9, 0xA4, 0xC7, 0xE3, 0xC1, 0xA6, 0xB4, 0xF2, 0xD4, 0xEC, 0xB6, 0xF8, 0xB3, 0xC9, 0xA3, 0xAC, 0xD7, 0xA8, 0xCA, 0xF4, 0xC9, 0xEE, 0xC2, 0xCC, 0xD2, 0xBB, 0xD1, 0xDB, 0xB1,
  0xE3, 0xD6, 0xAA, 0xC6, 0xE4, 0xCB, 0xF9, 0xCA, 0xF4, 0xA3, 0xAC, 0xD6, 0xF5, 0xC4, 0xBF, 0xB5, 0xC4, 0xB1, 0xEA, 0xCA, 0xB6, 0xD6, 0xC3, 0xD3, 0xDA, 0xB6, 0xA5, 0xB6, 0xCB, 0xD2, 0xEC, 0xB3, 0xA3, 0xBC, 0xE1, 0xB6, 0xA8, 0xA1, 0xA3, 0xFB,
  0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x90, 0xB0, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x28, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xDD, 0xFB, 0x06, 0xFA, 0x0C, 0xCB, 0xC4, 0xBE, 0xFD, 0xD7, 0xD3, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFA, 0x12, 0xB2, 0xCE, 0xD3, 0xEB, 0xB9, 0xFA, 0xB7, 0xE7, 0xCB, 0xC4, 0xBE,
  0xFD, 0xD7, 0xD3, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x4E, 0xB4, 0xBA, 0xB7, 0xE7, 0xB8, 0xA7, 0xC2, 0xE4, 0xC3, 0xB7, 0xBB, 0xA8, 0xB0, 0xEA, 0xA3, 0xAC, 0xB4, 0xB5,
  0xB5, 0xBD, 0xC1, 0xCB, 0xBC, 0xE1, 0xD2, 0xE3, 0xB5, 0xC4, 0xC7, 0xE0, 0xD6, 0xF1, 0xD6, 0xDC, 0xCE, 0xA7, 0xA3, 0xAC, 0xB2, 0xBB, 0xD6, 0xAA, 0xB2, 0xBB, 0xBE, 0xF5, 0xBC, 0xE4, 0xBE, 0xD5, 0xBB, 0xA8, 0xCA, 0xA2, 0xBF, 0xAA, 0xA3, 0xAC,
  0xC0, 0xBC, 0xBB, 0xA8, 0xD3, 0xDA, 0xD2, 0xBB, 0xB2, 0xE0, 0xCC, 0xF1, 0xBE, 0xB2, 0xC3, 0xC0, 0xBA, 0xC3, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x48, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x90, 0xFF, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x98, 0x23, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x51, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x10, 0x80, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xFD,
  0x00, 0x00, 0x00, 0x86, 0xFB, 0x01, 0xFA, 0x10, 0x32, 0x30, 0x32, 0x33, 0xB3, 0xB5, 0xCD, 0xF5, 0xB9, 0xDA, 0xBE, 0xFC, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x46, 0xC9,
  0xEE, 0xBA, 0xEC, 0xB1, 0xA6, 0xCA, 0xAF, 0xD4, 0xCC, 0xB2, 0xD8, 0xD7, 0xC5, 0xD1, 0xA1, 0xCA, 0xD6, 0xC3, 0xC7, 0xB5, 0xC4, 0xC8, 0xC8, 0xC7, 0xE9, 0xD3, 0xEB, 0xD0, 0xC4, 0xD1, 0xAA, 0xA3, 0xAC, 0xBD, 0xF0, 0xB9, 0xDA, 0xCE, 0xC8, 0xB9,
  0xCC, 0xB4, 0xF7, 0xD3, 0xDA, 0xB6, 0xA5, 0xB6, 0xCB, 0xA3, 0xAC, 0xD5, 0xE2, 0xB7, 0xDD, 0xC8, 0xD9, 0xD3, 0xFE, 0xCE, 0xDE, 0xBF, 0xC9, 0xC4, 0xA5, 0xC3, 0xF0, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x40,
  0xFB, 0x06, 0xFA, 0x0E, 0x32, 0x30, 0x32, 0x33, 0xB9, 0xDA, 0xBE, 0xFC, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x88, 0xFB, 0x01, 0xFA, 0x10, 0x32, 0x30, 0x32, 0x33,
  0xB3, 0xB5, 0xCD, 0xF5, 0xD1, 0xC7, 0xBE, 0xFC, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x48, 0xC9, 0xEE, 0xC0, 0xB6, 0xB1, 0xA6, 0xCA, 0xAF, 0xCF, 0xF3, 0xD5, 0xF7, 0xC9,
  0xEE, 0xB2, 0xBB, 0xBF, 0xC9, 0xB2, 0xE2, 0xB5, 0xC4, 0xC4, 0xDC, 0xC1, 0xBF, 0xA3, 0xAC, 0xC9, 0xD0, 0xCE, 0xB4, 0xCD, 0xEA, 0xC8, 0xAB, 0xB1, 0xBB, 0xB7, 0xA2, 0xBE, 0xF2, 0xA3, 0xAC, 0xD2, 0xF8, 0xB9, 0xDA, 0xBC, 0xD3, 0xC3, 0xE1, 0xA3,
  0xAC, 0xD2, 0xE0, 0xCA, 0xC7, 0xB6, 0xD4, 0xCA, 0xB5, 0xC1, 0xA6, 0xB5, 0xC4, 0xBF, 0xCF, 0xB6, 0xA8, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0x40, 0xFB, 0x06, 0xFA, 0x0E, 0x32, 0x30, 0x32, 0x33, 0xD1, 0xC7,
  0xBE, 0xFC, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x86, 0xFB, 0x01, 0xFA, 0x10, 0x32, 0x30, 0x32, 0x33, 0xB3, 0xB5, 0xCD, 0xF5, 0xBC, 0xBE, 0xBE, 0xFC, 0xBB, 0xF1,
  0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x46, 0xBD, 0xF0, 0xCD, 0xAD, 0xB4, 0xF2, 0xC4, 0xA5, 0xB5, 0xC3, 0xCA, 0xAE, 0xB7, 0xD6, 0xB9, 0xE2, 0xBB, 0xAC, 0xA3, 0xAC, 0xB2, 0xA8, 0xB9,
  0xE2, 0xC1, 0xF7, 0xD7, 0xAA, 0xBC, 0xE4, 0xCA, 0xC7, 0xD2, 0xBB, 0xB4, 0xCE, 0xC8, 0xFC, 0xCA, 0xC2, 0xB5, 0xC4, 0xBC, 0xCD, 0xC4, 0xEE, 0xA3, 0xAC, 0xD2, 0xE0, 0xCA, 0xC7, 0xB6, 0xD4, 0xCE, 0xB4, 0xC0, 0xB4, 0xC9, 0xFA, 0xBB, 0xEE, 0xB5,
  0xC4, 0xC3, 0xE3, 0xC0, 0xF8, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40, 0xFB, 0x06, 0xFA, 0x0E, 0x32, 0x30, 0x32, 0x33, 0xBC, 0xBE, 0xBE, 0xFC, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x30, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x9F, 0xFB, 0x06, 0xFA, 0x10, 0xBB, 0xFA, 0xD0, 0xB5, 0xC7, 0xE0, 0xC1, 0xFA, 0xCD, 0xF5, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFB, 0x01, 0xFA, 0x10, 0xB2, 0xCE, 0xD3, 0xEB, 0xC9, 0xF1,
  0xC1, 0xFA, 0xD5, 0xD9, 0xBB, 0xBD, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x44, 0xBC, 0xE1, 0xD2, 0xE3, 0xB5, 0xC4, 0xD1, 0xDB, 0xC9, 0xF1, 0xC1, 0xEE, 0xC8, 0xCB, 0xCE,
  0xDE, 0xB4, 0xA6, 0xBF, 0xC9, 0xCC, 0xD3, 0xD2, 0xB2, 0xB2, 0xBB, 0xB8, 0xD2, 0xD6, 0xB1, 0xCA, 0xD3, 0xA3, 0xAC, 0xD2, 0xD4, 0xB4, 0xF3, 0xB5, 0xD8, 0xD6, 0xAE, 0xC1, 0xA6, 0xD6, 0xFD, 0xB3, 0xC9, 0xC7, 0xE0, 0xBB, 0xB7, 0xA3, 0xAC, 0xCA,
  0xD8, 0xBB, 0xA4, 0xD2, 0xBB, 0xB7, 0xBD, 0xCA, 0xA5, 0xCD, 0xC1, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x12, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0xE0, 0xAC, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xBB, 0xFB, 0x06, 0xFA, 0x0E, 0xC9, 0xBD, 0xBA, 0xA3, 0xC9, 0xF1, 0xC1, 0xFA, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF,
  0xF2, 0xFB, 0x01, 0xFB, 0x16, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x3C, 0xC9, 0xBD, 0xBA, 0xA3, 0xB1, 0xE4, 0xBB, 0xBB, 0xA3, 0xAC, 0xCB, 0xC4, 0xC1, 0xFA, 0xD6, 0xD5, 0xBB, 0xE3, 0xBE, 0xDB,
  0xA3, 0xAC, 0xC9, 0xF1, 0xC1, 0xA6, 0xBE, 0xDB, 0xBC, 0xAF, 0xB2, 0xBB, 0xBF, 0xC9, 0xB5, 0xD6, 0xB5, 0xB2, 0xA3, 0xAC, 0xCA, 0xA5, 0xBD, 0xE0, 0xB5, 0xC4, 0xC9, 0xF1, 0xB9, 0xE2, 0xD2, 0xFD, 0xC8, 0xCB, 0xCC, 0xBD, 0xBE, 0xBF, 0xA1, 0xA3,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xFB, 0x14, 0xFD, 0x00, 0x00, 0x00, 0x48, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF8, 0x7F, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10,
  0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x7C, 0xFB, 0x01, 0xFA, 0x12, 0xB2, 0xCE, 0xD3, 0xEB, 0xC2, 0xDE, 0xD0, 0xA1, 0xBA, 0xDA, 0xBB, 0xEE,
  0xB6, 0xAF, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x04, 0xFA, 0x3C, 0xD2, 0xBB, 0xB2, 0xE0, 0xC2, 0xCC, 0xD1, 0xBF, 0xC7, 0xC4, 0xC8, 0xBB, 0xD5, 0xC0, 0xB7, 0xC5, 0xA3, 0xAC, 0xB3,
  0xE4, 0xC2, 0xFA, 0xC9, 0xFA, 0xBB, 0xFA, 0xA3, 0xAC, 0xC2, 0xDE, 0xD0, 0xA1, 0xBA, 0xDA, 0xD0, 0xDD, 0xED, 0xAC, 0xD3, 0xDA, 0xD2, 0xBB, 0xC5, 0xD4, 0xA3, 0xAC, 0xD2, 0xBB, 0xC6, 0xAC, 0xB4, 0xBA, 0xD2, 0xE2, 0xB0, 0xBB, 0xC8, 0xBB, 0xA1,
  0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x40, 0xFB, 0x06, 0xFA, 0x0C, 0xC2, 0xDE, 0xD0, 0xA1, 0xBA, 0xDA, 0xCD, 0xB7, 0xCF, 0xF1, 0xBF, 0xF2, 0xFA, 0x0B, 0x6D, 0x5F, 0x73, 0x74, 0x48, 0x65, 0x61, 0x64, 0x43, 0x66,
  0x67, 0xFD, 0x00, 0x00, 0x06, 0xAE, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0x9E, 0xFB, 0x01, 0xFA, 0x08, 0xC3, 0xE2, 0xB7, 0xD1, 0xBB, 0xF1, 0xB5, 0xC3, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x6B, 0xBF, 0xC9, 0xB0, 0xAE, 0xF6, 0xA6, 0xC0, 0xF6, 0xB5, 0xC4, 0x51, 0xB0, 0xE6, 0xD0, 0xA1, 0xE9, 0xD9, 0xD7, 0xD3, 0xA3, 0xAC, 0xBE, 0xDF, 0xD3, 0xD0, 0xCC, 0xD8, 0xCA, 0xE2, 0xEE, 0xBF, 0xB0, 0xED,
  0xC4, 0xDC, 0xC1, 0xA6, 0xA3, 0xAC, 0xB8, 0xF8, 0xD3, 0xE8, 0xCE, 0xDE, 0xCF, 0xDE, 0xD7, 0xA3, 0xB8, 0xA3, 0xA1, 0xA3, 0xC8, 0xC3, 0xBF, 0xAA, 0xC0, 0xCA, 0xC2, 0xCA, 0xD5, 0xE6, 0xB5, 0xC4, 0xD0, 0xA1, 0xE9, 0xD9, 0xD7, 0xD3, 0xC5, 0xE3,
  0xD4, 0xDA, 0xC4, 0xE3, 0xD7, 0xF3, 0xD3, 0xD2, 0xA3, 0xAC, 0xD6, 0xFA, 0xC4, 0xE3, 0xB3, 0xDB, 0xB3, 0xD2, 0xC8, 0xFC, 0xB3, 0xA1, 0xA3, 0xAC, 0xD3, 0xC2, 0xB6, 0xE1, 0xB9, 0xF0, 0xB9, 0xDA, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x06, 0xFA, 0x09, 0x51, 0xB0, 0xE6, 0xD0, 0xA1, 0xE9, 0xD9, 0xD7, 0xD3, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x92, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x67, 0xCB, 0xA7, 0xC6, 0xF8, 0xBE, 0xAB, 0xD6, 0xC2, 0xB5, 0xC4, 0x51, 0xB0, 0xE6, 0xB0, 0xD7, 0xD3, 0xC2, 0xCC, 0xAB, 0xA3, 0xAC, 0xB6, 0xD4, 0xC8, 0xFC, 0xB3, 0xB5, 0xD3, 0xD0,
  0xD7, 0xC5, 0xBC, 0xAB, 0xD6, 0xC2, 0xB5, 0xC4, 0xC8, 0xC8, 0xC7, 0xE9, 0xA3, 0xAC, 0xD3, 0xB5, 0xD3, 0xD0, 0xB3, 0xC9, 0xCE, 0xAA, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xB5, 0xDA, 0xD2, 0xBB, 0xB8, 0xDF, 0xCA, 0xD6, 0xB5, 0xC4,
  0xC3, 0xCE, 0xCF, 0xEB, 0xA3, 0xAC, 0xD3, 0xEB, 0xCB, 0xFB, 0xCF, 0xE0, 0xB0, 0xE9, 0xA3, 0xAC, 0xD2, 0xBB, 0xC6, 0xF0, 0xB3, 0xDB, 0xB3, 0xD2, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x06, 0xFA, 0x09, 0x51, 0xB0, 0xE6, 0xB0, 0xD7, 0xD3, 0xC2, 0xCC, 0xAB, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x85, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x5E, 0xBE, 0xB5, 0xA3, 0xAC, 0xBC, 0xAF, 0xC3, 0xC0, 0xC3, 0xB2, 0xD3, 0xEB, 0xD6, 0xC7, 0xBB, 0xDB, 0xD3, 0xDA, 0xD2, 0xBB, 0xC9, 0xED, 0xA3, 0xAC, 0xCA, 0xC7, 0xBC, 0xAB, 0xD0,
  0xC7, 0xB6, 0xAF, 0xC1, 0xA6, 0xCF, 0xD6, 0xC8, 0xCE, 0xB4, 0xFA, 0xD1, 0xD4, 0xC8, 0xCB, 0xA3, 0xAC, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xCB, 0xC4, 0xB4, 0xF3, 0xB3, 0xB5, 0xC9, 0xF1, 0xD6, 0xAE, 0xD2, 0xBB, 0xA3, 0xAC, 0xD3,
  0xEB, 0xCB, 0xFD, 0xCE, 0xAA, 0xB0, 0xE9, 0xCA, 0xC7, 0xB3, 0xC9, 0xCE, 0xAA, 0xB3, 0xB5, 0xCD, 0xF5, 0xB5, 0xC4, 0xBF, 0xAA, 0xCA, 0xBC, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFB, 0x06, 0xFA, 0x05,
  0x51, 0xB0, 0xE6, 0xBE, 0xB5, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x87, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x60, 0xAB, 0x68,
  0xA3, 0xAC, 0xD2, 0xBB, 0xCE, 0xBB, 0xCA, 0xB5, 0xC1, 0xA6, 0xC9, 0xEE, 0xB2, 0xBB, 0xBF, 0xC9, 0xB2, 0xE2, 0xB5, 0xC4, 0xC8, 0xFC, 0xB3, 0xB5, 0xCA, 0xD6, 0xA3, 0xAC, 0xD3, 0xD0, 0xD7, 0xC5, 0xCE, 0xDE, 0xCE, 0xB7, 0xD2, 0xBB, 0xC7, 0xD0,
  0xB5, 0xC4, 0xD3, 0xC2, 0xC6, 0xF8, 0xA3, 0xAC, 0xD3, 0xD0, 0xD7, 0xC5, 0xB6, 0xD4, 0xC8, 0xFC, 0xB3, 0xB5, 0xD2, 0xBB, 0xCD, 0xF9, 0xCE, 0xDE, 0xC7, 0xB0, 0xB5, 0xC4, 0xD6, 0xB4, 0xD7, 0xC5, 0xA3, 0xAC, 0xD3, 0xEB, 0xAB, 0x68, 0xCE, 0xAA,
  0xB0, 0xE9, 0xA3, 0xAC, 0xD6, 0xD5, 0xBD, 0xAB, 0xE8, 0xAD, 0xE8, 0xB2, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFB, 0x06, 0xFA, 0x05, 0x51, 0xB0, 0xE6, 0xAB, 0x68, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x14, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x9B, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x70, 0xCB, 0xA7, 0xC6, 0xF8, 0xB8, 0xDF, 0xC0, 0xE4, 0xB5, 0xC4, 0xCE, 0xF7, 0xD4,
  0xF3, 0xB6, 0xFB, 0xA3, 0xAC, 0xCA, 0xC7, 0xCC, 0xD8, 0xC2, 0xE5, 0xD2, 0xC1, 0xB9, 0xA4, 0xD2, 0xB5, 0xCF, 0xD6, 0xC8, 0xCE, 0xB4, 0xFA, 0xD1, 0xD4, 0xC8, 0xCB, 0xA3, 0xAC, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xCB, 0xC4, 0xB4,
  0xF3, 0xB3, 0xB5, 0xC9, 0xF1, 0xD6, 0xAE, 0xD2, 0xBB, 0xA3, 0xAC, 0xD6, 0xC1, 0xB8, 0xDF, 0xB3, 0xB5, 0xBC, 0xBC, 0xA3, 0xAC, 0xCE, 0xDE, 0xC8, 0xCB, 0xBF, 0xC9, 0xB1, 0xC8, 0xA3, 0xAC, 0xD3, 0xD0, 0xCB, 0xFB, 0xCF, 0xE0, 0xB0, 0xE9, 0xA3,
  0xAC, 0xB3, 0xC9, 0xCE, 0xAA, 0xB3, 0xB5, 0xC9, 0xF1, 0xD6, 0xB8, 0xC8, 0xD5, 0xBF, 0xC9, 0xB4, 0xFD, 0xA3, 0xA1, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFB, 0x06, 0xFA, 0x09, 0x51, 0xB0, 0xE6, 0xCE, 0xF7, 0xD4,
  0xF3, 0xB6, 0xFB, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x95, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x68, 0xC1, 0xF7, 0xBB, 0xF0,
  0xC5, 0xAE, 0xCD, 0xF5, 0xBF, 0xE2, 0xC2, 0xE5, 0xB5, 0xCF, 0xBF, 0xA8, 0xA3, 0xAC, 0xC7, 0xE5, 0xB4, 0xBF, 0xBF, 0xC9, 0xB0, 0xAE, 0xB5, 0xC4, 0xCD, 0xE2, 0xB1, 0xED, 0xCF, 0xC2, 0xD2, 0xFE, 0xB2, 0xD8, 0xD7, 0xC5, 0xD2, 0xBB, 0xBF, 0xC5,
  0xBE, 0xBA, 0xBC, 0xBC, 0xB5, 0xC4, 0xD0, 0xC4, 0xA3, 0xAC, 0xC0, 0xFA, 0xBE, 0xAD, 0xCE, 0xDE, 0xCA, 0xFD, 0xB3, 0xA1, 0xCA, 0xB5, 0xD5, 0xBD, 0xA3, 0xAC, 0xCE, 0xDE, 0xD2, 0xBB, 0xB0, 0xDC, 0xBC, 0xA8, 0xA3, 0xAC, 0xD3, 0xEB, 0xCB, 0xFD,
  0xCE, 0xAA, 0xB0, 0xE9, 0xA3, 0xAC, 0xCE, 0xB4, 0xC0, 0xB4, 0xB2, 0xBB, 0xBF, 0xC9, 0xB9, 0xC0, 0xC1, 0xBF, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFB, 0x06, 0xFA, 0x0B, 0x51, 0xB0, 0xE6, 0xBF, 0xE2,
  0xC2, 0xE5, 0xB5, 0xCF, 0xBF, 0xA8, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x8F, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x62, 0xB4,
  0xCF, 0xC3, 0xF7, 0xBE, 0xF8, 0xB6, 0xA5, 0xB5, 0xC4, 0xC4, 0xC2, 0xC4, 0xE1, 0xBF, 0xCB, 0xC0, 0xAD, 0xCA, 0xC7, 0xB0, 0xA2, 0xB6, 0xFB, 0xB7, 0xA8, 0xBF, 0xC6, 0xBC, 0xBC, 0xCF, 0xD6, 0xC8, 0xCE, 0xB4, 0xFA, 0xD1, 0xD4, 0xC8, 0xCB, 0xA3,
  0xAC, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xCB, 0xC4, 0xB4, 0xF3, 0xB3, 0xB5, 0xC9, 0xF1, 0xD6, 0xAE, 0xD2, 0xBB, 0xA3, 0xAC, 0xC9, 0xC3, 0xD3, 0xC3, 0xBF, 0xC6, 0xBC, 0xBC, 0xB8, 0xC4, 0xD7, 0xB0, 0xA3, 0xAC, 0xCA, 0xC7, 0xC3,
  0xBF, 0xD2, 0xBB, 0xCE, 0xBB, 0xB3, 0xB5, 0xCA, 0xD6, 0xB5, 0xC4, 0xB8, 0xA3, 0xD2, 0xF4, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFB, 0x06, 0xFA, 0x0B, 0x51, 0xB0, 0xE6, 0xC4, 0xC2, 0xC4, 0xE1, 0xBF,
  0xCB, 0xC0, 0xAD, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x97, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x6E, 0xC0, 0xD7, 0xD2, 0xF2,
  0xA3, 0xAC, 0xC0, 0xD7, 0xC5, 0xB5, 0xD6, 0xD8, 0xB9, 0xA4, 0xCF, 0xD6, 0xC8, 0xCE, 0xB4, 0xFA, 0xD1, 0xD4, 0xC8, 0xCB, 0xA3, 0xAC, 0xB7, 0xC9, 0xB3, 0xB5, 0xB4, 0xF3, 0xC2, 0xBD, 0xCB, 0xC4, 0xB4, 0xF3, 0xB3, 0xB5, 0xC9, 0xF1, 0xD6, 0xAE,
  0xD2, 0xBB, 0xA3, 0xAC, 0xD3, 0xB5, 0xD3, 0xD0, 0xCE, 0xDE, 0xCE, 0xB7, 0xD2, 0xBB, 0xC7, 0xD0, 0xB5, 0xC4, 0xD3, 0xC2, 0xC6, 0xF8, 0xA3, 0xAC, 0xBE, 0xAB, 0xCD, 0xA8, 0xC8, 0xFC, 0xB3, 0xB5, 0xB8, 0xC4, 0xD7, 0xB0, 0xA3, 0xAC, 0xCA, 0xC7,
  0xC3, 0xBF, 0xD2, 0xBB, 0xCE, 0xBB, 0xB3, 0xB5, 0xCA, 0xD6, 0xB6, 0xBC, 0xCF, 0xEB, 0xCF, 0xE0, 0xBD, 0xBB, 0xB5, 0xC4, 0xB3, 0xB5, 0xC9, 0xF1, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFB, 0x06, 0xFA,
  0x07, 0x51, 0xB0, 0xE6, 0xC0, 0xD7, 0xD2, 0xF2, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x84, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA,
  0x5A, 0xCB, 0xA7, 0xC6, 0xF8, 0xBE, 0xAB, 0xD6, 0xC2, 0xB5, 0xC4, 0xC1, 0xB3, 0xC5, 0xD3, 0xB7, 0xFD, 0xBB, 0xF1, 0xD6, 0xDA, 0xB6, 0xE0, 0xD2, 0xEC, 0xD0, 0xD4, 0xA3, 0xAC, 0xD5, 0xE2, 0xCA, 0xC7, 0xCE, 0xAA, 0xB8, 0xDF, 0xCD, 0xE6, 0xB3,
  0xB5, 0xCA, 0xD6, 0xB4, 0xF2, 0xD4, 0xEC, 0xB5, 0xC4, 0xD7, 0xA8, 0xCA, 0xF4, 0xCD, 0xB7, 0xCF, 0xF1, 0xA3, 0xAC, 0xCC, 0xE1, 0xB8, 0xDF, 0xD4, 0xCB, 0xC6, 0xF8, 0xA3, 0xAC, 0xD6, 0xFA, 0xC4, 0xE3, 0xD4, 0xDA, 0xB6, 0xD4, 0xBF, 0xB9, 0xD6,
  0xD0, 0xBB, 0xAF, 0xCF, 0xD5, 0xCE, 0xAA, 0xD2, 0xC4, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFB, 0x06, 0xFA, 0x08, 0xCB, 0xA7, 0xB8, 0xE7, 0xCD, 0xB7, 0xCF, 0xF1, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0xA2, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xFA, 0x78, 0xBF, 0xC9, 0xB0, 0xAE, 0xC1, 0xB3, 0xC5, 0xD3, 0xB3, 0xC4, 0xCD, 0xD0, 0xC1,
  0xE9, 0xB6, 0xAF, 0xD1, 0xDB, 0xED, 0xF8, 0xA3, 0xAC, 0xD2, 0xBB, 0xF2, 0xAD, 0xD2, 0xBB, 0xD0, 0xA6, 0xB0, 0xD9, 0xC3, 0xC4, 0xB4, 0xD4, 0xC9, 0xFA, 0xA3, 0xAC, 0xC1, 0xEE, 0xD2, 0xEC, 0xD0, 0xD4, 0xCE, 0xAA, 0xD6, 0xAE, 0xC7, 0xE3, 0xB5,
  0xB9, 0xA3, 0xAC, 0xCA, 0xC7, 0xC5, 0xAE, 0xD7, 0xD3, 0xC8, 0xFC, 0xB3, 0xB5, 0xCA, 0xD6, 0xB5, 0xC4, 0xD7, 0xA8, 0xCA, 0xF4, 0xCD, 0xB7, 0xCF, 0xF1, 0xA3, 0xAC, 0xC4, 0xDA, 0xBA, 0xAC, 0xB3, 0xB5, 0xC9, 0xF1, 0xC6, 0xED, 0xB8, 0xA3, 0xD6,
  0xAE, 0xC1, 0xA6, 0xA3, 0xAC, 0xD6, 0xFA, 0xC4, 0xE3, 0xD4, 0xDA, 0xB6, 0xD4, 0xBE, 0xD6, 0xD6, 0xD0, 0xD2, 0xBB, 0xCD, 0xF9, 0xCE, 0xDE, 0xC7, 0xB0, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFB, 0x06,
  0xFA, 0x08, 0xF6, 0xA6, 0xC5, 0xAE, 0xCD, 0xB7, 0xCF, 0xF1, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x5C, 0xFB, 0x01, 0xFB, 0x39, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB,
  0x04, 0xFA, 0x34, 0xB7, 0xC9, 0xB3, 0xB5, 0xD6, 0xAE, 0xC2, 0xC3, 0xA3, 0xAC, 0xB3, 0xA9, 0xCF, 0xED, 0xCB, 0xD9, 0xB6, 0xC8, 0xD3, 0xEB, 0xC8, 0xE1, 0xC7, 0xE9, 0xA3, 0xAC, 0xCE, 0xA8, 0xC3, 0xC0, 0xC1, 0xF4, 0xD1, 0xD4, 0xA3, 0xAC, 0xDA,
  0xB9, 0xCA, 0xCD, 0xD6, 0xBF, 0xB0, 0xAE, 0xD3, 0xEB, 0xD7, 0xD4, 0xD3, 0xC9, 0xA1, 0xA3, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFB, 0x06, 0xFA, 0x06, 0x51, 0x51, 0xB7, 0xC9, 0xB3, 0xB5, 0x00, 0x00, 0x00
};
static unsigned char acBeta87_ReqHeadAndHeadShokActiveItemCfg[] = {
  0x00, 0x0D, 0x59, 0xFF, 0x5C, 0xC6, 0x65, 0xEF, 0x91, 0xDE, 0x00, 0x00, 0x00, 0x07, 0x17, 0x07, 0x13, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73, 0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x5E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF9, 0xFD, 0x00, 0x00, 0x06, 0xE7, 0xFA, 0x16, 0x6D, 0x5F, 0x73, 0x74, 0x41, 0x63, 0x74, 0x69, 0x76, 0x65, 0x48, 0x65, 0x61, 0x64, 0x49, 0x74, 0x65,
  0x6D, 0x4C, 0x69, 0x73, 0x74, 0xFD, 0x00, 0x00, 0x02, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0x50, 0xFA, 0x0F, 0x6D, 0x5F, 0x69, 0x41, 0x63, 0x74, 0x69, 0x76, 0x65, 0x50, 0x65, 0x72, 0x69, 0x6F,
  0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFA, 0x10, 0x6D, 0x5F, 0x75, 0x69, 0x41, 0x63, 0x74, 0x69, 0x76, 0x65, 0x48, 0x65, 0x61, 0x64, 0x49, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x10, 0x6D,
  0x5F, 0x75, 0x69, 0x41, 0x63, 0x74, 0x69, 0x76, 0x65, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF8, 0xD9, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40,
  0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x08, 0xDA, 0x00, 0x41, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x10, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14,
  0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x18, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x20, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x28, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21,
  0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x30, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x38, 0xDA, 0x00, 0x41,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x40, 0xDA, 0x00, 0x41, 0xFA, 0x1A, 0x6D, 0x5F, 0x73, 0x74, 0x41, 0x63, 0x74, 0x69, 0x76, 0x65, 0x48, 0x65, 0x61, 0x64, 0x53, 0x68, 0x6F, 0x6B, 0x49, 0x74, 0x65, 0x6D, 0x4C, 0x69, 0x73, 0x74, 0xFD, 0x00, 0x00, 0x04, 0xA4,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x48, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x08, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x50, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB,
  0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x58, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x5D, 0xFB, 0x02, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFA, 0x17, 0x6D, 0x5F, 0x66, 0x43, 0x75, 0x73, 0x74, 0x6F, 0x6D, 0x45, 0x78, 0x70, 0x69, 0x72, 0x61, 0x74, 0x69, 0x6F, 0x6E, 0x54, 0x69, 0x6D, 0x65, 0xFA, 0x21, 0x5F, 0x47, 0x65, 0x74, 0x52, 0x4D, 0x54,
  0x4F, 0x70, 0x52, 0x61, 0x63, 0x65, 0x48, 0x65, 0x61, 0x64, 0x46, 0x72, 0x61, 0x6D, 0x65, 0x45, 0x78, 0x70, 0x69, 0x72, 0x65, 0x64, 0x54, 0x69, 0x6D, 0x65, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xA2, 0x40, 0xFB, 0x03, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x60, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x18, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x68, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF,
  0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x70, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x78, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00,
  0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x88,
  0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFB,
  0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x90, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x28, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x98, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xA0, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xA8, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x40,
  0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xB0, 0xDA, 0x00, 0x41, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0xB8, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31,
  0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xC0, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xC8, 0xDA, 0x00, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x0F, 0x01, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21,
  0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xC8, 0x0F, 0x01, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x34, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x0F, 0x01, 0x41,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x40, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0xD8, 0x0F, 0x01, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x37, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x0F, 0x01, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB,
  0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xE8, 0x0F, 0x01, 0x41, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x21, 0xFB, 0x01, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x02, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x39, 0x40, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x0F, 0x01, 0x41, 0x00, 0x00, 0x00
};

static unsigned char acGetCarTreasureNoSelfSelectCfg[] = {
  0x00, 0x0D, 0x69, 0xBA, 0x2C, 0x84, 0x66, 0x1B, 0x49, 0xAA, 0x00, 0x00, 0x00, 0x12, 0x16, 0x12, 0x12, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73,
  0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFD, 0x00, 0x00, 0x11, 0xE7,
  0xFA, 0x0B, 0x69, 0x43, 0x6F, 0x73, 0x74, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x44, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x54, 0xF8, 0x40, 0xFA, 0x0A, 0x69, 0x43, 0x6C, 0x6F, 0x73, 0x65,
  0x44, 0x61, 0x74, 0x65, 0xF6, 0x00, 0x00, 0x00, 0xE0, 0x82, 0x4D, 0x73, 0x41, 0xFA, 0x0E, 0x61, 0x77, 0x61, 0x72, 0x64, 0x5F, 0x70, 0x6F, 0x6C, 0x6C, 0x5F, 0x63, 0x66, 0x67, 0xFD,
  0x00, 0x00, 0x10, 0xD3, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0xB1, 0xFA, 0x07, 0x69, 0x74, 0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x08, 0x69, 0x74, 0x65, 0x6D, 0x54, 0x79, 0x70, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x0C, 0x69, 0x41, 0x76,
  0x61, 0x69, 0x6C, 0x50, 0x65, 0x72, 0x69, 0x6F, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFA, 0x0C, 0x69, 0x43, 0x61, 0x6E, 0x45, 0x78, 0x63, 0x68, 0x61, 0x6E,
  0x67, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0F, 0x69, 0x4F, 0x74, 0x68, 0x65, 0x72, 0x41, 0x74, 0x74, 0x72, 0x69, 0x62, 0x75, 0x74, 0x65, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x06, 0x69, 0x74, 0x65, 0x6D, 0x49, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xB0, 0x84, 0xFF, 0x40, 0xFA, 0x0C, 0x69, 0x50, 0x72, 0x6F,
  0x62, 0x61, 0x62, 0x69, 0x6C, 0x69, 0x74, 0x79, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x11, 0x69, 0x45, 0x78, 0x63, 0x68, 0x61, 0x6E, 0x67, 0x65, 0x50, 0x69,
  0x65, 0x63, 0x65, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x97, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB,
  0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
  0x76, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0xB0, 0x84, 0xFF, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x40, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x40, 0xE4, 0xFE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x0A,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0x97, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x76, 0x40, 0xFB, 0x06, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x40, 0xE4, 0xFE, 0x40, 0xFB,
  0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40,
  0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x70, 0x70, 0xFE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x70, 0x97, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x76, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x70, 0x70, 0xFE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x3E, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB,
  0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x60, 0x0B, 0xFA, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x66, 0x40,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x60, 0x0B, 0xFA, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x79,
  0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x45,
  0xF4, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x66, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x45, 0xF4, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x79, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x26, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x14, 0xF8, 0x40, 0xFB, 0x09, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x49, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x28, 0x40, 0xFD, 0x00, 0x00,
  0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0xD0, 0x14, 0xF8, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x83, 0xFC, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x83,
  0xFC, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x2E, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x90, 0xB0, 0xFB, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x90, 0xB0, 0xFB, 0x40, 0xFB, 0x09, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31, 0x40, 0xFD, 0x00, 0x00,
  0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x40, 0xAB, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x32, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x40, 0xAB, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F,
  0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x33, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xD8,
  0xFE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x34, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xD8, 0xFE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x35, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x20, 0xB2, 0xF5, 0x40, 0xFB, 0x09, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36, 0x40, 0xFD, 0x00, 0x00,
  0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x20, 0xB2, 0xF5, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xBF, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x1D, 0xFC, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3E, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x1D,
  0xFC, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x7F, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x39, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x20, 0x34, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xBF, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3A, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0,
  0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x30, 0x34, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x40, 0xBF, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3B, 0x40, 0xFD, 0x00, 0x00,
  0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x80, 0x64, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xBF, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xB0, 0xAA, 0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xBF,
  0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0xD8,
  0xF6, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xBF, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x3E, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xFB, 0x05,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x30, 0x0A, 0xF7, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xBF, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3F, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB,
  0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0xD6, 0xDE, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58,
  0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0xC0, 0xA8, 0xDF, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x80, 0x40, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0xA9, 0xDF, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB,
  0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x41, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x40, 0xA9, 0xDF, 0x40,
  0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x41,
  0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0xCB, 0xEF, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x58, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB,
  0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xA0, 0xCB, 0xEF, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x70, 0xC7, 0x40, 0xFB, 0x0A, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x42, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x4D,
  0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x40, 0x76, 0xD5, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x58, 0xCB, 0x40, 0xFB, 0x06,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0x40, 0xFD,
  0x00, 0x00, 0x00, 0x4D, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0xC8, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x94, 0xD1, 0x40, 0xFB,
  0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x43, 0x40,
  0xFD, 0x00, 0x00, 0x00, 0x4D, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x2C, 0xC8, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x94, 0xD1, 0x40,
  0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44,
  0x40, 0xFD, 0x00, 0x00, 0x00, 0x4D, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2D, 0xC8, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x94, 0xD1,
  0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
  0x44, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x4D, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB,
  0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0xC8, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x94,
  0xD1, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x45, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x4D, 0xFB, 0x03, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x08, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x50, 0x95, 0xF7, 0x40, 0xFB, 0x09, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x94, 0xD1, 0x40, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x09, 0x69, 0x4F, 0x70,
  0x65, 0x6E, 0x54, 0x69, 0x6D, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x14, 0x69, 0x45, 0x78, 0x63, 0x68, 0x61, 0x6E, 0x67, 0x65, 0x50, 0x69, 0x65, 0x63,
  0x65, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x44, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0xF7, 0x40, 0xFA, 0x10, 0x52, 0x65, 0x74, 0x44, 0x65, 0x63, 0x70, 0x49, 0x74, 0x65, 0x6D, 0x54,
  0x61, 0x62, 0x6C, 0x65, 0xFD, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0F, 0x52, 0x65, 0x74, 0x52, 0x65, 0x63, 0x49, 0x74, 0x65, 0x6D, 0x54, 0x61, 0x62, 0x6C, 0x65, 0xFD, 0x00, 0x00, 0x00,
  0x00, 0xFA, 0x0A, 0x69, 0x43, 0x6C, 0x6F, 0x73, 0x65, 0x54, 0x69, 0x6D, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xB8, 0xCD, 0x0C, 0x41, 0xFA, 0x0F, 0x52, 0x65, 0x74, 0x43, 0x6F, 0x6D,
  0x49, 0x74, 0x65, 0x6D, 0x54, 0x61, 0x62, 0x6C, 0x65, 0xFD, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x10, 0x69, 0x43, 0x61, 0x6F, 0x73, 0x74, 0x4E, 0x75, 0x6D, 0x54, 0x65, 0x6E, 0x54, 0x69,
  0x6D, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFA, 0x0F, 0x69, 0x43, 0x6F, 0x73, 0x74, 0x4E, 0x75, 0x6D, 0x4F, 0x6E, 0x65, 0x54, 0x69, 0x6D, 0x65, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x09, 0x69, 0x4F, 0x70, 0x65, 0x6E, 0x44, 0x61, 0x74, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x10, 0x81, 0x4D, 0x73, 0x41, 0x00, 0x00
};

static unsigned char acdata1[] = {
  0x00, 0x0D, 0xAF, 0x9E, 0x9A, 0x79, 0x66, 0x1F, 0xD4, 0xD1, 0x00, 0x00, 0x00, 0x03, 0x1A, 0x03, 0x16, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73,
  0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x37, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFD, 0x00, 0x00, 0x02, 0xC8,
  0xFA, 0x0A, 0x6D, 0x5F, 0x73, 0x49, 0x74, 0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x40, 0xFA, 0x0D, 0x6D, 0x5F, 0x69, 0x53, 0x75, 0x70, 0x65,
  0x72, 0x4D, 0x6F, 0x6E, 0x65, 0x79, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0A, 0x6D, 0x5F, 0x69, 0x43, 0x6F, 0x75, 0x70, 0x6F, 0x6E, 0x73, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0D, 0x6D, 0x5F, 0x61, 0x73, 0x74, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x6E, 0x66, 0x6F, 0xFD, 0x00, 0x00, 0x02, 0x72, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD, 0x00, 0x00, 0x00, 0x5A, 0xFA, 0x0E, 0x6D, 0x5F, 0x69, 0x41, 0x76, 0x61, 0x69, 0x6C, 0x50, 0x65, 0x72, 0x69, 0x6F, 0x64, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x80, 0x86, 0x40, 0xFA, 0x0D, 0x6D, 0x5F, 0x75, 0x73, 0x68, 0x49, 0x74, 0x65, 0x6D, 0x54, 0x79, 0x70, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA,
  0x0A, 0x6D, 0x5F, 0x69, 0x49, 0x74, 0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x09, 0x6D, 0x5F, 0x69, 0x49, 0x74, 0x65, 0x6D, 0x49,
  0x44, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xD0, 0x14, 0xF8, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x2E, 0xC8, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x65, 0x40, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x80, 0xCB, 0xEF, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x80, 0x2C, 0xC8, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x40, 0xFB,
  0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x64,
  0xF6, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x2C, 0xC8, 0x40,
  0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1C, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x2C, 0xC8, 0x40, 0xF6, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x2C, 0xC8, 0x40, 0xF6, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x22, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x80, 0x2C, 0xC8, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x24, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x2C, 0xFB, 0x04, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFB, 0x05, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F,
  0xFB, 0x06, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFB, 0x07, 0xF6, 0x00, 0x00, 0x00, 0x00, 0xF0, 0xD8, 0xFE, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x1E, 0xFA, 0x06, 0x43,
  0x6F, 0x6E, 0x70, 0x75, 0x73, 0xFD, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0A, 0x53, 0x75, 0x70, 0x65, 0x72, 0x4D, 0x6F, 0x6E, 0x65, 0x79, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x42
};


//解析F6消息
//template <typename T>
//T Kget(const BYTE* b, size_t offset) {
//
//	T value;
//	std::memcpy(&value, b + offset, sizeof(T));
//	return value;
//}
BOOL isDBtHasItem(ClientNode* Client, int ItemID, int count)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int ItemNum = 0;
	//GetItemNum
	if (sqlite3_prepare_v2(PlayerDB, "SELECT ItemNum from Item WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemID);

		if (sqlite3_step(stmt) == SQLITE_ROW) ItemNum = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (ItemNum >= count)
	{
		return TRUE;
	}
	return FALSE;
}
char* myutf8trans(char* utf8str)
{
	wchar_t* wstr = NULL;
	char* str = NULL;
	int len = MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, NULL, NULL);
	wstr = new wchar_t[len + 1];
	memset(wstr, 0, len + 1);
	MultiByteToWideChar(CP_UTF8, 0, utf8str, -1, wstr, len);
	len = WideCharToMultiByte(CP_ACP, 0, wstr, -1, NULL, NULL, NULL, NULL);
	str = new char[len + 1];
	memset(str, 0, len + 1);
	WideCharToMultiByte(CP_ACP, 0, wstr, -1, str, len, NULL, NULL);
	if (wstr)
	{
		delete[] wstr;
		wstr = NULL;
	}
	return str;
}
//GB2312到UTF-8的转换
char* G2U(const char* gb2312)
{
	wchar_t* wstr = NULL;
	char* str = NULL;
	int len = MultiByteToWideChar(CP_ACP, 0, gb2312, -1, NULL, 0);
	wstr = new wchar_t[len + 1];
	memset(wstr, 0, len + 1);
	MultiByteToWideChar(CP_ACP, 0, gb2312, -1, wstr, len);
	len = WideCharToMultiByte(CP_UTF8, 0, wstr, -1, NULL, 0, NULL, NULL);
	str = new char[len + 1];
	memset(str, 0, len + 1);
	WideCharToMultiByte(CP_UTF8, 0, wstr, -1, str, len, NULL, NULL);
	if (wstr)
	{
		delete[] wstr;
		wstr = NULL;
	}
	return str;



}
struct Quanfuguangbo {
	char strings[120]; // 包含10个char类型字符串的数组
};
struct Quanfuguangbo strings2[20] = {
	   {"/C11[全服广播]:/C00房间聊天框内输入/C04“开启单挑”/C00即可开启单挑模式。"},
	   {"/C11[全服广播]:/C00房间聊天框内输入/C04“开启比赛模式”/C00即可开启比赛模式。"},
	   {"/C11[全服广播]:/C00房间聊天框内输入/C04“开启四人竞赛模式”/C00即可开启四人竞赛模式。"},
	   {"/C11[全服广播]:/C00房间聊天框内输入/C04“开启六人竞赛模式”/C00即可开启六人竞赛模式。"},
	   {"/C11[全服广播]:/C00房间聊天框内输入/C04“开启观战模式”/C00即可开启观战模式。"},
	   {"/C11[全服广播]:/C00佩戴奶糖，即可全局装备/C04两颗四级宝石。"},
	   {"/C11[全服广播]:/C00佩戴菠萝糖，即可全局装备/C04三颗六级宝石。"},
	   {"/C11[全服广播]:/C00佩戴薄荷糖，即可全局装备/C04三颗四级宝石。"},
	   {"/C11[全服广播]:/C00佩戴太妃糖，即可全局装备/C04五颗六级宝石。"},
	   {"/C11[全服广播]:/C00房间输入绑定qq加qq号,例如绑定qq123456，即可/C04绑定QQ拉取头像。"},
};
std::string Alltalktext;
void OnRecvFromClient(ClientNode* Client, USHORT MsgID, BYTE* Body, size_t BodyLen)
{

	UINT itemid = 0;
	UINT temp = 0;
	UINT temp2 = 0;
	UINT temp3 = 0;
	BYTE* BodyHead;
	ItemInfo* Items = NULL;
	
	if (!Client->IsLogin)
	{
		if (MsgID > 100)
		{
			return; //未登录则不能执行太多操作
		}
	}
	//printf("MSG:%u\n", MsgID);
	//if (MsgID != 538/*AckAntiBot*/ && MsgID != 562/*AckDpData*/ && MsgID != 153/*RequestTransferByTCP*/){
	//	printf("[GameServer][ConnID:%d]RecvMsg:%d\n", Client->ConnID, MsgID);
	//}
	switch (MsgID)
	{
		//MyServer
	case 1:
		//printf("MSG:%u\n", MsgID);
		MyRequestGetUin(Client, Body, BodyLen);
		break;
	case 2:
		//	printf("MSG:%u\n", MsgID);
			//PrintfBody(Client, 0, Body, BodyLen);
		if (registerflag == 1)
		{
			MyRequestRegister(Client, Body, BodyLen);
		}
		break;
		//DirServer
	case 3:
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, 0, Body, BodyLen);
	//if (registerflag == 1)
	{
		MyRequestChangepassword(Client, Body, BodyLen);
	}
	break;
	case 90:
		//printf("MSG:%u\n", MsgID);
		RequestGetWorldInfo(Client, Body, BodyLen);
		break;
	case 91:
		//printf("MSG:%u\n", MsgID);
		RequestGetChatRoomList(Client, Body, BodyLen);
		break;
		//GameServer
	case 100:
		//printf("MSG:%u\n", MsgID);
		RequestLogin(Client, Body, BodyLen);
		break;
	case 101:
		//	printf("MSG:%u\n", MsgID);
		RequestLogout(Client, Body, BodyLen);
		break;
	case 102:
		//	printf("MSG:%u\n", MsgID);
			//PrintfBody(Client, 0, Body, BodyLen);
		RequestGetRoomList(Client, Body, BodyLen);
		NotifyBugletTalk2(Alltalktext.c_str(), 100, 12);
		for (int i = 0; i <11; i++) {
			NotifyTalk2(Client, 2, 0, 0, 100, strings2[i].strings);
		}
		break;
	case 103:
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, 0,Body, BodyLen);
		RequestCreateRoom(Client, Body, BodyLen);
		break;
	case 104:
		//printf("MSG:%u\n", MsgID);
		//请求进入房间
		//PrintfBody(Client, 0, Body, BodyLen);
		RequestEnterRoom(Client, Body, BodyLen);
		break;
	case 105:

		//系统某些情况会自动调用
		//printf("RequestLeaveRoom:%u\n", MsgID);
		//请求离开房间
		//PrintfBody(Client, 0, Body, BodyLen);

		RequestLeaveRoom(Client, Body, BodyLen);


		break;
	case 107:
		//PrintfBody(Client, 0, Body, BodyLen);
		RequestChangeSeatState(Client, Body, BodyLen);
		break;
	case 108:
		//	printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, 0, Body, BodyLen);
		RequestKickFromRoom(Client, Body, BodyLen);
		break;
	case 109:
		//	printf("MSG:%u\n", MsgID);
			//PrintfBody(Client, 0, Body, BodyLen);
		RequestChangeReadyState(Client, Body, BodyLen);
		break;
	case 110://玩家点击开始游戏
		//	printf("MSG:%u\n", MsgID);
		RequestStartGame(Client, Body, BodyLen);
		break;
	case 24220:
		RequestStartGame(Client, Body, BodyLen);
		break;
	case 111:
		//printf("MSG:%u\n", MsgID);
		RequestTalk(Client, Body, BodyLen);
		break;
	case 112:
		//printf("MSG:%u\n", MsgID);
		RequestHello(Client, Body, BodyLen);
		//NotifyTaskAward(Client, 148);//在线任务奖励 taskid:148-150
		break;
	case 120:
		//if(Client->TaskID==0)//紫钻练习场房间也会请求这个消息 需要过滤
		RequestPrepareReady(Client, Body, BodyLen);
		break;
	case 121:
		//	printf("MSG:%u\n", MsgID);
		RequestChangeMap(Client, Body, BodyLen);
		break;
	case 122:
		//	printf("MSG:%u\n", MsgID);
		// 存在空指针
		//PrintfBody(Client, 0, Body, BodyLen);
		RequestFindPlayerByQQ(Client, Body, BodyLen);
		break;
	case 123:
		//printf("MSG:%u\n", MsgID);
		//对局实时报告 频繁适度减少读取优化
		//if (Client->IsFinish == TRUE)break;
		RequestReportCurrentInfo(Client, Body, BodyLen);
		break;
	case 124:
		//	printf("MSG:%u\n", MsgID);
		RequestGetProp(Client, Body, BodyLen);
		break;
	case 130:
		//	printf("MSG:%u\n", MsgID);
			//PrintfBody(Client, Body, BodyLen);
		RequestChangeItemStatus(Client, Body, BodyLen);
		break;
	case 135:
		//	printf("MSG:%u\n", MsgID);
		RequestGetTaskList(Client, Body, BodyLen);
		break;
	case 139:
		//printf("MSG:%u\n", MsgID);
		//直接结束单人任务
		//Read32(Body);
		//Read32(Body);
		Body += 8;
		temp = Read16(Body);
		//printf("temp:%d\n", temp);

		if (temp != 0x2)//练习场完成12 练习场手动退出4
		{
			//练习场完成会请求这个消息 然后请求RequestReportCurrentInfo
			SendToClient(Client, 532, (BYTE*)"\x00\x00", 2, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
			SendToClient(Client, 534, (BYTE*)"\x00\x00", 2, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
			if (temp == 4)
			{
				Client->TaskID = 0;
			}
			Client->OptNum = 0;
		}
		else
		{
			Client->OptNum += 1;//单人 碰撞 踩雷次数
			ResponseReportCurrentOpt(Client);
		}

		break;
	case 145:
		//	printf("MSG:%u\n", MsgID);
			//RequestGetLicenseInfo(Client, Body, BodyLen);
		break;
	case 151:
		//	printf("MSG:%u\n", MsgID);
			//RequestSwitchInterface(Client, Body, BodyLen);
		break;
	case 152:
		//	printf("MSG:%u\n", MsgID);
		RequestGetSystemTaskList(Client, Body, BodyLen);
		break;
	case 153:
		//printf("RequestTransferByTCP:%u\n", MsgID);
		//对局请求 udp取消该请求 
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestTransferByTCPA(Client, Body, BodyLen);

		break;
	case 162:
		//printf("MSG:%u\n", MsgID);
		RequestChangeGender(Client, Body, BodyLen);
		break;
	case 163:
		//	printf("MSG:%u\n", MsgID);
		RequestNewGetFriendList(Client, Body, BodyLen);
		break;
	case 167://加载好友列表（现在还可以用来加载切频道不消失的效果）
		RequestCancelEngage(Client, Body, BodyLen);
		break;
	case 116://加载好友列表（现在还可以用来加载切频道不消失的效果）
		//RequestAddFriendGroup(Client);
		break;
	case 148:
		//好友列表信息 启动客户端时获取
		//PrintfBody(Client, MsgID, Body, BodyLen);
		//printf("ResponseGetGroupFriendBaseInfo\n");
		RequestGetGroupFriendBaseInfo(Client);
		//一次只能发送一个人 多次发送即可
		break;
	case 159:
		RequestInvitePlayer(Client, Body, BodyLen);
		break;
	case 114:
		//添加好友
		RequestAddFriend(Client, Body, BodyLen);
		break;
	case 507:
		//添加好友结果
		//PrintfBody(Client, MsgID, Body, BodyLen);
		AckBeAddedAsFriend(Client, Body, BodyLen);
		break;
	case 166:
		//订婚
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestEngage(Client, Body, BodyLen);
		break;
	case 572:
		//订婚结果

		AckBeEngaged(Client, Body, BodyLen);
		break;
	case 165:
		//	printf("MSG:%u\n", MsgID);
			////当游戏模式是影子挑战 紫钻练习不触发这个消息可以取消重生宝石功能 极限挑战需要
		if (Client->GameID != 0 && Client->StoneOpenFlag == 0)
		{
			RequestUseProp2(Client, Body, BodyLen);
		}
		break;
	case 174:
		//printf("请求改装MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestRefitKart(Client, Body, BodyLen);
		break;
	case 179:
		//	printf("MSG:%u\n", MsgID);
			//改变UDP状态
		//	RequestChangeUdpState(Client, Body, BodyLen);
		break;
	case 183:
		//	printf("MSG:%u\n", MsgID);
		RequestSkipFreshTask(Client, Body, BodyLen);
		break;
	case 187:
		//	printf("MSG:%u\n", MsgID);
			//RequestGetRandomTask(Client, Body, BodyLen);
		break;
	case 253:
		//	printf("MSG:%u\n", MsgID);
		RequestDanceChangeMusic(Client, Body, BodyLen);
		break;
	case 254:
		//	printf("MSG:%u\n", MsgID);
		RequestChangeScene(Client, Body, BodyLen);
		break;
	case 255: // 房间  极限挑战
		ResponseGetInviteList(Client, Body, BodyLen);
		break;
	case 257:
		//	printf("MSG:%u\n", MsgID);
		RequestDanceChangeMode(Client, Body, BodyLen);
		break;
	case 258:
		//	printf("MSG:%u\n", MsgID);
		RequestDanceChangeRandKeyFlag(Client, Body, BodyLen);
		break;
	case 259:
		//	printf("MSG:%u\n", MsgID);
		RequestDancePrepareReady(Client, Body, BodyLen);
		break;
	case 260:
		//	printf("MSG:%u\n", MsgID);
		RequestDanceStepStatistics(Client, Body, BodyLen);
		break;
	case 261:
		//	printf("MSG:%u\n", MsgID);
		RequestDeleteOneItem(Client, Body, BodyLen);
		break;
	case 262:
		//	printf("MSG:%u\n", MsgID);
		RequestLoverDanceChangeOneMode(Client, Body, BodyLen);
		break;
	case 263:
		//	printf("MSG:%u\n", MsgID);
		RequestLoverDanceStepStatistics(Client, Body, BodyLen);
		break;
	case 271:
		//printf("请求赛车改装信息MSG:%u\n", MsgID);
		RequestKartRefitInfo(Client, Body, BodyLen);
		break;
	case 277:
		//	printf("MSG:%u\n", MsgID);
		RequestChangeModel(Client, Body, BodyLen);
		break;
	case 351:
		//	printf("MSG:%u\n", MsgID);
			//PrintfBody(Client, 0, Body, BodyLen);
		RequestHeroMove(Client, Body, BodyLen);
		break;
	case 352:
		//printf("MSG:%u\n", MsgID);
		//进入户外休闲房间？
		RequestEnterOutdoor(Client, Body, BodyLen);
	case 353:
		//离开户外休闲房间
		//PrintfBody(Client, 0, Body, BodyLen);
		RequestLeaveOutdoor(Client, Body, BodyLen);
		break;
	case 357:
		//	printf("MSG:%u\n", MsgID);
			//检查重复用户名
		RequestRegister2(Client, Body, BodyLen);
		break;
	case 360:
		//	printf("MSG:%u\n", MsgID);
		RequestChangeChairState(Client, Body, BodyLen);
		break;
	case 363:
		//	printf("MSG:%u\n", MsgID);
			//RequestGetMaster(Client, Body, BodyLen);
		break;
	case 373:
		//	printf("MSG:%u\n", MsgID);//成就列表
		RequestGetAchieveList(Client, Body, BodyLen);
		break;
	case 376:
		//	printf("MSG:%u\n", MsgID);
		RequestModifyPlayerSignature(Client, Body, BodyLen);
		break;
	case 452:
		//	printf("MSG:%u\n", MsgID);
			//RequestGetShoppingCarItemList(Client, Body, BodyLen);
		break;
	case 461:
		// 存在空指针
	//	printf("MSG:%u\n", MsgID);//

		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestTopList(Client, Body, BodyLen);
		break;
	case 499:
		//	printf("MSG:%u\n", MsgID);
			//RequestTransferUDPOK(Client, Body, BodyLen);
		break;
	case 636://完成地图圈报告
		RequestGameLogicCommonReport(Client, Body, BodyLen);
		break;
	case 901:
		//	printf("MSG:%u\n", MsgID);
		RequestInlaySkillStone(Client, Body, BodyLen);
		break;
	case 944:
		//	printf("MSG:%u\n", MsgID);
		RequestFizzInfo(Client, Body, BodyLen);
		break;
	case 1500:
		//	printf("MSG:%u\n", MsgID);
		RequestStartShadowChallenge(Client, Body, BodyLen);
		break;
	case 1501:
		//printf("MSG:%u\n", MsgID);
		RequestEndShadowChallenge(Client, Body, BodyLen);
		break;
	case 10501:
		//	printf("MSG:%u\n", MsgID);
		RequestFishLogin(Client, Body, BodyLen);
		break;
	case 11451:
		//	printf("MSG:%u\n", MsgID);
		RequestGetPlayerEventCfg(Client, Body, BodyLen);
		break;
	case 11452:
		//	printf("MSG:%u\n", MsgID);
		RequestGetPlayerEvent(Client, Body, BodyLen);
		break;
	case 11474:
		RequestGetWizardHomeBaseInfo(Client, Body, BodyLen);
		break;
	case 13710:
		//printf("MSG:%u\n", MsgID);//请求车库配置
		//RequestC2SGetKartAltasConfig(Client, Body, BodyLen);
		break;
	case 13705:
		RequestC2SSearchKartAltas(Client, Body, BodyLen);
		break;
#ifndef ZingSpeed
	case 317://请求获取赛车皮肤数据
		//printf("请求赛车皮肤配置MSG:%u\n", MsgID);
		RequestGetShapeRefitCfg(Client, Body, BodyLen);
		break;
	case 319:
		//printf("请求传奇皮肤操作:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestShapeLegendOperate(Client, Body, BodyLen);
		break;
	case 424:
		//printf("MSG:%u\n", MsgID);
		//对局请求退出消息424
		//影子挑战请求退出是1501
		RequestLeaveGame(Client, Body, BodyLen);
		break;
	case 1401:
		//签到页面
		RequestC2GSign3Operate(Client, Body, BodyLen);
		break;
	case 24029:
		//printf("活跃中心MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestGetActivityCenterInfo(Client, Body, BodyLen);
		break;
	case 16055:
		//printf("MSG:%u\n", MsgID);
		RequestGetPrivilegeIntroInfo(Client, Body, BodyLen);
		break;
	case 20079:
		
		Body += 8;
		temp = Read16(Body);//0x1立即竞速
		Body += 6;
		temp2 = Read32(Body);
		if (temp2 != 0)
		{
			temp3 = Read32(Body);//指定赛道匹配
		}
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		//RequestAddToMatchQueue(Client, Body, BodyLen);

		if (temp == 0x8)
		{
			//ResponseStartTimerChallenge2(Client); 
			break;
			//龙晶大闯关
		}
		else if (temp == 0x0)//联机边境
		{
			if (Borderset[0] == 0)
			{
				ResponseStartGame(Client, "边境关闭!");
				break;
			}
			if (Borderset[1] == 0)
			{
				ResponseStartBorderGame(Client, temp, temp3);
			}
			else
			{
				ResponseStartQuickMatchGame(Client, temp, temp3);
			}
			break;

		}
		else if (temp == 0x1)//单人立即竞速
		{
			//printf("temp:%u\n", temp);
			ResponseStartQuickMatchGame(Client, temp, temp3);
			break;

		}

		else if (temp == 0xa)//联机排位
		{
			if (Rankset[0] == 0)
			{
				ResponseStartGame(Client, "排位关闭!");
				break;
			}
			if (Rankset[1] == 0)
			{

				ResponseStartRankedGame(Client, temp, temp3);
			}
			else
			{
				ResponseStartQuickMatchGame(Client, temp, temp3);
			}

			break;
			//排位
		}
		break;
	case 20080:
		RequestCancelMatch(Client);
		//取消匹配
	case 20210:// 组队匹配 排位 开始
		RequestAddToTeamMatchQueue(Client, Body, BodyLen);
		break;
	case 20083:
		NotifyBorderGameCondition(Client);
		//RequestBuyCommodity(Client, Body, BodyLen);
		break;
	case 703:
		//RequestPVPHello
		SendToClient(Client, 703, (BYTE*)"\x00\x00", 2, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		break;
	case 20082:
		//printf("RequestEnterMatchRoom MSG:%u\n", MsgID);
		//printf("ServerID:%u\n", Client->ServerID);
		//printf("ConnID:%u\n", Client->ConnID);
		RequestEnterMatchRoom(Client, Body, BodyLen);
		break;
	case 697:
		//printf("RequestPVPLogin MSG:%u\n", MsgID);
		//RequestPVPLogin(Client, Body, BodyLen);
		SendToClient(Client, 697, (BYTE*)"\x00\x00", 2, Client->ServerID, FE_PLAYER, Client->ServerID, Response);
		break;
	case 21110:
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestSecondRefitKart(Client, Body, BodyLen);
		break;
	case 21111:
		//printf("MSG:%u\n", MsgID);
		RequestSecondGetKartRefitLimitCfg(Client, Body, BodyLen);
		break;
	case 24201:
		//printf("MSG:%u\n", MsgID);
		//RequestGetItemTimeLimtCfg(Client, Body, BodyLen);
		break;
	case 881://创建城邦
		RequestC2GCreateWonderLand(Client, Body, BodyLen);
		break;
	case 895://检测城邦名字
		RequestC2GCheckWonderLandName(Client, Body, BodyLen);
		break;
	case 24471: // 魔法阵抽奖
		ResponseMagicHouseCallOn(Client, Body, BodyLen);
		break;
	case 24470: // 魔法阵抽奖
		RequestGetMagicHouseInfo(Client, Body, BodyLen);
		break;
	case 24786: // 魔法阵抽奖 商店
		ResponseGetExchangeShopInfo(Client, Body, BodyLen);
		break;
	case 24787: // 魔法阵抽奖 商店 兑换道具
		ResponseDoShopExchange(Client, Body, BodyLen);
		break;
	case 11216:
		RequestUpdateCustomMapList(Client, Body, BodyLen);
		break;
	case 24202:
		//printf("MSG:%u\n", MsgID);
		//龙晶大闯关挑战配置
		RequestHyperSpaceJumboGetCfg(Client, Body, BodyLen); //
		break;
	case 24251:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestQuickRPC(Client, Body, BodyLen);
		break;
	case 24215:
		//printf("MSG:%u\n", MsgID);
		//RequestGetKeyTranslateInfoNew(Client, Body, BodyLen);
		break;
	case 24258:
		//printf("MSG:%u\n", MsgID);
		//RequestTimerChallenge2ndMoreHallInfo(Client, Body, BodyLen);
		break;
	case 24391:
		//printf("MSG:%u\n", MsgID);
		//RequestWeRelayCommonCfg(Client, Body, BodyLen);
		break;
	case 24465:
		RequestGetCommonBoxAward(Client, Body, BodyLen);
		break;
	case 24466:
		ResponseGetCommonBoxAward(Client, Body, BodyLen);
		break;
	case 28321:
		//ResponsePreGetCommonBoxAward2(Client, Body, BodyLen);
		ResponseGetCommonBoxAward2(Client, Body, BodyLen);
		//PrintfBody(Client, MsgID, Body, BodyLen);
	case 24721:
		//printf("MSG:%u\n", MsgID);
		//RequestSSCOpenStatus(Client, Body, BodyLen);
		break;
	case 28421:
		//printf("MSG:%u\n", MsgID);
		RequestReplayOperate(Client, Body, BodyLen);
		break;
#endif
		//ShopServer
	case 20000:
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestBuyCommodity(Client, Body, BodyLen);
	case 316: //选择皮肤
		//changekartskin(Body, MsgID, BodyLen, Client);
		RequestSaveShapeRefitNew(Client, Body, BodyLen);
		break;
	case 168: {//打开宝箱
		//PrintfBody(Client, MsgID, Body, BodyLen);

		{
			//输出打开宝箱日志

			/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
			printf("ResponseOpenBox	Hex:%s\n", pMsg);*/

			LPOpenBoxDef OpenBoxDef = reinterpret_cast<LPOpenBoxDef>(Body);
			UINT Uin = DWORDSWAP(OpenBoxDef->Uin);
			UINT BoxID = DWORDSWAP(OpenBoxDef->BoxID);
			WORD BoxType = WORDSWAP(OpenBoxDef->BoxType);
			DWORD UItemNum = DWORDSWAP(OpenBoxDef->ItemNum);
			WORD KeyType = WORDSWAP(OpenBoxDef->KeyType);
			DWORD KeyID = DWORDSWAP(OpenBoxDef->KeyID);
			DWORD KeyNum = DWORDSWAP(OpenBoxDef->KeyNum);

			if (BoxType == 7) {
				LPOpenBox2Def OpenBox2Def = reinterpret_cast<LPOpenBox2Def>(Body);
				DWORD UItemNum = DWORDSWAP(OpenBox2Def->ItemNum);
				auto ServerLogger = spdlog::get("SpeedServer_logger");
				ServerLogger->info("[打开稀有宝箱][Uin:{:d}][宝箱ID:{:d}][宝箱类型:{:d}][打开数量:{:d}]", Uin, BoxID, BoxType, UItemNum);

			}
			else {
				auto ServerLogger = spdlog::get("SpeedServer_logger");
				ServerLogger->info("[打开普通宝箱][Uin:{:d}]][宝箱ID:{:d}][宝箱类型:{:d}][打开数量:{:d}]", Uin, BoxID, BoxType, UItemNum);
			}

		}

		Body += 8;
		itemid = Read32(Body);//这里普通宝箱这样读取是可以的 但是其他宝箱不是
		Body += 12;
		temp = Read8(Body);//多开次数 打开次数 实际上是4位 int 你这里只是读取一位
		if (temp == 0) {
			temp++;//星宝瓶等道具是0
		}
		if (propflag == 0)
		{
			ResponseStartGame(Client, "抽奖暂时关闭!");
			break;
		}
		if (!isDBtHasItem(Client, itemid, temp))
		{
			ResponseStartGame(Client, "宝箱数量不足!");
			break;
		}
		if (itemid == 62787)//魅力蝴蝶结加魅力
		{
			RequestAddCharm(Client, itemid, temp);

			break;
		}

		Items = GetRandItem(Client, itemid, temp);
		if (Items == NULL) {
			ResponseStartGame(Client, "宝箱里面没有物品请配置宝箱!");
		}
		else
		{
			virtualsend(Client, Items, temp, itemid);
			NotifyClientAddItem(Client, temp, Items);//通知客户端添加道具
		}
		break;

	}
	case 138:
		//紫钻练习场
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		Read32(Body);
		Read32(Body);
		StartSingleGame(Client, Body);
		/*if (Read32(Body) == 0x000006a5)
		{
			StartZiZuanGame(Client);
		}
		else
		{
			Body -= 4;
			StartSingleGame(Client, Body);
		}*/
		break;
	case 119:
		//漂移会触发 
		//printf("MSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestGetSuperN2O(Body, Client);
		break;
	case 10929:
		//printf("RequestGetBattleModeCarSkillInfoListMSG:%u\n", MsgID);
		//PrintfBody(Client, MsgID, Body, BodyLen);
		//ResponseGetBattleModeCarSkillInfoList(Client);
		break;
	case 20097:
		//Uin+Time+2字节flag1+2字节flag2+0x44
		//flag1=0xa //平地小喷
		//0x27 使用氮气
		//PrintfBody(Client, MsgID, Body, BodyLen);
		//break;
	case 24754:
		break;
		ResponsePointChallengeOpenMainBoard(Client);//极限挑战 //

		break;
	case 24236:

		//ResponseStartTimerChallenge(Client);
		break;
	case 24237:
		//RequestReportTimerChallengeEvent(Client,Body,BodyLen);
		break;
	case 24753:
		//极限挑战购买道具 key：586复活卡 588增时卡 590最后一搏
		//PrintfBody(Client, MsgID, Body, BodyLen);
		break;
	case 25000:
		ResponseGetRankedMatchShowInfo(Client);//排位

		break;
	case 25010://排位 禁图
		RequestRankedMatchDoBanMap(Client, Body, BodyLen);
		break;
	case 131:
		RequestChangeIdentity(Client, Body, BodyLen);
		break;
	case 24254:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		//RequestReportTimerChallenge2ndEvent(Client, Body, BodyLen);
		break;

	case 313:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		Body += 8;
		itemid = Read32(Body);
		ResponseGetNewHandCritBoxAwardCfg(itemid, Client);
		break;
	case 20128://查询产出途径
		break;
	case 24756://幸运3选一 结果
		//PrintfBody(Client, MsgID, Body, BodyLen);
		break;
	case 25012:  //请求个人信息面板更多排位数据和赛季飞饰信息
		RequestRankedMatchPersonalPanelInfo(Client, Body, BodyLen);
		break;
	case 28412://置顶
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestDoBagItemShowOperate(Client, Body, BodyLen);
		break;
	case 28379://快速获取随机地图
		//PrintfBody(Client, MsgID, Body, BodyLen);//赛道匹配
		ResponseGetQuickRaceTimeRandMap(Client);
		break;
	case 909://宝石发动通知
		RequestReportSkillStoneTakeEffect(Client, Body, BodyLen);
		break;
	case 134:
		//观战模式
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestChangeOBState(Client, Body, BodyLen);
		break;
	case 713:// 转让房主
		RequestChangeRoomOwner(Client, Body, BodyLen);
		break;
	case 1652://摇号
		RequestRandomOneNobleID(Client, Body, BodyLen);
		break;
	case 1653: // 取消替换皇族ID
		RequestDropRandomNobleID(Client, Body, BodyLen);
		break;
	case 1654: // 替换皇族ID
		RequestReplaceNobleID(Client, Body, BodyLen);
	case 912:
		RequestRemoveSkillStone(Client, Body, BodyLen);
		break;
	case 905:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestCompositeSkillStone(Client, Body, BodyLen);
		break;
	case 420:
		//仓库状态
		RequestGetWareHouseStatus(Client, Body, BodyLen);
		break;
	case 421:
		//仓库列表
		RequestGetWareHouseItemList(Client, Body, BodyLen);
		break;
	case 1618: //佩戴称号
		RequestWearAppellation(Client, Body, BodyLen);
		break;
	case 1619: //取消佩戴称号
		RequestUnwearAppellation(Client, Body, BodyLen);
		break;
	case 422:
		//存取仓库
		RequestDoWareHouseOperation(Client, Body, BodyLen);
		break;
	case 21036:
		//批量仓库
		RequestDoWareHouseOperationBatch(Client, Body, BodyLen);
		break;
	case 24724:
		RequestGetPwdRedEnvelopeContent(Client, Body, BodyLen);
		break;
	case 24723://口令红包 输入口令
		RequestSendPwdRedEnvelope(Client, Body, BodyLen);
		break;
	case 20040: // 天天爱升级 领取经验
		ResponseC2SReceiveTimesExperience(Client, Body, BodyLen);
		break;
	case 20041: // 天天爱升级 冻结经验
		ResponseC2SFrostThawTimesExperience(Client, Body, BodyLen);
		break;
	case 20042: // 天天爱升级
		ResponseC2SGetTimesExperienceInfo(Client, Body, BodyLen);
		break;
	case 133:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestCheckName(Client, Body, BodyLen);
		break;
	case 21035:
		RequestBatchDeleteItem(Client, Body, BodyLen);
		break;
	case 11356:
		RequestGetShortCutSet(Client, Body, BodyLen);
		break;
	case 24507:
		RequestGetMagicLampCfg(Client, Body, BodyLen);
		break;
	case 24508:
		RequestMagicLampLightOn(Client, Body, BodyLen);
		break;
	case 20002:
		RequestGetCfgFile(Client, Body, BodyLen);
		break;
	case 24352:
		RequestGetLoveBabyInfo(Client, Body, BodyLen);
		break;
	case 24386:
		RequestChangeLoverBabyEquipStatus(Client, Body, BodyLen);
		break;
	case 251:
		RequestDanceGetRoomList(Client, Body, BodyLen);
		break;
	case 252:
		RequestDanceEnterRoom(Client, Body, BodyLen);
		break;
	case 24726:
		RequestGetMagicCupCfg(Client, Body, BodyLen);
		break;
	case 24727:
		RequestGetTempBoxItemInfo(Client, Body, BodyLen);
		break;
	case 24728:
		RequestMagicCupGetAward(Client, Body, BodyLen);
		break;
	case 24729:
		//PrintfBody(Client, MsgID, Body, BodyLen);
		RequestMagicCupExchangePiece(Client, Body, BodyLen);
		break;
	case 15000:
		RequestCreateGuild(Client, Body, BodyLen);
		break;
	case 15002:
		RequestRemoveMember(Client, Body, BodyLen);
		break;
	case 15010:
		RequestApplyJoinGuild(Client, Body, BodyLen);
		break;
	case 15013:
		RequestReplyJoinGuild(Client, Body, BodyLen);
		break;
	case 15004:
		RequestGetGuildList(Client, Body, BodyLen);
		break;
	case 15003:
		RequestGuildDetail(Client, Body, BodyLen);
		break;
	case 15009:
		RequestFindGuild(Client, Body, BodyLen);
		break;
	case 158:
		RequestUseItem(Client, Body, BodyLen);
		break;
	case 28435:
		RequestRankedMatchTopRaceOpt(Client, Body, BodyLen);//巅峰赛
		break;
	case 11411:
		RequestGetAuctionCfg(Client, Body, BodyLen);
		break;
	case 11412:
		RequestGetParticipateAuction(Client, Body, BodyLen);
		break;
	case 11413:
		RequestGetCurAuctionInfo(Client, Body, BodyLen);
		break;
	case 11414:
		RequestGetAuctionList(Client, Body, BodyLen);
		break;
	case 11415:
		RequestBidAuctionCommodity(Client, Body, BodyLen);
		break;
	case 11418:
		RequestPayAuctionCommodity(Client, Body, BodyLen);
		break;
	case 11419:
		RequestGetSingleAuctionInfo(Client, Body, BodyLen);
		break;
	default:
		//printf("未知消息:%u\n",MsgID);//
		//fflush(stdout);//
		//PrintfBody(Client, MsgID, Body, BodyLen);//
		break;
	case 25130: // 每日一抽 打开
		ResponseGetDailyExtractShowInfo(Client, Body, BodyLen);
		break;
	case 25131: // 每日一抽 试试手气 抽奖
		ResponseDailyExtractInfo(Client, Body, BodyLen);
		break;
	case 25132: // 每日一抽 选定奖励
		ResponseChooseAwardForDailyExtract(Client, Body, BodyLen);
		break;
	case 1702:
		RequestBattleRecord(Client, Body, BodyLen); //对战
		break;
	case 1703:
		RequestBattleRecordOne(Client, Body, BodyLen);
		//RequestFindPlayerByQQ(Client, Body, BodyLen);
		break;
	}
}
void RequestBattleRecord(ClientNode* Client, BYTE* Body, size_t BodyLen) {
	std::vector<BYTE> buf(819200); BYTE* p = buf.data();
	size_t len;
	int count = 0;
	Write16(p, 0);
	Write32(p, Client->Uin);
	Write16(p, 1);

	BYTE* pInfo = p;
	Write16(pInfo, 0);

	{
		Write16(pInfo, 1);

		BYTE* pMapNum = pInfo;
		Write16(pInfo, 0);


		const char* sql = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;
		sql = "SELECT * FROM (SELECT a.mapid, b.Ranking, a.recordid, a.gamemode, a.datetime FROM BattleRecord a JOIN battledetails b ON a.recordid = b.Recordid WHERE b.Uin = ? ORDER BY a.datetime DESC LIMIT 50) AS subquery ORDER BY datetime asc;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Client->Uin);
			while (sqlite3_step(stmt) == SQLITE_ROW) {
				count++;
				BYTE* pMapInfo = pInfo;
				Write16(pMapInfo, 0);

				Write32(pMapInfo, sqlite3_column_int(stmt, 0));
				Write16(pMapInfo, sqlite3_column_int(stmt, 1));
				Write32(pMapInfo, sqlite3_column_int(stmt, 4));
				Write32(pMapInfo, sqlite3_column_int(stmt, 2));
				Write32(pMapInfo, sqlite3_column_int(stmt, 3));

				len = pMapInfo - pInfo;
				Set16(pInfo, (WORD)len);
				pInfo += len;
			}
		}
		Set16(pMapNum, (WORD)count);
		sqlite3_finalize(stmt);
		stmt = NULL;
	}

	len = pInfo - p;
	Set16(p, (WORD)len);
	p += len;

	len = p - buf.data();
	SendToClient(Client, 1702, buf.data(), len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestBattleRecordOne(ClientNode* Client, BYTE* Body, size_t BodyLen) {

	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	Read16(p);
	UINT recordid = Read32(p);
	int targetIndex;
	
	ResponseBattleRecordOne(Client, recordid);
}
//gdk转utf8
char* gbkToUtf8Windows(const char* gbkStr) {
	if (gbkStr == nullptr) {
		std::cerr << "Input gbkStr is null." << std::endl;
		return nullptr;
	}

	int gbkLen = MultiByteToWideChar(CP_ACP, 0, gbkStr, -1, nullptr, 0);
	if (gbkLen == 0) {
		std::cerr << "MultiByteToWideChar failed for gbk to wide char conversion." << std::endl;
		return nullptr;
	}

	wchar_t* wideCharBuf = new wchar_t[gbkLen];
	if (!MultiByteToWideChar(CP_ACP, 0, gbkStr, -1, wideCharBuf, gbkLen)) {
		std::cerr << "MultiByteToWideChar failed for gbk to wide char conversion." << std::endl;
		delete[] wideCharBuf;
		return nullptr;
	}

	int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wideCharBuf, -1, nullptr, 0, nullptr, nullptr);
	if (utf8Len == 0) {
		std::cerr << "WideCharToMultiByte failed for wide char to utf8 conversion." << std::endl;
		delete[] wideCharBuf;
		return nullptr;
	}

	char* utf8Buf = new char[utf8Len];
	if (!WideCharToMultiByte(CP_UTF8, 0, wideCharBuf, -1, utf8Buf, utf8Len, nullptr, nullptr)) {
		std::cerr << "WideCharToMultiByte failed for wide char to utf8 conversion." << std::endl;
		delete[] utf8Buf;
		delete[] wideCharBuf;
		return nullptr;
	}

	char* result = new char[utf8Len + 1];
	strcpy(result, utf8Buf);
	result[utf8Len] = '\0';

	delete[] utf8Buf;
	delete[] wideCharBuf;

	return result;
}
//utf8转gdk
//utf8转gdk
char* utf8ToGbk(const char* utf8Str) {
	if (utf8Str == nullptr) {
		std::cerr << "Input utf8Str is null." << std::endl;
		return nullptr;
	}

	int utf8Len = MultiByteToWideChar(CP_UTF8, 0, utf8Str, -1, nullptr, 0);
	if (utf8Len == 0) {
		std::cerr << "MultiByteToWideChar failed for utf8 to wide char conversion." << std::endl;
		return nullptr;
	}

	wchar_t* wideCharBuf = new wchar_t[utf8Len];
	if (!MultiByteToWideChar(CP_UTF8, 0, utf8Str, -1, wideCharBuf, utf8Len)) {
		std::cerr << "MultiByteToWideChar failed for utf8 to wide char conversion." << std::endl;
		delete[] wideCharBuf;
		return nullptr;
	}

	int gbkLen = WideCharToMultiByte(CP_ACP, 0, wideCharBuf, -1, nullptr, 0, nullptr, nullptr);
	if (gbkLen == 0) {
		std::cerr << "WideCharToMultiByte failed for wide char to gbk conversion." << std::endl;
		delete[] wideCharBuf;
		return nullptr;
	}

	char* gbkBuf = new char[gbkLen];
	if (!WideCharToMultiByte(CP_ACP, 0, wideCharBuf, -1, gbkBuf, gbkLen, nullptr, nullptr)) {
		std::cerr << "WideCharToMultiByte failed for wide char to gbk conversion." << std::endl;
		delete[] gbkBuf;
		delete[] wideCharBuf;
		return nullptr;
	}

	char* result = new char[gbkLen + 1];
	strcpy(result, gbkBuf);
	result[gbkLen] = '\0';

	delete[] gbkBuf;
	delete[] wideCharBuf;

	return result;
}

void ResponseBattleRecordOne(ClientNode* Client, UINT Recordid) {
	std::vector<BYTE> buf(819200); BYTE* p = buf.data();
	size_t len;
	char* NickName = NULL;
	char* newname = NULL;
	int count = 0;
	

	Write16(p, 0);
	Write32(p, Client->Uin);

	Write16(p, 1);
	Write16(p, 0);
	Write16(p, 0);

	BYTE* pInfo = p;
	Write16(pInfo, 0);


	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	sql = "SELECT count(1) FROM battledetails a,baseinfo b WHERE a.Uin = b.uin and a.recordid =?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Recordid);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			count = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (count == 0) return;

	Write16(pInfo, count);

	sql = "SELECT b.nickname,a.* FROM battledetails a,baseinfo b WHERE a.Uin = b.uin and a.recordid =? ORDER BY CASE WHEN ranking = -1 THEN 99 ELSE ranking END,ranking asc;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Recordid);
		while (sqlite3_step(stmt) == SQLITE_ROW) {
			BYTE* pBaseInfo = pInfo;
			Write16(pBaseInfo, 0);

			Write32(pBaseInfo, sqlite3_column_int(stmt, 2));

			NickName = (char*)sqlite3_column_text(stmt, 0);
			newname = utf8ToGbk(NickName);


			memset(pBaseInfo, 0, 17);
			if (newname) {

				memcpy((char*)pBaseInfo, newname, strlen(newname));
				delete[] newname;
				newname = NULL;
			}
			
			
	
			
			
			pBaseInfo += 17;
			Write32(pBaseInfo, sqlite3_column_int(stmt, 6));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 7));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 8));
			Write32(pBaseInfo, 0);
			Write32(pBaseInfo, sqlite3_column_int(stmt, 9));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 10));

			Write32(pBaseInfo, 0);
			Write32(pBaseInfo, 1);
			Write32(pBaseInfo, 0);

			Write32(pBaseInfo, sqlite3_column_int(stmt, 11));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 12));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 13));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 14));
			Write32(pBaseInfo, sqlite3_column_int(stmt, 15));

			memset(pBaseInfo, 0, 49);
			pBaseInfo += 49;

			Write8(pBaseInfo, sqlite3_column_int(stmt, 17));

			memset(pBaseInfo, 0, 32);
			pBaseInfo += 32;

			len = pBaseInfo - pInfo;
			Set16(pInfo, (WORD)len);
			pInfo += len;

			
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	len = pInfo - p;
	Set16(p, (WORD)len);
	p += len;

	len = p - buf.data();
	SendToClient(Client, 1703, buf.data(), len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	
	
}


//void ResponseStartTimerChallenge2(ClientNode* Client)
//{
//	Client->TaskID = 0xFFFF;
//	Client->GameID = 2;
//	Client->TotalRound = 1;
//	Client->Loop = false;
//	Client->FinishTime = 0;
//	Client->Round = 0;
//	Client->PassedCheckPoint = 0;
//	Client->MapCompatibilityMode = true;
//	Client->EndCheckPoint = 0xFFFF;//结束点暂未定义 可以根据24256消息
//	BYTE* p = StartTimerChallenge2;
//	p += 57;
//	Write32(p, Client->Uin);
//	p += 82;
//	Write32(p, Client->Uin);
//	Write32(p, Client->KartID);
//	p += 104;
//	Write32(p, Client->Uin);
//	p += 196;
//	Write32(p, Client->Uin);
//	p += 20;
//	Write32(p, Client->Uin);
//	//ResponseAddToMatchQueue(Client, 0x8);
//	//NotifyMatchResult(Client, 0x8);
//	//NotifyTimerChallenge2ndCommonInfo
//	const char* buf1 = "\x01\xc1\x00\x00\x00\x02\x00\xd4\x13\x00\x63\x00\x01\x00\x02\x00\x03\x00\x05\x00\x06\x00\x07\x00\x09\x00\x0a\x00\x0b\x00\x0d\x00\x0e\x00\x0f\x00\x11\x00\x12\x00\x13\x00\x16\x00\x17\x00\x18\x00\x19\x00\x1a\x00\x1b\x00\x1d\x00\x1e\x00\x1f\x00\x21\x00\x22\x00\x23\x00\x25\x00\x26\x00\x27\x00\x2a\x00\x2b\x00\x2c\x00\x2e\x00\x2f\x00\x30\x00\x32\x00\x33\x00\x34\x00\x37\x00\x38\x00\x39\x00\x3a\x00\x3b\x00\x3c\x00\x3e\x00\x3f\x00\x40\x00\x43\x00\x44\x00\x45\x00\x46\x00\x47\x00\x48\x00\x49\x00\x4a\x00\x4b\x00\x4c\x00\x4d\x00\x4e\x00\x4f\x00\x50\x00\x51\x00\x5e\x00\x5f\x00\x60\x00\x61\x00\x62\x00\x63\x00\x64\x00\x65\x00\x66\x00\x67\x00\x68\x00\x69\x00\x6a\x00\x6b\x00\x6c\x00\x6d\x00\x6e\x00\x6f\x00\x70\x00\x71\x00\x72\x00\x73\x00\x74\x00\x75\x00\x82\x00\x83\x00\x84\x00\x85\x00\x86\x00\x87\x00\x8e\x00\x8f\x00\x90\x00\x91\x00\x92\x00\x93\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6e\x11\x00\x30\x00\x04\x00\x08\x00\x0c\x00\x10\x00\x14\x00\x15\x00\x1c\x00\x20\x00\x24\x00\x28\x00\x29\x00\x2d\x00\x31\x00\x35\x00\x36\x00\x3d\x00\x41\x00\x42\x00\x52\x00\x53\x00\x54\x00\x55\x00\x56\x00\x57\x00\x58\x00\x59\x00\x5a\x00\x5b\x00\x5c\x00\x5d\x00\x76\x00\x77\x00\x78\x00\x79\x00\x7a\x00\x7b\x00\x7c\x00\x7d\x00\x7e\x00\x7f\x00\x80\x00\x81\x00\x88\x00\x89\x00\x8a\x00\x8b\x00\x8c\x00\x8d\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x6d\x01\x00\x6a\x00\x00\x00\x00\x00\x00\x51\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x10\x02\x4d\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x02\x4d\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x02\x4e\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x1b\x58\x00\x00\x00\x01\x50\x0f\x01\x00\x00\x4e\x20\x00\x00\x00\x01\x00\x00\x00\x01\x00\x00\x23\x28\x01\x00\x53\x00\x00\x27\x11\x01\x00\x4c\x00\x12\x00\x00\x00\x01\x00\x00\x00\x02\x00\x00\x00\x03\x00\x00\x00\x05\x00\x00\x00\x06\x00\x00\x00\x07\x00\x00\x00\x09\x00\x00\x00\x0a\x00\x00\x00\x0b\x00\x00\x00\x0d\x00\x00\x00\x0e\x00\x00\x00\x0f\x00\x00\x00\x12\x00\x00\x00\x13\x00\x00\x00\x11\x00\x00\x00\x16\x00\x00\x00\x17\x00\x00\x00\x18\x01\x00\x01\x00\x00";
//
//	//NotifyTimerChallenge2ndEvent
//	const char* buf2 = "\x00\x00\x00\x07\x00\x00\x00\x06\x00\x00\x00\x00\x00\x01\x38\x80\x00\x01\x38\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00";
//	//开始计时
//	const char* buf3 = "\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x38\x80\x00\x01\x38\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x61\x6c";
//	//技能显示在notifygamebegin
//	SendToClient(Client, 509, StartTimerChallenge2, 816, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
//	NotifyKartPhysParam(Client, NULL);
//	SendToClient(Client, 24256, (BYTE*)buf1, 565, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
//	SendToClient(Client, 24255, (BYTE*)buf2, 91, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
//	//NotifyOtherKartStoneInfo(Client);
//
//	NotifyRaceBegin(Client);
//
//	SendToClient(Client, 24255, (BYTE*)buf3, 91, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
//	if (Client->JumpThread == 0)
//	{
//		HANDLE jump = CreateThread(NULL, 0, OnSingleJump, Client, 0, NULL);
//		if (jump)
//		{
//			Client->JumpThread = 1;
//			CloseHandle(jump);
//		}
//	}
//}
//获取好友列表在线状态
void RequestC2GGetPlayerStatus(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	USHORT Num = Read16(p);
	ItemStatus* aItemStatus = (ItemStatus*)malloc(sizeof(ItemStatus) * Num);
	for (size_t i = 0; i < Num; i++) {
		aItemStatus[i].ItemID = Read32(p);
	}
	ResponseC2GGetPlayerStatus(Client, Num, aItemStatus);
}

void ResponseC2GGetPlayerStatus(ClientNode* Client, USHORT Num, ItemStatus* aItemStatus)
{
	int n = 0;
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, Num);			 // Num
	for (size_t i = 0; i < Num; i++)
	{ // PlayerStatus
		BYTE* pPlayerStatus = p;
		Write16(pPlayerStatus, 0); // len

		Write32(pPlayerStatus, aItemStatus[i].ItemID); // Uin

		Write8(pPlayerStatus, GetClient(aItemStatus[i].ItemID) ? 1 : 0);	   // IsOnLine

		Write32(pPlayerStatus, 1);	   // PlayerStatus
		Write16(pPlayerStatus, 1);	   // ServerType
		Write8(pPlayerStatus, 1);	   // GVoiceState

		len = pPlayerStatus - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24053, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
char* ResponseOnlinePlayerList()
{
	int onlineNum = Clients.size();
	std::string NickNameList = "在线的玩家：";


	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* OnlineClient = iter->second;
		if (OnlineClient)
		{
			char* NickName = OnlineClient->NickName;
			NickNameList += NickName;
			NickNameList += ",";
		}
		iter++;
	}
	NickNameList = NickNameList.substr(0, NickNameList.length() - 1);
	char* charResult = new char[NickNameList.length() + 1];
	strcpy(charResult, NickNameList.c_str());

	return charResult;
}

void RequestWearAppellation(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UCHAR Type = Read8(p);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "update BaseInfo set WearAppellation = ? where Uin = ?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Type);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	ResponseWearAppellation(Client, Type);
}


void ResponseWearAppellation(ClientNode* Client, UCHAR Type)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0);	 // ResultId
	Write8(p, Type); // Type

	len = p - buf;
	SendToClient(Client, 1618, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestUnwearAppellation(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UCHAR Type = Read8(p);

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "update BaseInfo set WearAppellation = 0 where Uin = ?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;



	ResponseUnwearAppellation(Client, Type);
}
void ResponseUnwearAppellation(ClientNode* Client, UCHAR Type)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0);	 // ResultId
	Write8(p, Type); // Type

	len = p - buf;
	SendToClient(Client, 1619, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

//通知拥有的称号列表
void NotifyAppellationList(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write8(p, Appellations.size()); // AppellationNum
	std::map<UINT, AppellationInfo*>::iterator iter;

	for (iter = Appellations.begin(); iter != Appellations.end(); iter++)
	{ // Achieves
		AppellationInfo* AppellationInfo = iter->second;
		if (!AppellationInfo)
		{
			continue;
		}
		BYTE* pRecord = p;
		Write16(pRecord, 0); // len

		Write8(pRecord, AppellationInfo->Type);		  // Type
		Write8(pRecord, AppellationInfo->Level);	  // Level
		Write8(pRecord, 0);							  // Status
		Write8(pRecord, AppellationInfo->Difficulty); // Difficulty
		Write32(pRecord, AppellationInfo->MapId);	  // MapId
		Write32(pRecord, AppellationInfo->Value);	  // Value

		len = pRecord - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 1616, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);

}
void RequestGetSuperN2O(BYTE* Body, ClientNode* Client)
{
	UINT temp = 0;
	Read32(Body);//Uin
	Read32(Body);//Time
	Read32(Body);// DriftFlag
	temp = Read32(Body);//当前漂移集气总量0x03e8==1000时获得一个氮气
	Client->SuperJetKartFuelInc += temp;//总量
	Client->CurrentAccelerateFuel += temp;//临时量
	//if (Client->CurrentAccelerateFuel >= 1000 && Client->KartSkinID == 127616)
	if (Client->CurrentAccelerateFuel >= 1000 && (Client->KartSkinID == 127616
		|| Client->KartSkinID == 135165 || Client->KartSkinID == 144521 || Client->KartSkinID == 135166 || Client->KartSkinID == 135167 || Client->KartSkinID == 135168 ||
		Client->KartSkinID == 138124 || Client->KartSkinID == 138125 || Client->KartSkinID == 138126 || Client->KartSkinID == 138127 || Client->KartSkinID == 110710))
	{
		ResponseGetSuperN2O(Client);
		return;
	}
	else if (temp != 1000)//完美集气获得一个超级氮气
	{
		return;
	}
	if (Client->SuperN2O != 0)
		ResponseGetSuperN2O2(Client);
	else
		return;
}
void RequestRankedMatchPersonalPanelInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT DstUin = Read32(p);
	UINT Time = Read32(p);
	ResponseRankedMatchPersonalPanelInfo(Client);
}
void ResponseRankedMatchPersonalPanelInfo(ClientNode* Client)
{
	BYTE buf[8192 * 2];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, 0);			 // ResltID
	Write16(p, 37);			 // SeasonRecordInfoNums
	for (size_t i = 0; i < 37; i++)
	{ // SeasonRecordInfos
		BYTE* pSeasonRecordInfos = p;
		Write16(pSeasonRecordInfos, 0); // len

		Write32(pSeasonRecordInfos, i + 1);	 // SeasonID
		Write32(pSeasonRecordInfos, 451);	 // MapID
		Write32(pSeasonRecordInfos, 999);	 // RaceNums
		Write32(pSeasonRecordInfos, 999);	 // WinNums
		Write32(pSeasonRecordInfos, 999);	 // FinishNums
		Write32(pSeasonRecordInfos, 999);	 // ArenaWinNums
		Write32(pSeasonRecordInfos, 999);	 // ArenaRaceNums
		Write32(pSeasonRecordInfos, 999);	 // ArenaFiveWinNums
		Write32(pSeasonRecordInfos, 127616); // CommonlyUsedKartID
		Write32(pSeasonRecordInfos, 999);	 // MaxContinuousWinNums
		Write32(pSeasonRecordInfos, 999);	 // CurrentContinuousWinNums
		Write32(pSeasonRecordInfos, 999);	 // SeasonRankTop1Nums
		Write32(pSeasonRecordInfos, 999);	 // SeasonFinishNums
		Write32(pSeasonRecordInfos, 127616); // BenmingKartID

		len = pSeasonRecordInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 31); // FeishInfoNums
	UINT FeishiInfos[] =
	{
		146571, 144224, 139858, 138190, 136523, 134945, 133506, 132001, 130616, 130615, 129238, 127502, 126527, 124741, 123296, 121988, 120356, 118859, 100076,
		102969, 104125, 105686, 108387, 109443, 124742, 126526, 126527, 127502, 127503, 129237, 129238 };
	for (size_t i = 0; i < 31; i++)
	{ // FeishiInfos
		BYTE* pFeishiInfos = p;
		Write16(pFeishiInfos, 0); // len

		Write32(pFeishiInfos, FeishiInfos[i]); // FeishItemID
		Write32(pFeishiInfos, 0);			   // FeiShiDescLen
		Write8(pFeishiInfos, 1);			   // HaveOrNot

		len = pFeishiInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); // SeasonDesInfoNums
	for (size_t i = 0; i < 0; i++)
	{ // RankedMatchSeasonDesInfos
		BYTE* pRankedMatchSeasonDesInfos = p;
		Write16(pRankedMatchSeasonDesInfos, 0); // len

		Write32(pRankedMatchSeasonDesInfos, i + 1);						// SeasonID
		//WriteString(pRankedMatchSeasonDesInfos, "空白", MaxNickName); // SeasonName[]

		len = pRankedMatchSeasonDesInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 37); // SeasonSuperRaceInfoNums
	for (size_t i = 0; i < 37; i++)
	{ // SuperRaceInfo
		BYTE* pSuperRaceInfo = p;
		Write16(pSuperRaceInfo, 0); // len

		Write32(pSuperRaceInfo, i + 1); // SeasonID
		Write32(pSuperRaceInfo, 999);	// SuperRaceTotalRank
		Write32(pSuperRaceInfo, 999);	// SuperRaceTotalRaceNums
		Write32(pSuperRaceInfo, 999);	// SuperRaceTotalFinishNums
		Write32(pSuperRaceInfo, 0);		// Para1
		Write32(pSuperRaceInfo, 0);		// Para2
		Write32(pSuperRaceInfo, 0);		// Para3
		Write32(pSuperRaceInfo, 0);		// Para4
		Write32(pSuperRaceInfo, 0);		// Para5

		len = pSuperRaceInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 10);	 // BestSpeedGodShowStep
	Write32(p, 999); // MaxSeasonRankTop1Nums
	Write32(p, 999); // MaxSeasonFinishNums

	len = p - buf;
	SendToClient(Client, 25012, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
//获取随机地图id
UINT GetRandMap(short MapID)//0全随 1速度随机 2人气随机 5边境随机 8赛事随机 13经典随机 16排位随机
{
	//全随 云游天府 415
	//边境 维京海港 302
	//赛事 玄门 380
	//排位 拉力 262
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int allmap = 0;
	int randindex = 0;
	UINT mapid = 0;

	//SELECT AllMap FROM MapRand ORDER BY RANDOM() LIMIT 1;
	if (MapID == 5) //边境随机
	{
		//sql = "SELECT count(BorderMap) FROM MapRand;";
		sql = "SELECT BorderMap FROM MapRand WHERE BorderMap IS NOT NULL ORDER BY RANDOM() LIMIT 1;";
	}
	else if (MapID == 8) //赛事随机
	{
		//sql = "SELECT count(EventMap) FROM MapRand;";
		sql = "SELECT EventMap FROM MapRand WHERE EventMap IS NOT NULL ORDER BY RANDOM() LIMIT 1;";
	}
	else if (MapID == 16) //排位随机
	{
		//sql = "SELECT count(RankMap) FROM MapRand;";
		sql = "SELECT RankMap FROM MapRand WHERE RankMap IS NOT NULL ORDER BY RANDOM() LIMIT 1;";
	}
	else //全随 速度随机 人气随机 经典随机
	{
		//sql = "SELECT count(AllMap) FROM MapRand;";
		sql = "SELECT AllMap FROM MapRand WHERE AllMap IS NOT NULL ORDER BY RANDOM() LIMIT 1;";
	}
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			mapid = sqlite3_column_int(stmt, 0);  //获取随机地图的mapid
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//if (mapid == 0)   //若获取到的随机地图mapid为0，则直接返回114（道具练习场）  该判断可注释
	//	return 256; //114道具练习场 256城市网吧

	//std::cout << "随机选中的mapId" << mapid << std::endl;

	return mapid;

}
//系统通知
void SystemNotify(ClientNode* Client, const char* Content, short clength)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;



	Write8(p, 1); //BugletNum
	for (size_t i = 0; i < 1; i++)
	{ //BugletInfo
		BYTE* pBugletInfo = p;
		Write16(pBugletInfo, 0); //len

		Write32(pBugletInfo, Client->Uin); //SrcUin
		memset(pBugletInfo, 0, 17);

		memcpy(pBugletInfo, Client->NickName, 17);

		pBugletInfo += 17;
		//WriteString(pBugletInfo, 0); //SrcNickName[]

		memset(pBugletInfo, 0, 17);//SrcGuildName[]
		pBugletInfo += 17;
		Write8(pBugletInfo, 0); //Gender
		Write16(pBugletInfo, clength); //ContentLength
		memcpy(pBugletInfo, Content, clength);
		pBugletInfo += clength;

		//memcpy(pBugletInfo, (BYTE*)"\x0c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x12\x00\x00\x00\x0a\x00\x00\x27\x24\x00\x00\x00\x01\xff\xff\xff\xff\x00\x00", 74);
		//pBugletInfo += 74;

		Write8(pBugletInfo, 15); //BugletType
		Write32(pBugletInfo, 0); //Identify
		Write16(pBugletInfo, 0x107); //VipFlag
		memset(pBugletInfo, 0, 18); //Contentid[]
		pBugletInfo += 18;
		{ //NobleInfo
			BYTE* pNobleInfo = pBugletInfo;
			Write16(pNobleInfo, 0); //len

			Write32(pNobleInfo, 0); //NobleID
			Write8(pNobleInfo, 6); //NobleLevel
			Write32(pNobleInfo, 0); //NoblePoint
			Write32(pNobleInfo, 0); //NobleLeftDays

			len = pNobleInfo - pBugletInfo;
			Set16(pBugletInfo, (WORD)len);
			pBugletInfo += len;
		}
		{ //GuildVipBaseInfo
			BYTE* pGuildVipBaseInfo = pBugletInfo;
			Write16(pGuildVipBaseInfo, 0); //len

			Write8(pGuildVipBaseInfo, 1); //GuildVipLevel
			Write32(pGuildVipBaseInfo, 0); //GuildVipPoint

			len = pGuildVipBaseInfo - pBugletInfo;
			Set16(pBugletInfo, (WORD)len);
			pBugletInfo += len;
		}
		Write8(pBugletInfo, 1); //HasLoverVip
		for (size_t i = 0; i < 1; i++)
		{ //LoverVipInfo
			BYTE* pLoverVipInfo = pBugletInfo;
			Write16(pLoverVipInfo, 0); //len

			Write8(pLoverVipInfo, 1); //LoverVipLevel
			Write32(pLoverVipInfo, 0); //LoverVipPoint
			Write8(pLoverVipInfo, 0); //GrowRate

			len = pLoverVipInfo - pBugletInfo;
			Set16(pBugletInfo, (WORD)len);
			pBugletInfo += len;
		}
		Write8(pBugletInfo, 6); //GardenLevel
		Write32(pBugletInfo, 6); //ConsumeVipLevel
		{ //EmperorInfo
			BYTE* pEmperorInfo = pBugletInfo;
			Write16(pEmperorInfo, 0); //len

			Write8(pEmperorInfo, 6); //EmperorLevel
			Write32(pEmperorInfo, 0); //EmperorPoint
			Write32(pEmperorInfo, 0); //EmperorLeftDays
			Write8(pEmperorInfo, 0); //EmperorGrowRate

			len = pEmperorInfo - pBugletInfo;
			Set16(pBugletInfo, (WORD)len);
			pBugletInfo += len;
		}
		Write8(pBugletInfo, 0); //HasCarLottoryRecord

		len = pBugletInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			SendToClient(DstClient, 555, buf, len, DstClient->ConnID, FE_PLAYER, DstClient->ConnID, Notify);
		}
		iter++;
	}
}
void SwapItem(ItemInfo* ItemsLow, ItemInfo* ItemHigh)
{
	ItemInfo Temp;
	Temp = *ItemsLow;
	*ItemsLow = *ItemHigh;
	*ItemHigh = Temp;
}

int getPartion(ItemInfo* Items, int low, int high)
{
	int key = Items[low].ItemType;
	while (low < high)
	{
		while (low < high && key >= Items[high].ItemType)//降序排序
			high--;
		SwapItem(&Items[low], &Items[high]);

		while (low < high && key <= Items[low].ItemType)
			low++;
		SwapItem(&Items[low], &Items[high]);
	}
	return low;//返回key值的下标
}


void QuitSort(ItemInfo* Items, int low, int high)
{
	if (low < high)
	{
		int keyindex = getPartion(Items, low, high);

		QuitSort(Items, low, keyindex - 1);
		QuitSort(Items, keyindex + 1, high);
	}
}
ItemInfo* GetRandItem(ClientNode* Client, UINT Itemid, short count)
{

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int allitem = 0;
	int alllist = 0;
	int randindex = 0;
	int listindex = 0;
	ItemInfo* Items = NULL;

	UINT Seed = 0;
	UINT SeedTemp = 0;
	UINT ItemType = 0;
	Client->LuckyValue = -1;
	//DWORD dwStart = GetTickCount64(); //取windows启动到现在的流逝时间(毫秒)
	TREASUREBOX* TreasureBox = GetTreasureBox(Itemid);
	if (!TreasureBox)
	{
		return NULL;//如果内存没有
	}
	TreasureAward TreasureAward;
	ItemInfo AwardItem;
	alllist = TreasureBox->TreasureBoxSize;
	if (alllist == 0)
	{
		return NULL;//无物品
	}
	Items = new ItemInfo[count];
	if (!Items)
	{
		return NULL;//创建失败
	}

	sql = "select LuckyValue from TreasureLuckyInfo where Uin=? and ItemID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, Itemid);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Client->LuckyValue = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (Client->LuckyValue == -1)
	{
		Client->LuckyValue = 0;
		sql = "INSERT INTO TreasureLuckyInfo(Uin,ItemID) VALUES(?, ?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, Itemid);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}

	memset(Items, 0, sizeof(ItemInfo) * count);
	std::uniform_int_distribution<int> u(0, 10000000);
	std::default_random_engine e;
	e.seed(time(NULL));
	char hasAward = 0;
	int Dnum = 0;
	for (int j = 0; j < count; j++)
	{
	GetRandAward:
		hasAward = 0;
		TreasureAward = TreasureBox->TreasureAwards[listindex];
		Seed = u(e);
		SeedTemp = TreasureAward.Seed;
		ItemType = TreasureAward.ItemType;
		if (Client->LuckyValue >= LuckyLimit)
			goto GetItem;
		while (SeedTemp < Seed)
		{

			listindex++;
			if (listindex == alllist)
			{
				listindex = 0;//如果都不在范围 再重新计算随机值 直到有
				Seed = u(e);//取(0,100]
			}
			TreasureAward = TreasureBox->TreasureAwards[listindex];
			SeedTemp = TreasureAward.Seed;
			ItemType = TreasureAward.ItemType;
		}

	GetItem:
		allitem = TreasureAward.TreasureAwardSize;
		if (allitem == 0)
		{
			continue;//无物品
		}
		if (listindex == 0)//如果是前8个 按顺序查询出货
		{
			if (Client->LuckyValue < LuckyLimit)
			{
				listindex++;
				goto GetRandAward;
			}
			Client->LuckyValue = 0;//重置幸运
			sql = "SELECT 1 FROM Item Where ItemID=? and Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			for (int i = 0; i < allitem; i++)
			{
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, TreasureAward.AwardItems[i].ItemID);
					sqlite3_bind_int(stmt, 2, Client->Uin);
					if (sqlite3_step(stmt) == SQLITE_ROW)
					{
						hasAward = 1;
					}
					else
					{
						hasAward = 0;
						randindex = i;
						break;
					}
				}
				sqlite3_reset(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			if (hasAward)
			{
				listindex++;
				goto GetRandAward;
			}
		}
		else
		{
			randindex = (UINT)(rand() % allitem);
		}

		AwardItem = TreasureAward.AwardItems[randindex];
		Items[j].ItemID = AwardItem.ItemID;
		Items[j].ItemNum = AwardItem.ItemNum;
		//Items[j].AvailPeriod = -1;//显示永久
		Items[j].ItemType = ItemType;
		Items[j].AvailPeriod = AwardItem.AvailPeriod;
		Items[j].ObtainTime = AwardItem.ObtainTime;

		Dnum++;
		//if (TreasureAward.ItemType != 0 && Dnum < 2)
		//{
		//	std::string Content = "恭喜 玩家/C01【";
		//	Content += Client->NickName;
		//	Content += "】/C09打开 【";

		//	//Content += Getitemname(Itemid);
		//	std::string itemName1 = GetItemName(Itemid);
		//	Content += itemName1;

		//	Content += TreasureBox->Name;

		//	Content += "】获得/C01【";
		//	//Content += AwardItem.Name;

		//	std::string itemName2 = GetItemName(Items[j].ItemID);
		//	Content += itemName2;
		//	Content += "】";
		//	SystemNotify(Client, Content.c_str(), Content.length());  //全服系统通知
		//}
		if (Itemid != 24726)
		{


			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			PlayerDB_AddItem(Client, Client->Uin, Items[j].ItemID, Items[j].ItemNum, Items[j].AvailPeriod, 0);
			//Items[j].ItemNum = PlayerDB_AddItem(Client, Client->Uin, Items[j].ItemID, Items[j].ItemNum, Items[j].AvailPeriod, 0);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		}
		listindex = 0;
	}
	Client->LuckyValue += count;

	sql = "UPDATE TreasureLuckyInfo SET LuckyValue=?  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->LuckyValue);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		sqlite3_bind_int(stmt, 3, Itemid);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (Client->LuckyValue >= LuckyLimit)
	{
		ResponseStartGame(Client, "抽奖幸运值已满下次必出极品!");
	}
	//DWORD dwUsed = GetTickCount64() - dwStart; //计算该函数所消耗的时间
	//printf("getranditem lost:%d ms\n", dwUsed);
	return Items;
}

//新抽奖
//std::string getPremiumNameFromYAML( int itemID) {
//	YAML::Node config;
//	try {
//		config = YAML::LoadFile("item.yml");
//	}
//	catch (const YAML::BadFile& e) {
//		std::cerr << "无法打开 item.yml 文件: " << e.what() << std::endl;
//		return "";
//	}
//
//	for (const auto& itemNode : config) {
//		if (itemNode["ID"] && itemNode["ID"].as< int>() == itemID) {
//			if (itemNode["Name"]) {
//				return itemNode["Name"].as<std::string>();
//			}
//		}
//	}
//	return "";
//}
//ItemInfo* GetRandItem(ClientNode* Client, UINT Itemid, short count)
//{
//	const char* sql = NULL;
//	sqlite3_stmt* stmt = NULL;
//	int result;
//	int allitem = 0;
//	int alllist = 0;
//	int randindex = 0;
//	int listindex = 0;
//	ItemInfo* Items = NULL;
//	double Seed = 0;
//	double SeedTemp = 0;
//	UINT ItemType = 0;
//	TREASUREBOX* TreasureBox = GetTreasureBox(Itemid);
//	if (!TreasureBox)//未在内存中找到指定道具的奖池信息
//	{
//		return NULL;
//	}
//	int BaoDiNum = TreasureBox->BaoDiNum;  //保底数量
//	int LuckyValue = 0;   //现有幸运值
//	int LuckyValueTemp = 0; //现有幸运值备份
//	if (BaoDiNum > 0)  //保底定义大于0，才进行查询幸运值，为0则无保底，无需查询
//	{
//		const char* sql = NULL;
//		sqlite3_stmt* stmt = NULL;
//		int result;
//		bool HasNoLuckyValue = FALSE;
//		//查宝箱幸运值
//		sql = "select luckyvalue from boxbaodi where uin=? and boxid=?;";
//		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//		if (result == SQLITE_OK)
//		{
//			sqlite3_bind_int(stmt, 1, Client->Uin);
//			sqlite3_bind_int(stmt, 2, Itemid);
//			if (sqlite3_step(stmt) == SQLITE_ROW)
//			{
//				LuckyValue = sqlite3_column_int(stmt, 0);
//			}
//			else
//			{
//				HasNoLuckyValue = true;   //没有该宝箱的幸运值
//			}
//		}
//		sqlite3_finalize(stmt);
//		stmt = NULL;
//		if (HasNoLuckyValue)   //没有该宝箱的幸运值，则首次插入该宝箱的幸运值
//		{
//			sql = "INSERT INTO BoxBaoDi(Uin,BoxID,LuckyValue) VALUES(?,?,?);";
//			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//			if (result == SQLITE_OK)
//			{
//				sqlite3_bind_int(stmt, 1, Client->Uin);
//				sqlite3_bind_int(stmt, 2, Itemid);
//				sqlite3_bind_int(stmt, 3, 0);  //默认为0
//				sqlite3_step(stmt);
//			}
//			sqlite3_finalize(stmt);
//			stmt = NULL;
//		}
//		LuckyValueTemp = LuckyValue; //现有幸运值备份
//	}
//	TreasureAward TreasureAward;
//	ItemInfo AwardItem;
//	alllist = TreasureBox->TreasureBoxSize;
//	if (alllist == 0) //指定道具的奖池数量为0
//	{
//		return NULL;
//	}
//	Items = new ItemInfo[count];  //创建抽取到的奖励数组（抽到的物品信息将放在此数组内）
//	if (!Items)
//	{
//		return NULL;//创建失败
//	}
//	memset(Items, 0, sizeof(ItemInfo) * count);
//	char hasAward = 0;
//	bool HasGetAareAward = false;  //是否获取极品奖励
//	//循环从奖池中抽取指定次数
//	for (int j = 0; j < count; j++)
//	{
//	GetRandAward:
//		hasAward = 0;
//		TreasureAward = TreasureBox->TreasureAwards[1];
//		//seed = (rand() % 100) + 1;//取(0,100]  随机数
//		Seed = ((double)rand() / RAND_MAX) * 99.9 + 0.1;
//		SeedTemp = TreasureAward.Seed; //概率
//		ItemType = TreasureAward.ItemType;
//		while (SeedTemp < Seed)
//		{
//			if (BaoDiNum > 0 && !HasGetAareAward && (LuckyValue + count >= BaoDiNum)) //当该道具已抽取总次数加将要抽取次数大于保底数量时 ,从配置文件第一个seed节点里面抽一个稀有奖励
//			{
//				//std::cout << "达到保底要求，直接一个极品" << std::endl;
//				LuckyValue -= BaoDiNum;
//				HasGetAareAward = true;
//				break;
//			}
//			//随机挑选seed节点
//			listindex++;
//			if (listindex == alllist)  //到最后一个
//			{
//				listindex = 0;//如果都不在范围 再重新计算随机值 直到有
//				Seed = (rand() % 100) + 1;//取(0,100]
//			}
//			TreasureAward = TreasureBox->TreasureAwards[listindex];
//			SeedTemp = TreasureAward.Seed;
//			ItemType = TreasureAward.ItemType;
//		}
//		allitem = TreasureAward.TreasureAwardSize;
//		if (allitem == 0)
//		{
//			continue;//无物品
//		}
//		randindex = (UINT)(rand() % allitem);
//		AwardItem = TreasureAward.AwardItems[randindex];  //从已挑选出的seed节点的物品中随机抽取一个物品
//		//抽取到了物品，开始存入items数组内
//		Items[j].ItemID = AwardItem.ItemID;
//		Items[j].ItemNum = AwardItem.ItemNum;
//		Items[j].ItemType = ItemType;  //奖励边框颜色 0普通 1金色极品 2紫色稀有
//		Items[j].AvailPeriod = AwardItem.AvailPeriod; //物品属性： 0数量类型  -1永久类型  其他 期限类型？
//		Items[j].ObtainTime = AwardItem.ObtainTime; //获取时间
//		if (listindex == 0)
//		{//同步查询
//			sql = "select 1 from item where itemid=? and uin=? and availperiod = -1;";  //该装备如果有永久
//			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//			if (result == SQLITE_OK) {
//				sqlite3_bind_int(stmt, 1, Items[j].ItemID);
//				sqlite3_bind_int(stmt, 2, Client->Uin);
//				if (sqlite3_step(stmt) == SQLITE_OK)
//				{
//					hasAward = 1;
//				}
//			}
//			sqlite3_finalize(stmt);
//			stmt = NULL;
//		}
//		if (hasAward)//如果抽到的物品已有永久,则本次抽取重新开始
//		{
//			listindex++;
//			if (BaoDiNum > 0)
//			{
//				LuckyValue = LuckyValueTemp;  //本次抽取重新抽取，现有现有幸运值恢复原值
//				//hasgetaareaward = false;  //当玩家已拥有所有永久稀有物品时，此处的hasgetaareaward为false的话会导致抽奖进入死循环（解决办法是在抽奖开始判断玩家是否已拥有所有永久稀有物品）
//			}
//
//			goto GetRandAward;
//		}
//
//		sql = "begin"; //开始事务
//		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
//
//		//更新数据库，并返回该道具的总数量
//		PlayerDB_AddItem(Client, Client->Uin, Items[j].ItemID, Items[j].ItemNum, Items[j].AvailPeriod, 0);
//		sql = "commit"; //提交事务
//		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
//		listindex = 0;
//			
//		if (Items[j].ItemType != 3) //抽到稀有奖励，全服通知
//			{
//
//				std::string PremiumName = GetItemName(Items[j].ItemID);
//
//				if (!PremiumName.empty()) //当配置文件中存在该稀有奖励名时
//				{
//
//
//
//					/*PremiumName = pItemName->Name;
//					将premiumname转为char*类型
//					charPremiumName = new char[PremiumName.length() + 1];
//					std::strcpy(charPremiumName, PremiumName.c_str());
//					转换为gbk格式
//					PremiumName = myutf8trans(charPremiumName);
//					delete[] charPremiumName;*/
//
//				}
//				
//	
//				std::string prefixedName = "，获得/C10"  + PremiumName;
//				const char* itemName = prefixedName.c_str();
//				const char* eventText = "恭喜/C11";
//				std::string itemName1 = "，打开/C13" + GetItemName(Itemid);
//				const char* eventDescription = itemName1.c_str();
//				int messageLength = strlen(eventText) + strlen(Client->NickName) + strlen(eventDescription) + strlen(itemName);
//				std::string message;
//				message.reserve(messageLength + 1);
//				message += eventText;
//				message += Client->NickName;
//				message += eventDescription;
//				message += itemName;
//				SystemNotify(Client, message.c_str(), message.length());  //全服系统通知
//			}
//		}
//		if (BaoDiNum > 0)   //有保底
//		{
//			LuckyValue += count;  //加上本次抽取获得的幸运值
//			LuckyValue = LuckyValue >= BaoDiNum ? 0 : LuckyValue;  //超过保底，幸运值清零
//			const char* updatesql = NULL;
//			sqlite3_stmt* updatestmt = NULL;
//			int updateresult;
//			updatesql = "update BoxBaoDi set LuckyValue = ? where Uin = ? and BoxID = ?";
//			updateresult = sqlite3_prepare_v2(PlayerDB, updatesql, -1, &updatestmt, NULL);
//			if (updateresult == SQLITE_OK)
//			{
//				sqlite3_bind_int(updatestmt, 1, LuckyValue);
//				sqlite3_bind_int(updatestmt, 2, Client->Uin);
//				sqlite3_bind_int(updatestmt, 3, Itemid);
//				updateresult = sqlite3_step(updatestmt);
//			}
//			sqlite3_finalize(updatestmt);
//			updatestmt = NULL;
//		}
//		return Items;	
//}
void changekartskin(BYTE* Body, USHORT MsgID, size_t BodyLen, ClientNode* Client)
{
	//正常装皮肤 统一使用原车性能
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT srcid = Read32(Body);//原车代码
	Body++;
	UINT karthead = Read32(Body);
	UINT kartail = Read32(Body);
	UINT karflank = Read32(Body);
	UINT kartire = Read32(Body);
	//Body += 17;
	UINT dstid = Read32(Body);//新皮肤代码
	UINT updateflag = 1;
	UINT ItemNum = 1;
	UINT isjijia = 0;//是否是机甲
	ItemStatus* aItemStatus;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;


	aItemStatus = new ItemStatus;
	if (!aItemStatus)
	{
		return;
	}
	aItemStatus[0].NewStatus = 1;
	aItemStatus[0].ItemID = dstid;
	if (karthead == 0 && kartail == 0 && karflank == 0 && kartire == 0)
	{
		updateflag = 0;//如果全为0
	}
	if (dstid == 95405 || dstid == 96462)//本机更换机甲
	{
		isjijia = dstid;

		ResponseChangeItemStatus(Client, 1, aItemStatus);//穿机甲不用改数据库

		dstid = 0;
	}
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	if (0 != updateflag)
	{
		sql = "UPDATE KartRefit SET KartHeadRefitItemID=?, KartTailRefitItemID=?,KartFlankRefitItemID=?,KartTireRefitItemID=? WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, karthead);
			sqlite3_bind_int(stmt, 2, kartail);
			sqlite3_bind_int(stmt, 3, karflank);
			sqlite3_bind_int(stmt, 4, kartire);

			sqlite3_bind_int(stmt, 5, Client->Uin);
			sqlite3_bind_int(stmt, 6, srcid);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	sql = "UPDATE KartRefit SET ShapeSuitID=? WHERE Uin=? AND KartID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, dstid);
		//sqlite3_bind_int(stmt, 2, 10);
		//sqlite3_bind_int(stmt, 3, 1111);
		//sqlite3_bind_int(stmt, 4, dstid);

		sqlite3_bind_int(stmt, 2, Client->Uin);
		sqlite3_bind_int(stmt, 3, srcid);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);


	ResponseSkinChange(Client, srcid, dstid, karthead, kartail, karflank, kartire);//通知本地皮肤变化
	if (Client->KartID == srcid)//如果当前装备车辆和srcid相同 通知别人我已换皮肤
	{
		Client->ClientKartRefitItemInfo.KartHeadRefitItemID = karthead;
		Client->ClientKartRefitItemInfo.KartTailRefitItemID = kartail;
		Client->ClientKartRefitItemInfo.KartFlankRefitItemID = karflank;
		Client->ClientKartRefitItemInfo.KartTireRefitItemID = kartire;
		Client->ClientKartRefitItemInfo.ShapeSuitID = Client->KartSkinID = dstid;
		aItemStatus[0].NewStatus = 1;
		if (isjijia)
		{
			aItemStatus[0].ItemID = isjijia;//穿机甲同时系统会自动请求requestchangeitemstatus更换94505 改成原车id即可
		}
		else
		{
			aItemStatus[0].ItemID = srcid;
		}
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
					NotifyChangeItemStatus(RoomClient, Client, 1, aItemStatus);
				}
			}
		}
	}
	delete aItemStatus;
}

void virtualsend(ClientNode* Client, ItemInfo* Items, short count, UINT itemid)
{

	BYTE buf[8192]; BYTE* p = buf; size_t len;
	short ItemNum = 0;

	//NotifyClientAddItem(Client, count, Items);//通知客户端添加道具
	NotifyUseItemResult2(Client, itemid, count);

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	{ //TreasureBoxToClient
		BYTE* pTreasureBoxToClient = p;
		Write16(pTreasureBoxToClient, 0); //len

		Write32(pTreasureBoxToClient, itemid); //BoxID
		Write32(pTreasureBoxToClient, 0); //BoxType
		{ //Key
			BYTE* pKey = pTreasureBoxToClient;
			Write16(pKey, 0); //len

			Write32(pKey, 0); //KeyType
			for (size_t i = 0; i < count; i++)
			{ //KeyEntry
				BYTE* pKeyEntry = pKey;
				Write16(pKeyEntry, 0); //len

				Write32(pKeyEntry, 0); //KeyID
				Write32(pKeyEntry, 0); //Num

				len = pKeyEntry - pKey;
				Set16(pKey, (WORD)len);
				pKey += len;
			}
			Write8(pKey, 0); //IsNotConsume

			len = pKey - pTreasureBoxToClient;
			Set16(pTreasureBoxToClient, (WORD)len);
			pTreasureBoxToClient += len;
		}
		{ //AwardEntry
			BYTE* pAwardEntry = pTreasureBoxToClient;
			Write16(pAwardEntry, 0); //len

			Write32(pAwardEntry, 0); //Exp
			Write32(pAwardEntry, 0); //Money
			Write32(pAwardEntry, 0); //SuperMoney
			BYTE* pItemNum = pAwardEntry;
			Write16(pAwardEntry, 0); //ItemNum
			for (size_t i = 0; i < count; i++)
			{ //ItemInfo
				BYTE* pItemInfo = pAwardEntry;
				Write16(pItemInfo, 0); //len
				//if (Items[i].ItemID == 0)
				//{
				//	continue;
				//}
				ItemNum++;
				Write32(pItemInfo, Items[i].ItemID); //ItemID
				Write32(pItemInfo, Items[i].ItemNum); //ItemNum
				Write32(pItemInfo, Items[i].AvailPeriod); //AvailPeriod
				Write8(pItemInfo, 0); //Status
				Write32(pItemInfo, Items[i].ObtainTime); //ObtainTime
				Write32(pItemInfo, 0); //OtherAttribute
				Write16(pItemInfo, Items[i].ItemType); //ItemType 0普通 1极品金色 2稀有紫色

				len = pItemInfo - pAwardEntry;
				Set16(pAwardEntry, (WORD)len);
				pAwardEntry += len;

			}
			Set16(pItemNum, ItemNum);
			Write32(pAwardEntry, 0); //Coupons
			Write32(pAwardEntry, 0); //GuildPoint
			Write32(pAwardEntry, 0); //LuckMoney
			Write8(pAwardEntry, 0); //ExtendInfoNum
			Write32(pAwardEntry, 0); //SpeedCoin

			len = pAwardEntry - pTreasureBoxToClient;
			Set16(pTreasureBoxToClient, (WORD)len);
			pTreasureBoxToClient += len;
		}

		len = pTreasureBoxToClient - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //ReasonLen
	Write32(p, ItemNum); //Reserve
	Write32(p, 0); //MaxLuckVaue
	Write32(p, 0); //LuckValue
	Write32(p, 0); //TotalLuckValue
	Write32(p, 0); //OpenDate
	Write32(p, 0); //CloseDate
	Write32(p, 0); //OpenTime
	Write32(p, 0); //CloseTime

	len = p - buf;
	SendToClient(Client, 168, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

	delete[] Items;


}

void PrintfBody(ClientNode* Client, USHORT MsgID, BYTE* Body, size_t BodyLen)
{

	printf("MsgID:%d  Body 内容大小：%d\n", MsgID, BodyLen);
	fflush(stdout);
	for (int i = 0; i < BodyLen; i++)
	{
		printf("%02X ", *(Body + i));
		fflush(stdout);
	}
	printf("\n");
	fflush(stdout);

}

BOOL SendToClient(ClientNode* Client, short MsgID, const BYTE* Data, DWORD Length, short SrcID, char SrcFE, short DstID, short MsgType, char Encrypt)
{
	CSHEAD* ProtocolHead;
	MSGHEAD* MsgHead;
	void* MsgBody;
	int TotalLength;

	int MsgLen = sizeof(MSGHEAD) + Length;
	MsgHead = (MSGHEAD*)malloc(MsgLen);
	if (!MsgHead)
	{
		return 0;
	}
	MsgHead->MsgID = htons(MsgID);
	MsgHead->MsgType = htons(MsgType);
	MsgHead->MsgSeq = htonl(-1);
	MsgHead->SrcFE = SrcFE;
	MsgHead->DstFE = FE_CLIENT;
	MsgHead->SrcID = htons(SrcID);
	MsgHead->DstID = htons(DstID);
	MsgHead->BodyLen = htons(sizeof(USHORT) + USHORT(Length));
	MsgBody = (void*)(MsgHead + 1);
	memcpy(MsgBody, Data, Length);

	Encrypt = false;
	if (Encrypt)
	{
		int EncryptLen = oi_symmetry_encrypt2_len(MsgLen);
		TotalLength = sizeof(CSHEAD) + EncryptLen;
		if (!(ProtocolHead = (CSHEAD*)malloc(TotalLength)))
		{
			return 0;
		}
		//加密数据包
		oi_symmetry_encrypt2((BYTE*)MsgHead, MsgLen, Client->Key, (BYTE*)(ProtocolHead + 1), &EncryptLen);
		TotalLength = sizeof(CSHEAD) + EncryptLen;
	}
	else
	{
		TotalLength = sizeof(CSHEAD) + MsgLen;
		if (!(ProtocolHead = (CSHEAD*)malloc(TotalLength)))
		{
			return 0;
		}
		memcpy((MSGHEAD*)(ProtocolHead + 1), MsgHead, MsgLen);
	}
	free(MsgHead);

	ProtocolHead->TotalLength = htonl(TotalLength);
	ProtocolHead->Ver = htons(116);
	ProtocolHead->DialogID = htons(SrcID);
	ProtocolHead->Seq = htonl(-1);
	ProtocolHead->Uin = htonl(Client->Uin);
	ProtocolHead->BodyFlag = Encrypt;
	ProtocolHead->OptLength = 0;

	Client->Server->Send(Client->ConnID, (BYTE*)ProtocolHead, TotalLength);

#ifdef DEBUG
	printf("[ConnID:%d]SendMsg:%d\n", Client->ConnID, MsgID);
#endif
	free(ProtocolHead);


	return 0;
}

void OnFullReceive(ClientNode* Client, BYTE* Data, size_t Length)
{

	if (Length < sizeof(CSHEAD))
	{
		Client->IsLogin = FALSE;
		Client->Server->Disconnect(Client->ConnID);

		return;
	}
	CSHEAD* ProtocolHead = (CSHEAD*)Data;
	BYTE* Body;
	DWORD HeadLen = sizeof(CSHEAD) + ProtocolHead->OptLength;

	if (ProtocolHead->Ver == 23115)
	{



	}

	if (Length < HeadLen)
	{
		Client->IsLogin = FALSE;
		Client->Server->Disconnect(Client->ConnID);
		return;
	}
	UINT Uin = ntohl(ProtocolHead->Uin);
	if (Uin) {

		/*auto ServerLogger = spdlog::get("SpeedServer_logger");
		ServerLogger->info("[OnFullReceive][Uin:{:d}][Content:{:d}][Ver:{:d}][BodyFlag:{:d}]",
			Uin, Client->ConnID, ProtocolHead->Ver, ProtocolHead->BodyFlag);*/

		Client->ConnIDUin = Uin;
		if (!Client->IsLogin)
		{
			if (ProtocolHead->OptLength)
			{
				Body = (BYTE*)(ProtocolHead + 1);
				char Password[64] = { 0 };
				if (ProtocolHead->OptLength < 64)
				{

					memcpy(Password, Body, ProtocolHead->OptLength);
					if (UserDB_CmpPassword(Uin, Password))
					{
						Client->IsLogin = TRUE;
					}
					char* Key = GetKey(Uin);
					if (Key)
					{
						memcpy(Client->Key, Key, 16);
					}
				}
			}
		}
	}


	DWORD BodyLen = Length - HeadLen;
	if (BodyLen >= sizeof(MSGHEAD))
	{
		MSGHEAD* MsgHead = (MSGHEAD*)((DWORD)Data + HeadLen);
		if (ProtocolHead->BodyFlag)
		{
			Body = (BYTE*)malloc(BodyLen);
			if (!Body)
			{
				return;
			}
			if (Clients.size() > 99999)
			{
				free(Body);
				return;
			}
			if (oi_symmetry_decrypt2((BYTE*)MsgHead, BodyLen, Client->Key, Body, (int*)&BodyLen) == false)
			{
				auto ServerLogger = spdlog::get("SpeedServer_logger");
				ServerLogger->info("[OnFullReceive][解密失败][Uin:{:d}][Content:{:d}][Ver:{:d}][BodyFlag:{:d}]",
					Uin, Client->ConnID, ProtocolHead->Ver, ProtocolHead->BodyFlag);


				free(Body);
				return;
			}
		}
		else
		{
			Body = (BYTE*)malloc(BodyLen);
			if (!Body)
			{
				return;
			}
			memcpy(Body, MsgHead, BodyLen);
		}
		MsgHead = (MSGHEAD*)Body;
		Body = (BYTE*)Body + sizeof(MSGHEAD);
		BodyLen = BodyLen - sizeof(MSGHEAD);

		if (ProtocolHead->OptLength)
		{
			Client->ServerID = ntohs(MsgHead->DstID);
		}

		const unsigned short MsgID = ntohs(MsgHead->MsgID);
		const unsigned short BodyLen = ntohs(MsgHead->BodyLen);

		/*auto ServerLogger = spdlog::get("SpeedServer_logger");
		ServerLogger->info("[OnRecvFromClient][ConnID:{:d}][Uin:{:d}][MsgID:{:d}][BodyLen:{:d}][Ver:{:d}][BodyFlag:{:d}]",
			Client->ConnID, Uin, MsgID, BodyLen, ProtocolHead->Ver, ProtocolHead->BodyFlag);*/


		OnRecvFromClient(Client, MsgID, Body, BodyLen);

		free(MsgHead);
	}
	else
	{
		//printf("[ConnID:%d]不支持请求检查更新\n", Client->ConnID);
		Client->IsLogin = FALSE;
		Client->Server->Disconnect(Client->ConnID);
	}

}

void RequestFishLogin(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseFishLogin(Client);
}
void ResponseFishLogin(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //Result
	Write32(p, Client->Uin); //Uin

	{ //BaseFishInfo
		BYTE* pBaseFishInfo = p;
		Write16(pBaseFishInfo, 0); //len

		Write32(pBaseFishInfo, 0); //Experience
		Write32(pBaseFishInfo, 0); //Money
		Write8(pBaseFishInfo, 0); //FishStockNum
		Write8(pBaseFishInfo, 0); //RubbishCount

		len = pBaseFishInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //TodayInfo
		BYTE* pTodayInfo = p;
		Write16(pTodayInfo, 0); //len

		Write8(pTodayInfo, 0); //RestStealCount
		Write8(pTodayInfo, 0); //RestVisitStrangerCount
		Write8(pTodayInfo, 0); //RestClearRubbishCount

		len = pTodayInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 0); //FishStockNum
	/*
m_astFishStockInfo[].m_uchFishStockID
m_astFishStockInfo[].m_uchMaturityCount
m_astFishStockInfo[].m_uchTotalGrowStage
m_astFishStockInfo[].m_uchCurrentGrowStage
m_astFishStockInfo[].m_uchFishNum
m_astFishStockInfo[].m_uchStealedCount
m_astFishStockInfo[].m_uchFeedInfo
m_astFishStockInfo[].m_iFishItemID
m_astFishStockInfo[].m_uiFishStartTime
m_astFishStockInfo[].m_uiMaturityTime
m_astFishStockInfo[].m_uiCurGrowStageEndTime
	*/

	Write8(p, 0); //ReasonLen


	len = p - buf;
	SendToClient(Client, 10501, buf, len, 0, 32, Client->ConnID, Response);
}


void RequestGetPlayerEventCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseGetPlayerEventCfg(Client);
}
void ResponseGetPlayerEventCfg(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write32(p, 0); //GetFriendsEventInterval
	Write32(p, 0); //GetOtherEventInterval
	Write32(p, 0); //FilterTimeLimit

	len = p - buf;
	SendToClient(Client, 11451, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetPlayerEvent(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE TargetType = Read8(Body);
	BYTE TimeType = Read8(Body);

	//m_ushTarGetNum
	//m_astTarGetInfo[].m_uiUin
	//m_astTarGetInfo[].m_uiEventID

	ResponseGetPlayerEvent(Client, TargetType, TimeType);
}
void ResponseGetPlayerEvent(ClientNode* Client, BYTE TargetType, BYTE TimeType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write8(p, TargetType); //
	Write8(p, TimeType); //
	Write16(p, 0); //Num
	/*
m_astEvent[].m_uiUin
m_astEvent[].m_ucType
m_astEvent[].m_uiEventID
m_astEvent[].m_ucIntNum
m_astEvent[].m_auiPara[]
m_astEvent[].m_ucShortNum
m_astEvent[].m_aushPara[]
m_astEvent[].m_uStrNum
m_astEvent[].m_astPara[].m_szStr[]
m_astEvent[].m_uiTime
	*/

	len = p - buf;
	SendToClient(Client, 11452, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestChangeUdpState(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE State = Read8(Body);
	//printf("Uin:%d ChangeUdpState:%d\n", Uin,State);
	//TransferModel = State;

	//fflush(stdout);

}

void RequestTransferUDPOK(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	short DstDlg = Read16(Body);
	UINT DstUin = Read32(Body);
	short InfoLength = Read16(Body);
	ResponseTransferUDPOK(Client);
}
void ResponseTransferUDPOK(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	len = p - buf;
	SendToClient(Client, 499, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
/*
999
--------------------CNotifyUDPOKPara--------------------
m_unUin
m_unTime
m_nSrcDlg
m_unSrcUin
m_nInfoLength
--------------------------------------------------------
*/





void RequestFizzInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseFizzInfo(Client);
}
void ResponseFizzInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	{ //FizzBaseInfo
		BYTE* pFizzBaseInfo = p;
		Write16(pFizzBaseInfo, 0); //len

		Write16(pFizzBaseInfo, 0); //FizzPointDaily
		Write16(pFizzBaseInfo, 0); //FizzPointWeekly
		Write32(pFizzBaseInfo, 0); //FizzPointTotal
		Write8(pFizzBaseInfo, 0); //FizzEmblem

		len = pFizzBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //FizzTaskNum
	/*
	for (size_t i = 0; i < 0; i++)
	{ //FizzTaskInfo
		BYTE* pFizzTaskInfo = p;
		Write16(pFizzTaskInfo, 0); //len

		Write8(pFizzTaskInfo, 0); //TaskID
		Write8(pFizzTaskInfo, 0); //Status
		Write32(pFizzTaskInfo, 0); //TotalProgress
		Write32(pFizzTaskInfo, 0); //CurrentProgress
		Write16(pFizzTaskInfo, 0); //FizzPoint
		Write8(pFizzTaskInfo, 0); //DisplayPri
		Write8(pFizzTaskInfo, 0); //SpecialFlag

		len = pFizzTaskInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //FizzLotteryNum
	/*
	for (size_t i = 0; i < 0; i++)
	{ //FizzLotteryInfo
		BYTE* pFizzLotteryInfo = p;
		Write16(pFizzLotteryInfo, 0); //len

		Write8(pFizzLotteryInfo, 0); //LotteryType
		Write8(pFizzLotteryInfo, 0); //Status
		Write16(pFizzLotteryInfo, 0); //FizzPoint
		Write8(pFizzLotteryInfo, 0); //ControlledItemNum
		Write32(pFizzLotteryInfo, 0); //ControlledItem[]

		len = pFizzLotteryInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/

	len = p - buf;
	SendToClient(Client, 944, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetShoppingCarItemList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	//ResponseGetShoppingCarItemList(Client);
}
void ResponseGetShoppingCarItemList(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	{ //ShoppingCarItemList
		BYTE* pShoppingCarItemList = p;
		Write16(pShoppingCarItemList, 0); //len

		Write8(pShoppingCarItemList, 1); //ItemNum
		Write32(pShoppingCarItemList, 10020); //Item[]

		len = pShoppingCarItemList - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 452, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetKeyTranslateInfoNew(ClientNode* Client, BYTE* Body, size_t BodyLen)//获取新键盘设置
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseGetKeyTranslateInfoNew(Client);
}
void ResponseGetKeyTranslateInfoNew(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 0); //Uin
	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	{ //KeyTranslateInfo
		BYTE* pKeyTranslateInfo = p;
		Write16(pKeyTranslateInfo, 0); //len

		Write8(pKeyTranslateInfo, 0); //KeyTranslateDefaultKeyNum1
		Write8(pKeyTranslateInfo, 0); //KeyTranslateNewKeyNum1
		Write8(pKeyTranslateInfo, 0); //KeyTranslateDefaultKeyNum2
		Write8(pKeyTranslateInfo, 0); //KeyTranslateNewKeyNum2

		len = pKeyTranslateInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24215, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseGetDailyExtractShowInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	const static UINT AwardItemPollGroup[] = { 126349, 123507, 119074, 113416, 109564, 109563 };

	Write32(p, Uin); // Uin
	Write16(p, 0);	 // ResultID
	Write8(p, 1);	 // ChoosedAward  选择奖励
	Write16(p, 1);	 // ChooseAwardNums 选择奖励数量
	for (size_t i = 0; i < 1; i++)
	{ // ChooseAwardInfos
		BYTE* pChooseAwardInfos = p;
		Write16(pChooseAwardInfos, 0); // len

		Write32(pChooseAwardInfos, i); // ChooseIndex
		Write16(pChooseAwardInfos, 1); // AwardType
		{							   // AwardInfo
			BYTE* pAwardInfo = pChooseAwardInfos;
			Write16(pAwardInfo, 0); // len

			Write32(pAwardInfo, 0); // Exp
			Write32(pAwardInfo, 0); // Money
			Write32(pAwardInfo, 0); // SuperMoney
			Write16(pAwardInfo, 1); // ItemNum
			for (size_t i = 0; i < 1; i++)
			{ // ItemInfo
				BYTE* pItemInfo = pAwardInfo;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, 126347); // ItemID  极星之翼
				Write32(pItemInfo, 1);		// ItemNum
				Write32(pItemInfo, -1);		// AvailPeriod
				Write8(pItemInfo, 0);		// Status
				Write32(pItemInfo, 0);		// ObtainTime
				Write32(pItemInfo, 0);		// OtherAttribute
				Write16(pItemInfo, 1);		// ItemType

				len = pItemInfo - pAwardInfo;
				Set16(pAwardInfo, (WORD)len);
				pAwardInfo += len;
			}
			Write32(pAwardInfo, 0); // Coupons
			Write32(pAwardInfo, 0); // GuildPoint
			Write32(pAwardInfo, 0); // LuckMoney
			Write8(pAwardInfo, 0);	// ExtendInfoNum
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

			len = pAwardInfo - pChooseAwardInfos;
			Set16(pChooseAwardInfos, (WORD)len);
			pChooseAwardInfos += len;
		}
		Write8(pChooseAwardInfos, 0); // AlreayGotten
		Write8(pChooseAwardInfos, 0); // HaveAlreadyGottenPermanentItem

		len = pChooseAwardInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // ChoosedAwardInfo 选择的奖项信息
		BYTE* pChoosedAwardInfo = p;
		Write16(pChoosedAwardInfo, 0); // len

		Write32(pChoosedAwardInfo, 0); // ChooseIndex
		Write16(pChoosedAwardInfo, 0); // AwardType
		{							   // AwardInfo
			BYTE* pAwardInfo = pChoosedAwardInfo;
			Write16(pAwardInfo, 0); // len

			Write32(pAwardInfo, 0); // Exp
			Write32(pAwardInfo, 0); // Money
			Write32(pAwardInfo, 0); // SuperMoney
			Write16(pAwardInfo, 1); // ItemNum
			for (size_t i = 0; i < 1; i++)
			{ // ItemInfo
				BYTE* pItemInfo = pAwardInfo;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, 120646); // ItemID  镇海之戟
				Write32(pItemInfo, 1);		// ItemNum
				Write32(pItemInfo, -1);		// AvailPeriod
				Write8(pItemInfo, 0);		// Status
				Write32(pItemInfo, 0);		// ObtainTime
				Write32(pItemInfo, 0);		// OtherAttribute
				Write16(pItemInfo, 1);		// ItemType

				len = pItemInfo - pAwardInfo;
				Set16(pAwardInfo, (WORD)len);
				pAwardInfo += len;
			}
			Write32(pAwardInfo, 0); // Coupons
			Write32(pAwardInfo, 0); // GuildPoint
			Write32(pAwardInfo, 0); // LuckMoney
			Write8(pAwardInfo, 0);	// ExtendInfoNum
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

			len = pAwardInfo - pChoosedAwardInfo;
			Set16(pChoosedAwardInfo, (WORD)len);
			pChoosedAwardInfo += len;
		}
		Write8(pChoosedAwardInfo, 0); // AlreayGotten
		Write8(pChoosedAwardInfo, 0); // HaveAlreadyGottenPermanentItem

		len = pChoosedAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 5); // DailyExtarctAwardNums  每日Extarct奖励数量
	for (size_t Extarcti = 0; Extarcti < 5; Extarcti++)
	{ // DailyExtractAwardInfos  奖励列表
		BYTE* pDailyExtractAwardInfos = p;
		Write16(pDailyExtractAwardInfos, 0); // len

		Write32(pDailyExtractAwardInfos, 0); // ChooseIndex
		Write16(pDailyExtractAwardInfos, 0); // AwardType
		{									 // AwardInfo
			BYTE* pAwardInfo = pDailyExtractAwardInfos;
			Write16(pAwardInfo, 0); // len

			Write32(pAwardInfo, 0); // Exp
			Write32(pAwardInfo, 0); // Money
			Write32(pAwardInfo, 0); // SuperMoney
			Write16(pAwardInfo, 1); // ItemNum
			for (size_t i = 0; i < 1; i++)
			{ // ItemInfo
				BYTE* pItemInfo = pAwardInfo;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, AwardItemPollGroup[Extarcti]); // ItemID
				Write32(pItemInfo, 1);							  // ItemNum
				Write32(pItemInfo, -1);							  // AvailPeriod
				Write8(pItemInfo, 0);							  // Status
				Write32(pItemInfo, 0);							  // ObtainTime
				Write32(pItemInfo, 0);							  // OtherAttribute
				Write16(pItemInfo, 1);							  // ItemType

				len = pItemInfo - pAwardInfo;
				Set16(pAwardInfo, (WORD)len);
				pAwardInfo += len;
			}
			Write32(pAwardInfo, 0); // Coupons
			Write32(pAwardInfo, 0); // GuildPoint
			Write32(pAwardInfo, 0); // LuckMoney
			Write8(pAwardInfo, 0);	// ExtendInfoNum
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

			len = pAwardInfo - pDailyExtractAwardInfos;
			Set16(pDailyExtractAwardInfos, (WORD)len);
			pDailyExtractAwardInfos += len;
		}
		Write8(pDailyExtractAwardInfos, 0); // AlreayGotten  得到
		Write8(pDailyExtractAwardInfos, 0); // HaveAlreadyGottenPermanentItem  已经得到永久物品

		len = pDailyExtractAwardInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 1678084039); // OpenDate
	Write32(p, 3382237639); // CloseDate
	Write32(p, 1678084039); // OpenTime
	Write32(p, 3382237639); // CloseTime
	Write32(p, 7);			// CostItemNums  消耗多少张手气卡
	Write32(p, 7);			// CurrentCaiDanAwardNums
	Write8(p, 0);			// CanChangeChooseAward   可以更改选择奖项
	Write8(p, 0);			// HaveExtractedAllAward

	len = p - buf;
	SendToClient(Client, 25130, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void ResponseChooseAwardForDailyExtract(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT ChooseIndex = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Uin);		 // Uin
	Write16(p, 0);			 // ResultID
	Write32(p, ChooseIndex); // ChooseIndex

	len = p - buf;
	SendToClient(Client, 25132, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseDailyExtractInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	printf("ResponseDailyExtractInfo	Hex:%s\n", pMsg);*/

	Write32(p, Uin); // Uin
	Write16(p, 0);	 // ResultID
	{				 // AwardInfo
		BYTE* pAwardInfo = p;
		Write16(pAwardInfo, 0); // len

		Write32(pAwardInfo, 0); // Exp
		Write32(pAwardInfo, 0); // Money
		Write32(pAwardInfo, 0); // SuperMoney
		Write16(pAwardInfo, 1); // ItemNum
		for (size_t i = 0; i < 1; i++)
		{ // ItemInfo
			BYTE* pItemInfo = pAwardInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 65027); // ItemID
			Write32(pItemInfo, 1);		// ItemNum
			Write32(pItemInfo, 0);		// AvailPeriod
			Write8(pItemInfo, 0);		// Status
			Write32(pItemInfo, 0);		// ObtainTime
			Write32(pItemInfo, 0);		// OtherAttribute
			Write16(pItemInfo, 1);		// ItemType

			len = pItemInfo - pAwardInfo;
			Set16(pAwardInfo, (WORD)len);
			pAwardInfo += len;
		}
		Write32(pAwardInfo, 0); // Coupons
		Write32(pAwardInfo, 0); // GuildPoint
		Write32(pAwardInfo, 0); // LuckMoney
		Write8(pAwardInfo, 0);	// ExtendInfoNum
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

		len = pAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 3); // CaiDanAwardNums
	Write32(p, 7); // CostItemNums
	Write8(p, 0);  // CanChangeChooseAward
	Write32(p, 0); // AwardType
	Write32(p, 0); // CurrentCaiDanAwardNums
	Write8(p, 0);  // HaveExtractedAllAward
	Write8(p, 0);  // HaveAlreadyGottenItem

	len = p - buf;
	PlayerDB_AddItem(Client, Client->Uin, 65027, 1, 0, false);
	{
		BYTE* buf = new BYTE[8192]; if (!buf) { return; }
		BYTE* p = buf;
		size_t len;

		Write32(p, Client->Uin); // Uin
		Write32(p, Client->Uin); // SrcUin
		Write16(p, 1);	 // ItemNum
		{
			for (size_t i = 0; i < 1; i++)
			{
				BYTE* pItemInfo = p;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, 65027);
				Write32(pItemInfo, 1);
				Write32(pItemInfo, 0);
				Write8(pItemInfo, 0);
				Write32(pItemInfo, 0x66248290);
				Write32(pItemInfo, 0);
				Write16(pItemInfo, 0); // ItemType
				len = pItemInfo - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
		Write16(p, 0); // AttachLen
		Write16(p, 0); // AddKartNum
		Write8(p, 0); // IncRedPacketNum

		len = p - buf;
		SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
	}
	SendToClient(Client, 25131, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}


void RequestGetMaster(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseGetMaster(Client);
}
void ResponseGetMaster(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write8(p, 0); //AccStatus
	Write32(p, 0); //MasterUin
	Write32(p, 0); //AccTime
	Write32(p, 0); //GraduateTime
	Write16(p, 0); //RecentPMAwardNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //RecentPMAwards
		BYTE* pRecentPMAwards = p;
		Write16(pRecentPMAwards, 0); //len

		Write16(pRecentPMAwards, 0); //RecentPMAwardDesLen 描述长度

		len = pRecentPMAwards - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 363, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestSSCOpenStatus(ClientNode* Client, BYTE* Body, size_t BodyLen)//SSC比赛打开状态
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseSSCOpenStatus(Client);
}
void ResponseSSCOpenStatus(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, 1); //Satus
	Write8(p, 0); //TipsLen

	len = p - buf;
	SendToClient(Client, 24721, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestSwitchInterface(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	bool InterfaceType = Read8(Body);

	ResponseSwitchInterface(Client);
}
void ResponseSwitchInterface(ClientNode* Client)
{
	BYTE buf[6]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, 0); //Uin

	len = p - buf;
	SendToClient(Client, 151, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseSecondRefitKart(ClientNode* Client, int KartItemId, int RefitItemID, short Speed2Weight, short DriftVecWeight, short AdditionalZSpeedWeight)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, KartItemId); //KartItemID
	Write32(p, RefitItemID); //RefitItemID
	Write16(p, 0); //RefitTimes
	Write16(p, 1); //ResponseIdx
	Write8(p, 1); //LastIdx
	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen

	{ //Increasement
		BYTE* pIncreasement = p;
		Write16(pIncreasement, 0); //len

		Write32(pIncreasement, Client->Uin); //Uin
		Write32(pIncreasement, KartItemId); //KartId
		Write32(pIncreasement, Client->ClientKartRefitItemInfo.RefitCout); //RefitCout
		Write16(pIncreasement, 0); //MaxFlags
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.WWeight); //WWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.SpeedWeight); //SpeedWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.JetWeight); //JetWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.SJetWeight); //SJetWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.AccuWeight); //AccuWeight
		Write32(pIncreasement, 0); //ShapeRefitCount
		Write32(pIncreasement, 0); //KartHeadRefitItemID
		Write32(pIncreasement, 0); //KartTailRefitItemID
		Write32(pIncreasement, 0); //KartFlankRefitItemID
		Write32(pIncreasement, 0); //KartTireRefitItemID
		Write32(pIncreasement, 0); //SecondRefitCount
		Write16(pIncreasement, Speed2Weight); //Speed2Weight
		Write16(pIncreasement, DriftVecWeight); //DriftVecWeight
		Write16(pIncreasement, AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pIncreasement, Client->ClientKartRefitItemInfo.AntiCollisionWeight); //AntiCollisionWeight
		Write16(pIncreasement, 0); //LuckyValue
		Write16(pIncreasement, 0); //RefitLuckyValueMaxWeight
		Write32(pIncreasement, 0); //ShapeSuitID
		Write8(pIncreasement, 0); //LegendSuitLevel
		Write32(pIncreasement, 0); //LegendSuitLevelChoice
		Write32(pIncreasement, 0); //ShapeLegendSuitID

		len = pIncreasement - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //CurAttr
		BYTE* pCurAttr = p;
		Write16(pCurAttr, 0); //len

		Write32(pCurAttr, Client->Uin); //Uin
		Write32(pCurAttr, KartItemId); //KartId
		Write32(pCurAttr, Client->ClientKartRefitItemInfo.RefitCout); //RefitCout
		Write16(pCurAttr, 0); //MaxFlags
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.WWeight); //WWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.SpeedWeight); //SpeedWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.JetWeight); //JetWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.SJetWeight); //SJetWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.AccuWeight); //AccuWeight
		Write32(pCurAttr, 0); //ShapeRefitCount
		Write32(pCurAttr, 0); //KartHeadRefitItemID
		Write32(pCurAttr, 0); //KartTailRefitItemID
		Write32(pCurAttr, 0); //KartFlankRefitItemID
		Write32(pCurAttr, 0); //KartTireRefitItemID
		Write32(pCurAttr, 0); //SecondRefitCount
		Write16(pCurAttr, Speed2Weight); //Speed2Weight
		Write16(pCurAttr, DriftVecWeight); //DriftVecWeight
		Write16(pCurAttr, AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pCurAttr, Client->ClientKartRefitItemInfo.AntiCollisionWeight); //AntiCollisionWeight
		Write16(pCurAttr, 0); //LuckyValue
		Write16(pCurAttr, 0); //RefitLuckyValueMaxWeight
		Write32(pCurAttr, 0); //ShapeSuitID
		Write8(pCurAttr, 0); //LegendSuitLevel
		Write32(pCurAttr, 0); //LegendSuitLevelChoice
		Write32(pCurAttr, 0); //ShapeLegendSuitID

		len = pCurAttr - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //ExpAward
	Write32(p, 0); //RefitFragmentItemID
	Write32(p, 0); //RefitFragmentItemNum

	len = p - buf;
	SendToClient(Client, 21110, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestSecondRefitKart(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int KartItemID = Read32(p);
	int RefitItemID = Read32(p);
	short RefitCount = Read16(p);
	//UCHAR KartNameLen = Read8(p);
	//const char* Reason = "改装成功!";
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int RefitItemNum = 0;
	//查询当前车辆改装信息
	short Speed2Weight = 0;
	short DriftVecWeight = 0;
	short AdditionalZSpeedWeight = 0;
	char RefitUseItem = 0;

	sqlite3* PlayerDB2 = Client->PlayerDB2;
	//GetItemNum
	if (sqlite3_prepare_v2(PlayerDB2, "SELECT ItemNum from Item WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, RefitItemID);

		if (sqlite3_step(stmt) == SQLITE_ROW) RefitItemNum = sqlite3_column_int(stmt, 0);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//查询当前改装属性
	sql = "SELECT Speed2Weight,DriftVecWeight,AdditionalZSpeedWeight FROM KartRefit WHERE Uin=? AND KartID=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, KartItemID);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{

			Speed2Weight = sqlite3_column_int(stmt, 0);
			DriftVecWeight = sqlite3_column_int(stmt, 1);
			AdditionalZSpeedWeight = sqlite3_column_int(stmt, 2);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	char RefitLimit = 0;

	while (RefitCount >= 0)
	{
		RefitCount++;
		if (RefitItemNum > 0) {
			//改装上限29
			switch (RefitItemID)
			{
			case 65025: //普通推进+1
				Speed2Weight += 1;
				if (Speed2Weight > 40)
				{
					Speed2Weight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65026: //精推进+2
				Speed2Weight += 2;
				if (Speed2Weight > 40)
				{
					Speed2Weight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65027: //极致推进+3
				Speed2Weight += 3;
				if (Speed2Weight > 40)
				{
					Speed2Weight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65034: //推进-1
				Speed2Weight -= 1;
				if (Speed2Weight <= 0)
				{
					Speed2Weight = 0;
					RefitLimit = 1;
					ResponseStartGame(Client, "+0就是下限 懂吗？");
					break;
				}
				break;
			case 65028: //离合+1
				DriftVecWeight += 1;
				if (DriftVecWeight > 40)
				{
					DriftVecWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65029: //离合+2
				DriftVecWeight += 2;
				if (DriftVecWeight > 40)
				{
					DriftVecWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65030: //离合+3
				DriftVecWeight += 3;
				if (DriftVecWeight > 40)
				{
					DriftVecWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65035: //离合-1
				DriftVecWeight -= 1;
				if (DriftVecWeight <= 0)
				{
					DriftVecWeight = 0;
					RefitLimit = 1;
					ResponseStartGame(Client, "+0就是下限 懂吗？");
					break;
				}
				break;
			case 65031: //平衡+1
				AdditionalZSpeedWeight += 1;
				if (AdditionalZSpeedWeight > 40)
				{
					AdditionalZSpeedWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65032: //平衡+2
				AdditionalZSpeedWeight += 2;
				if (AdditionalZSpeedWeight > 40)
				{
					AdditionalZSpeedWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65033: //平衡+3
				AdditionalZSpeedWeight += 3;
				if (AdditionalZSpeedWeight > 40)
				{
					AdditionalZSpeedWeight = 40;
					RefitLimit = 1;
					ResponseStartGame(Client, "+40就是上限 懂吗？");
					break;
				}
				break;
			case 65036: //平衡-1
				AdditionalZSpeedWeight -= 1;
				if (AdditionalZSpeedWeight <= 0)
				{
					AdditionalZSpeedWeight = 0;
					RefitLimit = 1;
					ResponseStartGame(Client, "+0就是下限 懂吗？");
					break;
				}
				break;
			default:
				ResponseStartGame(Client, "不能改看不懂？");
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
	if (KartItemID == Client->KartID)
	{
		//更新内存性能
		Client->ClientKartRefitItemInfo.Speed2Weight = Speed2Weight;
		Client->ClientKartRefitItemInfo.DriftVecWeight = DriftVecWeight;
		Client->ClientKartRefitItemInfo.AdditionalZSpeedWeight = AdditionalZSpeedWeight;
	}
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "UPDATE KartRefit SET RefitCout=RefitCout+1, Speed2Weight=?,DriftVecWeight=?,AdditionalZSpeedWeight=? WHERE Uin=? AND KartID=?;";
	//sql = "UPDATE KartRefit SET RefitCout=RefitCout+1, SJetWeight=SJetWeight+?,AccuWeight=AccuWeight+?,JetWeight=JetWeight+?,WWeight=WWeight+?,SpeedWeight=SpeedWeight+?,AntiCollisionWeight=AntiCollisionWeight+?,SJetWeightRefitCout = SJetWeightRefitCout + ? , AccuWeightRefitCout = AccuWeightRefitCout + ? , JetWeightRefitCout = JetWeightRefitCout + ? , WWeightRefitCout = WWeightRefitCout + ? , SpeedWeightRefitCout = SpeedWeightRefitCout + ? , AntiCollisionWeightRefitCout = AntiCollisionWeightRefitCout + ? WHERE Uin=? AND KartID=?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Speed2Weight);
		sqlite3_bind_int(stmt, 2, DriftVecWeight);
		sqlite3_bind_int(stmt, 3, AdditionalZSpeedWeight);
		sqlite3_bind_int(stmt, 4, Client->Uin);
		sqlite3_bind_int(stmt, 5, KartItemID);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (RefitItemNum <= 0) {//Delete Item
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM Item  WHERE Uin=? AND ItemID=?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, RefitItemID);
			sqlite3_step(stmt);
		}
	}
	else
	{
		if (sqlite3_prepare_v2(PlayerDB, "UPDATE Item SET ItemNum=? WHERE Uin = ? AND ItemID = ?;", -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, RefitItemNum);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, RefitItemID);
			sqlite3_step(stmt);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	NotifyUseItemResult(Client, RefitItemID, RefitUseItem, RefitItemNum);
	ResponseSecondRefitKart(Client, KartItemID, RefitItemID, Speed2Weight, DriftVecWeight, AdditionalZSpeedWeight);
}



void RequestSecondGetKartRefitLimitCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//二次进阶改装
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseSecondGetKartRefitLimitCfg(Client);
}
void ResponseSecondGetKartRefitLimitCfg(ClientNode* Client)
{

	//回复进阶改装信息?
	BYTE buf[8192]; BYTE* p = buf; size_t len;



	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	{ //KartRefitLimitCfg
		BYTE* pKartRefitLimitCfg = p;
		Write16(pKartRefitLimitCfg, 0); //len

		Write16(pKartRefitLimitCfg, 21); //OpenKartTypeNum 
		for (int i = 1539; i <= 1559; i++) //EAIT_CAR_NEW_A - EAIT_CAR_NEW_T4
		{
			Write32(pKartRefitLimitCfg, i);//OpenKartTypeList[]
		}
		Write32(pKartRefitLimitCfg, 0); //MinFormerRefitTime
		Write16(pKartRefitLimitCfg, 0); //ExcludeKartTypeNum
		//Write32(pKartRefitLimitCfg, 0); //ExcludeKartTypeList[]
		Write16(pKartRefitLimitCfg, 0); //ForbidListNum
		//Write32(pKartRefitLimitCfg, 0); //ForbidRefitKartID[]

		len = pKartRefitLimitCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // RefitItemWeightTypeCfg
		BYTE* pRefitItemWeightTypeCfg = p;
		Write16(pRefitItemWeightTypeCfg, 0); // len

		Write8(pRefitItemWeightTypeCfg, 5); // TypeNum
		for (size_t i = 0; i < 4; i++)
		{ // ItemWeightLevel
			BYTE* pItemWeightLevel = pRefitItemWeightTypeCfg;
			Write16(pItemWeightLevel, 0); // len

			Write8(pItemWeightLevel, i); // ItemWeightLevel
			Write16(pItemWeightLevel, 0);		 // MinWeight
			Write16(pItemWeightLevel, 50);		 // MaxWeight
			Write16(pItemWeightLevel, 0);		 // ExpAward

			len = pItemWeightLevel - pRefitItemWeightTypeCfg;
			Set16(pRefitItemWeightTypeCfg, (WORD)len);
			pRefitItemWeightTypeCfg += len;
		}
		{ // ItemWeightLevel
			BYTE* pItemWeightLevel = pRefitItemWeightTypeCfg;
			Write16(pItemWeightLevel, 0); // len

			Write8(pItemWeightLevel, 0); // ItemWeightLevel
			Write16(pItemWeightLevel, 0);		 // MinWeight
			Write16(pItemWeightLevel, 0);		 // MaxWeight
			Write16(pItemWeightLevel, 0);		 // ExpAward

			len = pItemWeightLevel - pRefitItemWeightTypeCfg;
			Set16(pRefitItemWeightTypeCfg, (WORD)len);
			pRefitItemWeightTypeCfg += len;
		}
		len = pRefitItemWeightTypeCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // RefitItemCfg
		BYTE* pRefitItemCfg = p;
		Write16(pRefitItemCfg, 0); // len

		Write16(pRefitItemCfg, 12); // ItemNum
		for (size_t i = 0; i < 12; i++)
		{ // RefitItem
			BYTE* pRefitItem = pRefitItemCfg;
			Write16(pRefitItem, 0); // len

			Write32(pRefitItem, RefitItemCfg[i].ItemID);			   // ItemID
			Write8(pRefitItem, RefitItemCfg[i].ItemType);			   // ItemType
			Write8(pRefitItem, RefitItemCfg[i].ItemWeightLevel);	   // ItemWeightLevel
			Write16(pRefitItem, RefitItemCfg[i].Value);				   // Value
			Write32(pRefitItem, RefitItemCfg[i].FragmentItemID);	   // FragmentItemID
			Write32(pRefitItem, RefitItemCfg[i].FragmentNumToOneItem); // FragmentNumToOneItem
			Write16(pRefitItem, RefitItemCfg[i].IsItemOpen);		   // IsItemOpen

			len = pRefitItem - pRefitItemCfg;
			Set16(pRefitItemCfg, (WORD)len);
			pRefitItemCfg += len;
		}

		len = pRefitItemCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 21111, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestGetPrivilegeIntroInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);

	ResponseGetPrivilegeIntroInfo(Client);
}
void ResponseGetPrivilegeIntroInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, 0); //CharmValueOfMonth
	Write32(p, 0); //VipLevel
	Write16(p, 0); //PrivilegeInfoNums


	len = p - buf;
	SendToClient(Client, 16055, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetItemTimeLimtCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT UpdateTime = Read32(Body);

	ResponsetGetItemTimeLimtCfg(Client, UpdateTime);
}
void ResponsetGetItemTimeLimtCfg(ClientNode* Client, UINT UpdateTime)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID

	Write32(p, 0); //ItemNum
	Write32(p, UpdateTime); //UpdateTime

	len = p - buf;
	SendToClient(Client, 24201, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

NOINLINE void RequestGetShapeRefitCfg_old(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	SendToClient(Client, 317, MolData::acResponseGetShapeRefitCfg, 16655, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetShapeRefitCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseGetShapeRefitCfgTest(Client);
}
void ResponseGetShapeRefitCfgTest(ClientNode* Client)
{
	int n = 1;
	BYTE* buf = new BYTE[8192 * 3]; if (!buf) { return; }
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); // ResultID
	BYTE* pKartShapeRefitSuitNum = p;
	// size_t i = 1;
	Write16(p, ShapeRefitCfg["ShapeRefitLefend"].size()); // KartShapeRefitSuitNum
	for (size_t i = 0; i < ShapeRefitCfg["ShapeRefitLefend"].size(); i++)
	{ // ShapeRefitSuit

		BYTE* pShapeRefitSuit = p;
		Write16(pShapeRefitSuit, 0); // len

		Write32(pShapeRefitSuit, ShapeRefitCfg["ShapeRefitLefend"][i]["KartID"].as<int>()); // KartID
		if (ShapeRefitCfg["ShapeRefitLefend"][i]["KarNameLen"])
		{
			std::string GradeResource = ShapeRefitCfg["ShapeRefitLefend"][i]["KarNameLen"].as<std::string>();
			UINT GradeResourceLen = strlen(GradeResource.c_str());
			Write8(pShapeRefitSuit, GradeResourceLen);						  // KarNameLen
			memcpy(pShapeRefitSuit, GradeResource.c_str(), GradeResourceLen); // Resource 资源 兔年限定
			pShapeRefitSuit += GradeResourceLen;
		}
		else
		{
			Write8(pShapeRefitSuit, strlen("测试"));		 // KarNameLen
			memcpy(pShapeRefitSuit, "测试", strlen("测试")); // Resource 资源 兔年限定
			pShapeRefitSuit += strlen("测试");
		}
		Write8(pShapeRefitSuit, 0);	 // RefitItemNum
		//Write32(pShapeRefitSuit, 0); // RefitItem[]
		INT EffectNum = 0;
		if (ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"]) {
			EffectNum = ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"].size();
		}
		Write8(pShapeRefitSuit, EffectNum); // EffectNum
		for (size_t j = 0; j < EffectNum; j++)
		{ // RefitEffects
			BYTE* pRefitEffects = pShapeRefitSuit;
			Write16(pRefitEffects, 0); // len

			Write16(pRefitEffects, ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["EffectID"].as<int>()); // EffectID
			Write8(pRefitEffects, ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["Level"].as<int>());  // Level
			Write32(pRefitEffects, ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["Value1"].as<int>()); // Value1
			Write32(pRefitEffects, ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["Value2"].as<int>()); // Value2
			std::string Resource = ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["Resource"].as<std::string>();
			UINT ResourceeLen = strlen(Resource.c_str());
			Write8(pRefitEffects, ResourceeLen);										   // ResourceLen
			memcpy(pRefitEffects, Resource.c_str(), ResourceeLen); // Resource 资源
			pRefitEffects += ResourceeLen;


			std::string EffectRes = ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["EffectRes"].as<std::string>();
			UINT EffectResLen = strlen(EffectRes.c_str());
			Write8(pRefitEffects, EffectResLen);										   // EffectResLen
			memcpy(pRefitEffects, EffectRes.c_str(), EffectResLen); // EffectRes 资源
			pRefitEffects += EffectResLen;
			Write8(pRefitEffects, ShapeRefitCfg["ShapeRefitLefend"][i]["RefitEffects"][j]["Grade"].as<int>()); // Grade

			len = pRefitEffects - pShapeRefitSuit;
			Set16(pShapeRefitSuit, (WORD)len);
			pShapeRefitSuit += len;
		}
		if (ShapeRefitCfg["ShapeRefitLefend"][i]["Grade"])
		{
			Write16(pShapeRefitSuit, ShapeRefitCfg["ShapeRefitLefend"][i]["Grade"].as<UINT>()); // Grade
		}
		else
		{
			Write16(pShapeRefitSuit, 1); // Grade
		}
		if (ShapeRefitCfg["ShapeRefitLefend"][i]["DressPoint"])
		{
			Write16(pShapeRefitSuit, ShapeRefitCfg["ShapeRefitLefend"][i]["DressPoint"].as<UINT>()); // Grade
		}
		else
		{
			Write16(pShapeRefitSuit, 5);  // DressPoint
		}

		Write16(pShapeRefitSuit, 200); // CarLibraryCollectValue
		INT RefitModifyNum = 0;
		Write8(pShapeRefitSuit, RefitModifyNum); // RefitModifyNum
		for (size_t i = 0; i < RefitModifyNum; i++)
		{ // RefitModify
			BYTE* pRefitModify = pShapeRefitSuit;
			Write16(pRefitModify, 0); // len

			Write16(pRefitModify, 1); // RefitID
			Write8(pRefitModify, 0);  // RefitModify
			Write32(pRefitModify, 0); // RefitLimitInc
			Write32(pRefitModify, 0); // RefitInc

			len = pRefitModify - pShapeRefitSuit;
			Set16(pShapeRefitSuit, (WORD)len);
			pShapeRefitSuit += len;
		}
		INT HasTurnModify = 0;
		Write8(pShapeRefitSuit, HasTurnModify); // HasTurnModify
		for (size_t i = 0; i < HasTurnModify; i++)
		{ // TurnModify
			BYTE* pTurnModify = pShapeRefitSuit;
			Write16(pTurnModify, 0); // len

			Write32(pTurnModify, 0); // BaseTurnRate
			Write32(pTurnModify, 0); // VolatileTurnRate
			Write32(pTurnModify, 0); // MaxTurnSpeed
			Write32(pTurnModify, 0); // MinTurnSpeed
			Write32(pTurnModify, 0); // MaxAccuTime
			Write32(pTurnModify, 0); // BaseAccuRate
			Write32(pTurnModify, 0); // MaxAffectSpeed

			len = pTurnModify - pShapeRefitSuit;
			Set16(pShapeRefitSuit, (WORD)len);
			pShapeRefitSuit += len;
		}

		// int ShapeSuitID = 127616;
		Write32(pShapeRefitSuit, ShapeRefitCfg["ShapeRefitLefend"][i]["ShapeSuitID"].as<int>()); // ShapeSuitID
		Write8(pShapeRefitSuit, 0);																 // RefitAddtionNum
		//Write32(pShapeRefitSuit, 0);															 // RefitAddition[]
		//Write32(pShapeRefitSuit, 0);															 // RefitAddition[]
		//Write32(pShapeRefitSuit, 0);															 // RefitAddition[]
		//Write32(pShapeRefitSuit, 0);															 // RefitAddition[]
		if (ShapeRefitCfg["ShapeRefitLefend"][i]["GradeResourceLen"])
		{
			std::string GradeResource = ShapeRefitCfg["ShapeRefitLefend"][i]["GradeResourceLen"].as<std::string>();
			UINT GradeResourceLen = strlen(GradeResource.c_str());
			Write8(pShapeRefitSuit, GradeResourceLen);						  // GradeResourceLen
			memcpy(pShapeRefitSuit, GradeResource.c_str(), GradeResourceLen); // Resource 资源 兔年限定
			pShapeRefitSuit += GradeResourceLen;
		}
		else
		{
			std::string GradeResource = "Rare";
			UINT GradeResourceLen = strlen(GradeResource.c_str());
			Write8(pShapeRefitSuit, GradeResourceLen);						  // GradeResourceLen
			memcpy(pShapeRefitSuit, GradeResource.c_str(), GradeResourceLen); // Resource 资源 兔年限定
			pShapeRefitSuit += GradeResourceLen;
		}
		Write8(pShapeRefitSuit, 0);//HasKartPhysParam
		for (size_t i = 0; i < 0; i++)
		{//KartPhysParam
			BYTE* pKartPhysParam = pShapeRefitSuit;
			Write16(pKartPhysParam, 0);//len

			Write32(pKartPhysParam, 0);//DirKeyTwist
			Write32(pKartPhysParam, 0);//BannerTwist
			Write32(pKartPhysParam, 0);//BannerKeyTwist
			Write32(pKartPhysParam, 0);//BannerVecForce
			Write32(pKartPhysParam, 0);//StartVec
			Write32(pKartPhysParam, 0);//EndVecFist
			Write32(pKartPhysParam, 0);//EndVecSecon
			Write32(pKartPhysParam, 0);//DirKeyForce
			Write32(pKartPhysParam, 0);//BannerHeadForce
			Write32(pKartPhysParam, 0);//SlidFricForce
			Write32(pKartPhysParam, 0);//RollFricForce
			Write32(pKartPhysParam, 0);//StartWec
			Write32(pKartPhysParam, 0);//MaxWec
			Write32(pKartPhysParam, 0);//SuaiJianTwist
			Write32(pKartPhysParam, 0);//DirUpKeyForce

			len = (WORD)(pKartPhysParam - pShapeRefitSuit);
			Set16(pShapeRefitSuit, len);
			pShapeRefitSuit += len;
		}
		Write8(pShapeRefitSuit, 0);//PhysInfoCount
		for (size_t i = 0; i < 0; i++)
		{//PhysInfo
			BYTE* pPhysInfo = pShapeRefitSuit;
			Write16(pPhysInfo, 0);//len

			Write32(pPhysInfo, 0);//PID
			Write32(pPhysInfo, 0);//AffectID
			Write32(pPhysInfo, 0);//Param
			Write32(pPhysInfo, 0);//LifeTime
			Write8(pPhysInfo, 0);//CommonParaNum
			Write32(pPhysInfo, 0);//CommonPara[]

			len = (WORD)(pPhysInfo - pShapeRefitSuit);
			Set16(pShapeRefitSuit, len);
			pShapeRefitSuit += len;
		}
		len = pShapeRefitSuit - p;
		Set16(p, (WORD)len);
		p += len;
	}

	//Z_INFO("赛车皮肤加载完成[%d]!\n", ShapeRefitCfg["ShapeRefitLefend"].size());

	std::vector<KartShapeRefitLegendInfo> KartShapeRefitLegendInfoCfg;

	KartShapeRefitLegendInfo KartShapeRefitLegend{ 0 };  // 爆天甲曜影
	KartShapeRefitLegendInfo KartShapeRefitLegend1{ 0 }; // 雷诺幻夜
	KartShapeRefitLegendInfo KartShapeRefitLegend2{ 0 }; // 众神乾坤
	KartShapeRefitLegendInfo KartShapeRefitLegend3{ 0 }; // 终麦天行
	KartShapeRefitLegendInfo KartShapeRefitLegend4{ 0 }; // 暴风雪极光
	KartShapeRefitLegendInfo KartShapeRefitLegend5{ 0 }; // 大河皮肤
	KartShapeRefitLegendInfo KartShapeRefitLegend6{ 0 }; // 奥莉娜传奇
	KartShapeRefitLegendInfo KartShapeRefitLegend7{ 0 }; // 烟雨
	KartShapeRefitLegendInfo KartShapeRefitLegend8{ 0 }; // 哈雷特-炽焰骑士
	KartShapeRefitLegendInfo KartShapeRefitLegend9{ 0 }; // 齐天大圣
	KartShapeRefitLegendInfo KartShapeRefitLegend14{ 0 }; // 墨影青龙敖丙


	{												   // 爆天甲曜影
		KartShapeRefitLegend.KartID = 74362;		   // 爆天甲
		KartShapeRefitLegend.Grade = 3;
		KartShapeRefitLegend.KarName = "爆天-曜影";//120246
		KartShapeRefitLegend.GradeResource = "Legend";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118727; // 爆天·曜影-黑白	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 120247; // 爆天-曜影-黑红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 120248; // 爆天-曜影-蓝绿	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118728; // 爆天·曜影-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/118728/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/118728/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118728; // 爆天·曜影-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 6
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 6;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/118728/MODEL/cheqianguangzhaoHUANGse.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/118728/MODEL/cheqianguangzhaoHUANGse.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118728; // 爆天·曜影-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 500;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 7
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 7;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118729; // 爆天·曜影-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 600;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 8
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 8;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/118729/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/118729/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118729; // 爆天·曜影-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 700;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 9
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 9;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/118729/MODEL/cheqianguangzhaoHUANGse.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/118729/MODEL/cheqianguangzhaoHUANGse.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118729; // 爆天·曜影-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 800;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 10
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 10;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 4;
			RefitEffectsCfg.Level = 4;
			RefitEffectsCfg.Value1 = 4001;
			RefitEffectsCfg.Value2 = 1750;
			RefitEffectsCfg.Resource = "KartAvatarEffect/SuperJet/JetEff.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/118729/MODEL/startshow.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 110;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 118729; // 爆天·曜影-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 116759; // 曜影蓝图	功能道具
			ConsumInfo.ItemNum = 30;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1400;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend.ShapeSuitID = 120246; // 爆天-曜影	赛车皮肤

		// MaxConsumInfo
		// KartShapeRefitLegend.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend.MaxConsumInfo.ItemID = 121593; // 曜影结晶-直升10级	宝 箱
		KartShapeRefitLegend.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend.LegendSkinType = 0;
	}

	{										  // 雷诺幻夜
		KartShapeRefitLegend1.KartID = 12720; // 雷诺
		KartShapeRefitLegend1.Grade = 3;
		KartShapeRefitLegend1.KarName = "雷诺-幻夜";//127359
		KartShapeRefitLegend1.GradeResource = "Legend";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126533; // 雷诺·幻夜-天青	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126534; // 雷诺·幻夜-日出	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126535; // 雷诺·幻夜-童梦	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126536; // 雷诺·幻夜-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/126536/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/126536/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126536; // 雷诺·幻夜-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 6
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 6;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/126536/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/126536/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126536; // 雷诺·幻夜-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 500;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 7
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 7;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126537; // 雷诺·幻夜-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 600;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 8
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 8;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/126537/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/126537/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126537; // 雷诺·幻夜-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 700;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 9
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 9;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/126537/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/126537/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126537; // 雷诺·幻夜-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 800;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 10
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 10;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 4;
			RefitEffectsCfg.Level = 4;
			RefitEffectsCfg.Value1 = 4001;
			RefitEffectsCfg.Value2 = 1750;
			RefitEffectsCfg.Resource = "KartAvatarEffect/SuperJet/JetEff.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/126537/MODEL/startshow.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 110;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 126537; // 雷诺·幻夜-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 126538; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 30;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1400;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend1.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend1.ShapeSuitID = 127359; // 雷诺·幻夜	赛车皮肤

		// MaxConsumInfo
		// KartShapeRefitLegend1.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend1.MaxConsumInfo.ItemID = 127349; // 幻夜结晶-直升10级
		KartShapeRefitLegend1.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend1.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend1.LegendSkinType = 0;
	}

	{										  // 众神乾坤
		KartShapeRefitLegend2.KartID = 90945; // 众神之神
		KartShapeRefitLegend2.Grade = 3;
		KartShapeRefitLegend2.KarName = "众神·乾坤";//127360
		KartShapeRefitLegend2.GradeResource = "Legend";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127361; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127362; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127363; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127364; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/127364/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127364/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127364; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 6
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 6;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/127364/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127364/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127364; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 500;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 7
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 7;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127365; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 600;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 8
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 8;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/127365/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127365/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127365; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 700;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 9
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 9;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/127365/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127365/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127365; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 800;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 10
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 10;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 4;
			RefitEffectsCfg.Level = 4;
			RefitEffectsCfg.Value1 = 4001;
			RefitEffectsCfg.Value2 = 1750;
			RefitEffectsCfg.Resource = "KartAvatarEffect/SuperJet/JetEff.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127365/MODEL/startshow.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 110;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127365; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 127350; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 30;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1400;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend2.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend2.ShapeSuitID = 127360; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend2.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend2.MaxConsumInfo.ItemID = 127352; // 幻夜结晶-直升10级
		KartShapeRefitLegend2.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend2.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend2.LegendSkinType = 0;
	}
	{										  // 终麦天行
		KartShapeRefitLegend3.KartID = 70047; // 众神之神
		KartShapeRefitLegend3.Grade = 3;
		KartShapeRefitLegend3.KarName = "终麦·天行";//132203
		KartShapeRefitLegend3.GradeResource = "Legend";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132204; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132205; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132206; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132207; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/132207/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/132207/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132207; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 6
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 6;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/132207/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/132207/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132207; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 500;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 7
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 7;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132208; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 600;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 8
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 8;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/132208/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/132208/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132208; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 700;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 9
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 9;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/132208/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/132208/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132208; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 800;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 10
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 10;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 4;
			RefitEffectsCfg.Level = 4;
			RefitEffectsCfg.Value1 = 4001;
			RefitEffectsCfg.Value2 = 1750;
			RefitEffectsCfg.Resource = "KartAvatarEffect/SuperJet/JetEff.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/132208/MODEL/startshow.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 110;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 132208; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136705; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 30;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1400;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend3.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend3.ShapeSuitID = 132203; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend3.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend3.MaxConsumInfo.ItemID = 136707; // 幻夜结晶-直升10级
		KartShapeRefitLegend3.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend3.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend3.LegendSkinType = 0;
	}
	{										  // 暴风雪极光
		KartShapeRefitLegend4.KartID = 11376; // 众神之神
		KartShapeRefitLegend4.Grade = 3;
		KartShapeRefitLegend4.KarName = "暴风雪·极光";//136715
		KartShapeRefitLegend4.GradeResource = "Legend";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136716; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136717; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136718; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136719; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/136719/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/136719/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136719; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 6
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 6;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/136719/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/136719/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136719; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 6;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 500;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 7
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 7;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136720; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 600;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 8
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 8;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/136720/MODEL/zishen.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/136720/MODEL/zishen.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136720; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 700;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 9
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 9;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 1;
			RefitEffectsCfg.Level = 3;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/136720/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/136720/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 50;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136720; // 众神·乾坤-高阶
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 15;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 800;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 10
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 10;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 4;
			RefitEffectsCfg.Level = 4;
			RefitEffectsCfg.Value1 = 4001;
			RefitEffectsCfg.Value2 = 1750;
			RefitEffectsCfg.Resource = "KartAvatarEffect/SuperJet/JetEff.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/136720/MODEL/startshow.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 110;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 136720; // 众神·乾坤-高阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 136709; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 30;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1400;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend4.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend4.ShapeSuitID = 136715; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend4.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend4.MaxConsumInfo.ItemID = 136711; // 幻夜结晶-直升10级
		KartShapeRefitLegend4.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend4.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend4.LegendSkinType = 0;
	}
	{										   // 源极
		KartShapeRefitLegend5.KartID = 126345; // 源极之星EXA
		KartShapeRefitLegend5.Grade = 3;
		KartShapeRefitLegend5.KarName = "源极-大河神卫";//126355
		KartShapeRefitLegend5.GradeResource = "huanghexianding";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127436; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend5.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127436; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend5.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127436; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 3000; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend5.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127436; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend5.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/127437/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/127437/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 127437; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 5000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend5.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend5.ShapeSuitID = 126355; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend5.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend5.MaxConsumInfo.ItemID = 129142; // 幻夜结晶-直升10级
		KartShapeRefitLegend5.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend5.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend5.LegendSkinType = 1;
	}

	{										   // 源极
		KartShapeRefitLegend6.KartID = 130538; // 源极之星EXA
		KartShapeRefitLegend6.Grade = 3;
		KartShapeRefitLegend6.KarName = "奥莉娜·天穹战音";//130539
		KartShapeRefitLegend6.GradeResource = "Epic";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 130798; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend6.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 130798; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend6.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 130799; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend6.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 130799; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend6.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/130800/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/130800/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 130800; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 5000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend6.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend6.ShapeSuitID = 130539; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend6.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend6.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
		KartShapeRefitLegend6.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend6.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend6.LegendSkinType = 1;
	}
	{										   // 源极
		KartShapeRefitLegend7.KartID = 126345; // 源极之星EXA
		KartShapeRefitLegend7.Grade = 3;
		KartShapeRefitLegend7.KarName = "源极-烟雨天青";//133683
		KartShapeRefitLegend7.GradeResource = "jiangxi";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133684; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend7.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133684; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend7.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133685; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend7.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133685; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend7.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/133686/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/133686/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133686; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 5000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend7.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend7.ShapeSuitID = 133683; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend7.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend7.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
		KartShapeRefitLegend7.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend7.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend7.LegendSkinType = 1;
	}
	{										   // 源极
		KartShapeRefitLegend8.KartID = 133722; // 源极之星EXA
		KartShapeRefitLegend8.Grade = 3;
		KartShapeRefitLegend8.KarName = "哈雷特-炽焰龙骑";//133723
		KartShapeRefitLegend8.GradeResource = "Epic";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133724; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend8.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133724; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend8.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133725; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend8.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133725; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend8.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/133726/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/133726/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 133726; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 5000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend8.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend8.ShapeSuitID = 133723; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend8.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend8.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
		KartShapeRefitLegend8.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend8.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend8.LegendSkinType = 1;
	}
	{										   // 源极
		KartShapeRefitLegend9.KartID = 123512; // 源极之星EXA
		KartShapeRefitLegend9.Grade = 3;
		KartShapeRefitLegend9.KarName = "悟空-齐天大圣";
		KartShapeRefitLegend9.GradeResource = "86xiyou";//123513

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 123237; // 众神·乾坤-炫紫	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend9.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 123237; // 众神·乾坤-魔能	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend9.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 10;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 123237; // 众神·乾坤-黯红	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 2000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend9.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			KartShapeRefitLegendLevelInfo.DressPoint = 5;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 123237; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 3000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend9.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
			KartShapeRefitLegendLevelInfo.ConsumInfo.clear();
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.clear();
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/123238/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/123238/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 123238; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 129141; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = 5000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend9.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend9.ShapeSuitID = 123513; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend9.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend9.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
		KartShapeRefitLegend9.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend9.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend9.LegendSkinType = 1;
	}
	//{										   // 源极
	//	KartShapeRefitLegend10.KartID = 106676; // 源极之星EXA
	//	KartShapeRefitLegend10.Grade = 3;
	//	KartShapeRefitLegend10.KarName = "至尊-青龙";
	//	KartShapeRefitLegend10.GradeResource = "Legend";

	//	KartShapeRefitLegend10.ShapeSuitID = 138124; // 众神·乾坤

	//	// MaxConsumInfo
	//	// KartShapeRefitLegend10.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
	//	KartShapeRefitLegend10.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
	//	KartShapeRefitLegend10.MaxConsumInfo.ItemNum = 1;
	//	KartShapeRefitLegend10.MaxConsumInfo.ItemPeriod = 0;

	//	KartShapeRefitLegend10.LegendSkinType = 2;
	//}
	//{										   // 源极
	//	KartShapeRefitLegend11.KartID = 106676; // 源极之星EXA
	//	KartShapeRefitLegend11.Grade = 3;
	//	KartShapeRefitLegend11.KarName = "至尊-应龙";
	//	KartShapeRefitLegend11.GradeResource = "Legend";

	//	KartShapeRefitLegend11.ShapeSuitID = 138125; // 众神·乾坤

	//	// MaxConsumInfo
	//	// KartShapeRefitLegend11.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
	//	KartShapeRefitLegend11.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
	//	KartShapeRefitLegend11.MaxConsumInfo.ItemNum = 1;
	//	KartShapeRefitLegend11.MaxConsumInfo.ItemPeriod = 0;

	//	KartShapeRefitLegend11.LegendSkinType = 2;
	//}
	//{										   // 源极
	//	KartShapeRefitLegend12.KartID = 106676; // 源极之星EXA
	//	KartShapeRefitLegend12.Grade = 3;
	//	KartShapeRefitLegend12.KarName = "至尊-烛龙";
	//	KartShapeRefitLegend12.GradeResource = "Legend";

	//	KartShapeRefitLegend12.ShapeSuitID = 138126; // 众神·乾坤

	//	// MaxConsumInfo
	//	// KartShapeRefitLegend12.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
	//	KartShapeRefitLegend12.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
	//	KartShapeRefitLegend12.MaxConsumInfo.ItemNum = 1;
	//	KartShapeRefitLegend12.MaxConsumInfo.ItemPeriod = 0;

	//	KartShapeRefitLegend12.LegendSkinType = 2;
	//}
	//{										   // 源极
	//	KartShapeRefitLegend13.KartID = 106676; // 源极之星EXA
	//	KartShapeRefitLegend13.Grade = 3;
	//	KartShapeRefitLegend13.KarName = "至尊-冰夷";
	//	KartShapeRefitLegend13.GradeResource = "Legend";

	//	KartShapeRefitLegend13.ShapeSuitID = 138127; // 众神·乾坤

	//	// MaxConsumInfo
	//	// KartShapeRefitLegend13.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
	//	KartShapeRefitLegend13.MaxConsumInfo.ItemID = 129602; // 幻夜结晶-直升10级
	//	KartShapeRefitLegend13.MaxConsumInfo.ItemNum = 1;
	//	KartShapeRefitLegend13.MaxConsumInfo.ItemPeriod = 0;

	//	KartShapeRefitLegend13.LegendSkinType = 2;
	//}
	{										   // 源极
		KartShapeRefitLegend14.KartID = 138412; // 源极之星EXA
		KartShapeRefitLegend14.Grade = 3;
		KartShapeRefitLegend14.KarName = "墨影青龙·敖丙";//138408
		KartShapeRefitLegend14.GradeResource = "Epic";

		// Level 1
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 1;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 138409; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 138387; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = KartShapeRefitLegendLevelInfo.Level * 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend14.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 2
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 2;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 138409; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 138387; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = KartShapeRefitLegendLevelInfo.Level * 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend14.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 3
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 3;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 138410; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 138387; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = KartShapeRefitLegendLevelInfo.Level * 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend14.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 4
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 4;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 138410; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 138387; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = KartShapeRefitLegendLevelInfo.Level * 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend14.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}

		// Level 5
		{
			KartShapeRefitLegendLevelCfg KartShapeRefitLegendLevelInfo;
			KartShapeRefitLegendLevelInfo.Level = 5;
			// RefitEffectsCfg
			KartShapeRefitLegendRefitEffectsCfg RefitEffectsCfg;
			RefitEffectsCfg.EffectID = 0;
			RefitEffectsCfg.Level = 2;
			RefitEffectsCfg.Value1 = 0;
			RefitEffectsCfg.Value2 = 0;
			RefitEffectsCfg.Resource = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.EffectRes = "Avatar/kart_new/138411/MODEL/dapentexiao.nif";
			RefitEffectsCfg.Grade = 1;
			KartShapeRefitLegendLevelInfo.RefitEffectsInfo.emplace_back(RefitEffectsCfg);
			KartShapeRefitLegendLevelInfo.DressPoint = 2;
			KartShapeRefitLegendLevelInfo.CarLibraryCollectValue = 20;
			KartShapeRefitLegendLevelInfo.ShapeSuitID = 138411; // 众神·乾坤-中阶	赛车皮肤
			KartShapeRefitLegendMaxConsumCfg ConsumInfo{};
			ConsumInfo.ItemID = 138387; // 幻夜蓝图	功能道具
			ConsumInfo.ItemNum = KartShapeRefitLegendLevelInfo.Level * 1000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			ConsumInfo.ItemID = 127748; // 传奇能源	功能道具
			ConsumInfo.ItemNum = 4000;
			ConsumInfo.ItemPeriod = 0;
			KartShapeRefitLegendLevelInfo.ConsumInfo.emplace_back(ConsumInfo);
			KartShapeRefitLegend14.LevelInfo.emplace_back(KartShapeRefitLegendLevelInfo);
		}
		KartShapeRefitLegend14.ShapeSuitID = 138408; // 众神·乾坤

		// MaxConsumInfo
		// KartShapeRefitLegend14.MaxConsumInfo = new KartShapeRefitLegendMaxConsumCfg;
		KartShapeRefitLegend14.MaxConsumInfo.ItemID = 138389; // 幻夜结晶-直升10级
		KartShapeRefitLegend14.MaxConsumInfo.ItemNum = 1;
		KartShapeRefitLegend14.MaxConsumInfo.ItemPeriod = 0;

		KartShapeRefitLegend14.LegendSkinType = 1;
	}
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend1);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend2);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend3);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend4);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend5);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend6);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend7);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend8);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend9);
	//KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend10);
	//KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend11);
	//KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend12);
	//KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend13);
	KartShapeRefitLegendInfoCfg.emplace_back(KartShapeRefitLegend14);

	UCHAR KartShapeRefitLegendNum = KartShapeRefitLegendInfoCfg.size();

	Write16(p, KartShapeRefitLegendNum); // KartShapeRefitLegendNum
	for (size_t Ki = 0; Ki < KartShapeRefitLegendNum; Ki++)
	{ // ShapeRefitLegend
		BYTE* pShapeRefitLegend = p;
		Write16(pShapeRefitLegend, 0); // len

		Write32(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].KartID); // KartID		爆天甲
		UCHAR KarNameLen = KartShapeRefitLegendInfoCfg[Ki].KarName.length();
		Write8(pShapeRefitLegend, KarNameLen); // KarNameLen
		if (KarNameLen)
		{
			memcpy(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].KarName.data(), KarNameLen); // 品级 资源 传奇
			pShapeRefitLegend += KarNameLen;
		}
		Write16(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].Grade); // Grade			品级

		UCHAR GradeResourceLen = KartShapeRefitLegendInfoCfg[Ki].GradeResource.length();

		Write8(pShapeRefitLegend, GradeResourceLen); // GradeResourceLen
		if (GradeResourceLen)
		{
			memcpy(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].GradeResource.data(), GradeResourceLen); // 品级 资源 传奇
			pShapeRefitLegend += GradeResourceLen;
		}

		auto& LevelInfoGroup = KartShapeRefitLegendInfoCfg[Ki].LevelInfo;
		UCHAR LevelNum = LevelInfoGroup.size();

		Write8(pShapeRefitLegend, LevelNum); // LevelNum  皮肤等级数量
		for (size_t LevelNumi = 0; LevelNumi < LevelNum; LevelNumi++)
		{ // LevelCfg
			BYTE* pLevelCfg = pShapeRefitLegend;
			Write16(pLevelCfg, 0); // len

			Write8(pLevelCfg, LevelInfoGroup[LevelNumi].Level); // Level
			Write8(pLevelCfg, 0);								// RefitItemNum
			// Write32(pLevelCfg, 0); //RefitItem[]

			auto& EffectGroup = LevelInfoGroup[LevelNumi].RefitEffectsInfo;
			UCHAR EffectNum = EffectGroup.size();

			Write8(pLevelCfg, EffectNum); // EffectNum
			for (size_t i = 0; i < EffectNum; i++)
			{ // RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); // len

				Write16(pRefitEffects, EffectGroup[i].EffectID); // EffectID
				Write8(pRefitEffects, EffectGroup[i].Level);	 // Level
				Write32(pRefitEffects, EffectGroup[i].Value1);	 // Value1
				Write32(pRefitEffects, EffectGroup[i].Value2);	 // Value2

				UCHAR ResourceLen = EffectGroup[i].Resource.length();
				Write8(pRefitEffects, ResourceLen); // ResourceLen
				if (ResourceLen)
				{
					memcpy(pRefitEffects, EffectGroup[i].Resource.data(), ResourceLen); // 品级 资源 传奇
					pRefitEffects += ResourceLen;
				}
				UCHAR EffectResLen = EffectGroup[i].EffectRes.length();
				Write8(pRefitEffects, EffectResLen); // EffectResLen
				if (EffectResLen)
				{
					memcpy(pRefitEffects, EffectGroup[i].EffectRes.data(), EffectResLen); // 品级 资源 传奇
					pRefitEffects += EffectResLen;
				}

				Write8(pRefitEffects, EffectGroup[i].Grade); // Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			Write16(pLevelCfg, LevelInfoGroup[LevelNumi].DressPoint);			  // DressPoint
			Write16(pLevelCfg, LevelInfoGroup[LevelNumi].CarLibraryCollectValue); // CarLibraryCollectValue
			Write8(pLevelCfg, 0);												  // RefitModifyNum
			for (size_t i = 0; i < 0; i++)
			{ // RefitModify
				BYTE* pRefitModify = pLevelCfg;
				Write16(pRefitModify, 0); // len

				Write16(pRefitModify, 0); // RefitID
				Write8(pRefitModify, 0);  // RefitModify
				Write32(pRefitModify, 0); // RefitLimitInc
				Write32(pRefitModify, 0); // RefitInc

				len = pRefitModify - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			Write8(pLevelCfg, 0); // HasTurnModify
			for (size_t i = 0; i < 0; i++)
			{ // TurnModify
				BYTE* pTurnModify = pLevelCfg;
				Write16(pTurnModify, 0); // len

				Write32(pTurnModify, 0); // BaseTurnRate
				Write32(pTurnModify, 0); // VolatileTurnRate
				Write32(pTurnModify, 0); // MaxTurnSpeed
				Write32(pTurnModify, 0); // MinTurnSpeed
				Write32(pTurnModify, 0); // MaxAccuTime
				Write32(pTurnModify, 0); // BaseAccuRate
				Write32(pTurnModify, 0); // MaxAffectSpeed

				len = pTurnModify - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			Write32(pLevelCfg, LevelInfoGroup[LevelNumi].ShapeSuitID); // ShapeSuitID

			auto& ConsumInfoGroup = LevelInfoGroup[LevelNumi].ConsumInfo;
			UCHAR ConsumeNum = ConsumInfoGroup.size();

			Write8(pLevelCfg, ConsumeNum); // ConsumeNum
			for (size_t i = 0; i < ConsumeNum; i++)
			{ // ConsumInfo
				BYTE* pConsumInfo = pLevelCfg;
				Write16(pConsumInfo, 0); // len

				Write32(pConsumInfo, ConsumInfoGroup[i].ItemID);	 // ItemID
				Write32(pConsumInfo, ConsumInfoGroup[i].ItemNum);	 // ItemNum
				Write32(pConsumInfo, ConsumInfoGroup[i].ItemPeriod); // ItemPeriod

				len = pConsumInfo - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}

			Write16(pLevelCfg, 0); // 未知参数

			len = pLevelCfg - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write32(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].ShapeSuitID); // ShapeSuitID

		auto& MaxConsumInfo = KartShapeRefitLegendInfoCfg[Ki].MaxConsumInfo;

		{ // MaxConsumInfo
			BYTE* pMaxConsumInfo = pShapeRefitLegend;
			Write16(pMaxConsumInfo, 0); // len

			Write32(pMaxConsumInfo, MaxConsumInfo.ItemID);	   // ItemID
			Write32(pMaxConsumInfo, MaxConsumInfo.ItemNum);	   // ItemNum
			Write32(pMaxConsumInfo, MaxConsumInfo.ItemPeriod); // ItemPeriod

			len = pMaxConsumInfo - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write8(pShapeRefitLegend, KartShapeRefitLegendInfoCfg[Ki].LegendSkinType); // LegendSkinType

		len = pShapeRefitLegend - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write16(p, 0); // 未知参数
	//Z_INFO("赛车传奇皮肤加载完成[%d]!\n", KartShapeRefitLegendInfoCfg.size());
	len = p - buf;
	SendToClient(Client, 317, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void ResponseGetShapeRefitCfg(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	UINT total = 0;
	Write16(p, 0); //ResultID

	UINT curskin = 0;
	UINT curkart = 0;
	//UINT curskin[64] = { 0 };

	const char* sql = NULL;

	sqlite3_stmt* stmt = NULL;

	int result;



	BYTE* pTotalSkin = p;
	Write16(p, 0); //KartShapeRefitSuitNum 皮肤配置总数量

	//查询赛车皮肤总量并循环回复客户端

	sql = "SELECT * FROM SkinItem;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			total += 1;//变量增加数量
			//查询所有皮肤id存入缓冲区
			curkart = sqlite3_column_int(stmt, 0);
			curskin = sqlite3_column_int(stmt, 1);
			{ //ShapeRefitSuit
				BYTE* pShapeRefitSuit = p;
				Write16(pShapeRefitSuit, 0); //len

				Write32(pShapeRefitSuit, curkart); //KartID
				Write8(pShapeRefitSuit, 0); //KarNameLen
				Write8(pShapeRefitSuit, 0); //RefitItemNum
				//Write32(pShapeRefitSuit, 0); //RefitItem[]
				Write8(pShapeRefitSuit, 0); //EffectNum
				for (size_t i = 0; i < 0; i++)
				{ //RefitEffects
					BYTE* pRefitEffects = pShapeRefitSuit;
					Write16(pRefitEffects, 0); //len

					Write16(pRefitEffects, 0); //EffectID 
					Write8(pRefitEffects, 0); //Level
					Write32(pRefitEffects, 0); //Value1
					Write32(pRefitEffects, 0); //Value2
					Write8(pRefitEffects, 0); //ResourceLen
					//WriteString(pRefitEffects, "\x4b\x61\x72\x74\x41\x76\x61\x74\x61\x72\x45\x66\x66\x65\x63\x74\x2f\x53\x75\x70\x65\x72\x4a\x65\x74\x2f\x4a\x65\x74\x45\x66\x66\x2e\x6e\x69\x66");
					Write8(pRefitEffects, 0); //EffectResLen
					Write8(pRefitEffects, 0); //Grade

					len = pRefitEffects - pShapeRefitSuit;
					Set16(pShapeRefitSuit, (WORD)len);
					pShapeRefitSuit += len;
				}
				Write16(pShapeRefitSuit, 0x0); //Grade
				Write16(pShapeRefitSuit, 0x0); //DressPoint
				Write16(pShapeRefitSuit, 0x0); //CarLibraryCollectValue
				Write8(pShapeRefitSuit, 0); //RefitModifyNum
				/*for (size_t i = 0; i < n; i++)
				{ //RefitModify
					BYTE* pRefitModify = pShapeRefitSuit;
					Write16(pRefitModify, 0); //len

					Write16(pRefitModify, 0); //RefitID
					Write8(pRefitModify, 0); //RefitModify
					Write32(pRefitModify, 0); //RefitLimitInc//
					Write32(pRefitModify, 0); //RefitInc

					len = pRefitModify - pShapeRefitSuit;
					Set16(pShapeRefitSuit, (WORD)len);
					pShapeRefitSuit += len;
				}*/
				Write8(pShapeRefitSuit, 0); //HasTurnModify
				/*for (size_t i = 0; i < n; i++)
				{ //TurnModify
					BYTE* pTurnModify = pShapeRefitSuit;
					Write16(pTurnModify, 0); //len

					Write32(pTurnModify, 0); //BaseTurnRate
					Write32(pTurnModify, 0); //VolatileTurnRate
					Write32(pTurnModify, 0); //MaxTurnSpeed
					Write32(pTurnModify, 0); //MinTurnSpeed
					Write32(pTurnModify, 0); //MaxAccuTime
					Write32(pTurnModify, 0); //BaseAccuRate
					Write32(pTurnModify, 0); //MaxAffectSpeed

					len = pTurnModify - pShapeRefitSuit;
					Set16(pShapeRefitSuit, (WORD)len);
					pShapeRefitSuit += len;
				}*/
				Write32(pShapeRefitSuit, curskin); //ShapeSuitID
				Write8(pShapeRefitSuit, 0); //RefitAddtionNum
				//Write32(pShapeRefitSuit, 0);
				//Write32(pShapeRefitSuit, 0);
				//Write32(pShapeRefitSuit, 0);
				//Write32(pShapeRefitSuit, 0);
				Write8(pShapeRefitSuit, 0xe); //GradeResourceLen
				WriteString(pShapeRefitSuit, "\x74\x75\x6e\x69\x61\x6e\x78\x69\x61\x6e\x64\x69\x6e\x67");
				len = pShapeRefitSuit - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	Set16(pTotalSkin, total);
	sqlite3_finalize(stmt);
	stmt = NULL;



	//卡10级完整进场特效设置legendSuitLevelChoice为1111可显示
	//该字段是一个32位值
	Write16(p, 4); //KartShapeRefitLegendNum 传奇皮肤配置
	{ //ShapeRefitLegend 
		BYTE* pShapeRefitLegend = p;
		Write16(pShapeRefitLegend, 0); //len

		Write32(pShapeRefitLegend, 12720); //KartID
		Write8(pShapeRefitLegend, 0); //KarNameLen
		Write16(pShapeRefitLegend, 0); //Grade
		Write8(pShapeRefitLegend, 0); //GradeResourceLen
		//Write8(pShapeRefitLegend, 0xe); //GradeResourceLen
		//WriteString(pShapeRefitLegend, "\x74\x75\x6e\x69\x61\x6e\x78\x69\x61\x6e\x64\x69\x6e\x67");
		Write8(pShapeRefitLegend, 1); //LevelNum
		{ //LevelCfg
			BYTE* pLevelCfg = pShapeRefitLegend;
			Write16(pLevelCfg, 0); //len

			Write8(pLevelCfg, 1); //Level
			Write8(pLevelCfg, 0); //RefitItemNum
			Write8(pLevelCfg, 3); //EffectNum
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 0); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x27); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x36\x35\x33\x37\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x27); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x36\x35\x33\x37\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 1); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x2c); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x36\x35\x33\x37\x2f\x4d\x4f\x44\x45\x4c\x2f\x64\x61\x70\x65\x6e\x74\x65\x78\x69\x61\x6f\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x2c); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x36\x35\x33\x37\x2f\x4d\x4f\x44\x45\x4c\x2f\x64\x61\x70\x65\x6e\x74\x65\x78\x69\x61\x6f\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 4); //EffectID 0影响外观身体 1影响喷气时 
				Write8(pRefitEffects, 4); //Level
				Write32(pRefitEffects, 0x0fa1); //Value1
				Write32(pRefitEffects, 0x06d6); //Value2
				Write8(pRefitEffects, 0x24); //ResourceLen
				WriteString(pRefitEffects, "\x4b\x61\x72\x74\x41\x76\x61\x74\x61\x72\x45\x66\x66\x65\x63\x74\x2f\x53\x75\x70\x65\x72\x4a\x65\x74\x2f\x4a\x65\x74\x45\x66\x66\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x2a); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x36\x35\x33\x37\x2f\x4d\x4f\x44\x45\x4c\x2f\x73\x74\x61\x72\x74\x73\x68\x6f\x77\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}

			Write16(pLevelCfg, 0); //DressPoint
			Write16(pLevelCfg, 0); //CarLibraryCollectValue
			Write8(pLevelCfg, 0); //RefitModifyNum
			Write8(pLevelCfg, 0); //HasTurnModify
			Write32(pLevelCfg, 126537); //ShapeSuitID
			Write8(pLevelCfg, 0); //ConsumeNum
			len = pLevelCfg - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}


		Write32(pShapeRefitLegend, 126537); //ShapeSuitID
		{ //MaxConsumInfo
			BYTE* pMaxConsumInfo = pShapeRefitLegend;
			Write16(pMaxConsumInfo, 0); //len

			Write32(pMaxConsumInfo, 0); //ItemID
			Write32(pMaxConsumInfo, 0); //ItemNum
			Write32(pMaxConsumInfo, 0); //ItemPeriod

			len = pMaxConsumInfo - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write8(pShapeRefitLegend, 0); //LegendSkinType 传奇皮肤类型

		len = pShapeRefitLegend - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeRefitLegend 
		BYTE* pShapeRefitLegend = p;
		Write16(pShapeRefitLegend, 0); //len

		Write32(pShapeRefitLegend, 12720); //KartID
		Write8(pShapeRefitLegend, 0); //KarNameLen
		Write16(pShapeRefitLegend, 0); //Grade
		//Write8(pShapeRefitLegend, 0); //GradeResourceLen
		Write8(pShapeRefitLegend, 0xe); //GradeResourceLen
		WriteString(pShapeRefitLegend, "\x74\x75\x6e\x69\x61\x6e\x78\x69\x61\x6e\x64\x69\x6e\x67");
		Write8(pShapeRefitLegend, 1); //LevelNum
		{ //LevelCfg
			BYTE* pLevelCfg = pShapeRefitLegend;
			Write16(pLevelCfg, 0); //len

			Write8(pLevelCfg, 1); //Level
			Write8(pLevelCfg, 0); //RefitItemNum
			Write8(pLevelCfg, 1); //EffectNum

			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 1); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x2c); //ResourceLen
				WriteString(pRefitEffects, "Avatar/kart_new/123506/MODEL/dapentexiao.nif");
				Write8(pRefitEffects, 0x2c); //EffectResLen
				WriteString(pRefitEffects, "Avatar/kart_new/123506/MODEL/dapentexiao.nif");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}

			Write16(pLevelCfg, 0); //DressPoint
			Write16(pLevelCfg, 0); //CarLibraryCollectValue
			Write8(pLevelCfg, 0); //RefitModifyNum
			Write8(pLevelCfg, 0); //HasTurnModify
			Write32(pLevelCfg, 123506); //ShapeSuitID
			Write8(pLevelCfg, 0); //ConsumeNum
			len = pLevelCfg - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}


		Write32(pShapeRefitLegend, 123506); //ShapeSuitID
		{ //MaxConsumInfo
			BYTE* pMaxConsumInfo = pShapeRefitLegend;
			Write16(pMaxConsumInfo, 0); //len

			Write32(pMaxConsumInfo, 0); //ItemID
			Write32(pMaxConsumInfo, 0); //ItemNum
			Write32(pMaxConsumInfo, 0); //ItemPeriod

			len = pMaxConsumInfo - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write8(pShapeRefitLegend, 0); //LegendSkinType 传奇皮肤类型

		len = pShapeRefitLegend - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeRefitLegend 
		BYTE* pShapeRefitLegend = p;
		Write16(pShapeRefitLegend, 0); //len

		Write32(pShapeRefitLegend, 74362); //KartID
		Write8(pShapeRefitLegend, 0); //KarNameLen
		Write16(pShapeRefitLegend, 0); //Grade
		Write8(pShapeRefitLegend, 0); //GradeResourceLen
		Write8(pShapeRefitLegend, 1); //LevelNum
		{ //LevelCfg
			BYTE* pLevelCfg = pShapeRefitLegend;
			Write16(pLevelCfg, 0); //len

			Write8(pLevelCfg, 1); //Level
			Write8(pLevelCfg, 0); //RefitItemNum
			Write8(pLevelCfg, 3); //EffectNum
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 0); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x27); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x31\x38\x37\x32\x39\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x27); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x31\x38\x37\x32\x39\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 1); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x38); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x31\x38\x37\x32\x39\x2f\x4d\x4f\x44\x45\x4c\x2f\x63\x68\x65\x71\x69\x61\x6e\x67\x75\x61\x6e\x67\x7a\x68\x61\x6f\x48\x55\x41\x4e\x47\x73\x65\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x38); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x31\x38\x37\x32\x39\x2f\x4d\x4f\x44\x45\x4c\x2f\x63\x68\x65\x71\x69\x61\x6e\x67\x75\x61\x6e\x67\x7a\x68\x61\x6f\x48\x55\x41\x4e\x47\x73\x65\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 4); //EffectID
				Write8(pRefitEffects, 4); //Level
				Write32(pRefitEffects, 0x0fa1); //Value1
				Write32(pRefitEffects, 0x06d6); //Value2
				Write8(pRefitEffects, 0x24); //ResourceLen
				WriteString(pRefitEffects, "\x4b\x61\x72\x74\x41\x76\x61\x74\x61\x72\x45\x66\x66\x65\x63\x74\x2f\x53\x75\x70\x65\x72\x4a\x65\x74\x2f\x4a\x65\x74\x45\x66\x66\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x2a); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x31\x38\x37\x32\x39\x2f\x4d\x4f\x44\x45\x4c\x2f\x73\x74\x61\x72\x74\x73\x68\x6f\x77\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}

			Write16(pLevelCfg, 0); //DressPoint
			Write16(pLevelCfg, 0); //CarLibraryCollectValue
			Write8(pLevelCfg, 0); //RefitModifyNum
			Write8(pLevelCfg, 0); //HasTurnModify
			Write32(pLevelCfg, 118729); //ShapeSuitID
			Write8(pLevelCfg, 0); //ConsumeNum
			len = pLevelCfg - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}


		Write32(pShapeRefitLegend, 118729); //ShapeSuitID
		{ //MaxConsumInfo
			BYTE* pMaxConsumInfo = pShapeRefitLegend;
			Write16(pMaxConsumInfo, 0); //len

			Write32(pMaxConsumInfo, 0); //ItemID
			Write32(pMaxConsumInfo, 0); //ItemNum
			Write32(pMaxConsumInfo, 0); //ItemPeriod

			len = pMaxConsumInfo - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write8(pShapeRefitLegend, 0); //LegendSkinType 传奇皮肤类型

		len = pShapeRefitLegend - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeRefitLegend 
		BYTE* pShapeRefitLegend = p;
		Write16(pShapeRefitLegend, 0); //len

		Write32(pShapeRefitLegend, 90945); //KartID
		Write8(pShapeRefitLegend, 0); //KarNameLen
		Write16(pShapeRefitLegend, 0); //Grade
		Write8(pShapeRefitLegend, 0); //GradeResourceLen
		Write8(pShapeRefitLegend, 1); //LevelNum
		{ //LevelCfg
			BYTE* pLevelCfg = pShapeRefitLegend;
			Write16(pLevelCfg, 0); //len

			Write8(pLevelCfg, 1); //Level
			Write8(pLevelCfg, 0); //RefitItemNum
			Write8(pLevelCfg, 3); //EffectNum
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 0); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x27); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x37\x33\x36\x35\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x27); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x37\x33\x36\x35\x2f\x4d\x4f\x44\x45\x4c\x2f\x7a\x69\x73\x68\x65\x6e\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 1); //EffectID
				Write8(pRefitEffects, 3); //Level
				Write32(pRefitEffects, 0); //Value1
				Write32(pRefitEffects, 0); //Value2
				Write8(pRefitEffects, 0x2c); //ResourceLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x37\x33\x36\x35\x2f\x4d\x4f\x44\x45\x4c\x2f\x64\x61\x70\x65\x6e\x74\x65\x78\x69\x61\x6f\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x2c); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x37\x33\x36\x35\x2f\x4d\x4f\x44\x45\x4c\x2f\x64\x61\x70\x65\x6e\x74\x65\x78\x69\x61\x6f\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}
			{ //RefitEffects
				BYTE* pRefitEffects = pLevelCfg;
				Write16(pRefitEffects, 0); //len

				Write16(pRefitEffects, 4); //EffectID
				Write8(pRefitEffects, 4); //Level
				Write32(pRefitEffects, 0x0fa1); //Value1
				Write32(pRefitEffects, 0x06d6); //Value2
				Write8(pRefitEffects, 0x24); //ResourceLen
				WriteString(pRefitEffects, "\x4b\x61\x72\x74\x41\x76\x61\x74\x61\x72\x45\x66\x66\x65\x63\x74\x2f\x53\x75\x70\x65\x72\x4a\x65\x74\x2f\x4a\x65\x74\x45\x66\x66\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 0x2a); //EffectResLen
				WriteString(pRefitEffects, "\x41\x76\x61\x74\x61\x72\x2f\x6b\x61\x72\x74\x5f\x6e\x65\x77\x2f\x31\x32\x37\x33\x36\x35\x2f\x4d\x4f\x44\x45\x4c\x2f\x73\x74\x61\x72\x74\x73\x68\x6f\x77\x2e\x6e\x69\x66");
				Write8(pRefitEffects, 1); //Grade

				len = pRefitEffects - pLevelCfg;
				Set16(pLevelCfg, (WORD)len);
				pLevelCfg += len;
			}

			Write16(pLevelCfg, 0); //DressPoint
			Write16(pLevelCfg, 0); //CarLibraryCollectValue
			Write8(pLevelCfg, 0); //RefitModifyNum
			Write8(pLevelCfg, 0); //HasTurnModify
			Write32(pLevelCfg, 127365); //ShapeSuitID
			Write8(pLevelCfg, 0); //ConsumeNum
			len = pLevelCfg - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}


		Write32(pShapeRefitLegend, 127365); //ShapeSuitID
		{ //MaxConsumInfo
			BYTE* pMaxConsumInfo = pShapeRefitLegend;
			Write16(pMaxConsumInfo, 0); //len

			Write32(pMaxConsumInfo, 0); //ItemID
			Write32(pMaxConsumInfo, 0); //ItemNum
			Write32(pMaxConsumInfo, 0); //ItemPeriod

			len = pMaxConsumInfo - pShapeRefitLegend;
			Set16(pShapeRefitLegend, (WORD)len);
			pShapeRefitLegend += len;
		}
		Write8(pShapeRefitLegend, 0); //LegendSkinType 传奇皮肤类型

		len = pShapeRefitLegend - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 317, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestWeRelayCommonCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	ResponseWeRelayCommonCfg(Client);
}
void ResponseWeRelayCommonCfg(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, 0); //Uin
	{ //SeasonCfg
		BYTE* pSeasonCfg = p;
		Write16(pSeasonCfg, 0); //len

		Write32(pSeasonCfg, 1); //SeasonId
		Write32(pSeasonCfg, 0); //OpenDate
		Write32(pSeasonCfg, 0); //CloseDate
		Write32(pSeasonCfg, 0); //OpenDayNum
		Write32(pSeasonCfg, 0); //BroadCastContentLen
		Write32(pSeasonCfg, 0); //OpenTimeTipsLen

		const int MAX_SPEEDRALLY_OPEN_DAY_NUM = 1;
		for (size_t i = 0; i < MAX_SPEEDRALLY_OPEN_DAY_NUM; i++)
		{ //tDayOpenCfg
			BYTE* ptDayOpenCfg = pSeasonCfg;
			Write16(ptDayOpenCfg, 0); //len

			Write32(ptDayOpenCfg, 0); //DayID
			Write32(ptDayOpenCfg, 0); //OpenTimeNum
			/*
			for (size_t i = 0; i < MAX_OPEN_TIME_NUM; i++)
			{ //tOpenTimeCfg
				BYTE* ptOpenTimeCfg = ptDayOpenCfg;
				Write16(ptOpenTimeCfg, 0); //len

				Write32(ptOpenTimeCfg, 0); //OpenTime
				Write32(ptOpenTimeCfg, 0); //CloseTime
				Write32(ptOpenTimeCfg, 0); //TiyanOpenTime
				Write32(ptOpenTimeCfg, 0); //TiyanCloseTime

				len = ptOpenTimeCfg - ptDayOpenCfg;
				Set16(ptDayOpenCfg, (WORD)len);
				ptDayOpenCfg += len;
			}
			*/
			len = ptDayOpenCfg - pSeasonCfg;
			Set16(pSeasonCfg, (WORD)len);
			pSeasonCfg += len;
		}
		Write32(pSeasonCfg, 0); //LuckyBoxIndex
		Write32(pSeasonCfg, 0); //LuckyBoxPriority
		Write32(pSeasonCfg, 0); //LuckyBoxDayLimit

		len = pSeasonCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //RankNum
	
	Write32(p, 0); //ActiveAwardNum
	
	Write32(p, 0); //CarTypeNum
	
	Write32(p, 0); //TiyanCarTypeNum
	
	{ //LuckyAwardToClient
		BYTE* pLuckyAwardToClient = p;
		Write16(pLuckyAwardToClient, 0); //len

		Write32(pLuckyAwardToClient, 0); //LuckBoxGet
		{ //Award
			BYTE* pAward = pLuckyAwardToClient;
			Write16(pAward, 0); //len

			Write32(pAward, 0); //Exp
			Write32(pAward, 0); //Money
			Write32(pAward, 0); //SuperMoney
			Write16(pAward, 0); //ItemNum
			
			Write32(pAward, 0); //Coupons
			Write32(pAward, 0); //GuildPoint
			Write32(pAward, 0); //LuckMoney
			Write8(pAward, 0); //ExtendInfoNum
			
			Write32(pAward, 0); //SpeedCoin

			len = pAward - pLuckyAwardToClient;
			Set16(pLuckyAwardToClient, (WORD)len);
			pLuckyAwardToClient += len;
		}

		len = pLuckyAwardToClient - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24391, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void ResponseDoBagItemShowOperate(ClientNode* Client, USHORT OptType, USHORT ShowType, USHORT TabType, UINT ItemID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int TabItemTopNum = 0;
	int StarItemNum = 0;
	UINT* Items = new UINT[1000];

	if (OptType == 0x7 || OptType == 0x1 && ItemID != 0)//置顶或星标
	{
		sql = "UPDATE Item SET OtherAttribute=?  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, 1);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, ItemID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	else if (OptType == 0x2 && ItemID != 0)//取消置顶
	{
		sql = "UPDATE Item SET OtherAttribute=?  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, 0);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, ItemID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}


	sql = "SELECT ItemID FROM Item WHERE Uin = ? and OtherAttribute=1;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Items[StarItemNum] = sqlite3_column_int(stmt, 0);
			if (TabItemTopNum < 24)//背包置顶上限
			{
				TabItemTopNum++;
			}
			StarItemNum++;//星标无上限
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write16(p, OptType); //OptType
	Write16(p, ShowType); //ShowType
	Write16(p, TabType); //TabType
	Write32(p, 1); //HasBagItemShowInfo
	//BagItemShowInfo
	BYTE* pBagItemShowInfo = p;
	Write16(pBagItemShowInfo, 0); //len
	Write32(pBagItemShowInfo, 6); //TabNum 6个页 赛车-宝石
	for (int i = 0; i < 6; i++)
	{
		BYTE* pBagTabItemTopInfo = pBagItemShowInfo;
		Write16(pBagTabItemTopInfo, 0); //len

		Write32(pBagTabItemTopInfo, TabItemTopNum); //ItemNum

		for (int j = 0; j < TabItemTopNum; j++)
		{
			Write32(pBagTabItemTopInfo, Items[j]);
		}

		len = pBagTabItemTopInfo - pBagItemShowInfo;
		Set16(pBagItemShowInfo, (WORD)len);
		pBagItemShowInfo += len;
	}
	Write32(pBagItemShowInfo, StarItemNum); //StarItemNum 星标数量
	for (int j = 0; j < StarItemNum; j++)
	{
		Write32(pBagItemShowInfo, Items[j]);
	}
	Write32(pBagItemShowInfo, 0); //TabTopItemNumMax
	Write32(pBagItemShowInfo, 0); //StarItemNumMax

	len = pBagItemShowInfo - p;
	Set16(p, (WORD)len);
	p += len;

	Write32(p, 0); //Para0
	Write32(p, 0); //ItemNum
	//Write32(p, 0); //ItemID[]

	len = p - buf;
	SendToClient(Client, 28412, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	delete[] Items;
}

void RequestDoBagItemShowOperate(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	USHORT OptType = Read16(p);//0x0 打开背包 0x7置顶 0x2取消置顶 0x1 星标
	USHORT ShowType = Read16(p);
	USHORT TabType = Read16(p);
	int ItemID = Read32(p);
	//int ItemNum = Read32(p);

	ResponseDoBagItemShowOperate(Client, OptType, ShowType, TabType, ItemID);

}

void ResponseGetQuickRaceTimeRandMap(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, (UINT)time(nullptr)); //Time
	Write8(p, 3); //QuickRaceRandMapNum

	for (int i = 0; i < 3; i++) {
		BYTE* pQuickRaceRandMapInfo = p;
		Write16(pQuickRaceRandMapInfo, 0); //len

		Write32(pQuickRaceRandMapInfo, AllMap->MapID[rand() % (AllMap->Size)]);
		Write8(pQuickRaceRandMapInfo, 0);

		len = pQuickRaceRandMapInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, 9); //QuickRaceRandMapRefreshTime
	Write16(p, 0); //SeasonMapNums

	len = p - buf;
	SendToClient(Client, 28379, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}
void NotifyBeAddedAsFriend(ClientNode* Client, ClientNode* SrcClient)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcClient->Uin); //SrcUin
	Write32(p, Client->Uin); //DstUin
	{ //SrcPlayerInfo
		BYTE* pSrcPlayerInfo = p;
		Write16(pSrcPlayerInfo, 0); //len

		Write8(pSrcPlayerInfo, 0); //Gender
		Write8(pSrcPlayerInfo, 0); //Country
		memset(pSrcPlayerInfo, 0, 17);

		memcpy(pSrcPlayerInfo, SrcClient->NickName, 17);

		pSrcPlayerInfo += 17;
		len = pSrcPlayerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //WordLength
	Write8(p, 0); //Type
	Write16(p, 0); //Src

	len = p - buf;
	SendToClient(Client, 507, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestAddFriend(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyBeAddedAsFriend(DstClient, Client);
	}
	//UINT WordLength = Read32(p);
	//UCHAR Type = Read8(p);
	//USHORT Src = Read16(p);
	else
	{
		ResponseStartGame(Client, "该用户不在线,无法发送请求");
		return;
	}
}

void NotifyAddFriendResult(ClientNode* Client, USHORT result, ClientNode* SrcClient)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result2;

	if (result == 0)
	{
		BOOL haveFriend = 0;
		// 先查询是否有


		sql = "SELECT 1 FROM FriendInfo Where Uin=? and FriendUin=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, SrcClient->Uin);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				haveFriend = 1;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		if (!haveFriend)
		{
			sql = "INSERT INTO FriendInfo VALUES(?, ?);";
			result2 = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result2 == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_bind_int(stmt, 2, SrcClient->Uin);
				sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
	}

	Write16(p, result); //ResultID
	Write32(p, Client->Uin); //SrcUin
	Write32(p, SrcClient->Uin); //DstUin
	Write16(p, 0); //WordLength
	if (result == 0)
	{
		Write8(p, 8); //ReasonLen
		WriteString(p, "添加成功");
	}
	else
	{
		Write8(p, 16); //ReasonLen
		WriteString(p, "对方拒绝好友申请");
	}
	Write8(p, 0); //Type
	Write16(p, 0); //Src
	len = p - buf;
	SendToClient(Client, 508, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);

	if (result == 0)
	{
		ResponseGetGroupFriendBaseInfo(Client, SrcClient->Uin, SrcClient->NickName);
	}


}

void AckBeAddedAsFriend(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	short ResultID = Read16(p);//0 同意 1不同意
	UINT SrcUin = Read32(p);
	UINT DstUin = Read32(p);
	//short WordLength = Read16(p);
	//UCHAR Type = Read8(p);
	//USHORT Src = Read16(p);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyAddFriendResult(DstClient, ResultID, Client);
		NotifyAddFriendResult(Client, ResultID, DstClient);
	}


}


void NotifyOtherSkillStoneTakeEffect(ClientNode* Client, UINT SrcUin, UINT StoneID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcUin); //Uin
	Write32(p, StoneID); //StoneID

	len = p - buf;
	SendToClient(Client, 910, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestReportSkillStoneTakeEffect(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int StoneID = Read32(p);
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
		if (RoomClient && RoomClient != Client)
		{
			NotifyOtherSkillStoneTakeEffect(RoomClient, Uin, StoneID);
		}
	}
}
void NotifyBeEngaged(ClientNode* Client, ClientNode* SrcClient, UINT RingId)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcClient->Uin); //SrcUin
	Write32(p, Client->Uin); //DstUin
	Write32(p, 0); //EngageType
	{ //SrcPlayerInfo
		BYTE* pSrcPlayerInfo = p;
		Write16(pSrcPlayerInfo, 0); //len

		Write8(pSrcPlayerInfo, 0); //Gender
		Write8(pSrcPlayerInfo, 0); //Country
		memset(pSrcPlayerInfo, 0, 17);

		memcpy(pSrcPlayerInfo, SrcClient->NickName, 17);

		pSrcPlayerInfo += 17;
		len = pSrcPlayerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //WordLength
	Write32(p, RingId); //RingId

	len = p - buf;
	SendToClient(Client, 572, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestEngage(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT SrcUin = Read32(p);
	UINT Time = Read32(p);
	int EngageType = Read32(p);
	int RingID = Read32(p);
	UINT DstUin = Read32(p);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyBeEngaged(DstClient, Client, RingID);
	}

	//char[] NickName[] = ReadString(p);
	//short WordLength = Read16(p);

}

void NotifyEngageResult(ClientNode* Client, USHORT resultID, ClientNode* SrcClient)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;


	Write16(p, resultID); //ResultID
	Write32(p, Client->Uin); //Uin
	Write32(p, SrcClient->Uin); //DstUin

	short namelen = strlen(SrcClient->NickName);
	Write8(p, namelen);
	memcpy(p, SrcClient->NickName, namelen);
	p += namelen;
	Write32(p, 0); //EngageType
	Write16(p, 0); //WordLength
	Write8(p, 0); //ReasonLen
	Write32(p, 0); //RingId
	Write32(p, 0); //EngageTime
	Write8(p, 0); //EngageFlag

	len = p - buf;
	SendToClient(Client, 573, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);


	if (resultID == 0)
	{

		// 先查询是否有
		if (Client->EngageUin != 0 && Client->EngageUin != SrcClient->Uin)
		{//存在情侣且不同时
			sql = "UPDATE EngageInfo SET EngageUin=? WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, SrcClient->Uin);
				sqlite3_bind_int(stmt, 2, Client->Uin);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		else if (Client->EngageUin == 0)//不存在情侣
		{
			sql = "INSERT INTO EngageInfo VALUES(?, ?,0,0);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_bind_int(stmt, 2, SrcClient->Uin);
				sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			Client->EngageUin = SrcClient->Uin;
			NotifyClientLoveBabyInfoWhenLogIn(Client);
		}
	}
}
void AckBeEngaged(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	short ResultID = Read16(p);
	UINT SrcUin = Read32(p);
	UINT DstUin = Read32(p);
	//int EngageType = Read32(p);
	//short WordLength = Read16(p);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyEngageResult(DstClient, ResultID, Client);
		NotifyEngageResult(Client, ResultID, DstClient);
	}
}


void ResponseCancelEngage(ClientNode* Client, UINT DstUin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write32(p, DstUin); //DstUin
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 167, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyCancelEngage(ClientNode* Client, UINT SrcUin, ClientNode* DstClient, int EngageType)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcUin); //SrcUin
	memcpy(p, DstClient->NickName, 17); //NickName[]
	p += 17;
	Write32(p, DstClient->Uin); //DstUin
	Write32(p, EngageType); //EngageType
	Write16(p, 0); //WordLength

	len = p - buf;
	SendToClient(Client, 574, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestCancelEngage(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);
	int EngageType = Read32(p);
	short WordLength = Read16(p);
	int UseItemId = Read32(p);
	ResponseCancelEngage(Client, DstUin);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyCancelEngage(DstClient, DstUin, Client, EngageType);
	}
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "DELETE FROM EngageInfo WHERE Uin = ? or Uin = ?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, DstUin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}

void RequestAddCharm(ClientNode* Client, UINT ItemID, UINT count)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int ItemNum = 0;

	char Content[64] = { 0 };

	//查询总量 全开
	sql = "SELECT ItemNum FROM Item Where ItemId = 62787 and Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			ItemNum = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	if (ItemNum <= 0)
	{
		return;
	}
	int RandValue = 0;
	srand((unsigned)time(0) + GetSysTimeMicros());  // 产生随机种子
	int temp = ItemNum;
	while (temp > 0)
	{
		RandValue += (UINT)(30);
		temp--;
	}
	Client->Charm += RandValue;


	NotifyUseItemResult2(Client, ItemID, ItemNum);




	sql = "UPDATE BaseInfo SET Charm=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Charm);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sprintf_s(Content, "\r\n\n\n/C01魅力值总增加 %d 点\r\n\n\n\n\n", RandValue);
	ResponseStartGame(Client, Content);

}

void NotifyBeInvited(ClientNode* Client, ClientNode* SrcClient)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, SrcClient->Uin); // SrcUin
	memset(p, 0, 17);
	memcpy(p, SrcClient->NickName, MaxNickName);
	p += MaxNickName;
	Write32(p, Client->Uin); // DstUin
	{					   // PositionInfo
		BYTE* pPositionInfo = p;
		Write16(pPositionInfo, 0); // len

		Write8(pPositionInfo, 0);				// ServerType
		Write16(pPositionInfo, 0);				// Status
		Write32(pPositionInfo, SrcClient->ServerID); // ServerID
		{										// RoomInfo
			BYTE* pRoomInfo = pPositionInfo;
			Write16(pRoomInfo, 0); // len

			Write16(pRoomInfo, SrcClient->RoomID);			   // RoomID
			Write16(pRoomInfo, 0);	   // BaseGameMode
			Write16(pRoomInfo, 0);	   // SubGameMode
			Write8(pRoomInfo, 0); // CurrentPlayerNum
			Write8(pRoomInfo, 0);		   // TotalSeatNum
			Write8(pRoomInfo, 0);	   // Status
			Write32(pRoomInfo, 0);		   // MapID
			Write16(pRoomInfo, 0);			   // Flag
			len = pRoomInfo - pPositionInfo;
			Set16(pPositionInfo, (WORD)len);
			pPositionInfo += len;
		}
		len = pPositionInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 569, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestInvitePlayer(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);
	//bool Type = Read8(p);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyBeInvited(DstClient, Client);
	}
	else
	{
		ResponseStartGame(Client, "该玩家不在线");
		return;
	}
}


void ResponseC2SearchKartAltas(ClientNode* Client, UINT DstUin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 0); //Result
	Write32(p, DstUin); //DstUin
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

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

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
	Write8(p, 0); //HasMoreInfo

	len = p - buf;
	SendToClient(Client, 13705, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestC2SSearchKartAltas(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);
	ResponseC2SearchKartAltas(Client, DstUin);
}

void ResponseQuickRPC4(ClientNode* Client, UINT Uin, UINT Time, UINT Temp)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Uin); //Uin
		Write32(pHead, Time); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}

	memcpy(p, "\x00\x2c\x00\x28\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x31\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 46);
	p += 29;
	Write32(p, Temp);
	p += 13;

	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}
void ResponseQuickRPC3(ClientNode* Client, UINT Uin, UINT Time, UINT Temp)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Uin); //Uin
		Write32(pHead, Time); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	memcpy(p, "\x0b\x17\x0b\x13\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x24\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfd\x00\x00\x0a\xe6\xfa\x0b\x77\x65\x65\x6b\x65\x78\x70\x5f\x6d\x61\x78\xf6\x00\x00\x00\x00\x00\x82\xb4\x40\xfa\x09\x72\x65\x71\x62\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfa\x06\x73\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfa\x0d\x73\x6c\x65\x76\x65\x6c\x5f\x65\x78\x70\x63\x75\x72\xf6\x00\x00\x00\x00\x00\x7c\xaa\x40\xfa\x07\x42\x61\x73\x65\x43\x66\x67\xfd\x00\x00\x00\x56\xfa\x13\x4d\x61\x78\x4c\x65\x76\x65\x6c\x5f\x53\x6d\x61\x6c\x6c\x4c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfa\x11\x57\x65\x65\x6b\x4d\x61\x78\x54\x6f\x74\x61\x6c\x53\x63\x6f\x72\x65\xf6\x00\x00\x00\x00\x00\x40\x9f\x40\xfa\x11\x4d\x61\x78\x4c\x65\x76\x65\x6c\x5f\x42\x69\x67\x4c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xfa\x08\x50\x6f\x77\x65\x72\x43\x66\x67\xfd\x00\x00\x02\xf7\xf6\x00\x00\x00\x00\x00\x60\x92\x40\xfd\x00\x00\x00\x6b\xfa\x0b\x73\x69\x6d\x70\x6c\x65\x5f\x64\x65\x73\x63\xfa\x18\xb8\xc4\xd7\xb0\xd0\xd2\xd4\xcb\xd6\xb5\xc9\xfa\xd0\xa7\xb5\xc8\xbc\xb6\xc9\xcf\xcf\xde\x2b\x31\xfa\x04\x6e\x61\x6d\x65\xfa\x12\xb8\xc4\xd7\xb0\xd0\xd2\xd4\xcb\xd6\xb5\xc9\xcf\xcf\xde\xcc\xd8\xc8\xa8\xfa\x04\x64\x65\x73\x63\xfa\x22\xb8\xc4\xd7\xb0\xd0\xd2\xd4\xcb\xd6\xb5\xc9\xfa\xd0\xa7\xb5\xc8\xbc\xb6\xc9\xcf\xcf\xde\x2b\x31\xa3\xa8\xb1\xe4\xce\xaa\x31\x36\xa3\xa9\xf6\x00\x00\x00\x00\x00\x54\x92\x40\xfd\x00\x00\x00\x23\xfb\x09\xfa\x0f\xbb\xf1\xb5\xc3\xb9\xa4\xd7\xca\xcc\xe1\xc9\xfd\x31\x30\x25\xfb\x0b\xfa\x08\xb9\xa4\xd7\xca\xcc\xd8\xc8\xa8\xfb\x0d\xfb\x0f\xf6\x00\x00\x00\x00\x00\x64\x92\x40\xfd\x00\x00\x00\x43\xfb\x09\xfa\x14\xc2\xe4\xba\xf3\xbb\xf1\xb5\xc3\xbc\xaf\xc6\xf8\xd0\xa7\xc2\xca\xcc\xe1\xc9\xfd\xfb\x0b\xfa\x0c\xbc\xaf\xc6\xf8\xd0\xa7\xc2\xca\xcc\xd8\xc8\xa8\xfb\x0d\xfa\x17\xc2\xe4\xba\xf3\xbb\xf1\xb5\xc3\xbc\xaf\xc6\xf8\xd0\xa7\xc2\xca\xcc\xe1\xc9\xfd\x31\x35\x25\xf6\x00\x00\x00\x00\x00\x58\x92\x40\xfd\x00\x00\x00\x6e\xfb\x09\xfa\x14\xb1\xdf\xbe\xb3\xb6\xd4\xbe\xd6\xbb\xf1\xb5\xc3\xb6\xee\xcd\xe2\xc8\xd9\xd3\xfe\xfb\x0b\xfa\x0c\xb1\xdf\xbe\xb3\xc8\xd9\xd3\xfe\xcc\xd8\xc8\xa8\xfb\x0d\xfa\x42\xc3\xbf\xbe\xd6\xb1\xdf\xbe\xb3\xb1\xc8\xc8\xfc\xbb\xf1\xb5\xc3\xb6\xee\xcd\xe2\xb5\xe3\xc8\xd9\xd3\xfe\xa3\xac\xcf\xed\xca\xdc\xb6\xe0\xb1\xb6\xbc\xd3\xb3\xc9\x28\xb3\xf5\xbc\xb6\x2b\x35\xa3\xac\xb8\xdf\xbc\xb6\x2b\x31\x30\xa3\xac\xd7\xa8\xd2\xb5\x2b\x31\x35\x29\xf6\x00\x00\x00\x00\x00\x4c\x92\x40\xfd\x00\x00\x00\x8c\xfb\x09\xfa\x14\xc3\xbf\xc8\xd5\xcf\xde\xb6\xa8\xb4\xce\xca\xfd\xbe\xad\xd1\xe9\xbc\xd3\xb3\xc9\xfb\x0b\xfa\x08\xbe\xad\xd1\xe9\xcc\xd8\xc8\xa8\xfb\x0d\xfa\x64\xc3\xbf\xc8\xd5\xcf\xde\xb6\xa8\xc7\xb0\x31\x35\xbe\xd6\xc8\xce\xd2\xe2\xb1\xc8\xc8\xfc\xa3\xac\xc3\xbf\xbe\xd6\xb6\xee\xcd\xe2\xbb\xf1\xb5\xc3\x24\x7b\x61\x64\x64\x65\x78\x70\x5f\x66\x69\x78\x6e\x75\x6d\x7d\xbe\xad\xd1\xe9\x28\xce\xb4\xcd\xea\xb3\xc9\xbb\xf1\xb5\xc3\x24\x7b\x61\x64\x64\x65\x78\x70\x5f\x66\x69\x78\x6e\x75\x6d\x5f\x6e\x6f\x74\x66\x69\x6e\x69\x73\x68\x65\x64\x7d\xbe\xad\xd1\xe9\x29\xf6\x00\x00\x00\x00\x00\x5c\x92\x40\xfd\x00\x00\x00\x4e\xfb\x09\xfa\x16\xc3\xbf\xc8\xd5\xc5\xc5\xce\xbb\xca\xd7\xb4\xce\xca\xa7\xb0\xdc\xb2\xbb\xb5\xf4\xb7\xd6\xfb\x0b\xfa\x10\xc5\xc5\xce\xbb\xc8\xfc\xb2\xbb\xb5\xf4\xb7\xd6\xcc\xd8\xc8\xa8\xfb\x0d\xfa\x1c\xc3\xbf\xc8\xd5\xc5\xc5\xce\xbb\xc8\xfc\xb6\xd4\xbe\xd6\xca\xd7\xb4\xce\xca\xa7\xb0\xdc\xb2\xbb\xb5\xf4\xb7\xd6\xf6\x00\x00\x00\x00\x00\x50\x92\x40\xfd\x00\x00\x00\x7c\xfb\x09\xfa\x14\xc3\xbf\xd6\xdc\xcf\xde\xb6\xa8\xb4\xce\xca\xfd\xba\xcf\xb3\xc9\xb1\xa3\xbb\xa4\xfb\x0b\xfa\x0c\xb1\xa6\xca\xaf\xba\xcf\xb3\xc9\xcc\xd8\xc8\xa8\xfb\x0d\xfa\x50\xc3\xbf\xd6\xdc\xcf\xde\xb6\xa8\xc9\xfa\xd0\xa7\x33\xb4\xce\xa3\xac\xb1\xa6\xca\xaf\xba\xcf\xb3\xc9\xca\xa7\xb0\xdc\xca\xb1\xa3\xac\xbf\xc9\xb1\xa3\xc1\xf4\x31\xb8\xf6\xd3\xc3\xc0\xb4\xba\xcf\xb3\xc9\xb5\xc4\xb5\xcd\xb5\xc8\xbc\xb6\xb1\xa6\xca\xaf\xa3\xa8\xd3\xc5\xcf\xc8\xca\xb9\xd3\xc3\xd7\xa3\xb8\xa3\xca\xaf\xa3\xa9\xfa\x0e\x72\x65\x71\x62\x6c\x65\x76\x65\x6c\x5f\x69\x6e\x66\x6f\xfd\x00\x00\x05\x17\xfa\x07\x54\x61\x73\x6b\x43\x66\x67\xfd\x00\x00\x01\xe5\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x7e\xfa\x0a\x6d\x5f\x75\x63\x54\x61\x73\x6b\x49\x44\xf6\x00\x00\x00\x00\x00\xda\xae\x40\xfa\x12\x6d\x5f\x75\x69\x54\x61\x73\x6b\x46\x69\x6e\x69\x73\x68\x4e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\x00\x3e\x40\xfa\x06\x53\x74\x61\x74\x75\x73\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfa\x14\x6d\x5f\x75\x69\x41\x6c\x72\x65\x61\x64\x79\x41\x77\x61\x72\x64\x4e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\x00\x3e\x40\xfa\x11\x6d\x5f\x75\x69\x41\x77\x61\x72\x64\x4d\x6f\x76\x65\x4e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\x6f\xb0\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xdc\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x39\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x39\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xde\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xe0\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x89\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x89\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xe2\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xfa\x04\x6c\x63\x66\x67\xfd\x00\x00\x03\x19\xfb\x21\xfd\x00\x00\x01\x9e\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xda\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x3e\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x3e\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\x6f\xb0\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xdc\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x39\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x39\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xde\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xe0\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x89\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x89\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xfd\x00\x00\x00\x37\xfb\x22\xf6\x00\x00\x00\x00\x00\xe2\xae\x40\xfb\x23\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x24\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x25\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x26\xf6\x00\x00\x00\x00\x00\xc0\x82\x40\xfa\x05\x70\x6f\x77\x65\x72\xfd\x00\x00\x00\x24\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xf6\x00\x00\x00\x00\x00\x60\x92\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xf6\x00\x00\x00\x00\x00\x4c\x92\x40\xfa\x0d\x73\x74\x61\x72\x5f\x65\x78\x70\x74\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x94\xd1\x40\xfa\x0b\x73\x74\x61\x72\x5f\x65\x78\x70\x63\x66\x67\xfd\x00\x00\x00\x87\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x15\xfa\x0a\x75\x70\x5f\x6e\x65\x65\x64\x65\x78\x70\xf6\x00\x00\x00\x00\x00\x20\xac\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x0b\xfb\x2b\xf6\x00\x00\x00\x00\x00\x20\xac\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x0b\xfb\x2b\xf6\x00\x00\x00\x00\x00\x20\xac\x40\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfd\x00\x00\x00\x0b\xfb\x2b\xf6\x00\x00\x00\x00\x00\x20\xac\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfd\x00\x00\x00\x0b\xfb\x2b\xf6\x00\x00\x00\x00\x00\x20\xac\x40\xfa\x0f\x70\x6f\x69\x6e\x74\x5f\x77\x65\x65\x6b\x6c\x69\x6d\x69\x74\xf6\x00\x00\x00\x00\x00\x82\xb4\x40\xfa\x12\x43\x6f\x6d\x6d\x6f\x6e\x41\x77\x61\x72\x64\x42\x6f\x78\x54\x79\x70\x65\xf6\x00\x00\x00\x00\x00\xc0\x5c\x40\xfa\x0d\x61\x64\x64\x65\x78\x70\x5f\x66\x69\x78\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\xe0\x85\x40\xfa\x19\x61\x64\x64\x65\x78\x70\x5f\x66\x69\x78\x6e\x75\x6d\x5f\x6e\x6f\x74\x66\x69\x6e\x69\x73\x68\x65\x64\xf6\x00\x00\x00\x00\x00\x80\x71\x40\xfa\x05\x6c\x69\x6d\x69\x74\xfd\x00\x00\x00\x14\xfa\x09\x75\x73\x65\x72\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x59\x40\xfa\x0b\x50\x6f\x77\x65\x72\x53\x74\x61\x74\x75\x73\xfd\x00\x00\x01\xaf\xf6\x00\x00\x00\x00\x00\x60\x92\x40\xfd\x00\x00\x00\x55\xfa\x04\x6e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\x00\x26\x40\xfa\x0c\x70\x6f\x77\x65\x72\x5f\x62\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x0b\xfb\x0c\xfb\x09\xfb\x0a\xfa\x06\x73\x74\x61\x74\x75\x73\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x07\x6d\x61\x78\x6e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\x00\xf0\xbf\xfb\x0d\xfb\x0e\xf6\x00\x00\x00\x00\x00\x54\x92\x40\xfd\x00\x00\x00\x22\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfb\x0b\xfb\x10\xfb\x09\xfb\x0f\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfb\x0f\xf6\x00\x00\x00\x00\x00\x64\x92\x40\xfd\x00\x00\x00\x22\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xfb\x0b\xfb\x12\xfb\x09\xfb\x11\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfb\x13\xf6\x00\x00\x00\x00\x00\x58\x92\x40\xfd\x00\x00\x00\x22\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfb\x0b\xfb\x15\xfb\x09\xfb\x14\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfb\x16\xf6\x00\x00\x00\x00\x00\x4c\x92\x40\xfd\x00\x00\x00\x38\xfb\x33\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x0b\xfb\x18\xfb\x09\xfb\x17\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x36\xf6\x00\x00\x00\x00\x00\x00\x2e\x40\xfb\x0d\xfb\x19\xf6\x00\x00\x00\x00\x00\x5c\x92\x40\xfd\x00\x00\x00\x22\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfb\x0b\xfb\x1b\xfb\x09\xfb\x1a\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfb\x1c\xf6\x00\x00\x00\x00\x00\x50\x92\x40\xfd\x00\x00\x00\x38\xfb\x33\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x34\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x0b\xfb\x1e\xfb\x09\xfb\x1d\xfb\x35\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x36\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfb\x0d\xfb\x1f\xfa\x07\x77\x65\x65\x6b\x65\x78\x70\xf6\x00\x00\x00\x00\x00\x00\x5a\x40\xfa\x06\x62\x6c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfa\x0e\x73\x6c\x65\x76\x65\x6c\x5f\x65\x78\x70\x6e\x65\x65\x64\xf6\x00\x00\x00\x00\x00\x20\xac\x40\x00\x00\x00\x00", 2841);
	p += 29;
	Write32(p, Temp);
	p += 2808;

	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}
void ResponseQuickRPC2(ClientNode* Client, UINT Uin, UINT Time, UINT Temp)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Uin); //Uin
		Write32(pHead, Time); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	memcpy(p, "\x00\x2f\x00\x2b\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x1c\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfd\x00\x00\x00\x00\x00\x00", 49);
	p += 29;
	Write32(p, Temp);
	p += 886;
	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}
void ResponseQuickRPC(ClientNode* Client, UINT Uin, UINT Time, UINT Temp)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Uin); //Uin
		Write32(pHead, Time); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	memcpy(p, "\x03\x95\x03\x91\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfd\x00\x00\x03\x64\xfa\x18\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\x49\x6e\x4c\x65\x76\x65\x6c\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x88\xc3\x40\xfa\x0c\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\xf6\x00\x00\x00\x00\x00\x75\xbf\x40\xfa\x07\x50\x6f\x73\x49\x6e\x66\x6f\xfd\x00\x00\x00\xc6\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xf6\x00\x00\x00\x00\x40\xdb\xf2\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xf6\x00\x00\x00\x00\xc0\x27\xf2\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xf6\x00\x00\x00\x00\x00\xc5\xd3\x40\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xf6\x00\x00\x00\x00\x00\x41\xd1\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xf6\x00\x00\x00\x00\x10\xe0\xf8\x40\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xf6\x00\x00\x00\x00\x30\x5c\xf7\x40\xf6\x00\x00\x00\x00\x00\x00\x1c\x40\xf6\x00\x00\x00\x00\xf0\x6c\xf8\x40\xf6\x00\x00\x00\x00\x00\x00\x20\x40\xf6\x00\x00\x00\x00\x90\xfb\xf4\x40\xf6\x00\x00\x00\x00\x00\x00\x22\x40\xf6\x00\x00\x00\x00\x20\xc2\xf0\x40\xf6\x00\x00\x00\x00\x00\x00\x24\x40\xf6\x00\x00\x00\x00\x60\x1d\xfc\x40\xf6\x00\x00\x00\x00\x00\x00\x26\x40\xf6\x00\x00\x00\x00\xa0\x27\xf2\x40\xfa\x1a\x48\x69\x73\x74\x6f\x72\x79\x48\x69\x67\x68\x65\x73\x74\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\xf6\x00\x00\x00\x00\x00\x75\xbf\x40\xfa\x05\x54\x31\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfa\x05\x54\x32\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x05\x54\x33\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfa\x09\x46\x6c\x61\x67\x56\x61\x6c\x75\x65\xfd\x00\x00\x00\x36\xf6\x00\x00\x00\x00\x00\x00\x3d\x40\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xf6\x00\x00\x00\x00\x00\x00\x3b\x40\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xf6\x00\x00\x00\x00\x00\x00\x3c\x40\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x07\x53\x75\x69\x74\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x07\x42\x61\x73\x65\x43\x66\x67\xfd\x00\x00\x01\x0c\xfa\x0e\x41\x6c\x6c\x6f\x77\x50\x6c\x61\x63\x65\x54\x50\x6f\x73\xfd\x00\x00\x00\x5a\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xf6\x00\x00\x00\x00\x00\x00\x1c\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xf6\x00\x00\x00\x00\x00\x00\x20\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xf6\x00\x00\x00\x00\x00\x00\x22\x40\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xf6\x00\x00\x00\x00\x00\x00\x24\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xf6\x00\x00\x00\x00\x00\x00\x26\x40\xfa\x09\x53\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x80\x5d\x40\xfa\x14\x4d\x61\x78\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\x4c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x24\x40\xfa\x0c\x53\x75\x69\x74\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x00\x43\x40\xfa\x0a\x54\x32\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x80\x51\x40\xfa\x0a\x54\x31\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x00\x49\x40\xfa\x09\x41\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\xf8\x81\x40\xfa\x0a\x54\x33\x6e\x75\x6d\x54\x6f\x74\x61\x6c\xf6\x00\x00\x00\x00\x00\x00\x22\x40\xfa\x11\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\x4c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x00\x20\x40\xfa\x04\x41\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\x30\x40\xfa\x0a\x46\x6f\x72\x62\x69\x64\x53\x68\x6f\x77\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x05\x6f\x74\x68\x65\x72\xf6\x00\x00\x00\x00\x00\x00\x42\x40\xfa\x07\x53\x68\x6f\x77\x4e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\x26\x40\xfa\x13\x43\x6f\x6c\x6c\x65\x63\x74\x56\x61\x6c\x75\x65\x49\x6e\x4c\x65\x76\x65\x6c\xf6\x00\x00\x00\x00\x00\x75\xbf\x40\xfa\x04\x53\x6e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\x10\x40\x35\x00\x00\x00", 919);
	p += 29;
	Write32(p, Temp);
	p += 886;

	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}
void RequestQuickRPC(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;
	//PrintfBody(Client, 24251, Body, BodyLen);
	UINT temp1 = 0, temp2 = 0, temp3 = 0;
	//Head
	BYTE* pHead = p;
	len = Read16(pHead);

	UINT Uin = Read32(pHead);
	UINT Time = Read32(pHead);
	BYTE Version = Read8(pHead);
	BYTE Compress = Read8(pHead);
	BYTE OptLength = Read8(pHead);

	{
		USHORT Bodylen = Read16(pHead);// 读取正文长度
		USHORT MsgLen = Read16(pHead);// 读取消息长度

		std::string pMsg(reinterpret_cast<char*>(pHead));







		if (pMsg.compare(0, 39, "Co.RequestGetCarTreasureNoSelfSelectCfg") == 0) {
			//夺宝
			RequestGetCarTreasureNoSelfSelectCfg(Client, pHead);
			return;
		}
		else if (pMsg.compare(0, 41, "Co.RequestGetCarTreasureNoSelfSelectAward") == 0) {
			//夺宝
			RequestGetCarTreasureNoSelfSelectAward(Client, pHead);

			return;
		}
		else if (pMsg.compare(0, 22, "Co.Beta83_ClientVerify") == 0) {
			RequestClientVerify(Client, pHead);

			return;
		}
		else if (pMsg == "Co.CarLibrary_OpenMainDlg") {
			//resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
			RequestQuickRPCABCD(Client, Body, BodyLen);

			return;

		}
		else if (pMsg == "Co.MapChallenge_GetOpenResultID") {
			//resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
			RequestQuickRPCABCD(Client, Body, BodyLen);

			return;

		}
		else if (pMsg == "Co.MapChallenge_OpenMainDlg") {
			//resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
			RequestQuickRPCABCD(Client, Body, BodyLen);

			return;

		}
		else if (pMsg.compare(0, 36, "Co.Beta87_ReqSelfHeadAndHeadShokInfo") == 0) {
			//获取当前头像配置
			Request_Beta87_ReqSelfHeadAndHeadShokInfo(Client, pHead);
			return;
		}
		else if (pMsg.compare(0, 37, "Co.Beta87_ReqHeadAndHeadShokAvatarCfg") == 0) {
			//获取头像配置
			Beta87_ReqHeadAndHeadShokAvatarCfg(Client, pHead);
			return;
		}


		else if (pMsg.compare(0, 41, "Co.Beta87_ReqHeadAndHeadShokActiveItemCfg") == 0) {
			//获取头像框配置
			Beta87_ReqHeadAndHeadShokActiveItemCfg(Client, pHead);
			return;
		}
		else if (pMsg.compare(0, 30, "Co.Beta87_ReqOpHeadAndHeadShok") == 0) {
			//切换头像
			Request_Beta87_ReqOpHeadAndHeadShok(Client, pHead);
			return;
		}
		else if (pMsg.compare(0, 32, "Co.Beta87_ReqSetOrUnSetUseQQHead") == 0) {
			//切换头像
			Request_Beta87_ReqSetOrUnSetUseQQHead(Client, pHead);
			return;
		}
		else if (pMsg == "Co.Beta90_RequestGetLoveBabyEquipItem") {
			//resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
			RequestQuickRPCABCD(Client, Body, BodyLen);


			return;
			//Co.CheJian_QueryOrderInfo
		}//Co.Beta90_RequestGetLoveBabyEquipItem
		else if (pMsg == "Co.CheJian_QueryOrderInfo") {
			//resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
			RequestQuickRPCABCD(Client, Body, BodyLen);


			return;
			//Co.CheJian_QueryOrderInfo
		}//Co.Beta90_RequestGetLoveBabyEquipItem
		else if (pMsg == "Co.Beta87_ReqBatchHeadAndHeadShokInfo") {

			Request_Beta87_ReqBatchHeadAndHeadShokInfo(Client, pHead);
			return;

		}
		else if (pMsg == "Co.Beta87_ReqGetQQUrlHead") {
			//我的qq头像
			Request_Beta87_ReqGetQQUrlHead(Client, pHead);
			return;
		}






		len = Read16(p);

		if (len == 0x2a)//边境
		{
			NotifyBorderGameCondition(Client);
		}
		else if (len == 0x28)//旧的28
		{
			//车库1
			USHORT MsgLen = Read16(p);

			p += 32;
			temp1 = Read32(p);//序列号?不一致会导致环境异常报错
			//序列号在0x00 0x00 0xf6后面 4字节0+后四字节未知序列号 
			//ResponseQuickRPC(Client, Uin, Time, temp1);
		}
		else if (len == 0x31)//旧的31
		{
			//车库2
			//USHORT MsgLen = Read16(p);

			//p += 32;
			//temp1 = Read32(p);//序列号?不一致会导致环境异常报错
			//ResponseQuickRPC2(Client, Uin, Time, temp1);
		}
		else if (len == 0x34)
		{
			//查看别人车库 
			//USHORT MsgLen = Read16(p);

			//p += 35;
			//temp1 = Read32(p);//序列号?不一致会导致环境异常报错
			//ResponseQuickRPC3(Client, Uin, Time, temp1);
		}
		else if (len == 0x2e)
		{
			//赛道挑战图标
			USHORT MsgLen = Read16(p);
			p += 38;
			temp1 = Read32(p);//序列号?不一致会导致环境异常报错
			ResponseQuickRPC4(Client, Uin, Time, temp1);
		}
		else if (len == 0x33)
		{
			//赛道挑战打开面板
			USHORT MsgLen = Read16(p);
			p += 34;
			temp1 = Read32(p);
			//需要先回复ResponsePreGetCommonBoxAward 24465消息才可以收到该24251消息
			//"\x05\xe7\x05\xe3\x44\x69\x73\x70\x61\x74\x63\x68\x43\x6f\x52\x65\x73\x70\x6f\x6e\x73\x65\x00\x00\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfd\x00\x00\x05\xb6\xfa\x09\x43\x6c\x6f\x73\x65\x54\x69\x6d\x65\xf6\x00\x00\xc0\xbf\x67\x28\xd9\x41\xfa\x10\x48\x61\x73\x4d\x61\x70\x52\x65\x63\x6f\x72\x64\x44\x61\x74\x61\xf8\xfa\x07\x6d\x61\x70\x69\x6e\x66\x6f\xfd\x00\x00\x05\x1f\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x01\x2e\xfa\x05\x4d\x61\x70\x49\x44\xf6\x00\x00\x00\x00\x00\xb0\x78\x40\xfa\x0d\x4d\x61\x70\x52\x65\x63\x6f\x72\x64\x54\x69\x6d\x65\xf6\x00\x00\x00\x00\xf0\x19\xf7\x40\xfa\x0a\x41\x73\x73\x65\x73\x73\x49\x6e\x66\x6f\xfd\x00\x00\x00\x72\xfa\x03\x4e\x75\x6d\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfa\x0a\x41\x73\x73\x65\x73\x73\x54\x79\x70\x65\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfa\x03\x4d\x73\x67\xfa\x19\xcd\xea\xb3\xc9\xb1\xc8\xc8\xfc\xb2\xa2\xca\xb9\xd3\xc3\x57\x43\x57\xc5\xe7\x7b\x74\x63\x7d\xb4\xce\xfa\x07\x4d\x73\x67\x47\x61\x6d\x65\xfa\x11\xca\xb9\xd3\xc3\x57\x43\x57\xc5\xe7\x7b\x74\x63\x7d\xb4\xce\xa3\xba\xfa\x08\x69\x73\x66\x69\x6e\x69\x73\x68\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfa\x08\x53\x74\x61\x72\x49\x6e\x66\x6f\xfd\x00\x00\x00\x74\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x1e\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfa\x08\x62\x61\x73\x65\x74\x69\x6d\x65\xf6\x00\x00\x00\x00\xf0\x01\xfb\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xf0\x07\xfa\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xf0\x0d\xf9\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\xb9\xfb\x03\xf6\x00\x00\x00\x00\x00\xe0\x6f\x40\xfb\x04\xf6\x00\x00\x00\x00\x70\xf3\xf6\x40\xfb\x05\xfd\x00\x00\x00\x29\xfb\x06\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x07\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfb\x08\xfb\x09\xfb\x0a\xfb\x0b\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfd\x00\x00\x00\x6c\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x70\xdb\xfa\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x70\xe1\xf9\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x70\xe7\xf8\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\xb9\xfb\x03\xf6\x00\x00\x00\x00\x00\x00\x65\x40\xfb\x04\xf6\x00\x00\x00\x00\x00\x00\xf0\xbf\xfb\x05\xfd\x00\x00\x00\x29\xfb\x06\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x07\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfb\x08\xfb\x09\xfb\x0a\xfb\x0b\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfd\x00\x00\x00\x6c\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xc0\x44\x09\x41\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xc0\xc7\x08\x41\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xc0\x4a\x08\x41\xf6\x00\x00\x00\x00\x00\x00\x10\x40\xfd\x00\x00\x00\xb9\xfb\x03\xf6\x00\x00\x00\x00\x00\x00\x70\x40\xfb\x04\xf6\x00\x00\x00\x00\x80\x2b\xf9\x40\xfb\x05\xfd\x00\x00\x00\x29\xfb\x06\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x07\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfb\x08\xfb\x09\xfb\x0a\xfb\x0b\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfd\x00\x00\x00\x6c\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\x13\xfd\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\x19\xfc\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\x1f\xfb\x40\xf6\x00\x00\x00\x00\x00\x00\x14\x40\xfd\x00\x00\x00\xb9\xfb\x03\xf6\x00\x00\x00\x00\x00\x60\x6d\x40\xfb\x04\xf6\x00\x00\x00\x00\x00\x00\xf0\xbf\xfb\x05\xfd\x00\x00\x00\x29\xfb\x06\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x07\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfb\x08\xfb\x09\xfb\x0a\xfb\x0b\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfd\x00\x00\x00\x6c\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\x4f\x02\x41\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\xd2\x01\x41\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\x80\x55\x01\x41\xf6\x00\x00\x00\x00\x00\x00\x18\x40\xfd\x00\x00\x00\xb9\xfb\x03\xf6\x00\x00\x00\x00\x00\xc0\x74\x40\xfb\x04\xf6\x00\x00\x00\x00\xa0\xdc\xf3\x40\xfb\x05\xfd\x00\x00\x00\x29\xfb\x06\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfb\x07\xf6\x00\x00\x00\x00\x00\x00\x37\x40\xfb\x08\xfb\x09\xfb\x0a\xfb\x0b\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0d\xfd\x00\x00\x00\x6c\xf6\x00\x00\x00\x00\x00\x00\xf0\x3f\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xa0\xc4\xf7\x40\xf6\x00\x00\x00\x00\x00\x00\x00\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xa0\xca\xf6\x40\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfd\x00\x00\x00\x16\xfb\x0c\xf6\x00\x00\x00\x00\x00\x00\x00\x00\xfb\x0e\xf6\x00\x00\x00\x00\xa0\xd0\xf5\x40\xfa\x0f\x52\x65\x66\x72\x65\x73\x68\x4c\x65\x66\x74\x44\x61\x79\x73\xf6\x00\x00\x00\x00\x00\x00\x1c\x40\xfa\x07\x42\x61\x73\x65\x43\x66\x67\xfd\x00\x00\x00\x14\xfa\x09\x43\x68\x61\x6e\x6e\x65\x6c\x49\x44\xf6\x00\x00\x00\x00\x00\x00\x08\x40\xfa\x08\x4f\x70\x65\x6e\x54\x69\x6d\x65\xf6\x00\x00\x00\x20\x19\x26\xd9\x41\xfa\x08\x53\x74\x61\x72\x4e\x75\x6d\x73\xf6\x00\x00\x00\x00\x00\x00\x00\x00\x35\x31\x00\x00";

		}
	}
}
void RequestQuickRPCABCD(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	printf("RequestQuickRPC    Hex:%s\n", pMsg);*/

	size_t len;
	// Head
	len = Read16(Body);
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE Version = Read8(Body);
	BYTE Compress = Read8(Body);
	BYTE OptLength = Read8(Body);
	// Body
	len = Read16(Body);
	USHORT MsgLen = Read16(Body);
	// std::string pMsg((char *)Body);
	BYTE* msg = Body;
	std::string cmd((char*)msg);
	//Z_FATAL("debug, lineno=%d\n", __LINE__);
	double ping;
	{ // resolve msg
		int i = 0;
		for (; i < MsgLen - 1; i++) {
			if (msg[i] == 0 && msg[i + 1] == 0) {
				break;
			}
		}
		//Z_FATAL("debug, lineno=%d\n", __LINE__);
		// assert find i
		i += 2; // 0x0000
		i += 1; // 0xF6
		ping = z_get<double>(msg + i);

	}

	double pong;
	pong = ping;

	BYTE* response = NULL;
	std::string resp = "";
	if (cmd == "Co.CheJian_QueryOrderInfo") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000804540F60000000000000000FD00000000";
		//Z_FATAL("debug, lineno=%d\n", __LINE__);
	}
	else if (cmd == "Co.CarLibrary_OpenMainDlg") {
		// 自己替换bytes
		resp = "4469737061746368436F526573706F6E73650000F60000000000003340F60000000000000000FD00000364FA18436F6C6C65637456616C7565496E4C6576656C546F74616CF6000000000088C340FA0C436F6C6C65637456616C7565F6000000000075BF40FA07506F73496E666FFD000000C6F6000000000000F03FF60000000040DBF240F60000000000000040F600000000C027F240F60000000000000840F60000000000C5D340F60000000000001040F6000000000041D140F60000000000001440F60000000010E0F840F60000000000001840F600000000305CF740F60000000000001C40F600000000F06CF840F60000000000002040F60000000090FBF440F60000000000002240F60000000020C2F040F60000000000002440F600000000601DFC40F60000000000002640F600000000A027F240FA1A486973746F727948696768657374436F6C6C65637456616C7565F6000000000075BF40FA0554316E756DF60000000000001040FA0554326E756DF6000000000000F03FFA0554336E756DF60000000000000000FA09466C616756616C7565FD00000036F60000000000003D40F6000000000000F03FF60000000000003B40F6000000000000F03FF60000000000003C40F6000000000000F03FFA07537569746E756DF6000000000000F03FFA0742617365436667FD0000010CFA0E416C6C6F77506C61636554506F73FD0000005AF6000000000000F03FF60000000000001C40F60000000000000040F60000000000002040F60000000000000840F60000000000002240F60000000000001040F60000000000002440F60000000000001440F60000000000002640FA09536E756D546F74616CF60000000000805D40FA144D6178436F6C6C65637456616C75654C6576656CF60000000000002440FA0C537569746E756D546F74616CF60000000000004340FA0A54326E756D546F74616CF60000000000805140FA0A54316E756D546F74616CF60000000000004940FA09416E756D546F74616CF60000000000F88140FA0A54336E756D546F74616CF60000000000002240FA11436F6C6C65637456616C75654C6576656CF60000000000002040FA04416E756DF60000000000003040FA0A466F7262696453686F77F6000000000000F03FFA056F74686572F60000000000004240FA0753686F774E756DF60000000000002640FA13436F6C6C65637456616C7565496E4C6576656CF6000000000075BF40FA04536E756DF600000000000010403500";
		//Z_FATAL("debug, lineno=%d\n", __LINE__);
	}
	else if (cmd == "Co.MapChallenge_GetOpenResultID") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000003240F600000000000000000000";
	}
	else if (cmd == "Co.MapChallenge_OpenMainDlg") {
		// 自己替换bytes
		resp = "4469737061746368436F526573706F6E73650000F60000000000003340F60000000000000000FD000005B6FA09436C6F736554696D65F60000C0BF6728D941FA104861734D61705265636F726444617461F8FA076D6170696E666FFD0000051FF6000000000000F03FFD0000012EFA054D61704944F60000000000B07840FA0D4D61705265636F726454696D65F600000000F019F740FA0A417373657373496E666FFD00000072FA034E756DF6000000000000F03FFA0A41737365737354797065F60000000000003740FA034D7367FA19CDEAB3C9B1C8C8FCB2A2CAB9D3C3574357C5E77B74637DB4CEFA074D736747616D65FA11CAB9D3C3574357C5E77B74637DB4CEA3BAFA08697366696E697368F60000000000000000FA0853746172496E666FFD00000074F6000000000000F03FFD0000001EFB0CF60000000000000000FA086261736574696D65F600000000F001FB40F60000000000000040FD00000016FB0CF60000000000000000FB0EF600000000F007FA40F60000000000000840FD00000016FB0CF60000000000000000FB0EF600000000F00DF940F60000000000000040FD000000B9FB03F60000000000E06F40FB04F60000000070F3F640FB05FD00000029FB06F6000000000000F03FFB07F60000000000003740FB08FB09FB0AFB0BFB0CF60000000000000000FB0DFD0000006CF6000000000000F03FFD00000016FB0CF60000000000000000FB0EF60000000070DBFA40F60000000000000040FD00000016FB0CF60000000000000000FB0EF60000000070E1F940F60000000000000840FD00000016FB0CF60000000000000000FB0EF60000000070E7F840F60000000000000840FD000000B9FB03F60000000000006540FB04F6000000000000F0BFFB05FD00000029FB06F6000000000000F03FFB07F60000000000003740FB08FB09FB0AFB0BFB0CF60000000000000000FB0DFD0000006CF6000000000000F03FFD00000016FB0CF60000000000000000FB0EF600000000C0440941F60000000000000040FD00000016FB0CF60000000000000000FB0EF600000000C0C70841F60000000000000840FD00000016FB0CF60000000000000000FB0EF600000000C04A0841F60000000000001040FD000000B9FB03F60000000000007040FB04F600000000802BF940FB05FD00000029FB06F6000000000000F03FFB07F60000000000003740FB08FB09FB0AFB0BFB0CF60000000000000000FB0DFD0000006CF6000000000000F03FFD00000016FB0CF60000000000000000FB0EF6000000008013FD40F60000000000000040FD00000016FB0CF60000000000000000FB0EF6000000008019FC40F60000000000000840FD00000016FB0CF60000000000000000FB0EF600000000801FFB40F60000000000001440FD000000B9FB03F60000000000606D40FB04F6000000000000F0BFFB05FD00000029FB06F6000000000000F03FFB07F60000000000003740FB08FB09FB0AFB0BFB0CF60000000000000000FB0DFD0000006CF6000000000000F03FFD00000016FB0CF60000000000000000FB0EF600000000804F0241F60000000000000040FD00000016FB0CF60000000000000000FB0EF60000000080D20141F60000000000000840FD00000016FB0CF60000000000000000FB0EF60000000080550141F60000000000001840FD000000B9FB03F60000000000C07440FB04F600000000A0DCF340FB05FD00000029FB06F6000000000000F03FFB07F60000000000003740FB08FB09FB0AFB0BFB0CF60000000000000000FB0DFD0000006CF6000000000000F03FFD00000016FB0CF60000000000000000FB0EF600000000A0C4F740F60000000000000040FD00000016FB0CF60000000000000000FB0EF600000000A0CAF640F60000000000000840FD00000016FB0CF60000000000000000FB0EF600000000A0D0F540FA0F526566726573684C65667444617973F60000000000001C40FA0742617365436667FD00000014FA094368616E6E656C4944F60000000000000840FA084F70656E54696D65F6000000201926D941FA08537461724E756D73F600000000000000003531";
		//Z_FATAL("debug, lineno=%d\n", __LINE__);
	}
	else if (cmd == "Co.CarLibraryOp") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000004B40F60000000000409F40001A";
	}
	else if (cmd == "Co.CarLibrary_GetCollect") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000804A40F6000000000000894000A2";
	}
	else if (cmd == "Co.ProcessionLicense_OpenMainDlg") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000AE6FA0B7765656B6578705F6D6178F6000000000082B440FA09726571626C6576656CF60000000000000040FA06736C6576656CF60000000000001440FA0D736C6576656C5F657870637572F600000000007CAA40FA0742617365436667FD00000056FA134D61784C6576656C5F536D616C6C4C6576656CF60000000000001440FA115765656B4D6178546F74616C53636F7265F60000000000409F40FA114D61784C6576656C5F4269674C6576656CF60000000000001840FA08506F776572436667FD000002F7F60000000000609240FD0000006BFA0B73696D706C655F64657363FA18B8C4D7B0D0D2D4CBD6B5C9FAD0A7B5C8BCB6C9CFCFDE2B31FA046E616D65FA12B8C4D7B0D0D2D4CBD6B5C9CFCFDECCD8C8A8FA0464657363FA22B8C4D7B0D0D2D4CBD6B5C9FAD0A7B5C8BCB6C9CFCFDE2B31A3A8B1E4CEAA3136A3A9F60000000000549240FD00000023FB09FA0FBBF1B5C3B9A4D7CACCE1C9FD313025FB0BFA08B9A4D7CACCD8C8A8FB0DFB0FF60000000000649240FD00000043FB09FA14C2E4BAF3BBF1B5C3BCAFC6F8D0A7C2CACCE1C9FDFB0BFA0CBCAFC6F8D0A7C2CACCD8C8A8FB0DFA17C2E4BAF3BBF1B5C3BCAFC6F8D0A7C2CACCE1C9FD313525F60000000000589240FD0000006EFB09FA14B1DFBEB3B6D4BED6BBF1B5C3B6EECDE2C8D9D3FEFB0BFA0CB1DFBEB3C8D9D3FECCD8C8A8FB0DFA42C3BFBED6B1DFBEB3B1C8C8FCBBF1B5C3B6EECDE2B5E3C8D9D3FEA3ACCFEDCADCB6E0B1B6BCD3B3C928B3F5BCB62B35A3ACB8DFBCB62B3130A3ACD7A8D2B52B313529F600000000004C9240FD0000008CFB09FA14C3BFC8D5CFDEB6A8B4CECAFDBEADD1E9BCD3B3C9FB0BFA08BEADD1E9CCD8C8A8FB0DFA64C3BFC8D5CFDEB6A8C7B03135BED6C8CED2E2B1C8C8FCA3ACC3BFBED6B6EECDE2BBF1B5C3247B6164646578705F6669786E756D7DBEADD1E928CEB4CDEAB3C9BBF1B5C3247B6164646578705F6669786E756D5F6E6F7466696E69736865647DBEADD1E929F600000000005C9240FD0000004EFB09FA16C3BFC8D5C5C5CEBBCAD7B4CECAA7B0DCB2BBB5F4B7D6FB0BFA10C5C5CEBBC8FCB2BBB5F4B7D6CCD8C8A8FB0DFA1CC3BFC8D5C5C5CEBBC8FCB6D4BED6CAD7B4CECAA7B0DCB2BBB5F4B7D6F60000000000509240FD0000007CFB09FA14C3BFD6DCCFDEB6A8B4CECAFDBACFB3C9B1A3BBA4FB0BFA0CB1A6CAAFBACFB3C9CCD8C8A8FB0DFA50C3BFD6DCCFDEB6A8C9FAD0A733B4CEA3ACB1A6CAAFBACFB3C9CAA7B0DCCAB1A3ACBFC9B1A3C1F431B8F6D3C3C0B4BACFB3C9B5C4B5CDB5C8BCB6B1A6CAAFA3A8D3C5CFC8CAB9D3C3D7A3B8A3CAAFA3A9FA0E726571626C6576656C5F696E666FFD00000517FA075461736B436667FD000001E5F6000000000000F03FFD0000007EFA0A6D5F75635461736B4944F60000000000DAAE40FA126D5F75695461736B46696E6973684E756D73F60000000000003E40FA06537461747573F60000000000000040FA146D5F7569416C726561647941776172644E756D73F60000000000003E40FA116D5F756941776172644D6F76654E756D73F60000000000C08240F60000000000000040FD00000037FB22F600000000006FB040FB23F60000000000001440FB24F60000000000000040FB25F60000000000001440FB26F60000000000C08240F60000000000000840FD00000037FB22F60000000000DCAE40FB23F60000000000003940FB24F60000000000000040FB25F60000000000003940FB26F60000000000C08240F60000000000001040FD00000037FB22F60000000000DEAE40FB23F60000000000002E40FB24F60000000000000040FB25F60000000000002E40FB26F60000000000C08240F60000000000001440FD00000037FB22F60000000000E0AE40FB23F60000000000008940FB24F60000000000000040FB25F60000000000008940FB26F60000000000C08240F60000000000001840FD00000037FB22F60000000000E2AE40FB23F60000000000002E40FB24F60000000000000040FB25F60000000000002E40FB26F60000000000C08240FA046C636667FD00000319FB21FD0000019EF6000000000000F03FFD00000037FB22F60000000000DAAE40FB23F60000000000003E40FB24F60000000000000040FB25F60000000000003E40FB26F60000000000C08240F60000000000000040FD00000037FB22F600000000006FB040FB23F60000000000001440FB24F60000000000000040FB25F60000000000001440FB26F60000000000C08240F60000000000000840FD00000037FB22F60000000000DCAE40FB23F60000000000003940FB24F60000000000000040FB25F60000000000003940FB26F60000000000C08240F60000000000001040FD00000037FB22F60000000000DEAE40FB23F60000000000002E40FB24F60000000000000040FB25F60000000000002E40FB26F60000000000C08240F60000000000001440FD00000037FB22F60000000000E0AE40FB23F60000000000008940FB24F60000000000000040FB25F60000000000008940FB26F60000000000C08240F60000000000001840FD00000037FB22F60000000000E2AE40FB23F60000000000002E40FB24F60000000000000040FB25F60000000000002E40FB26F60000000000C08240FA05706F776572FD00000024F6000000000000F03FF60000000000609240F60000000000000040F600000000004C9240FA0D737461725F657870746F74616CF6000000000094D140FA0B737461725F657870636667FD00000087F6000000000000F03FFD00000015FA0A75705F6E656564657870F6000000000020AC40F60000000000000040FD0000000BFB2BF6000000000020AC40F60000000000000840FD0000000BFB2BF6000000000020AC40F60000000000001040FD0000000BFB2BF6000000000020AC40F60000000000001440FD0000000BFB2BF6000000000020AC40FA0F706F696E745F7765656B6C696D6974F6000000000082B440FA12436F6D6D6F6E4177617264426F7854797065F60000000000C05C40FA0D6164646578705F6669786E756DF60000000000E08540FA196164646578705F6669786E756D5F6E6F7466696E6973686564F60000000000807140FA056C696D6974FD00000014FA09757365726C6576656CF60000000000005940FA0B506F776572537461747573FD000001AFF60000000000609240FD00000055FA046E756D73F60000000000002640FA0C706F7765725F626C6576656CF60000000000000040FB0BFB0CFB09FB0AFA06737461747573F6000000000000F03FFA076D61786E756D73F6000000000000F0BFFB0DFB0EF60000000000549240FD00000022FB34F60000000000001040FB0BFB10FB09FB0FFB35F60000000000000000FB0DFB0FF60000000000649240FD00000022FB34F60000000000001840FB0BFB12FB09FB11FB35F60000000000000000FB0DFB13F60000000000589240FD00000022FB34F60000000000001440FB0BFB15FB09FB14FB35F60000000000000000FB0DFB16F600000000004C9240FD00000038FB33F60000000000000040FB34F6000000000000F03FFB0BFB18FB09FB17FB35F6000000000000F03FFB36F60000000000002E40FB0DFB19F600000000005C9240FD00000022FB34F60000000000000840FB0BFB1BFB09FB1AFB35F60000000000000000FB0DFB1CF60000000000509240FD00000038FB33F60000000000000000FB34F6000000000000F03FFB0BFB1EFB09FB1DFB35F6000000000000F03FFB36F60000000000000840FB0DFB1FFA077765656B657870F60000000000005A40FA06626C6576656CF60000000000000040FA0E736C6576656C5F6578706E656564F6000000000020AC400000";

	}
	else if (cmd == "Co.Beta83_ClientVerify") {
		resp = "4F6E4E6F746966795365727665725665726966790000";
		//Z_FATAL("debug, lineno=%d\n", __LINE__);
	}
	else if (cmd == "Co.Beta90_RequestGetLoveBabyEquipItem") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000003440F60000000000000000FD00000020FA0753686F774E756DF60000000000002240FA07506F73496E666FFD";
	}
	else if (cmd == "Co.Beta87_ReqHeadAndHeadShokAvatarCfg") {
		resp = "4469737061746368436F526573706F6E73650000F60000000000002E40F60000000000000000F6000000000000F03FF9FD00001566FA0F6D5F73744865616453686F6B436667FD00000D75F6000000000000F03FFD00000071FA166D5F63684163717569736974696F6E4368616E6E656CFA00FA0C6D5F75636844656661756C74F6000000000000F03FFA086D5F636844657363FB02FA0B6D5F757368486561644964F6000000000000F03FFA0C6D5F6368486561644E616D65FA0EC8A1CFFBD7B0B1B8CDB7CFF1BFF2F60000000000000040FD0000007AFB01FA103136D6DCC4EAC7ECBBEEB6AFBBF1B5C3FB03F60000000000000000FB04FA3CB7DBD7CFB0AED0C4D3DAB6A5B6CBC9C1CBB8A3ACD2FDC8CBD7A2C4BFA3ACC8FCB2A9C5F3BFCBB7E7B5C4BBC3B2CAD4B2BBB7D4F6CCEDBBEEC1A6A3A1FB05F60000000000000040FB06FA0C3136D6DCC4EACDB7CFF1BFF2F60000000000000840FD00000086FB01FA12B2CED3EBCDBFC4A8B4F3C2D2B6B7BBF1B5C3FB03F60000000000000000FB04FA42D1A4C0C3B5C4C9ABB2CAB2BBBEADD2E2BDBBC8DAA3ACBFB4CBC6CBE6D2E2A3ACCAB5D4F2B3E4C2FAD2D5CAF5B8D0A3ACC7E0B4BAC6F8CFA2C6CBC3E6B6F8C0B4A1A3FB05F60000000000001040FB06FA10CDBFC4A8B4F3C2D2B6B7CDB7CFF1BFF2F60000000000001040FD00000084FB01FA10E1DBB7E5C8FCBCBEBDE1CBE3BBF1B5C3FB03F60000000000000000FB04FA46EED1D2F8C6B4BDD3B4BFBDF0CDE2BFF2D5C3CFD4BBFAD0B5B8D0A3ACBAC3CBC6CDF5D5DFB5C7C1D9A3ACC1A2D3DABCABCBD9D6AEE1DBA3ACB8FCCFD4D7F0B9F3B0D4C6F8A1A3FB05F60000000000001440FB06FA0CE1DBB7E5C8FCCDB7CFF1BFF2F60000000000001440FD000000BCFB06FA0EC1FAD6AEB4ABC8CBCDB7CFF1BFF2FB01FA10B2CED3EBB3B5CDF5CAD6B2E1BBF1B5C3FB03F60000000000000000FB04FA4EBAECC9ABC1FACDB7CDFEC3CDCEDEB1C8A3ACC1FAC4BFC8E7D6E9CBC6D3F1A3ACCBE6B7E7C6AEB7C9B5C4BDF0F7EBCFF3D5F7D5F4D5F4C8D5C9CFA3ACBCE1B6A8CAD8BBA4E3F3E3F3BBAACFC4A1A3FB05F60000000000001840FA156D5F694E65656442656C6F6E674974656D4C697374FD00000012F6000000000000F03FF60000000020800041F60000000000001840FD000000A1FB06FA0EC7E0C1FAD5BCD0C7CDB7CFF1BFF2FB01FA10B2CED3EBC9BDBAA3C9F1C1FABBF1B5C3FB03F60000000000000000FB04FA48CCECB5D8D6AEC1E9BBE3BEDBA3ACC9F1C4BED6F0BDA5C9FAB3A4A3ACB7E7D4C6B1E4BBC3A3ACC0D7B5E7BDBBD6AFA3ACC9F1C1A6B9E0D7A2A3ACC9F1C1FAB5AED3DAC9BDC1D6A1A3FB05F60000000000001C40FB14FD00000012F6000000000000F03FF600000000E87F0041F60000000000001C40FD0000008BFB06FA0ED6F2C1FAC5AAD1E6CDB7CFF1BFF2FB01FB16FB03F60000000000000000FB04FA42B3E3D1E6D4DAC9F1C1A6B5C4BDBDB9E0CFC2CFD6B3F6C1FAD0CEA3ACD0D7C3CDB7C7B3A3A3ACD3C4C9ABD1E6BBF0D2FED2FEC8BCC9D5A3ACCEAAD6AED0EEC1A6A1A3FB05F60000000000002040FB14FD00000012F6000000000000F03FF600000000F87F0041F60000000000002040FD0000008BFB06FA0ED3A6C1FAD4A6B7E7CDB7CFF1BFF2FB01FB16FB03F60000000000000000FB04FA42B7E7C6F0D4C6D3BFA3ACD1B8CBD9BBE3BEDBD2BBB4A6BBC3D7F7C1FAD0CEA3ACD4CCBAACC6E4D6D0B5C4C9F1C1A6D5A7CFD6A3ACCFC6C6F0ECABB7E7CBC6D1E6A1A3FB05F60000000000002440FB14FD00000012F6000000000000F03FF600000000F07F0041F60000000000002240FD00000087FB06FA0EB1F9D2C4CCA4C0CBCDB7CFF1BFF2FB01FB16FB03F60000000000000000FB04FA3EC0CBCCCEB7ADD3BFB3CACFD6D2BBC6ACCFE9C8F0D6AECFF3A3ACC9F1C1FAE5DBD3CEC6E4D6D0CFC6C6F0B2E3B2E3C0CBBBA8A3ACBBDDD4F3CDF2CEEFA1A3FB05F60000000000002240FB14FD00000012F6000000000000F03FF60000000000800041F60000000000002440FD0000009DFB06FA0EBCABD0C7C4BEC0BCCDB7CFF1BFF2FB01FA10B2CED3EBC4BEC0BCBBEEB6AFBBF1B5C3FB03F60000000000000000FB04FA44B3D6BDA3BFC9CEC0B9FAB1A3BCD2A3ACB1F0F4A2BFC9CFCDBBDDB3D6BCD2A3ACD2D4D0A1D0A1C9EDC7FBC6BEBDE8BCE1B6A8D2E2D6BEB3C9BECDD2BBB4FAB4ABC6E6A1A3FB05F60000000000002640FB14FD00000012F6000000000000F03FF600000000A8B00041F60000000000002640FD000000A9FB06FA0EC0D7C5B5D6AEC1A6CDB7CFF1BFF2FB01FA16B2CED3EBC0D7D2F2B5C4D7B0BCD7B3B5BCE4BBF1B5C3FB03F60000000000000000FB04FA4AC0D7C5B5D6D8B9A4C7E3C1A6B4F2D4ECB6F8B3C9A3ACD7A8CAF4C9EEC2CCD2BBD1DBB1E3D6AAC6E4CBF9CAF4A3ACD6F5C4BFB5C4B1EACAB6D6C3D3DAB6A5B6CBD2ECB3A3BCE1B6A8A1A3FB05F60000000000002840FB14FD00000012F6000000000000F03FF60000000090B00041F60000000000002840FD000000DDFB06FA0CCBC4BEFDD7D3CDB7CFF1BFF2FB01FA12B2CED3EBB9FAB7E7CBC4BEFDD7D3BBF1B5C3FB03F60000000000000000FB04FA4EB4BAB7E7B8A7C2E4C3B7BBA8B0EAA3ACB4B5B5BDC1CBBCE1D2E3B5C4C7E0D6F1D6DCCEA7A3ACB2BBD6AAB2BBBEF5BCE4BED5BBA8CAA2BFAAA3ACC0BCBBA8D3DAD2BBB2E0CCF1BEB2C3C0BAC3A1A3FB05F60000000000002A40FB14FD00000048F6000000000000F03FF6000000008090FF40F60000000000000040F60000000098230041F60000000000000840F600000000C0510041F60000000000001040F60000000010800041F60000000000002A40FD00000086FB01FA1032303233B3B5CDF5B9DABEFCBBF1B5C3FB03F60000000000000000FB04FA46C9EEBAECB1A6CAAFD4CCB2D8D7C5D1A1CAD6C3C7B5C4C8C8C7E9D3EBD0C4D1AAA3ACBDF0B9DACEC8B9CCB4F7D3DAB6A5B6CBA3ACD5E2B7DDC8D9D3FECEDEBFC9C4A5C3F0A1A3FB05F60000000000002C40FB06FA0E32303233B9DABEFCCDB7CFF1BFF2F60000000000002C40FD00000088FB01FA1032303233B3B5CDF5D1C7BEFCBBF1B5C3FB03F60000000000000000FB04FA48C9EEC0B6B1A6CAAFCFF3D5F7C9EEB2BBBFC9B2E2B5C4C4DCC1BFA3ACC9D0CEB4CDEAC8ABB1BBB7A2BEF2A3ACD2F8B9DABCD3C3E1A3ACD2E0CAC7B6D4CAB5C1A6B5C4BFCFB6A8A1A3FB05F60000000000002E40FB06FA0E32303233D1C7BEFCCDB7CFF1BFF2F60000000000002E40FD00000086FB01FA1032303233B3B5CDF5BCBEBEFCBBF1B5C3FB03F60000000000000000FB04FA46BDF0CDADB4F2C4A5B5C3CAAEB7D6B9E2BBACA3ACB2A8B9E2C1F7D7AABCE4CAC7D2BBB4CEC8FCCAC2B5C4BCCDC4EEA3ACD2E0CAC7B6D4CEB4C0B4C9FABBEEB5C4C3E3C0F8A1A3FB05F60000000000003040FB06FA0E32303233BCBEBEFCCDB7CFF1BFF2F60000000000003040FD0000009FFB06FA10BBFAD0B5C7E0C1FACDF5CDB7CFF1BFF2FB01FA10B2CED3EBC9F1C1FAD5D9BBBDBBF1B5C3FB03F60000000000000000FB04FA44BCE1D2E3B5C4D1DBC9F1C1EEC8CBCEDEB4A6BFC9CCD3D2B2B2BBB8D2D6B1CAD3A3ACD2D4B4F3B5D8D6AEC1A6D6FDB3C9C7E0BBB7A3ACCAD8BBA4D2BBB7BDCAA5CDC1A1A3FB05F60000000000003140FB14FD00000012F6000000000000F03FF600000000E0AC0041F60000000000003140FD000000BBFB06FA0EC9BDBAA3C9F1C1FACDB7CFF1BFF2FB01FB16FB03F60000000000000000FB04FA3CC9BDBAA3B1E4BBBBA3ACCBC4C1FAD6D5BBE3BEDBA3ACC9F1C1A6BEDBBCAFB2BBBFC9B5D6B5B2A3ACCAA5BDE0B5C4C9F1B9E2D2FDC8CBCCBDBEBFA1A3FB05F60000000000003240FB14FD00000048F6000000000000F03FF600000000E87F0041F60000000000000040F600000000F07F0041F60000000000000840F600000000F87F0041F60000000000001040F60000000000800041F60000000000003240FD0000009DFB06FA0EC1FACCDABEC5CFF6CDB7CFF1BFF2FB01FA12BBF1B5C3C1FACCDABEC5CFF6BAF3BBF1B5C3FB03F60000000000000000FB04FA42C7E0C9ABC9C1B5E7B8BDD7C5A3ACBEDEC1FAB5C4D1DBBEA6A3ACC9EEE5E4C8E7D3EED6E6A3ACD3C4B9E2CBC4C9E4A3ACC9A2B7A2C1FAD7E5CDFED1CFB0D4C6F8A1A3FB05F60000000000003340FB14FD00000012F6000000000000F03FF60000000040B00041F60000000000003340FD0000007CFB01FA12B2CED3EBC2DED0A1BADABBEEB6AFBBF1B5C3FB03F60000000000000000FB04FA3CD2BBB2E0C2CCD1BFC7C4C8BBD5C0B7C5A3ACB3E4C2FAC9FABBFAA3ACC2DED0A1BADAD0DDEDACD3DAD2BBC5D4A3ACD2BBC6ACB4BAD2E2B0BBC8BBA1A3FB05F60000000000003440FB06FA0CC2DED0A1BADACDB7CFF1BFF2F60000000000003440FD000000CAFB06FA0ABFD7C3F7CDB7CFF1BFF2FB01FA1BBBF1B5C3D6D5BCABC1D2D1E6D0C2D0C72DBFD7C3F7BAF3BBF1B5C3FB03F60000000000000000FB04FA6AD2D4BFD7C3F7D3F0C9C8C2DABDEDCEAAC1E9B8D0D2B1C1B6B6F8B3C9A3ACD2F8BFF2CDBCD1F9C8DABACFB5C0B7A8BEABC9F1A3ACB0D7BAD7D3F0C9C8BBAFD7F7C7E1D3F0C2E4D4DAC1BDB2E0A3ACC0B6C9ABBEA7D7EAB5E3D7BAA3ACB6A8C4DCC9C1D2ABC8FCB3A1A1A3FB05F60000000000003840FB14FD00000012F6000000000000F03FF60000000090E50041F60000000000003540FD0000006CFB01FA14B2CED3EBD0A1D3A3B5C4B7E7D6AEC5C6BBF1B5C3FB03F60000000000000000FB04FA28B4BFD2F8D4B2BFF2C9C1D2ABECCFECCFB9E2BBD4A3ACBAC3CBC6C4A7B7A8D0FDD7AADDD3C8C6A1A3FB05F60000000000003940FB06FA0EC4BED6AEB1BED3A3CDB7CFF1BFF2FA0B6D5F737448656164436667FD000006AEF6000000000000F03FFD0000009EFB01FA08C3E2B7D1BBF1B5C3FB03F6000000000000F03FFB04FA6BBFC9B0AEF6A6C0F6B5C451B0E6D0A1E9D9D7D3A3ACBEDFD3D0CCD8CAE2EEBFB0EDC4DCC1A6A3ACB8F8D3E8CEDECFDED7A3B8A3A1A3C8C3BFAAC0CAC2CAD5E6B5C4D0A1E9D9D7D3C5E3D4DAC4E3D7F3D3D2A3ACD6FAC4E3B3DBB3D2C8FCB3A1A3ACD3C2B6E1B9F0B9DAA1A3FB05F6000000000000F03FFB06FA0951B0E6D0A1E9D9D7D3F60000000000000040FD00000092FB01FB42FB03F6000000000000F03FFB04FA67CBA7C6F8BEABD6C2B5C451B0E6B0D7D3C2CCABA3ACB6D4C8FCB3B5D3D0D7C5BCABD6C2B5C4C8C8C7E9A3ACD3B5D3D0B3C9CEAAB7C9B3B5B4F3C2BDB5DAD2BBB8DFCAD6B5C4C3CECFEBA3ACD3EBCBFBCFE0B0E9A3ACD2BBC6F0B3DBB3D2B7C9B3B5B4F3C2BDA1A3FB05F60000000000000040FB06FA0951B0E6B0D7D3C2CCABF60000000000000840FD00000085FB01FB42FB03F6000000000000F03FFB04FA5EBEB5A3ACBCAFC3C0C3B2D3EBD6C7BBDBD3DAD2BBC9EDA3ACCAC7BCABD0C7B6AFC1A6CFD6C8CEB4FAD1D4C8CBA3ACB7C9B3B5B4F3C2BDCBC4B4F3B3B5C9F1D6AED2BBA3ACD3EBCBFDCEAAB0E9CAC7B3C9CEAAB3B5CDF5B5C4BFAACABCA1A3FB05F60000000000000840FB06FA0551B0E6BEB5F60000000000001040FD00000087FB01FB42FB03F6000000000000F03FFB04FA60AB68A3ACD2BBCEBBCAB5C1A6C9EEB2BBBFC9B2E2B5C4C8FCB3B5CAD6A3ACD3D0D7C5CEDECEB7D2BBC7D0B5C4D3C2C6F8A3ACD3D0D7C5B6D4C8FCB3B5D2BBCDF9CEDEC7B0B5C4D6B4D7C5A3ACD3EBAB68CEAAB0E9A3ACD6D5BDABE8ADE8B2A1A3FB05F60000000000001040FB06FA0551B0E6AB68F60000000000001440FD0000009BFB01FB42FB03F6000000000000F03FFB04FA70CBA7C6F8B8DFC0E4B5C4CEF7D4F3B6FBA3ACCAC7CCD8C2E5D2C1B9A4D2B5CFD6C8CEB4FAD1D4C8CBA3ACB7C9B3B5B4F3C2BDCBC4B4F3B3B5C9F1D6AED2BBA3ACD6C1B8DFB3B5BCBCA3ACCEDEC8CBBFC9B1C8A3ACD3D0CBFBCFE0B0E9A3ACB3C9CEAAB3B5C9F1D6B8C8D5BFC9B4FDA3A1FB05F60000000000001440FB06FA0951B0E6CEF7D4F3B6FBF60000000000001840FD00000095FB01FB42FB03F6000000000000F03FFB04FA68C1F7BBF0C5AECDF5BFE2C2E5B5CFBFA8A3ACC7E5B4BFBFC9B0AEB5C4CDE2B1EDCFC2D2FEB2D8D7C5D2BBBFC5BEBABCBCB5C4D0C4A3ACC0FABEADCEDECAFDB3A1CAB5D5BDA3ACCEDED2BBB0DCBCA8A3ACD3EBCBFDCEAAB0E9A3ACCEB4C0B4B2BBBFC9B9C0C1BFA1A3FB05F60000000000001840FB06FA0B51B0E6BFE2C2E5B5CFBFA8F60000000000001C40FD0000008FFB01FB42FB03F6000000000000F03FFB04FA62B4CFC3F7BEF8B6A5B5C4C4C2C4E1BFCBC0ADCAC7B0A2B6FBB7A8BFC6BCBCCFD6C8CEB4FAD1D4C8CBA3ACB7C9B3B5B4F3C2BDCBC4B4F3B3B5C9F1D6AED2BBA3ACC9C3D3C3BFC6BCBCB8C4D7B0A3ACCAC7C3BFD2BBCEBBB3B5CAD6B5C4B8A3D2F4A1A3FB05F60000000000001C40FB06FA0B51B0E6C4C2C4E1BFCBC0ADF60000000000002040FD00000097FB01FB42FB03F6000000000000F03FFB04FA6EC0D7D2F2A3ACC0D7C5B5D6D8B9A4CFD6C8CEB4FAD1D4C8CBA3ACB7C9B3B5B4F3C2BDCBC4B4F3B3B5C9F1D6AED2BBA3ACD3B5D3D0CEDECEB7D2BBC7D0B5C4D3C2C6F8A3ACBEABCDA8C8FCB3B5B8C4D7B0A3ACCAC7C3BFD2BBCEBBB3B5CAD6B6BCCFEBCFE0BDBBB5C4B3B5C9F1A1A3FB05F60000000000002040FB06FA0751B0E6C0D7D2F2F60000000000002240FD00000084FB01FB42FB03F6000000000000F03FFB04FA5ACBA7C6F8BEABD6C2B5C4C1B3C5D3B7FDBBF1D6DAB6E0D2ECD0D4A3ACD5E2CAC7CEAAB8DFCDE6B3B5CAD6B4F2D4ECB5C4D7A8CAF4CDB7CFF1A3ACCCE1B8DFD4CBC6F8A3ACD6FAC4E3D4DAB6D4BFB9D6D0BBAFCFD5CEAAD2C4A1A3FB05F60000000000002240FB06FA08CBA7B8E7CDB7CFF1F60000000000002440FD000000A2FB01FB42FB03F6000000000000F03FFB04FA78BFC9B0AEC1B3C5D3B3C4CDD0C1E9B6AFD1DBEDF8A3ACD2BBF2ADD2BBD0A6B0D9C3C4B4D4C9FAA3ACC1EED2ECD0D4CEAAD6AEC7E3B5B9A3ACCAC7C5AED7D3C8FCB3B5CAD6B5C4D7A8CAF4CDB7CFF1A3ACC4DABAACB3B5C9F1C6EDB8A3D6AEC1A6A3ACD6FAC4E3D4DAB6D4BED6D6D0D2BBCDF9CEDEC7B0A1A3FB05F60000000000002440FB06FA08F6A6C5AECDB7CFF1F60000000000002640FD0000005CFB01FB42FB03F6000000000000F03FFB04FA34B7C9B3B5D6AEC2C3A3ACB3A9CFEDCBD9B6C8D3EBC8E1C7E9A3ACCEA8C3C0C1F4D1D4A3ACDAB9CACDD6BFB0AED3EBD7D4D3C9A1A3FB05F60000000000002640FB06FA065151B7C9B3B5FA106D5F73744261636B506C617465436667FD00000104F6000000000000F03FFD0000003AFB01FA08D7D4B6AFBBF1B5C3FB03F6000000000000F03FFB04FA0CC4ACC8CFC3FBC6ACB5D7B0E5FB05F6000000000000F03FFB06FA04C4ACC8CFF60000000000000040FD000000AEFB01FA10B2CED3EBD6B8B6A8BBEEB6AFBBF1B5C3FB03F60000000000000000FB04FA6CD0A1D3A3CAD6B3D6C4A7D5C8A3ACC9EDD7C5B0D7CCECB6ECC0F1B7FEA3ACBFC9B0AED3C5D1C5A3ACCDB7B4F7CBAEBEA7B9DAA3ACD1EFC6F0D7D4D0C5B5C4CEA2D0A6A3ACCAC7D7EED2ABD1DBB5C4B4E6D4DAA3ACC3BFCAB1C3BFBFCCB6BCBBE1B1BBCEFCD2FDCAD3CFDFA1A3FB05F60000000000000040FB06FA10B0D9B1E4D0A1D3A3C3FBC6ACB5D7B0E500000000000000000000000000000000000000000000000000";
	}
	else if (cmd == "Co.Beta87_ReqHeadAndHeadShokActiveItemCfg") {

		resp = "4469737061746368436F526573706F6E73650000F60000000000003040F60000000000000000F9FD0000067CFA166D5F7374416374697665486561644974656D4C697374FD00000205F6000000000000F03FFD00000050FA0F6D5F69416374697665506572696F64F6000000000000F0BFFA106D5F7569416374697665486561644964F6000000000000F03FFA106D5F75694163746976654974656D4964F600000000F8D90041F60000000000000040FD00000021FB01F6000000000000F0BFFB02F60000000000000040FB03F60000000000DA0041F60000000000000840FD00000021FB01F6000000000000F0BFFB02F60000000000000840FB03F60000000008DA0041F60000000000001040FD00000021FB01F6000000000000F0BFFB02F60000000000001040FB03F60000000010DA0041F60000000000001440FD00000021FB01F6000000000000F0BFFB02F60000000000001440FB03F60000000018DA0041F60000000000001840FD00000021FB01F6000000000000F0BFFB02F60000000000001840FB03F60000000020DA0041F60000000000001C40FD00000021FB01F6000000000000F0BFFB02F60000000000001C40FB03F60000000028DA0041F60000000000002040FD00000021FB01F6000000000000F0BFFB02F60000000000002040FB03F60000000030DA0041F60000000000002240FD00000021FB01F6000000000000F0BFFB02F60000000000002240FB03F60000000038DA0041F60000000000002440FD00000021FB01F6000000000000F0BFFB02F60000000000002440FB03F60000000040DA0041FA1A6D5F73744163746976654865616453686F6B4974656D4C697374FD000003E8F6000000000000F03FFD00000021FB01F6000000000000F0BFFB02F60000000000000040FB03F60000000048DA0041F60000000000000040FD00000021FB01F6000000000000F0BFFB02F60000000000001040FB03F60000000058DA0041F60000000000000840FD0000005DFB02F60000000000001440FA176D5F66437573746F6D45787069726174696F6E54696D65FA215F476574524D544F7052616365486561644672616D654578706972656454696D65FB01F60000000000C0A240FB03F60000000060DA0041F60000000000001040FD00000021FB01F6000000000000F0BFFB02F60000000000001840FB03F60000000068DA0041F60000000000001440FD00000021FB01F6000000000000F0BFFB02F60000000000001C40FB03F60000000070DA0041F60000000000001840FD00000021FB01F6000000000000F0BFFB02F60000000000002040FB03F60000000078DA0041F60000000000001C40FD00000021FB01F6000000000000F0BFFB02F60000000000002440FB03F60000000080DA0041F60000000000002040FD00000021FB01F6000000000000F0BFFB02F60000000000002240FB03F60000000088DA0041F60000000000002240FD00000021FB01F6000000000000F0BFFB02F60000000000002640FB03F60000000090DA0041F60000000000002440FD00000021FB01F6000000000000F0BFFB02F60000000000002840FB03F60000000098DA0041F60000000000002640FD00000021FB01F6000000000000F0BFFB02F60000000000002A40FB03F600000000A0DA0041F60000000000002840FD00000021FB01F6000000000000F0BFFB02F60000000000002C40FB03F600000000A8DA0041F60000000000002A40FD00000021FB01F6000000000000F0BFFB02F60000000000002E40FB03F600000000B0DA0041F60000000000002C40FD00000021FB01F6000000000000F0BFFB02F60000000000003040FB03F600000000B8DA0041F60000000000002E40FD00000021FB01F6000000000000F0BFFB02F60000000000003140FB03F600000000C0DA0041F60000000000003040FD00000021FB01F6000000000000F0BFFB02F60000000000003240FB03F600000000C8DA0041F60000000000003140FD00000021FB01F6000000000000F0BFFB02F60000000000003340FB03F600000000C00F0141F60000000000003240FD00000021FB01F6000000000000F0BFFB02F60000000000003440FB03F600000000C80F0141F60000000000003340FD00000021FB01F6000000000000F0BFFB02F60000000000003840FB03F600000000E80F0141F60000000000003440FD00000021FB01F6000000000000F0BFFB02F60000000000003940FB03F600000000F00F0141FA1B6D5F73744163746976654261636B506C6174654974656D4C697374FD0000002FF6000000000000F03FFD00000021FB01F6000000000000F0BFFB02F60000000000000040FB03F600000000D817014100000000";


	}
	else if (cmd == "Co.Beta87_ReqSelfHeadAndHeadShokInfo") {

		resp = "4469737061746368436F526573706F6E73650000F60000000000002840F60000000000000000FD000001D1FA0355696EF60000805CE825D141FA104163746976654865616449644C697374FD00000000FA1045717569704261636B506C6174654964FD0000003FFA024964F60000000000000040FA0E4C61737441637469766554696D65F60000C0566C8BD941FA0E45787069726174696F6E54696D65F6000000000000F0BFFA0D51514865616455726C496E666FFD00000000FA09557365515148656164F60000000000000000FA0B4571756970486561644964FD00000021FB03F60000000000000040FB04F60000802F198DD941FB05F6000000000000F0BFFA115151486561644C6567616C6C7954696D65F60000000000000000FA0F45717569704865616453686F6B4964FD00000021FB03F60000000000003940FB04F60000C0566C8BD941FB05F6000000000000F0BFFA144163746976654865616453686F6B49644C697374FD0000002FF6000000000000F03FFD00000021FB03F60000000000003940FB04F60000C0566C8BD941FB05F6000000000000F0BFFA154163746976654261636B506C61746549644C697374FD0000002FF6000000000000F03FFD00000021FB03F60000000000000040FB04F6000040CA0D8DD941FB05F6000000000000F0BFFA08526573756C744944F6000000000000000000000000";

	}
	else if (cmd == "Co.Beta87_ReqSetOrUnSetUseQQHead") {

		resp = "4469737061746368436F526573706F6E73650000F60000000000004040F60000000000000000000000000000";
	}
	else if (cmd == "Co.Beta87_ReqOpHeadAndHeadShok") {

		resp = "4469737061746368436F526573706F6E73650000F60000000000003A40F60000000000000000000000000000";
	}



	if (resp != "") {
		response = EHexToByte(resp.data());
		int len_of_response = resp.size() / 2;
		// replace pong
		int i = 0;
		for (; i < len_of_response; i++) {
			if (response[i] == 0 && response[i + 1] == 0) {
				break;
			}
		}
		// assert find i
		i += 2; // 0x0000
		i += 1; // 0xF6
		z_set<double>(response + i, pong);

		MyResponseQuickRPC(Client, response, len_of_response);

	}
	return;


}
void MyResponseQuickRPC(ClientNode* Client, BYTE* Msg, size_t MsgLen) {
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	{
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Client->Uin); //Uin
		Write32(pHead, (DWORD)time(nullptr)); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		Write16(pBody, MsgLen); //MsgLen
		memcpy(pBody, Msg, MsgLen);
		pBody += MsgLen;

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestClientVerify_old(ClientNode* Client)
{

	BYTE buf[8192]; BYTE* p = buf; size_t len;
	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Client->Uin); //Uin
		Write32(pHead, (DWORD)time(nullptr)); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		Write16(pBody, 22); //MsgLen
		memcpy(pBody, "OnNotifyServerVerify", 22);
		pBody += 22;

		Write16(pBody, 0);


		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestClientVerify(ClientNode* Client, BYTE* Body)
{
	Body += 25;
	UINT Parameter1 = Read32(Body);
	UINT Parameter2 = Read32(Body);
	//printf("Request_Beta87_ReqSelfHeadAndHeadShokInfo	Hex:%d\n", Parameter1);
	if (Parameter2 == 0x0000F03F) {
		int processid = UinProcess[Client->Uin];
		int ServerVerifyKey = 1414812756 ^ processid;
		//printf("Request_DaZaoWorkshop_OpenMainDlg	Parameter1:%d Parameter2:%d\n", ServerVerifyKey, Parameter2);
		BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
		{ //Head
			BYTE* pHead = p;
			Write16(pHead, 0); //len

			Write32(pHead, Client->Uin); //Uin
			Write32(pHead, (DWORD)time(nullptr)); //Time
			Write8(pHead, 0); //Version
			Write8(pHead, 0); //Compress
			Write8(pHead, 0); //OptLength

			len = pHead - p;
			Set16(p, (WORD)len);
			p += len;
		}
		{ //Body
			BYTE* pBody = p;
			Write16(pBody, 0); //len
			Write16(pBody, 31); //MsgLen
			memcpy(pBody, "OnNotifyServerVerify", 22);
			pBody += 22;

			Write8(pBody, 246);

			double intValue = ServerVerifyKey;
			std::memcpy(pBody, &intValue, sizeof(double));
			pBody += sizeof(double);
			//printf("RequestClientVerify	ServerVerifyKey:%d \n", ServerVerifyKey);
			Write16(pBody, 0);


			len = pBody - p;
			Set16(p, (WORD)len);
			p += len;
		}
		len = p - buf;
		SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		delete[] buf;
		if (UinProcess[Client->Uin]) {
			UinProcess.erase(Client->Uin);//验证通过map就不需要了
		}
	}
}




void ResponseChangeOBState(ClientNode* Client, BOOL OBState)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, OBState); //OBState
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 134, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyChangeOBState(ClientNode* Client, BOOL OBState, UINT Uin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write8(p, OBState); //OBState

	len = p - buf;
	SendToClient(Client, 609, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestChangeOBState(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	bool OBState = Read8(p);
	ResponseChangeOBState(Client, OBState);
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
			NotifyChangeOBState(RoomClient, OBState, Uin);
		}
	}
}
void LoadMapPool()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	AllMap = new MAPPOOL;
	AllMap->MapID = new USHORT[500];
	AllMap->Size = 0;
	BorderMap = new MAPPOOL;
	BorderMap->MapID = new USHORT[500];
	BorderMap->Size = 0;
	EventMap = new MAPPOOL;
	EventMap->MapID = new USHORT[500];
	EventMap->Size = 0;
	RankMap = new MAPPOOL;
	RankMap->MapID = new USHORT[500];
	RankMap->Size = 0;
	USHORT AllMapID = 0, BorderMapID = 0, EventMapID = 0, RankMapID = 0;


	sql = "SELECT * FROM MapRand;";
	result = sqlite3_prepare_v2(PlayerDB3, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			AllMapID = sqlite3_column_int(stmt, 0);
			if (AllMapID != 0)
			{
				AllMap->MapID[AllMap->Size] = AllMapID;
				AllMap->Size++;
			}
			BorderMapID = sqlite3_column_int(stmt, 1);
			if (BorderMapID != 0)
			{
				BorderMap->MapID[BorderMap->Size] = BorderMapID;
				BorderMap->Size++;
			}
			EventMapID = sqlite3_column_int(stmt, 2);
			if (EventMapID != 0)
			{
				EventMap->MapID[EventMap->Size] = EventMapID;
				EventMap->Size++;
			}
			RankMapID = sqlite3_column_int(stmt, 3);
			if (RankMapID != 0)
			{
				RankMap->MapID[RankMap->Size] = RankMapID;
				RankMap->Size++;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//printf("AllMapSize:%d,BorderMapSize:%d,EventMapSize:%d,RankMapSize:%d\n", AllMap->Size, BorderMap->Size, EventMap->Size, RankMap->Size);
}

void LoadPetItem()
{
	std::filesystem::path path(".\\Pet");
	if (exists(path))
	{																	  // 目录存在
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
					int id = std::stoi(PathInfo.stem().string());
					PETITEM* PetItem = new PETITEM;
					memset(PetItem, 0, sizeof(PETITEM));
					PetItem->PetID = id;
					PetItem->Level = uKartItem["Level"].as<int>();
					PetItem->Status = uKartItem["TopStatus"].as<int>();
					PetItem->StrengLevel = uKartItem["StrengLevel"].as<int>();
					const std::string& name = uKartItem["name"].as<std::string>();
					std::string defaultName = "宠物";
					strncpy(PetItem->PetName, name.empty() ? defaultName.c_str() : name.c_str(), sizeof(PetItem->PetName) - 1);
					//标准属性
					if (uKartItem["Skills"]) {
						for (const auto& skill : uKartItem["Skills"]) {
							int skillID = skill["SkillID"].as<int>();
							float value = skill["Value"].as<float>();
							if (PetItem->SkillID1 == 0)
							{
								PetItem->SkillID1 = skillID;
								PetItem->SkillValue1 = value;
							}
							else if (PetItem->SkillID2 == 0)
							{
								PetItem->SkillID2 = skillID;
								PetItem->SkillValue2 = value;
							}
							else if (PetItem->SkillID3 == 0)
							{
								PetItem->SkillID3 = skillID;
								PetItem->SkillValue3 = value;
							}
						}
					}
					//强化属性
					if (uKartItem["TopLevel"]) {
						for (const auto& TopLevel : uKartItem["TopLevel"])
						{
							int skillID = TopLevel["SkillID"].as<int>();
							float value = TopLevel["Value"].as<float>();
							PetSkill newSkill;
							newSkill.SkillID = skillID;
							newSkill.SkillValue = value;
							PetItem->Skills[PetItem->NumSkills] = newSkill;
							PetItem->NumSkills++;

						}
						TopLevel++;
					}
					PetItems[PetItem->PetID] = PetItem;
				}
			}
		}
	}
	printf("Load PetItem Success!\n");
}

PETITEM* GetPetItem(long PetID)
{
	PETITEM* PetItem = NULL;
	auto iter = PetItems.find(PetID);
	if (iter != PetItems.end())
	{
		PetItem = iter->second;
	}
	return PetItem;
}


int LoadTreasureBox()
{
	//目标文件夹路径
	std::string inPath = ".\\Treasure\\*.yml";//遍历文件夹下的所有.yml文件 加载宝箱

	//用于查找的句柄
	long handle;
	struct _finddata_t fileinfo;
	//第一次查找
	handle = _findfirst(inPath.c_str(), &fileinfo);
	if (handle == -1)
		return -1;
	YAML::Node config;
	YAML::Node SeedCfg;
	YAML::Node TreasureCfg;
	YAML::Node ItemCfg;
	UINT ConfigSize = 0;
	UINT ItemNum = 0;
	try {
		do
		{
			std::string outPath(".\\Treasure\\");
			outPath.append(fileinfo.name);

			config = YAML::LoadFile(outPath);
			//printf("TreasureID:%d\n", atoi(fileinfo.name));
			TREASUREBOX* TreasureBox = new TREASUREBOX;
			TreasureBoxs[atoi(fileinfo.name)] = TreasureBox;
			ConfigSize = config.size();
			TreasureBox->TreasureBoxSize = ConfigSize;
			TreasureBox->TreasureAwards = new TREASUREAWARD[ConfigSize];
			memset(TreasureBox->TreasureAwards, 0, sizeof(TREASUREAWARD) * ConfigSize);
			for (char i = 0; i < ConfigSize; i++)
			{
				SeedCfg = config[i];
				TreasureBox->TreasureAwards[i].Seed = SeedCfg["Seed"].as<int>();
				TreasureBox->TreasureAwards[i].ItemType = SeedCfg["ItemType"].as<int>();
				//printf("Seed:%d\n", TreasureBox->TreasureAwards[i].Seed);
				TreasureCfg = SeedCfg["Items"];

				ItemNum = TreasureCfg.size();
				TreasureBox->TreasureAwards[i].TreasureAwardSize = ItemNum;
				if (ItemNum == 0)
				{
					TreasureBox->TreasureAwards[i].AwardItems = NULL;
				}
				else
				{
					TreasureBox->TreasureAwards[i].AwardItems = new ItemInfo[ItemNum];
					memset(TreasureBox->TreasureAwards[i].AwardItems, 0, sizeof(ItemInfo) * ItemNum);
					for (int j = 0; j < ItemNum; j++)//int类型防止范围过大自动跳出
					{
						ItemCfg = TreasureCfg[j];

						TreasureBox->TreasureAwards[i].AwardItems[j].ItemID = ItemCfg["ItemId"].as<int>();
						TreasureBox->TreasureAwards[i].AwardItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
						TreasureBox->TreasureAwards[i].AwardItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
						TreasureBox->TreasureAwards[i].AwardItems[j].ObtainTime = ItemCfg["ObtainTime"].as<int>();
						ItemCfg.reset();
						//printf("ItemId:%d\n", TreasureBox->TreasureAwards[i].AwardItems[j].ItemID);
					}
				}
				TreasureCfg.reset();
				SeedCfg.reset();
			}

		} while (!_findnext(handle, &fileinfo));
	}
	catch (const std::exception&)
	{
		printf("Load TreasureBox Exception!\n");
	}

	_findclose(handle);
	printf("Load TreasureBox Success!\n");


	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\Treasure.yml");
		size_t alllist = Config.size();
		GameEndBox = new TREASUREBOX;
		GameEndBox->TreasureBoxSize = alllist;
		GameEndBox->TreasureAwards = new TreasureAward[alllist];
		size_t BoxSize = 0;
		for (char i = 0; i < alllist; i++)
		{
			YAML::Node SeedCfg = Config[i];//0开头
			GameEndBox->TreasureAwards[i].Seed = SeedCfg["Seed"].as<int>();
			YAML::Node TreasureCfg = SeedCfg["Items"];//0开头
			BoxSize = TreasureCfg.size();
			GameEndBox->TreasureAwards[i].TreasureAwardSize = BoxSize;
			GameEndBox->TreasureAwards[i].AwardItems = new ItemInfo[BoxSize];

			for (int j = 0; j < BoxSize; j++)
			{
				GameEndBox->TreasureAwards[i].AwardItems[j].ItemID = TreasureCfg[j]["ItemId"].as<int>();
				GameEndBox->TreasureAwards[i].AwardItems[j].ItemNum = TreasureCfg[j]["ItemNum"].as<int>();
			}
		}

	}
	catch (const std::exception&)
	{
		//return;
		printf("Load GameEndBox Exception!\n");
	}
	printf("Load GameEndBox Success!\n");
	return 0;
}

void NotifyPetHuanHuaCfgInfo(ClientNode* Client)
{
	BYTE buf[8192 * 4]; BYTE* p = buf; size_t len;

	Write32(p, 0); //StrengCardId
	Write32(p, TopLevel); //PetStrengNum
	for (const auto& item : PetItems)
	{
		long key = item.first;          // 获取键
		PETITEM* value = item.second;   // 获取值
		if (value->StrengLevel == 0)
		{
			continue;
		}
		//PetStrengInfos
		BYTE* pPetStrengInfos = p;
		Write16(pPetStrengInfos, 0); //len

		Write32(pPetStrengInfos, value->PetID); //Petid
		Write32(pPetStrengInfos, 0); //LevelNum
		for (size_t i = 0; i < 0; i++)
		{ //PetStrengLevels
			BYTE* pPetStrengLevels = pPetStrengInfos;
			Write16(pPetStrengLevels, 0); //len

			Write32(pPetStrengLevels, i + 1); //Level
			Write32(pPetStrengLevels, 0); //SuccProb
			Write32(pPetStrengLevels, 0); //ConsCardNum
			Write32(pPetStrengLevels, 0); //ConsSuperMoney
			Write32(pPetStrengLevels, 3); //SkillNum
			for (size_t i = 0; i < 3; i++)
			{ //SkillInfos
				BYTE* pSkillInfos = pPetStrengLevels;
				Write16(pSkillInfos, 0); //len

				Write16(pSkillInfos, i + 1); //SkillID
				Write8(pSkillInfos, 0); //Status
				Write8(pSkillInfos, 1); //Active
				Write32(pSkillInfos, 10); //Value

				len = pSkillInfos - pPetStrengLevels;
				Set16(pPetStrengLevels, (WORD)len);
				pPetStrengLevels += len;
			}
			Write8(pPetStrengLevels, 0); //Type
			Write32(pPetStrengLevels, 0); //HuanHuaItemPeriod
			Write32(pPetStrengLevels, 0); //BeginDate
			Write32(pPetStrengLevels, 0); //BeginTime
			Write32(pPetStrengLevels, 0); //BonusProb
			Write32(pPetStrengLevels, 0); //BonusProbBeginDate
			Write32(pPetStrengLevels, 0); //BonusProbBeginTime
			Write32(pPetStrengLevels, 0); //BonusProbEndDate
			Write32(pPetStrengLevels, 0); //BonusProbEndTime
			Write32(pPetStrengLevels, 0); //BaojiBeginNum
			Write32(pPetStrengLevels, 0); //BaojiInc

			len = pPetStrengLevels - pPetStrengInfos;
			Set16(pPetStrengInfos, (WORD)len);
			pPetStrengInfos += len;
		}
		Write32(pPetStrengInfos, 0); //HuanHuaItemID

		len = pPetStrengInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24073, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void NotifyPetStrengCfgInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, 0); //StrengCardId
	Write32(p, TopLevel); //PetStrengNum
	for (const auto& item : PetItems)
	{
		long key = item.first;          // 获取键
		PETITEM* value = item.second;   // 获取值
		if (value->StrengLevel == 0)
		{
			continue;
		}
		BYTE* pPetStrengInfos = p;
		Write16(pPetStrengInfos, 0); //len

		Write32(pPetStrengInfos, value->PetID); //Petid
		Write32(pPetStrengInfos, 1); //LevelNum
		for (size_t i = 0; i < 1; i++)
		{ //PetStrengLevels
			BYTE* pPetStrengLevels = pPetStrengInfos;
			Write16(pPetStrengLevels, 0); //len

			Write32(pPetStrengLevels, value->StrengLevel); //Level
			Write32(pPetStrengLevels, 33772); //SuccProb
			Write32(pPetStrengLevels, 10); //ConsCardNum
			Write32(pPetStrengLevels, 100); //ConsSuperMoney

			if (value->NumSkills > 0 && value->StrengLevel > 0)
			{
				Write32(pPetStrengLevels, value->NumSkills); //SkillNum

				for (size_t i = 0; i < value->NumSkills; i++)
				{ //SkillInfos
					BYTE* pSkillInfos = pPetStrengLevels;
					Write16(pSkillInfos, 0); //len

					Write16(pSkillInfos, value->Skills[i].SkillID); //SkillID
					Write8(pSkillInfos, 0); //Status
					Write8(pSkillInfos, 1); //Active
					Write32(pSkillInfos, value->Skills[i].SkillValue); //Value

					len = pSkillInfos - pPetStrengLevels;
					Set16(pPetStrengLevels, (WORD)len);
					pPetStrengLevels += len;
				}
			}
			else
			{
				Write32(pPetStrengLevels, 0); //SkillNum
			}
			Write8(pPetStrengLevels, i); //Type
			Write32(pPetStrengLevels, 0); //HuanHuaItemPeriod
			Write32(pPetStrengLevels, 0); //BeginDate
			Write32(pPetStrengLevels, 0); //BeginTime
			Write32(pPetStrengLevels, 0); //BonusProb
			Write32(pPetStrengLevels, 0); //BonusProbBeginDate
			Write32(pPetStrengLevels, 0); //BonusProbBeginTime
			Write32(pPetStrengLevels, 0); //BonusProbEndDate
			Write32(pPetStrengLevels, 0); //BonusProbEndTime
			Write32(pPetStrengLevels, 0); //BaojiBeginNum
			Write32(pPetStrengLevels, 0); //BaojiInc

			len = pPetStrengLevels - pPetStrengInfos;
			Set16(pPetStrengInfos, (WORD)len);
			pPetStrengInfos += len;
		}
		Write32(pPetStrengInfos, 0); //HuanHuaItemID

		len = pPetStrengInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //HasMoreInfo

	len = p - buf;
	SendToClient(Client, 20100, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

TREASUREBOX* GetTreasureBox(long ID)
{
	TREASUREBOX* TreasureBox = NULL;
	auto iter = TreasureBoxs.find(ID);
	if (iter != TreasureBoxs.end())
	{
		TreasureBox = iter->second;
	}
	else
	{
	}
	return TreasureBox;
}

void CancelRankedMatch(ClientNode* Client)
{
	std::lock_guard<std::recursive_mutex> lg(RankedQueueMutex);
	if (RankedMatchQueue.empty())
	{
		return;
	}
	for (std::deque<ClientNode*>::iterator it = RankedMatchQueue.begin(); it != RankedMatchQueue.end(); it++)
	{
		if ((*it) == Client)
		{
			Client->TaskID = 0;
			RankedMatchQueue.erase(it);
			break;
		}
	}
}
void CancelBorderMatch(ClientNode* Client)
{
	std::lock_guard<std::recursive_mutex> lg(BorderQueueMutex);
	if (BorderMatchQueue.empty())
	{
		return;
	}
	for (std::deque<ClientNode*>::iterator it = BorderMatchQueue.begin(); it != BorderMatchQueue.end(); it++)
	{
		if ((*it) == Client)
		{
			Client->TaskID = 0;
			BorderMatchQueue.erase(it);
			break;
		}
	}
}
void RequestCancelMatch(ClientNode* Client)
{
	//BYTE* p = Body; WORD len;
	//UINT Uin = Read32(p);
	//UINT Time = Read32(p);
	if (Client->TaskID == 0xFFFC)
	{
		CancelRankedMatch(Client);
	}
	else if (Client->TaskID == 0xFFFD)
	{
		CancelBorderMatch(Client);
	}

}

void ResponseRandomOneNobleID(ClientNode* Client, UCHAR RandType, UINT RandomID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write8(p, RandType); //RandType
	Write32(p, RandomID); //NobleID
	Write8(p, 1); //CanBroadcast

	len = p - buf;
	SendToClient(Client, 1652, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestRandomOneNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UCHAR RandType = Read8(p);
	UINT ItemID = 0;
	UINT AddNum = 0;
	std::uniform_int_distribution<unsigned> u(200000000, 800000000);//随机数分布类
	std::default_random_engine e(time(0));
	switch (RandType)
	{
	case 0://普通
		ItemID = 27517;
		AddNum = u(e);
		break;
	case 1://闪亮
		ItemID = 27518;
		AddNum = u(e) + 100000000;
		break;
	}
	NotifyUseItemResult2(Client, ItemID, 1);
	srand((unsigned)time(0));
	UINT RandomID = u(e) + AddNum;
	ResponseRandomOneNobleID(Client, RandType, RandomID);
}
void ResponseCompositeSkillStone(ClientNode* Client, int SkillStoneID, int LuckyStoneID, int BlessStoneID)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT GenSkillStoneID = 0;
	char Lv = 0;
	char AddSeed = 0;
	char DeleteStoneNum = 4;
	if (LuckyStoneID == 22076)
	{
		AddSeed += 5;//加概率
		NotifyUseItemResult2(Client, LuckyStoneID, 1);
	}
	if (BlessStoneID == 22073)
	{
		DeleteStoneNum -= 1;//减少宝石消耗一颗
		NotifyUseItemResult2(Client, BlessStoneID, 1);
	}
	NotifyUseItemResult2(Client, SkillStoneID, DeleteStoneNum);

	switch (SkillStoneID)
	{
	case 21983: // 重生宝珠LV1
		GenSkillStoneID = 21984;
		Lv = 0;
		break;
	case 21984: // 重生宝珠LV2
		GenSkillStoneID = 21985;
		Lv = 1;
		break;
	case 21985:// 重生宝珠LV3
		GenSkillStoneID = 21986;
		Lv = 2;
		break;

	case 21977:
		GenSkillStoneID = 21978;
		Lv = 0;
		break; // 效率宝珠LV1
	case 21978:
		GenSkillStoneID = 21979;
		Lv = 1;
		break; // 效率宝珠LV2
	case 21979:
		GenSkillStoneID = 21980;
		Lv = 2;
		break; // 效率宝珠LV3

	case 22037:
		GenSkillStoneID = 22038;
		Lv = 0;
		break; // 攻击之钻LV1
	case 22038:
		GenSkillStoneID = 22039;
		Lv = 1;
		break; // 攻击之钻LV2
	case 22039:
		GenSkillStoneID = 22040;
		Lv = 2;
		break; // 攻击之钻LV3


	case 22043:
		GenSkillStoneID = 22044;
		Lv = 0;
		break; // 复制之钻LV1
	case 22044:
		GenSkillStoneID = 22045;
		Lv = 1;
		break; // 复制之钻LV2
	case 22045:
		GenSkillStoneID = 22046;
		Lv = 2;
		break; // 复制之钻LV3


	case 22031:
		GenSkillStoneID = 22032;
		Lv = 0;
		break; // 闪电之钻LV1
	case 22032:
		GenSkillStoneID = 22033;
		Lv = 1;
		break; // 闪电之钻LV2
	case 22033:
		GenSkillStoneID = 22034;
		Lv = 2;
		break; // 闪电之钻LV3


	case 22025:
		GenSkillStoneID = 22026;
		Lv = 0;
		break; // 复仇之钻LV1
	case 22026:
		GenSkillStoneID = 22027;
		Lv = 1;
		break; // 复仇之钻LV2
	case 22027:
		GenSkillStoneID = 22028;
		Lv = 2;
		break; // 复仇之钻LV3


	case 22013:
		GenSkillStoneID = 22014;
		Lv = 0;
		break; // 后发宝珠LV1
	case 22014:
		GenSkillStoneID = 22015;
		Lv = 1;
		break; // 后发宝珠LV2
	case 22015:
		GenSkillStoneID = 22016;
		Lv = 2;
		break; // 后发宝珠LV3


	case 21989:
		GenSkillStoneID = 21990;
		Lv = 0;
		break; // 坚韧宝珠LV1
	case 21990:
		GenSkillStoneID = 21991;
		Lv = 1;
		break; // 坚韧宝珠LV2
	case 21991:
		GenSkillStoneID = 21992;
		Lv = 2;
		break; // 坚韧宝珠LV3

	}
	char status = 0;
	int SeedTemp = StoneLvSeed[Lv] + AddSeed;
	int Seed = rand() % 100;
	if (Seed < SeedTemp)
	{
		status = 0;//成功
		ItemInfo Items = { 0 };
		Items.ItemID = GenSkillStoneID;
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		Items.ItemNum = PlayerDB_AddItem(Client, Client->Uin, GenSkillStoneID, 1, 0, 0);
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientAddItem(Client, 1, &Items);
	}
	else
	{
		status = 1;//失败
	}
	Write16(p, status);					// ResultID  status 0成功 1失败
	Write8(p, 0);						// ReasonLen
	Write32(p, SkillStoneID);			// SkillStoneID	技能石ID
	Write32(p, LuckyStoneID);			// LuckyStoneID  幸运
	Write32(p, BlessStoneID);			// BlessStoneID  祝福
	Write32(p, 4);						// DecSkillStoneNum 减去的宝石数量
	Write32(p, GenSkillStoneID);		// GenSkillStoneID 合成的宝石ID
	Write32(p, 0); // ExperienceCompensation补偿的经验
	Write8(p, 0);						// LeftSkillStoneNumOnFailed_ModifyType 祝福类型

	len = p - buf;
	SendToClient(Client, 905, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestCompositeSkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int SkillStoneID = Read32(p);
	int LuckyStoneID = Read32(p);//幸运宝石 22076
	int BlessStoneID = Read32(p);//祝福宝石 22073
	ResponseCompositeSkillStone(Client, SkillStoneID, LuckyStoneID, BlessStoneID);
}

void RequestDropRandomNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT NobleID = Read32(p);

}

void NotifyClientUpdateNobleInfo(ClientNode* Client, int NobleID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	{ //NobleInfo
		BYTE* pNobleInfo = p;
		Write16(pNobleInfo, 0); //len

		Write32(pNobleInfo, NobleID); //NobleID
		Write8(pNobleInfo, 7); //NobleLevel
		Write32(pNobleInfo, 1); //NoblePoint
		Write32(pNobleInfo, 0); //NobleLeftDays

		len = pNobleInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 961, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseReplaceNobleID(ClientNode* Client, UINT NobleID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write32(p, NobleID); //NobleID

	len = p - buf;
	SendToClient(Client, 1654, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestReplaceNobleID(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT NobleID = Read32(p);
	UCHAR NeedBroadcast = Read8(p);

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE Player SET NobleID = ?  WHERE Uin=?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, NobleID);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	ResponseReplaceNobleID(Client, NobleID);
	NotifyClientUpdateNobleInfo(Client, NobleID);
}


void ResponseRemoveSkillStone(ClientNode* Client, int KartID, int StoneGrooveID, int RemovalToolID, int SkillStoneID)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 0);			   // ResultID
	Write32(p, KartID);		   // KartID
	Write32(p, StoneGrooveID); // StoneGrooveID
	Write32(p, RemovalToolID); // RemovalToolID
	Write32(p, SkillStoneID);  // ObtainSkillStoneID

	len = p - buf;
	SendToClient(Client, 912, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestRemoveSkillStone(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	// WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int KartID = Read32(p);
	int StoneGrooveID = Read32(p);
	int RemovalToolID = Read32(p);

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int SkillStoneID = -1;
	int ID = -1;
	sqlite3* PlayerDB2 = Client->PlayerDB2;
	sql = "SELECT ID FROM KartStoneGroove WHERE Uin=? AND KartID=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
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
	if (ID == -1)
	{
		return;
	}
	sql = "SELECT SkillStoneID FROM KartStone WHERE ID=? AND StoneGrooveID=?;";
	result = sqlite3_prepare_v2(PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, ID);
		sqlite3_bind_int(stmt, 2, StoneGrooveID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			SkillStoneID = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (SkillStoneID == -1)
	{
		return;
	}
	sql = "UPDATE KartStone SET SkillStoneID=0 WHERE ID=? AND StoneGrooveID=?";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, ID);
		sqlite3_bind_int(stmt, 2, StoneGrooveID);
		sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	int ItemNum = PlayerDB_AddItem(Client, Uin, SkillStoneID, 1, 0, 0);
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	ItemInfo Items = { 0 };
	Items.ItemID = SkillStoneID;
	Items.ItemNum = ItemNum;
	NotifyClientAddItem(Client, 1, &Items);
	NotifyUpdateKartSkillStoneInfo(Client, KartID);
	NotifyUseItemResult2(Client, 22082, 1);
	ResponseRemoveSkillStone(Client, KartID, StoneGrooveID, RemovalToolID, SkillStoneID);
}




void ResponseGetPwdRedEnvelopeContent(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, 0);			 // ResultID
	Write16(p, 0);			 // ContentLen

	len = p - buf;
	SendToClient(Client, 24724, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetPwdRedEnvelopeContent(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetPwdRedEnvelopeContent(Client);
}
void NotifyClientUpdateMoneyExp(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	{ //CurMoneyExp
		BYTE* pCurMoneyExp = p;
		Write16(pCurMoneyExp, 0); //len

		Write32(pCurMoneyExp, Client->Money); //Money
		Write32(pCurMoneyExp, Client->SuperMoney); //SuperMoney
		Write32(pCurMoneyExp, Client->Experience); //Exp
		Write32(pCurMoneyExp, Client->Charm); //Charm
		Write32(pCurMoneyExp, 0); //DanceExp
		Write32(pCurMoneyExp, 0); //Coupons
		Write32(pCurMoneyExp, 0); //Admiration
		Write32(pCurMoneyExp, 0); //LuckMoney
		Write32(pCurMoneyExp, 0); //TeamWorkExp
		Write32(pCurMoneyExp, 0); //AchievePoint
		Write32(pCurMoneyExp, 0); //ConsumeScore
		Write32(pCurMoneyExp, 0); //HistoryConsumeScore
		Write32(pCurMoneyExp, 0); //LadderMatchAchievePoint
		Write32(pCurMoneyExp, 0); //SpeedBean
		Write32(pCurMoneyExp, 0); //SpeedCoin

		len = pCurMoneyExp - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //Reason

	len = p - buf;
	SendToClient(Client, 559, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void ResponseSendPwdRedEnvelope(ClientNode* Client, short ResultID)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, ResultID);			 // ResultID

	len = p - buf;
	SendToClient(Client, 24723, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
BOOL SendPwdRedEnvelope(ClientNode* Client, int KeyIndex)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char FilePath[MAX_PATH];
	ItemInfo* Items = NULL;
	//printf("KeyIndex:%d \n", KeyIndex);
	sprintf_s(FilePath, ".\\CdkAward\\%d.yml", KeyIndex);
	try
	{

		YAML::Node config = YAML::LoadFile(FilePath);
		int Experience = config["Experience"].as<int>();
		int SuperMoney = config["SuperMoney"].as<int>();
		int Charm = config["Charm"].as<int>();
		int TotalHonor = config["TotalHonor"].as<int>();
		Client->Experience += Experience;
		Client->SuperMoney += SuperMoney;
		Client->Charm += Charm;
		Client->TotalHonor += TotalHonor;
		sql = "UPDATE BaseInfo SET Experience=?,SuperMoney=?,Charm=?,TotalHonor=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Experience);
			sqlite3_bind_int(stmt, 2, Client->SuperMoney);
			sqlite3_bind_int(stmt, 3, Client->Charm);
			sqlite3_bind_int(stmt, 4, Client->TotalHonor);
			sqlite3_bind_int(stmt, 5, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		NotifyClientUpdateMoneyExp(Client);;
		YAML::Node AwardCfg = config["Items"];
		int allitem = AwardCfg.size();
		if (allitem != 0)
		{
			Items = new ItemInfo[allitem];
			if (Items)
			{
				memset(Items, 0, sizeof(ItemInfo) * allitem);
			}
		}
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = AwardCfg[j];
			Items[j].ItemID = ItemCfg["ItemId"].as<int>();
			Items[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			Items[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			Items[j].ObtainTime = ItemCfg["ObtainTime"].as<int>();
			sql = "BEGIN";
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			Items[j].ItemNum = PlayerDB_AddItem(Client, Client->Uin, Items[j].ItemID, Items[j].ItemNum, Items[j].AvailPeriod, 0);
			sql = "COMMIT";
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			ItemCfg.reset();
		}
		NotifyClientAddItem(Client, allitem, Items);
		if (Items)
		{
			delete[] Items;
		}
		return TRUE;
	}
	catch (const std::exception&)
	{
		printf("Cdk奖励配置异常 请检查!");
	}
	if (Items)
	{
		delete[] Items;
	}
	return FALSE;
}

void LoadUserAuthorityConfig()
{
	AdminUinList.clear();
	GetItemUinList.clear();
	NotKickUinList.clear();
	PopMessageUinList.clear();
	YXBJ.clear();
	JSQX.clear();
	liushizhen.clear();

	try
	{
		const std::string configFile = ".\\Config\\UserAuthority.yml";
		YAML::Node config = YAML::LoadFile(configFile);
		if (config["AuthorityList"])
		{
			if (config["AuthorityList"]["AdminUins"])
			{
				for (const auto& uin : config["AuthorityList"]["AdminUins"])
				{
					AdminUinList.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["GetItemUins"])
			{
				for (const auto& uin : config["AuthorityList"]["GetItemUins"])
				{
					GetItemUinList.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["NotKickUins"])
			{
				for (const auto& uin : config["AuthorityList"]["NotKickUins"])
				{
					NotKickUinList.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["PopMessageUins"])  //全服消息弹窗权限
			{
				for (const auto& uin : config["AuthorityList"]["PopMessageUins"])
				{
					PopMessageUinList.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["YXBJ"])
			{
				for (const auto& uin : config["AuthorityList"]["YXBJ"])
				{
					YXBJ.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["JSQX"])
			{
				for (const auto& uin : config["AuthorityList"]["JSQX"])  //完成时间，计时特效，获取称号权限
				{
					YXBJ.insert(uin.as<int>());
				}
			}
			if (config["AuthorityList"]["liushizhen"])
			{
				for (const auto& uin : config["AuthorityList"]["liushizhen"])  //完成时间，计时特效，获取称号权限
				{
					liushizhen.insert(uin.as<int>());
				}
			}
		}
	}
	catch (const std::exception&)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		printf("加载加载用户权限配置文件失败！！\n");
	}

}
void ResponseOpenBox(ClientNode* Client, int TreasureBoxID, ItemInfo* aItemStatus, int itemNum, int ItemIDNum, int getNum, int getAvailPeriod)
{
	int n = itemNum;
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0);
	Write32(p, Client->Uin);
	{
		BYTE* pTreasureBoxToClient = p;
		Write16(pTreasureBoxToClient, 0);

		Write32(pTreasureBoxToClient, TreasureBoxID);
		Write32(pTreasureBoxToClient, 0);
		{
			BYTE* pKey = pTreasureBoxToClient;
			Write16(pKey, 0);

			Write32(pKey, 0);
			for (size_t i = 0; i < n; i++)
			{
				BYTE* pKeyEntry = pKey;
				Write16(pKeyEntry, 0);

				Write32(pKeyEntry, 0);
				Write32(pKeyEntry, 0);

				len = pKeyEntry - pKey;
				Set16(pKey, (WORD)len);
				pKey += len;
			}
			Write8(pKey, 0);

			len = pKey - pTreasureBoxToClient;
			Set16(pTreasureBoxToClient, (WORD)len);
			pTreasureBoxToClient += len;
		}
		{
			BYTE* pAwardEntry = pTreasureBoxToClient;
			Write16(pAwardEntry, 0);

			Write32(pAwardEntry, 0);
			Write32(pAwardEntry, 0);
			Write32(pAwardEntry, 0);
			Write16(pAwardEntry, n);
			for (size_t i = 0; i < n; i++)
			{
				BYTE* pItemInfo = pAwardEntry;
				Write16(pItemInfo, 0);

				Write32(pItemInfo, aItemStatus[i].ItemID);
				Write32(pItemInfo, getNum);
				Write32(pItemInfo, getAvailPeriod);
				Write8(pItemInfo, aItemStatus[i].Status);
				Write32(pItemInfo, aItemStatus[i].ObtainTime);
				Write32(pItemInfo, aItemStatus[i].OtherAttribute);
				Write16(pItemInfo, aItemStatus[i].ItemType);

				len = pItemInfo - pAwardEntry;
				Set16(pAwardEntry, (WORD)len);
				pAwardEntry += len;
			}
			Write32(pAwardEntry, 0);
			Write32(pAwardEntry, 0);
			Write32(pAwardEntry, 0);
			Write8(pAwardEntry, 0);
			for (size_t i = 0; i < 0; i++)
			{
				BYTE* pExtendInfoAward = pAwardEntry;
				Write16(pExtendInfoAward, 0);

				Write16(pExtendInfoAward, 0);
				Write32(pExtendInfoAward, 0);
				Write32(pExtendInfoAward, 0);
				Write8(pExtendInfoAward, 0);
				Write16(pExtendInfoAward, 0);
				Write8(pExtendInfoAward, 0);

				len = pExtendInfoAward - pAwardEntry;
				Set16(pAwardEntry, (WORD)len);
				pAwardEntry += len;
			}
			Write32(pAwardEntry, 0);

			len = pAwardEntry - pTreasureBoxToClient;
			Set16(pTreasureBoxToClient, (WORD)len);
			pTreasureBoxToClient += len;
		}

		len = pTreasureBoxToClient - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0);
	Write32(p, ItemIDNum);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);
	Write32(p, 0);

	len = p - buf;
	SendToClient(Client, 168, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

int openhongbao = 1;//0代表初始为全员红包 1代表GM红包 用户是AdminUins时 只能用10001a144521a1a1这种格式

void RequestSendPwdRedEnvelope(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;
	char cdk[64] = { 0 };
	char* dbcdk;
	char exchangesuccess = 0;
	int KeyIndex = 0;
	int KeyType = 0;
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	USHORT ContentLen = Read16(p);
	memcpy(cdk, p, ContentLen);
	char str1[10];
	char str2[10];
	char str3[10];
	char str4[10];

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int gmValue = PlayerDB_SeleteGm(Client->Uin);
	auto ServerLogger = spdlog::get("SpeedServer_logger");
	ServerLogger->info("[红包口令][Uin:{:d}][Content:{:s}]", Uin, cdk);
	sql = "select KeyValue,KeyIndex,KeyType from CdkInfo;";
	result = sqlite3_prepare_v2(CdkDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			dbcdk = (char*)sqlite3_column_text(stmt, 0);
			KeyIndex = sqlite3_column_int(stmt, 1);
			KeyType = sqlite3_column_int(stmt, 2);
			if (strcmp(dbcdk, cdk) == 0)
			{
				exchangesuccess = 1;
				break;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	char hasAward = 0;
	if (exchangesuccess)
	{//验证是否有过领取记录
		sql = "SELECT 1 FROM CdkRecord Where Uin=? and KeyIndex=?;";
		result = sqlite3_prepare_v2(CdkDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, KeyIndex);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				hasAward = 1;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (hasAward)
		{
			ResponseStartGame(Client, "CDK重复使用次数限制一次!");
			return;
		}
		BOOL SendOk = SendPwdRedEnvelope(Client, KeyIndex);
		if (SendOk)
		{
			sql = "BEGIN";
			result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
			sql = "INSERT INTO CdkRecord VALUES(?, ?);";
			result = sqlite3_prepare_v2(CdkDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_bind_int(stmt, 2, KeyIndex);
				sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
			if (KeyType == 1)
			{
				sqlite3_prepare_v2(CdkDB, "DELETE FROM CdkInfo  WHERE KeyIndex=?;", -1, &stmt, NULL);
				sqlite3_bind_int(stmt, 1, KeyIndex);
				sqlite3_step(stmt);
			}
			sql = "COMMIT";
			result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
			printf("Uin:%d CDK:%s 兑换成功\n", Client->Uin, cdk);
			ResponseSendPwdRedEnvelope(Client, 0);
		}
		else
		{
			printf("Uin:%d CDK:%s KeyIndex:%d 兑换异常\n", Client->Uin, cdk, KeyIndex);
			ResponseStartGame(Client, "兑换异常 请联系管理员!");
		}
	}
	else if (AdminUinList.count(Client->Uin)) {
		//try
		{

			char* token;
			token = strtok(cdk, "a");
			if (token != NULL) {
				strcpy(str1, token);
				token = strtok(NULL, "a");
				if (token != NULL) {
					strcpy(str2, token);
					token = strtok(NULL, "a");
					if (token != NULL) {
						strcpy(str3, token);
						token = strtok(NULL, "a");
						if (token != NULL) {
							strcpy(str4, token);
							token = strtok(NULL, "a");
							if (token != NULL)
							{
								ResponseStartGame(Client, "输入过多，请删除多余部分！");
								return;
							}
						}
						else
						{
							ResponseStartGame(Client, "格式输入错误，请重新输入！");
							return;
						}
					}
					else
					{
						ResponseStartGame(Client, "格式输入错误，请重新输入！");
						return;
					}
				}
				else
				{
					ResponseStartGame(Client, "格式输入错误，请重新输入！");
					return;
				}
			}
			else
			{
				ResponseStartGame(Client, "格式输入错误，请重新输入！");
				return;
			}



			int uin, itemId, itemNum, availPeriod;


			itemId = atof(str2);
			itemNum = atof(str3);
			availPeriod = atof(str4);

			if (availPeriod == 1)
			{
				availPeriod = -1;
			}




			if (strcmp(str1, "ALL") != 0)
			{
				uin = atof(str1);

				ClientNode* DstClient = GetClient(uin);

				if (!DstClient)
				{
					ResponseStartGame(Client, "该玩家不在线，无法赠送物品！");
					return;
				}

				PlayerDB_AddItem(DstClient, uin, itemId, itemNum, availPeriod, false);

				ItemInfo Items[5];

				sql = "SELECT ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute,ItemType FROM Item  WHERE Uin=? AND ItemID=?;";
				result = sqlite3_prepare_v2(DstClient->PlayerDB2, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, uin);
					sqlite3_bind_int(stmt, 2, itemId);
					result = sqlite3_step(stmt);
					if (result == SQLITE_ROW)
					{
						Items[0].ItemID = itemId;
						Items[0].ItemNum = sqlite3_column_int(stmt, 0);
						Items[0].AvailPeriod = sqlite3_column_int(stmt, 1);
						Items[0].Status = sqlite3_column_int(stmt, 2);
						Items[0].ObtainTime = sqlite3_column_int(stmt, 3);
						Items[0].OtherAttribute = sqlite3_column_int(stmt, 4);
						Items[0].ItemType = sqlite3_column_int(stmt, 5);
					}
					else
					{
						ResponseStartGame(Client, "赠送异常，请重试！");
						sqlite3_finalize(stmt);
						stmt = NULL;
						return;
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;



				if (Client->Uin != uin)
				{
					if (DstClient)
					{
						ResponseOpenBox(DstClient, 22107, Items, 1, 1, itemNum, availPeriod);
						NotifyClientAddItem(DstClient, 1, Items);

					}
					ResponseStartGame(Client, "物品赠送成功！");
					return;
				}


				ResponseOpenBox(Client, 22107, Items, 1, 1, itemNum, availPeriod);
				NotifyClientAddItem(Client, 1, Items);


			}
			else
			{
				int uinArray[1000];
				int count;
				PlayerDB_GetAllUin(uinArray, &count);
				for (int i = 0; i < count; i++)
				{
					uin = uinArray[i];
					if (uin == Client->Uin)
					{
						continue;
					}

					ClientNode* DstClient = GetClient(uin);

					if (!DstClient)
					{
						continue;
					}

					PlayerDB_AddItem(DstClient, uin, itemId, itemNum, availPeriod, false);

					ItemInfo Items[5];
					sql = "SELECT ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute,ItemType FROM Item  WHERE Uin=? AND ItemID=?;";
					result = sqlite3_prepare_v2(DstClient->PlayerDB2, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK)
					{
						sqlite3_bind_int(stmt, 1, uin);
						sqlite3_bind_int(stmt, 2, itemId);
						result = sqlite3_step(stmt);
						if (result == SQLITE_ROW)
						{
							Items[0].ItemID = itemId;
							Items[0].ItemNum = sqlite3_column_int(stmt, 0);
							Items[0].AvailPeriod = sqlite3_column_int(stmt, 1);
							Items[0].Status = sqlite3_column_int(stmt, 2);
							Items[0].ObtainTime = sqlite3_column_int(stmt, 3);
							Items[0].OtherAttribute = sqlite3_column_int(stmt, 4);
							Items[0].ItemType = sqlite3_column_int(stmt, 5);
						}
						else
						{
							std::string uinStr = std::to_string(uin);
							std::string message = "Uin为：" + uinStr + "的玩家赠送失败，请重试！";
							const char* messageStr = message.c_str();
							ResponseStartGame(Client, messageStr);
							sqlite3_finalize(stmt);
							stmt = NULL;
							continue;
						}
					}
					sqlite3_finalize(stmt);
					stmt = NULL;

					if (DstClient)
					{
						NotifyClientAddItem(DstClient, 1, Items);
						ResponseOpenBox(DstClient, 22107, Items, 1, 1, itemNum, availPeriod);
					}
				}
				ResponseStartGame(Client, "物品批量赠送成功！");

			}
		}
		/*catch (const std::exception&)
		{
			ResponseStartGame(Client, "格式输入错误，请检查无误后再试！");
		}*/
	}
	
	else if (GetItemUinList.count(Client->Uin) || openhongbao == 0 || gmValue == 1)  //gm红包
	{      
		
		// printf("openhongbao2=%d", openhongbao);
		int itemId = atoi(cdk);
		int itemNum, availPeriod;
		if (GetItemType(itemId) == EAIT_PROP || GetItemType(itemId) == EAIT_STONE) 
		{
			itemNum = itemidnumber;
			availPeriod = 0;
		}
		else if (GetItemType(itemId) == EAIT_PET || GetItemType(itemId) == EAIT_CAR
			|| GetItemType(itemId) == EAIT_SKIN || GetItemType(itemId) == EAIT_CLOTHES)
		{
			itemNum = 1;
			availPeriod = -1;
		}
		else
		{
			itemNum = 1;
			availPeriod = -1;

		}

		PlayerDB_AddItem(Client, Client->Uin, itemId, itemNum, availPeriod, false);

		ItemInfo Items[5];
		sql = "SELECT ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute,ItemType FROM Item  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, itemId);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				Items[0].ItemID = itemId;
				Items[0].ItemNum = sqlite3_column_int(stmt, 0);
				Items[0].AvailPeriod = sqlite3_column_int(stmt, 1);
				Items[0].Status = sqlite3_column_int(stmt, 2);
				Items[0].ObtainTime = sqlite3_column_int(stmt, 3);
				Items[0].OtherAttribute = sqlite3_column_int(stmt, 4);
				Items[0].ItemType = sqlite3_column_int(stmt, 5);
			}
			else
			{
				std::string message = "物品信息获取失败！";
				const char* messageStr = message.c_str();
				ResponseStartGame(Client, messageStr);
				sqlite3_finalize(stmt);
				stmt = NULL;
				return;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		ResponseOpenBox(Client, 22107, Items, 1, 1, itemNum, availPeriod);
		NotifyClientAddItem(Client, 1, Items);
	}
	else
	{

		ResponseSendPwdRedEnvelope(Client, 1);
		ResponseStartGame(Client, "CDK已使用或不存在!");
		//printf("%d,%d", Client->Uin, gmValue);
	}
}


void RequestSendPwdRedEnvelope3(ClientNode* Client, char* Content)
{
	//printf("Content2=%s ", Content);


	char cdk[64] = { 0 };
	char* dbcdk;
	char exchangesuccess = 0;
	int KeyIndex = 0;
	int KeyType = 0;
	//UINT Uin = Read32(p);
	//UINT Time = Read32(p);
	//USHORT ContentLen = Read16(p);
	//memcpy(cdk, p, ContentLen);
	char str1[10];
	char str2[10];
	char str3[10];
	char str4[10];
	int gmValue = PlayerDB_SeleteGm(Client->Uin);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	
	if (GetItemUinList.count(Client->Uin) || openhongbao == 0|| AdminUinList.count(Client->Uin)|| gmValue ==1)  
	{
		int num = atoi(Content);
		int itemId = num;
		int itemNum, availPeriod;
		if (GetItemType(itemId) == EAIT_PROP || GetItemType(itemId) == EAIT_STONE )
		{
			itemNum = itemidnumber;
			availPeriod = 0;
			
		}
		else if (GetItemType(itemId) == EAIT_PET || GetItemType(itemId) == EAIT_CAR
			|| GetItemType(itemId) == EAIT_SKIN || GetItemType(itemId) == EAIT_CLOTHES)
		{
			itemNum = 1;
			availPeriod = -1;
		}
		else
		{
			itemNum = 1;
			availPeriod = -1;

		}

		PlayerDB_AddItem(Client, Client->Uin, itemId, itemNum, availPeriod, false);

		ItemInfo Items[5];
		sql = "SELECT ItemNum,AvailPeriod,Status,ObtainTime,OtherAttribute,ItemType FROM Item  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, itemId);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				Items[0].ItemID = itemId;
				Items[0].ItemNum = sqlite3_column_int(stmt, 0);
				Items[0].AvailPeriod = sqlite3_column_int(stmt, 1);
				Items[0].Status = sqlite3_column_int(stmt, 2);
				Items[0].ObtainTime = sqlite3_column_int(stmt, 3);
				Items[0].OtherAttribute = sqlite3_column_int(stmt, 4);
				Items[0].ItemType = sqlite3_column_int(stmt, 5);
			}
			else
			{
				std::string message = "物品信息获取失败！";
				printf("%d,%d" ,Client->Uin, gmValue);
				const char* messageStr = message.c_str();
				ResponseStartGame(Client, messageStr);
				sqlite3_finalize(stmt);
				stmt = NULL;
				return;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		ResponseOpenBox(Client, 22107, Items, 1, 1, itemNum, availPeriod);
		NotifyClientAddItem(Client, 1, Items);
	}
	else
	{
		//ResponseSendPwdRedEnvelope(Client, 1);
		//ResponseStartGame(Client, "CDK已使用或不存在!");
	}
}

void RequestCheckName(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	UINT ItemNum = 0;
	sql = "SELECT ItemNum FROM Item Where ItemId=10595 and Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			ItemNum = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (ItemNum <= 0)
	{
		ResponseStartGame(Client, "请购买更名卡!");
		return;
	}

	BYTE* p = Body; WORD len;
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	char NickName[17];
	char* newname;
	BOOL isNameExist = 0;
	memcpy(NickName, p, 17);
	newname = G2U(NickName);
	sql = "SELECT 1 FROM BaseInfo Where NickName=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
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
	}
	else
	{
		sql = "UPDATE BaseInfo SET NickName=? WHERE Uin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			if (newname)
			{
				sqlite3_bind_text(stmt, 1, newname, strlen(newname), SQLITE_TRANSIENT);
			}
			sqlite3_bind_int(stmt, 2, Client->Uin);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		ResponseStartGame(Client, "用户名修改成功!");
		NotifyUseItemResult2(Client, 10595, 1);
	}
	if (newname)
	{
		delete[] newname;
	}
}


void ResponseBatchDeleteItem(ClientNode* Client, UINT* ItemID, int ItemNum)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "DELETE FROM Item  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	for (size_t i = 0; i < ItemNum; i++)
	{
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, ItemID[i]);
			sqlite3_step(stmt);
		}
		sqlite3_reset(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

	Write16(p, 0); //ResultID
	Write32(p, Client->Uin); //Uin
	Write32(p, ItemNum); //SuccessDeleteItemNum
	for (int i = 0; i < ItemNum; i++)
	{
		Write32(p, ItemID[i]); //SuccessDeleteItemID[]
	}
	Write32(p, 0); //FailDeleteItemNum

	len = p - buf;
	SendToClient(Client, 21035, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestBatchDeleteItem(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;
	UINT ItemID[200] = { 0 };
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int ItemNum = Read32(p);
	for (int i = 0; i < ItemNum; i++)
	{
		ItemID[i] = Read32(p);
		//printf("ItemID: %d\n", ItemID[i]);
	}
	ResponseBatchDeleteItem(Client, ItemID, ItemNum);
}

const static USHORT DesktopShortCut[64] = {
	0x0074,
	0x0089,
	0x008a
};
void ResponseGetShortCutSet(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	Write16(p, 0); //ResultID
	Write8(p, 64); // ShortCutSet  快捷方式集
	for (size_t i = 0; i < 3; i++)
	{
		Write16(p, DesktopShortCut[i]); // ShortCut[]
	}
	memset(p, 0, 122);
	p += 116;
	Write8(p, 0); //SuitToServer
	Write8(p, 0); //FixedShortCutNum

	len = p - buf;
	SendToClient(Client, 11356, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetShortCutSet(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetShortCutSet(Client);
}
MagicHousecfg* MagicHouseExchangeShopCar = NULL;
MagicHousecfg* MagicHouseExchangeShopPet = NULL;
MagicHousecfg* MagicHouseExchangeShopSeat = NULL;
//ItemInfo* MagicHouseExchangeShopCar = NULL;
void LoadMagicHouseExchangeShopCfg()
{
	int allitem;
	int allitem2;
	int allitem3;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\MagicHouseExchangeShop.yml");

		YAML::Node MagicCupExchangeConfig = Config["EAIT_CAR"];
		allitem = MagicCupExchangeConfig.size();
		MagicHouseExchangeShopCar = new MagicHousecfg;
		MagicHouseExchangeShopCar->MagicHouseItems = new ItemInfo[allitem];
		MagicHouseExchangeShopCar->Num = allitem;
		memset(MagicHouseExchangeShopCar->MagicHouseItems, 0, sizeof(ItemInfo) * allitem);

		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = MagicCupExchangeConfig[j];//0开头
			MagicHouseExchangeShopCar->MagicHouseItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MagicHouseExchangeShopCar->MagicHouseItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MagicHouseExchangeShopCar->MagicHouseItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MagicHouseExchangeShopCar->MagicHouseItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			MagicHouseExchangeShopCar->MagicHouseItems[j].ComsumeItemNum = ItemCfg["ComsumeItemNum"].as<int>();
			ItemCfg.reset();
		}

		YAML::Node MagicCupExchangeConfig2 = Config["EAIT_PET"];

		allitem2 = MagicCupExchangeConfig2.size();
		MagicHouseExchangeShopPet = new MagicHousecfg;
		MagicHouseExchangeShopPet->MagicHouseItems = new ItemInfo[allitem2];
		MagicHouseExchangeShopPet->Num = allitem2;
		memset(MagicHouseExchangeShopPet->MagicHouseItems, 0, sizeof(ItemInfo) * allitem2);
		for (int j = 0; j < allitem2; j++)
		{
			YAML::Node ItemCfg = MagicCupExchangeConfig2[j];//0开头
			MagicHouseExchangeShopPet->MagicHouseItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MagicHouseExchangeShopPet->MagicHouseItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MagicHouseExchangeShopPet->MagicHouseItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MagicHouseExchangeShopPet->MagicHouseItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			MagicHouseExchangeShopPet->MagicHouseItems[j].ComsumeItemNum = ItemCfg["ComsumeItemNum"].as<int>();
			ItemCfg.reset();
		}

		YAML::Node MagicCupExchangeConfig3 = Config["EAIT_SEAT"];
		allitem3 = MagicCupExchangeConfig3.size();
		MagicHouseExchangeShopSeat = new MagicHousecfg;
		MagicHouseExchangeShopSeat->MagicHouseItems = new ItemInfo[allitem3];
		MagicHouseExchangeShopSeat->Num = allitem3;
		memset(MagicHouseExchangeShopSeat->MagicHouseItems, 0, sizeof(ItemInfo) * allitem3);
		for (int j = 0; j < allitem3; j++)
		{
			YAML::Node ItemCfg = MagicCupExchangeConfig3[j];//0开头
			MagicHouseExchangeShopSeat->MagicHouseItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MagicHouseExchangeShopSeat->MagicHouseItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MagicHouseExchangeShopSeat->MagicHouseItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MagicHouseExchangeShopSeat->MagicHouseItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			MagicHouseExchangeShopSeat->MagicHouseItems[j].ComsumeItemNum = ItemCfg["ComsumeItemNum"].as<int>();
			ItemCfg.reset();
		}

		printf("Load MagicHouseExchangeShop Success!\n");
		//printf("MagicHouseExchangeShopCar->Num =%d\n", MagicHouseExchangeShopCar->Num);
		//printf("MagicHouseExchangeShopPet->Num =%d\n", MagicHouseExchangeShopPet->Num);
		//printf("MagicHouseExchangeShopSeat->Num =%d\n", MagicHouseExchangeShopSeat->Num);

	}
	catch (const std::exception&)
	{
		printf("Load MagicHouseExchangeShop Error!\n");
	}
}


int MagicHousenum = 0;
ItemInfo* MagicHouseItems = NULL;
void LoadMagicHouseCfg()
{
	int allitem;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\MagicHouse.yml");
		allitem = Config.size();
		MagicHousenum = allitem;
		MagicHouseItems = new ItemInfo[allitem];
		memset(MagicHouseItems, 0, sizeof(ItemInfo) * allitem);
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = Config[j];//0开头
			MagicHouseItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MagicHouseItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MagicHouseItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MagicHouseItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			ItemCfg.reset();
		}
		printf("Load MagicHouse Success!\n");
	}
	catch (const std::exception&)
	{
		printf("Load MagicHouse Error!\n");
	}
}




ItemInfo* MagicLampItems = NULL;
void LoadMagicLampCfg()
{
	int allitem;
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\MagicLampCfg.yml");
		allitem = Config.size();
		MagicLampItems = new ItemInfo[allitem];
		memset(MagicLampItems, 0, sizeof(ItemInfo) * allitem);
		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = Config[j];//0开头
			MagicLampItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			MagicLampItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			MagicLampItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			MagicLampItems[j].ItemType = ItemCfg["ItemType"].as<int>();
			ItemCfg.reset();
		}
		printf("Load MagicLampCfg Success!\n");
	}
	catch (const std::exception&)
	{
		printf("Load MagicLampCfg Error!\n");
	}
}
void ResponseGetMagicLampCfg(ClientNode* Client)
{
	if (!MagicLampItems)
	{
		return;
	}
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	const char* sql2 = NULL;
	sqlite3_stmt* stmt2 = NULL;
	int result2;
	sql = "select LightOn from MagicLampInfo where Uin=? and ItemID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	Write32(p, Client->Uin); // Uin
	Write16(p, 0);	 // ResultID
	Write32(p, 0);	 // MagicLampNum
	Write16(p, 0);	 // DescribeLen
	{				 // MagicLampItemCfg
		BYTE* pMagicLampItemCfg = p;
		Write16(pMagicLampItemCfg, 0); // len

		Write16(pMagicLampItemCfg, 6); // ItemNum
		for (size_t i = 0; i < 6; i++)
		{ // MagicLampOneItemCfg
			int CurrentRound = -1;

			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_bind_int(stmt, 2, MagicLampItems[i].ItemID);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					CurrentRound = sqlite3_column_int(stmt, 0);
				}
			}
			sqlite3_reset(stmt);

			if (CurrentRound == -1)
			{
				CurrentRound = 0;
				sql2 = "INSERT INTO MagicLampInfo(Uin,ItemID) VALUES(?, ?);";
				result2 = sqlite3_prepare_v2(PlayerDB, sql2, -1, &stmt2, NULL);
				if (result2 == SQLITE_OK) {
					sqlite3_bind_int(stmt2, 1, Client->Uin);
					sqlite3_bind_int(stmt2, 2, MagicLampItems[i].ItemID);
					sqlite3_step(stmt2);
				}
				sqlite3_finalize(stmt2);
				stmt2 = NULL;
			}


			BYTE* pMagicLampOneItemCfg = pMagicLampItemCfg;
			Write16(pMagicLampOneItemCfg, 0); // len

			Write16(pMagicLampOneItemCfg, 0); // RoundNum
			Write16(pMagicLampOneItemCfg, CurrentRound); // CurrentRound  本轮已点灯个数
			{								  // AwardToClient
				BYTE* pAwardToClient = pMagicLampOneItemCfg;
				Write16(pAwardToClient, 0); // len

				Write32(pAwardToClient, 0); // Exp
				Write32(pAwardToClient, 0); // Money
				Write32(pAwardToClient, 0); // SuperMoney
				Write16(pAwardToClient, 1); // ItemNum
				for (size_t j = 0; j < 1; j++)
				{ // ItemInfo
					BYTE* pItemInfo = pAwardToClient;
					Write16(pItemInfo, 0); // len

					Write32(pItemInfo, MagicLampItems[i].ItemID); // ItemID
					Write32(pItemInfo, MagicLampItems[i].ItemNum);					 // ItemNum
					Write32(pItemInfo, MagicLampItems[i].AvailPeriod);					 // AvailPeriod
					Write8(pItemInfo, 0);					 // Status
					Write32(pItemInfo, 0);					 // ObtainTime
					Write32(pItemInfo, 0);					 // OtherAttribute
					Write16(pItemInfo, MagicLampItems[i].ItemType);					 // ItemType

					len = pItemInfo - pAwardToClient;
					Set16(pAwardToClient, (WORD)len);
					pAwardToClient += len;
				}
				Write32(pAwardToClient, 0); // Coupons
				Write32(pAwardToClient, 0); // GuildPoint
				Write32(pAwardToClient, 0); // LuckMoney
				Write8(pAwardToClient, 0);	// ExtendInfoNum
				Write32(pAwardToClient, 0); // SpeedCoin

				len = pAwardToClient - pMagicLampOneItemCfg;
				Set16(pMagicLampOneItemCfg, (WORD)len);
				pMagicLampOneItemCfg += len;
			}
			Write8(pMagicLampOneItemCfg, 0); // IsCanFree 

			len = pMagicLampOneItemCfg - pMagicLampItemCfg;
			Set16(pMagicLampItemCfg, (WORD)len);
			pMagicLampItemCfg += len;
		}

		len = pMagicLampItemCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Write16(p, 0);			// FreeNum
	Write32(p, 0); // NextFreeTime
	Write32(p, 0);			// MaxFreeNum

	len = p - buf;
	SendToClient(Client, 24507, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetMagicLampCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetMagicLampCfg(Client);
}

void ResponseMagicLampLightOn(ClientNode* Client, UCHAR LightType, UINT ItemID)
{


	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int LightOn = 0;
	int LuckyValue = 0;
	int LightNum = 0;
	int SuccessNum = 0;
	char HasFinalAward = 0;
	ItemInfo Item = { 0 };
	switch (LightType)
	{
	case 1:
		LightNum = MagicLampLight1->LightNum1;  // 抽一次需要多少神灯券
		break;
	case 2:
		LightNum = MagicLampLight1->LightNum2; // 抽五次需要多少神灯券
		break;
	case 3:
		LightNum = MagicLampLight1->LightNum3; // 抽二十次需要多少神灯券
		break;
	}
	//printf("MagicLampLight1->LightItemID=%d\n", MagicLampLight1->LightItemID);
	//printf("LightNum=%d\n", LightNum);
	if (!isDBtHasItem(Client, MagicLampLight1->LightItemID, LightNum))
	{
		std::string number = std::to_string(LightNum);
		std::string reason = MagicLampLight1->LightItemName + "不足" + number + "个";
		ResponseStartGame(Client, reason.c_str());
		//ResponseStartGame(Client, "神灯券不足!");
		return;
	}
	sql = "select LightOn,LuckyValue from MagicLampInfo where Uin=? and ItemID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			LightOn = sqlite3_column_int(stmt, 0);
			LuckyValue = sqlite3_column_int(stmt, 1);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (LightOn >= 8)
	{
		ResponseStartGame(Client, "点灯数量已达上限!");
		return;
	}

	NotifyUseItemResult2(Client, MagicLampLight1->LightItemID, LightNum);//扣除神灯券

	std::uniform_int_distribution<unsigned> u(0, 100000);
	std::default_random_engine e(time(0));
	int Seed = 0;
	while (LightNum > 0)
	{
		LightNum--;
		Seed = u(e);
		if (Seed < MagicLamp[0])//命中概率
		{
			SuccessNum++;
			LightOn++;
			LuckyValue = 0;//重置幸运值
		}
		else
		{
			if (LuckyValue >= MagicLamp[1])//命中幸运值
			{
				SuccessNum++;
				LightOn++;
				LuckyValue = 0;//重置幸运值
			}
		}
		LuckyValue++;
	}

	if (LightOn >= 8)
	{
		LightOn = 8;
		HasFinalAward = 1;
	}



	sql = "UPDATE MagicLampInfo SET LightOn=?,LuckyValue=?  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, LightOn);
		sqlite3_bind_int(stmt, 2, LuckyValue);
		sqlite3_bind_int(stmt, 3, Client->Uin);
		sqlite3_bind_int(stmt, 4, ItemID);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;




	Write32(p, Client->Uin);	  // Uin
	Write16(p, 0);		  // Result
	Write16(p, SuccessNum);		  // SuccNum 
	Write32(p, ItemID);	  // ItemID
	Write8(p, LightType); // LightType
	Write32(p, 0);		  // MagicLampNum
	Write8(p, HasFinalAward);		  // HasFinalAward 
	if (!HasFinalAward)
	{
		Write16(p, 0);
	}
	else
	{
		for (int i = 0; i < 6; i++)
		{
			if (MagicLampItems[i].ItemID == ItemID)
			{
				Item = MagicLampItems[i];
				break;
			}
		}
		Write16(p, 1);		  // AwardNum 奖励信息
		for (size_t i = 0; i < 1; i++)
		{ // AwardToClient
			BYTE* pAwardToClient = p;
			Write16(pAwardToClient, 0); // len

			Write32(pAwardToClient, 0); // Exp
			Write32(pAwardToClient, 0); // Money
			Write32(pAwardToClient, 0); // SuperMoney
			Write16(pAwardToClient, 1); // ItemNum
			for (size_t j = 0; j < 1; j++)
			{ // ItemInfo
				BYTE* pItemInfo = pAwardToClient;
				Write16(pItemInfo, 0); // len

				Write32(pItemInfo, Item.ItemID); // ItemID
				Write32(pItemInfo, Item.ItemNum);	   // ItemNum
				Write32(pItemInfo, Item.AvailPeriod);	   // AvailPeriod
				Write8(pItemInfo, 0);	   // Status
				Write32(pItemInfo, 0);	   // ObtainTime
				Write32(pItemInfo, 0);	   // OtherAttribute
				Write16(pItemInfo, Item.ItemType);	   // ItemType

				len = pItemInfo - pAwardToClient;
				Set16(pAwardToClient, (WORD)len);
				pAwardToClient += len;
			}
			Write32(pAwardToClient, 0); // Coupons
			Write32(pAwardToClient, 0); // GuildPoint
			Write32(pAwardToClient, 0); // LuckMoney
			Write8(pAwardToClient, 0);	// ExtendInfoNum
			Write32(pAwardToClient, 0); // SpeedCoin

			len = pAwardToClient - p;
			Set16(p, (WORD)len);
			p += len;
		}
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		PlayerDB_AddItem(Client, Client->Uin, Item.ItemID, Item.ItemNum, Item.AvailPeriod, 0);
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientAddItem(Client, 1, &Item);
	}
	Write8(p, 0);  // CostMagicLampNum 
	Write16(p, 0); // FreeNum       
	Write32(p, 0); // NextFreeTime   

	len = p - buf;
	SendToClient(Client, 24508, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestMagicLampLightOn(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UCHAR LightType = Read8(p); // 1 点灯1次 2 点灯5次  3 点灯20次
	UINT ItemID = Read32(p);
	ResponseMagicLampLightOn(Client, LightType, ItemID);
}
void ResponseGetCfgFile(ClientNode* Client, UINT Uin, UINT Time, UINT FileID, UINT FileVersion, UINT CRC)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Uin);  // Uin
	Write32(p, Time); // Time
	Write16(p, 0);	  // ResultID
	{				  // CfgFileInfos
		BYTE* pCfgFileInfos = p;
		Write16(pCfgFileInfos, 0); // len

		Write32(pCfgFileInfos, FileID);		 // FileID
		Write32(pCfgFileInfos, FileVersion); // FileVersion
		Write32(pCfgFileInfos, CRC);		 // CRC
		Write32(pCfgFileInfos, 0);			 // FileLen
		Write32(pCfgFileInfos, 0);			 // FileZipLen
		Write32(pCfgFileInfos, 0);			 // CurFileZipLen

		len = pCfgFileInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0);  // CommDirectionLen
	Write32(p, 0); // DiscountCardVersion 
	Write32(p, 0); // ReduceCouponsVersion

	len = p - buf;
	SendToClient(Client, 20002, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetCfgFile(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	//CfgFileInfos
	BYTE* pCfgFileInfos = p;
	len = Read16(pCfgFileInfos);

	int FileID = Read32(pCfgFileInfos);
	int FileVersion = Read32(pCfgFileInfos);
	int CRC = Read32(pCfgFileInfos);

	p += len;

	ResponseGetCfgFile(Client, Uin, Time, FileID, FileVersion, CRC);
}



void ResponseGetLoveBabyInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, 0);			 // ResultID
	Write32(p, 0);			 // DailyFeedLimitNums
	Write32(p, 0);			 // DailyShowerLimitNums
	Write32(p, 0);			 // DailyFunLimitNums
	Write32(p, 0);			 // DailyFeedNums
	Write32(p, 0);			 // DailyShowerNums
	Write32(p, 0);			 // DailyFunNums
	Write32(p, 0);			 // ShowerAddMentalValue
	Write32(p, 0);			 // FunAddMentalValue
	Write32(p, 0);			 // FeedAddGrowValue
	Write32(p, 0);			 // DailyLikeBabyNum
	Write32(p, 0);			 // RemainingLearningTime
	{						 // LoveBabyInfo
		BYTE* pLoveBabyInfo = p;
		Write16(pLoveBabyInfo, 0); // len

		Write32(pLoveBabyInfo, 71555);		 // LoveBabyID
		Write32(pLoveBabyInfo, Client->Uin); // MasterLoveUin
		Write32(pLoveBabyInfo, Client->EngageUin); // ViceLoveUin
		Write32(pLoveBabyInfo, 100);		 // GrowValue
		Write32(pLoveBabyInfo, 100);		 // MentalValue
		Write32(pLoveBabyInfo, 100);			 // BabyGrowLevel
		Write32(pLoveBabyInfo, 5);			 // BabyProfileLevel
		Write32(pLoveBabyInfo, 0);			 // BabyStrengthLevel
		Write32(pLoveBabyInfo, 0);			 // BabyPLValue
		Write32(pLoveBabyInfo, 0);			 // BabyOrgPLValue
		Write8(pLoveBabyInfo, 16);
		memset(pLoveBabyInfo, 0, 16);
		memcpy(pLoveBabyInfo, "宝宝1", 5); //LoveBabyNickName[]
		pLoveBabyInfo += 16;
		Write16(pLoveBabyInfo, 0);	   // BabyStat
		Write16(pLoveBabyInfo, 0);	   // RemainingActiveDay
		Write16(pLoveBabyInfo, 1);	   // BackGroundID
		Write16(pLoveBabyInfo, 0);	   // LoverBabyGender
		Write16(pLoveBabyInfo, 100);	   // MentalTotalValue
		Write32(pLoveBabyInfo, 100);	   // NextGrowLevelGrowValue
		Write32(pLoveBabyInfo, 71555); // LoverBabyItemID
		Write16(pLoveBabyInfo, Client->LoverBaby1EquipStat);	   // EquipStat
		Write32(pLoveBabyInfo, 1);	   // BabySkillNums
		for (size_t i = 0; i < 1; i++)
		{ // PetSkillList
			BYTE* pPetSkillList = pLoveBabyInfo;
			Write16(pPetSkillList, 0); // len

			Write16(pPetSkillList, 15); // SkillID
			Write8(pPetSkillList, 1);  // Status
			Write8(pPetSkillList, 1);  // Active
			Write32(pPetSkillList, 500); // Value

			len = pPetSkillList - pLoveBabyInfo;
			Set16(pLoveBabyInfo, (WORD)len);
			pLoveBabyInfo += len;
		}
		Write16(pLoveBabyInfo, 0); // TreatMentalValue
		Write32(pLoveBabyInfo, 0); // DailyLikeNum
		Write32(pLoveBabyInfo, 0); // TotalLikeNum
		Write32(pLoveBabyInfo, 0); // DailyLearningNum
		Write32(pLoveBabyInfo, 0); // DaliyLearningLimtNum
		Write32(pLoveBabyInfo, 0); // AlreadyLikeNums
		Write32(pLoveBabyInfo, 0); // RemainingLikeNums
		Write16(pLoveBabyInfo, 5); // BabyTransferdProfileLevel
		Write16(pLoveBabyInfo, 0); // HaveBirthPresent

		len = pLoveBabyInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // SecondBabyInfo
		BYTE* pSecondBabyInfo = p;
		Write16(pSecondBabyInfo, 0); // len

		Write32(pSecondBabyInfo, 0); // DailyFeedLimitNums
		Write32(pSecondBabyInfo, 0); // DailyShowerLimitNums
		Write32(pSecondBabyInfo, 0); // DailyFunLimitNums
		Write32(pSecondBabyInfo, 0); // DailyFeedNums
		Write32(pSecondBabyInfo, 0); // DailyShowerNums
		Write32(pSecondBabyInfo, 0); // DailyFunNums
		Write32(pSecondBabyInfo, 0); // ShowerAddMentalValue
		Write32(pSecondBabyInfo, 0); // FunAddMentalValue
		Write32(pSecondBabyInfo, 0); // FeedAddGrowValue
		Write32(pSecondBabyInfo, 0); // DailyLikeBabyNum
		Write32(pSecondBabyInfo, 0); // RemainingLearningTime
		{							 // LoveBabyInfo
			BYTE* pLoveBabyInfo = pSecondBabyInfo;
			Write16(pLoveBabyInfo, 0); // len

			Write32(pLoveBabyInfo, 71554); // LoveBabyID
			Write32(pLoveBabyInfo, Client->Uin); // MasterLoveUin
			Write32(pLoveBabyInfo, Client->EngageUin); // ViceLoveUin
			Write32(pLoveBabyInfo, 5);		 // GrowValue
			Write32(pLoveBabyInfo, 5);		 // MentalValue
			Write32(pLoveBabyInfo, 100);			 // BabyGrowLevel
			Write32(pLoveBabyInfo, 5);			 // BabyProfileLevel
			Write32(pLoveBabyInfo, 5);			 // BabyStrengthLevel
			Write32(pLoveBabyInfo, 0); // BabyPLValue
			Write32(pLoveBabyInfo, 0); // BabyOrgPLValue
			Write8(pLoveBabyInfo, 16);
			memset(pLoveBabyInfo, 0, 16);
			memcpy(pLoveBabyInfo, "宝宝2", 5); //LoveBabyNickName[]
			pLoveBabyInfo += 16;
			Write16(pLoveBabyInfo, 0); // BabyStat
			Write16(pLoveBabyInfo, 0); // RemainingActiveDay
			Write16(pLoveBabyInfo, 1); // BackGroundID
			Write16(pLoveBabyInfo, 1); // LoverBabyGender
			Write16(pLoveBabyInfo, 0); // MentalTotalValue
			Write32(pLoveBabyInfo, 0); // NextGrowLevelGrowValue
			Write32(pLoveBabyInfo, 71554); // LoverBabyItemID
			Write16(pLoveBabyInfo, Client->LoverBaby2EquipStat); // EquipStat
			Write32(pLoveBabyInfo, 1); // BabySkillNums
			for (size_t i = 0; i < 1; i++)
			{ // PetSkillList
				BYTE* pPetSkillList = pLoveBabyInfo;
				Write16(pPetSkillList, 0); // len

				Write16(pPetSkillList, 15); // SkillID
				Write8(pPetSkillList, 1);  // Status
				Write8(pPetSkillList, 1);  // Active
				Write32(pPetSkillList, 500); // Value

				len = pPetSkillList - pLoveBabyInfo;
				Set16(pLoveBabyInfo, (WORD)len);
				pLoveBabyInfo += len;
			}
			Write16(pLoveBabyInfo, 0); // TreatMentalValue
			Write32(pLoveBabyInfo, 0); // DailyLikeNum
			Write32(pLoveBabyInfo, 0); // TotalLikeNum
			Write32(pLoveBabyInfo, 0); // DailyLearningNum
			Write32(pLoveBabyInfo, 0); // DaliyLearningLimtNum
			Write32(pLoveBabyInfo, 0); // AlreadyLikeNums
			Write32(pLoveBabyInfo, 0); // RemainingLikeNums
			Write16(pLoveBabyInfo, 5); // BabyTransferdProfileLevel
			Write16(pLoveBabyInfo, 0); // HaveBirthPresent

			len = pLoveBabyInfo - pSecondBabyInfo;
			Set16(pSecondBabyInfo, (WORD)len);
			pSecondBabyInfo += len;
		}

		len = pSecondBabyInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, Client->LoverBaby2EquipStat + Client->LoverBaby1EquipStat);  // EquipBaby
	Write16(p, 0); // ActivedExtralSkillNums
	for (size_t i = 0; i < 0; i++)
	{ // BabyExtralSkillInfos
		BYTE* pBabyExtralSkillInfos = p;
		Write16(pBabyExtralSkillInfos, 0); // len

		Write8(pBabyExtralSkillInfos, i);  // BabySeq
		Write16(pBabyExtralSkillInfos, 1); // SkillID

		len = pBabyExtralSkillInfos - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24352, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetLoveBabyInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT Flag = Read32(p);
	//const char* buf = "\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x71\x00\x01\x17\x83\x00\x00\x27\x11\x00\x00\x27\x12\x00\x00\x00\x64\x00\x00\x00\x64\x00\x00\x00\x64\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\xd2\xbb\xba\xc5\xb1\xa6\xb1\xa6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x64\x00\x00\x00\x64\x00\x01\x17\x83\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x9f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x71\x00\x01\x17\x82\x00\x00\x27\x11\x00\x00\x27\x12\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x64\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x10\xb6\xfe\xba\xc5\xb1\xa6\xb1\xa6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x01\x00\x00\x00\x00\x00\x00\x00\x01\x17\x82\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00";
	//SendToClient(Client, 24352, (BYTE*)buf, 327, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	ResponseGetLoveBabyInfo(Client);
}



void ResponseChangeLoverBabyEquipStatus(ClientNode* Client, short EquipStatus)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	if (EquipStatus == 0) {
		if (Client->LoverBaby1EquipStat == 1) {
			Client->LoverBaby1EquipStat = 0;
		}
		else if (Client->LoverBaby2EquipStat == 1) {
			Client->LoverBaby2EquipStat = 0;
		}
	}
	else if (EquipStatus == 1) {
		Client->LoverBaby1EquipStat = 1;
		Client->LoverBaby2EquipStat = 0;
	}
	else if (EquipStatus == 2) {
		Client->LoverBaby1EquipStat = 0;
		Client->LoverBaby2EquipStat = 1;
	}

	sql = "UPDATE EngageInfo SET Baby1EquipStat=?,Baby2EquipStat=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->LoverBaby1EquipStat);
		sqlite3_bind_int(stmt, 2, Client->LoverBaby2EquipStat);
		sqlite3_bind_int(stmt, 3, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResutID

	Write16(p, EquipStatus); //EquipStat



	len = p - buf;
	SendToClient(Client, 24386, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestChangeLoverBabyEquipStatus(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	short EquipStatus = Read16(p);
	ResponseChangeLoverBabyEquipStatus(Client, EquipStatus);
}


void ResponseGetMagicCupCfg(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	TREASUREBOX* TreasureBox = GetTreasureBox(24726);
	if (!TreasureBox)
	{
		return;
	}
	TreasureAward* TreasureAward = TreasureBox->TreasureAwards;
	if (!TreasureAward)
	{
		return;
	}
	Write32(p, Client->Uin); //Uin
	Write16(p, 0);	 // ResultID
	{				 // MagicCupSeasonCfg   
		BYTE* pMagicCupSeasonCfg = p;
		Write16(pMagicCupSeasonCfg, 0); // len

		Write32(pMagicCupSeasonCfg, 1);			 // SeasonID
		Write32(pMagicCupSeasonCfg, 1678084039); // OpenDate
		Write32(pMagicCupSeasonCfg, 1678084039); // OpenTime
		Write32(pMagicCupSeasonCfg, 3382237639); // CloseDate
		Write32(pMagicCupSeasonCfg, 3382237639); // CloseTime

		len = pMagicCupSeasonCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	int CostItemNum[] = { 1,10,45 };
	Write32(p, 3); // LotteryDrawCfgNum  
	for (size_t i = 0; i < 3; i++)
	{ // LotteryDrawCfg
		BYTE* pLotteryDrawCfg = p;
		Write16(pLotteryDrawCfg, 0); // len

		Write32(pLotteryDrawCfg, 81011);			   // CostItemID  
		Write32(pLotteryDrawCfg, CostItemNum[i]); // CostItemNum 
		Write32(pLotteryDrawCfg, 0);		   // ProduceItemNum
		Write32(pLotteryDrawCfg, 0);				   // AlreadyGotNum

		len = pLotteryDrawCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, TreasureAward[0].TreasureAwardSize); //AwardItemPoll 
	for (size_t i = 0; i < TreasureAward[0].TreasureAwardSize; i++)
	{ //AwardItemPollInfo
		BYTE* pAwardItemPollInfo = p;
		Write16(pAwardItemPollInfo, 0); //len

		Write32(pAwardItemPollInfo, TreasureAward[0].AwardItems[i].ItemID); //ItemID
		Write32(pAwardItemPollInfo, TreasureAward[0].AwardItems[i].ItemNum); //ItemNum
		Write32(pAwardItemPollInfo, TreasureAward[0].AwardItems[i].AvailPeriod); //AvailPeriod
		Write8(pAwardItemPollInfo, 0); //Status
		Write32(pAwardItemPollInfo, 0); //ObtainTime
		Write32(pAwardItemPollInfo, 0); //OtherAttribute
		Write16(pAwardItemPollInfo, TreasureAward[0].ItemType); //ItemType

		len = pAwardItemPollInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //PieceItemNum
	//Write32(p, 0); //PieceItemIDList[]

	len = p - buf;
	SendToClient(Client, 24726, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetMagicCupCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetMagicCupCfg(Client);
}

void ResponseGetTempBoxItemInfo(ClientNode* Client, ItemInfo* Items, int Num)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write16(p, 0); //CritItemNum
	Write16(p, Num); //TempBoxItemNum 

	for (size_t i = 0; i < Num; i++)
	{ //MagicCupTempBoxItemInfo 
		BYTE* pMagicCupTempBoxItemInfo = p;
		Write16(pMagicCupTempBoxItemInfo, 0); //len

		Write32(pMagicCupTempBoxItemInfo, Items[i].ItemID); //CostItemID 
		Write32(pMagicCupTempBoxItemInfo, Items[i].ItemType); //ItemType
		Write32(pMagicCupTempBoxItemInfo, 81012); //ProducePieceID 
		Write32(pMagicCupTempBoxItemInfo, MagicCupExchange[GetItemType(Items[i].ItemID)] * Items[i].ItemNum); //ProducePieceNum 
		Write32(pMagicCupTempBoxItemInfo, 0); //CostItemRecProb

		len = pMagicCupTempBoxItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24727, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetTempBoxItemInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int num = 0;
	ItemInfo* Items = new ItemInfo[1000];
	memset(Items, 0, sizeof(ItemInfo) * 1000);
	sql = "SELECT ItemID,ItemNum,ItemType FROM MagicCupTempBox  WHERE Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			Items[num].ItemID = sqlite3_column_int(stmt, 0);
			Items[num].ItemNum = sqlite3_column_int(stmt, 1);
			Items[num].ItemType = sqlite3_column_int(stmt, 2);
			num++;
			if (num == 1000)//不超过1000
			{
				break;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	ResponseGetTempBoxItemInfo(Client, Items, num);
	delete[] Items;
}

void ResponseMagicCupGetAward(ClientNode* Client, short Type, ItemInfo* TempItem, int ItemNum)
{

	BYTE buf[8192]; BYTE* p = buf; size_t len;



	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write16(p, Type); //Type
	Write16(p, 0); //TempBoxItemNum
	{ //AwardToClient
		BYTE* pAwardToClient = p;
		Write16(pAwardToClient, 0); //len

		Write32(pAwardToClient, 0); //Exp
		Write32(pAwardToClient, 0); //Money
		Write32(pAwardToClient, 0); //SuperMoney
		Write16(pAwardToClient, ItemNum); //ItemNum
		for (size_t i = 0; i < ItemNum; i++)
		{ //ItemInfo
			BYTE* pItemInfo = pAwardToClient;
			Write16(pItemInfo, 0); //len

			Write32(pItemInfo, TempItem[i].ItemID); //ItemID
			Write32(pItemInfo, TempItem[i].ItemNum); //ItemNum
			Write32(pItemInfo, TempItem[i].AvailPeriod); //AvailPeriod
			Write8(pItemInfo, 0); //Status
			Write32(pItemInfo, 0); //ObtainTime
			Write32(pItemInfo, 0); //OtherAttribute
			Write16(pItemInfo, TempItem[i].ItemType); //ItemType

			len = pItemInfo - pAwardToClient;
			Set16(pAwardToClient, (WORD)len);
			pAwardToClient += len;
		}
		Write32(pAwardToClient, 0); //Coupons
		Write32(pAwardToClient, 0); //GuildPoint
		Write32(pAwardToClient, 0); //LuckMoney
		Write8(pAwardToClient, 0); //ExtendInfoNum
		Write32(pAwardToClient, 0); //SpeedCoin

		len = pAwardToClient - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 24728, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}
void RequestMagicCupGetAward(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	short Type = Read16(p);
	int temp = 0;
	if (Type == 0)
	{
		temp = 1;
	}
	else if (Type == 1)
	{
		temp = 100;
	}
	else if (Type == 2)
	{
		temp = 500;
	}
	if (!isDBtHasItem(Client, 81011, temp))
	{
		ResponseStartGame(Client, "缺少魔力杖!");
		return;
	}
	NotifyUseItemResult2(Client, 81011, temp);
	if (Type == 0)
	{
		temp = 1;
	}
	else if (Type == 1)
	{
		temp = 10;
	}
	else if (Type == 2)
	{
		temp = 50;
	}
	ItemInfo* TempItems = GetRandItem(Client, 24726, temp);
	ResponseMagicCupGetAward(Client, Type, TempItems, temp);
	//加入魔法盒
	for (int i = 0; i < temp; i++)
	{
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		PlayerDB_AddMagicCupTempBox(Client, Client->Uin, TempItems[i].ItemID, TempItems[i].ItemNum, TempItems[i].AvailPeriod, TempItems[i].ItemType);
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	}

	delete[] TempItems;

}

void ResponseMagicCupExchangePiece(ClientNode* Client, ItemInfo* Items, int ItemNum, short Type)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write16(p, ItemNum); //AwardItemNum
	for (size_t i = 0; i < ItemNum; i++)
	{ //AwardItemInfo
		BYTE* pAwardItemInfo = p;
		Write16(pAwardItemInfo, 0); //len

		Write32(pAwardItemInfo, Items[i].ItemID); //ItemID
		Write32(pAwardItemInfo, Items[i].ItemNum); //ItemNum
		Write32(pAwardItemInfo, Items[i].AvailPeriod); //AvailPeriod
		Write8(pAwardItemInfo, 0); //Status
		Write32(pAwardItemInfo, 0); //ObtainTime
		Write32(pAwardItemInfo, 0); //OtherAttribute
		Write16(pAwardItemInfo, Items[i].ItemType); //ItemType

		len = pAwardItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, Type); //Type

	len = p - buf;
	SendToClient(Client, 24729, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseWareHouseOperation(ClientNode* Client, int ItemID, bool OpType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT ItemNum = 0;
	char AvailPeriod = 0;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "select ItemNum,AvailPeriod from Item WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			ItemNum = sqlite3_column_int(stmt, 0);
			AvailPeriod = sqlite3_column_int(stmt, 1);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Write16(p, 0);	   // ResultID
	Write8(p, OpType); // OpType
	{				   // ItemInfo
		BYTE* pItemInfo = p;
		Write16(pItemInfo, 0); // len

		Write32(pItemInfo, ItemID); // ItemID
		Write32(pItemInfo, ItemNum);		// ItemNum
		Write32(pItemInfo, AvailPeriod);		// AvailPeriod
		Write8(pItemInfo, 0);		// Status
		Write32(pItemInfo, time(0));		// ObtainTime
		Write32(pItemInfo, 0);		// OtherAttribute
		Write16(pItemInfo, 0);		// ItemType

		len = pItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 422, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseGetWareHouseStatus(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write8(p, 1);	   // Status
	Write16(p, 200); // MaxSize

	len = p - buf;
	SendToClient(Client, 420, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetWareHouseStatus(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetWareHouseStatus(Client);
}
void ResponseGetWareHouseItemList(ClientNode* Client)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	ItemInfo* Items = new ItemInfo[600];
	size_t ItemNum = 0;
	bool HasMoreInfo = false;

	sql = "SELECT ItemID,ItemNum,AvailPeriod,Status,ObtainTime  FROM Item WHERE Uin = ? and WareHouse = 1;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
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
			Items[ItemNum].OtherAttribute = 0;
			Items[ItemNum].ItemType = 0;
			ItemNum++;
			if (ItemNum >= 600)
			{
				break;
			}
		}
	}
	BYTE* buf = new BYTE[20480];
	BYTE* p = buf;
	size_t len;

	Write16(p, ItemNum); // ItemNum
	for (size_t i = 0; i < ItemNum; i++)
	{ // WareHouseItems
		BYTE* pWareHouseItems = p;
		Write16(pWareHouseItems, 0); // len

		Write32(pWareHouseItems, Items[i].ItemID);		   // ItemID
		Write32(pWareHouseItems, Items[i].ItemNum);		   // ItemNum
		Write32(pWareHouseItems, Items[i].AvailPeriod);	   // AvailPeriod
		Write8(pWareHouseItems, Items[i].Status);		   // Status
		Write32(pWareHouseItems, Items[i].ObtainTime);	   // ObtainTime
		Write32(pWareHouseItems, Items[i].OtherAttribute); // OtherAttribute
		Write16(pWareHouseItems, Items[i].ItemType);	   // ItemType

		len = pWareHouseItems - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); // HasMoreInfo

	len = p - buf;
	SendToClient(Client, 421, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	delete[] Items;
	delete[] buf;
}
void RequestGetWareHouseItemList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetWareHouseItemList(Client);
}
void RequestDoWareHouseOperation(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int ItemID = Read32(p);
	bool OpType = Read8(p); // 1 取出 0 放入
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE Item SET WareHouse=? WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, OpType == 1 ? 0 : 1);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		sqlite3_bind_int(stmt, 3, ItemID);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	ResponseWareHouseOperation(Client, ItemID, OpType);
}
void RequestDoWareHouseOperationBatch(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int ItemNum = Read32(p);
	ItemStatus Items[200];
	for (int i = 0; i < ItemNum; i++)
	{
		Items[i].ItemID = Read32(p);
	}
	bool OpType = Read8(p);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	for (int i = 0; i < ItemNum; i++)
	{
		sql = "UPDATE Item SET WareHouse=? WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, OpType == 1 ? 0 : 1);
			sqlite3_bind_int(stmt, 2, Client->Uin);
			sqlite3_bind_int(stmt, 3, Items[i].ItemID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	for (int i = 0; i < ItemNum; i++)
	{
		ResponseWareHouseOperation(Client, Items[i].ItemID, OpType);
	}

}

void RequestMagicCupExchangePiece(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	short ItemNum = Read16(p);
	ItemInfo* Items = new ItemInfo[1000];
	memset(Items, 0, sizeof(ItemInfo) * 1000);
	for (int i = 0; i < ItemNum; i++)
	{
		Items[i].ItemID = Read32(p);
	}
	short Type = Read16(p);
	sql = "SELECT ItemNum FROM MagicCupTempBox  WHERE Uin=? and ItemID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	for (int i = 0; i < ItemNum; i++)
	{
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, Items[i].ItemID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Items[i].ItemNum = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_reset(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (Type == 0)
	{//分解
		ItemInfo PieceItem = { 0 };
		PieceItem.ItemID = 81012;
		PieceItem.ItemType = 2;
		for (int i = 0; i < ItemNum; i++)
		{
			PieceItem.ItemNum += (Items[i].ItemNum * MagicCupExchange[GetItemType(Items[i].ItemID)]);
		}

		ResponseMagicCupExchangePiece(Client, &PieceItem, 1, Type);

		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		PieceItem.ItemNum = PlayerDB_AddItem(Client, Client->Uin, PieceItem.ItemID, PieceItem.ItemNum, PieceItem.AvailPeriod, 0);
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		NotifyClientAddItem(Client, 1, &PieceItem);
	}
	else if (Type == 1)//领取
	{
		ResponseMagicCupExchangePiece(Client, Items, ItemNum, Type);
		for (int i = 0; i < ItemNum; i++)
		{
			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			Items[i].ItemNum = PlayerDB_AddItem(Client, Client->Uin, Items[i].ItemID, Items[i].ItemNum, Items[i].AvailPeriod, 0);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		}
		NotifyClientAddItem(Client, ItemNum, Items);
	}

	//删除
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "DELETE FROM MagicCupTempBox WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	for (int i = 0; i < ItemNum; i++)
	{
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, Items[i].ItemID);
			sqlite3_step(stmt);
		}
		sqlite3_reset(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	delete[] Items;
}

void ResponseGetCommonBoxAward(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int AwardIdx = Read32(p);
	USHORT Type = Read16(p);
	int PosKey = Read32(p);
	int ItemNum = 0;
	if (Type == 45) {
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
		if (ItemNum >= MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum)
		{

			ResponsePreGetCommonBoxAward(Client, Uin, AwardIdx, Type, PosKey, 1);
			NotifyUseItemResult2(Client, MiracleCfg->MiracleItems[AwardIdx].ComsumeItemId, MiracleCfg->MiracleItems[AwardIdx].ComsumeItemNum);
			ItemInfo TempItem = { 0 };
			TempItem.ItemID = MiracleCfg->MiracleItems[AwardIdx].ItemID;
			TempItem.ItemNum = MiracleCfg->MiracleItems[AwardIdx].ItemNum;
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
	else if (Type == 312)
	{
		BYTE* p = Body; WORD len;

		UINT Uin = Read32(p);
		UINT Time = Read32(p);
		UINT AwardIdx = Read32(p);
		USHORT Type = Read16(p);
		int PosKey = Read32(p);
		CarTreasureInfo* CarTs = NULL;
		UINT ItemId = 0;
		UINT ItemNum = 0;
		INT AvailPeriod = 0;
		if (CommonBoxAwards[Type].size() - 1 >= PosKey) {
			CarTreasureInfo* CarTs = CommonBoxAwards[Type][PosKey];
			if (!CarTs) {
				ResponseStartGame(Client, "无效的物品");
				return;
			}
			if (CarTs == nullptr) {
				ResponseStartGame(Client, "无效的物品");
				return;
			}
			if (Type == 312) {
				int ItemSpNum = PlayerDB_GetItemNum(Client->Uin, 94880);
				if (CarTs->ExchangePieceNum > ItemSpNum) {//碎片不够
					ResponseStartGame(Client, "夺宝碎片不足");
					return;
				}
				else {//兑换扣除碎片
					ItemId = CarTs->ItemId;
					ItemNum = CarTs->ItemNum;
					AvailPeriod = CarTs->AvailPeriod;
					PlayerDB_Reduce(Client->Uin, 94880, CarTs->ExchangePieceNum);
					NotifyUseItemResult(Client, 94880, CarTs->ExchangePieceNum, ItemSpNum - CarTs->ExchangePieceNum);
				}
			}
		}
		else {
			ResponseStartGame(Client, "无效的物品");
			return;
		}

		//printf("RequestGetCommonBoxAward PosKey:%d,Type:%d\n", PosKey,Type);
		{
			BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;

			Write32(p, Client->Uin); //Uin
			Write16(p, 0); //ResultID
			Write32(p, PosKey); //AwardIdx //PosKey
			Write16(p, Type); //Type
			{ //Award
				BYTE* pAward = p;
				Write8(pAward, 0); //len

				Write32(pAward, 0); //Exp
				Write32(pAward, 0); //Money
				Write32(pAward, 0); //SuperMoney
				Write16(pAward, 0); //ItemNum
				for (size_t i = 0; i < 0; i++)
				{ //ItemInfo
					BYTE* pItemInfo = pAward;
					Write16(pItemInfo, 0); //len

					Write32(pItemInfo, 0); //ItemID
					Write32(pItemInfo, 0); //ItemNum
					Write32(pItemInfo, 0); //AvailPeriod
					Write8(pItemInfo, 0); //Status
					Write32(pItemInfo, 0); //ObtainTime
					Write32(pItemInfo, 0); //OtherAttribute
					Write16(pItemInfo, 0); //ItemType

					len = pItemInfo - pAward;
					Set16(pAward, (WORD)len);
					pAward += len;
				}
				Write32(pAward, 0); //Coupons
				Write32(pAward, 0); //GuildPoint
				Write32(pAward, 0); //LuckMoney
				Write8(pAward, 0); //ExtendInfoNum
				for (size_t i = 0; i < 0; i++)
				{ //ExtendInfoAward
					BYTE* pExtendInfoAward = pAward;
					Write16(pExtendInfoAward, 0); //len

					Write16(pExtendInfoAward, 0); //Key
					Write32(pExtendInfoAward, 0); //AddValue
					Write32(pExtendInfoAward, 0); //TotalValue
					Write8(pExtendInfoAward, 0); //ShowPriority
					Write16(pExtendInfoAward, 0); //BuyNeedScore
					Write8(pExtendInfoAward, 0); //OneMatchMaxNum

					len = pExtendInfoAward - pAward;
					Set16(pAward, (WORD)len);
					pAward += len;
				}
				Write32(pAward, 0); //SpeedCoin

				len = pAward - p;
				Set16(p, (WORD)len);
				p += len;
			}
			Write32(p, PosKey); //PosKey
			Write32(p, 0); //Score
			Write32(p, 0); //ParaNum
			//Write32(p, 0); //ParaList[]
			Write8(p, 0);
			Write16(p, 0);
			len = p - buf;
			SendToClient(Client, 24466, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
			delete[] buf;
			if (ItemId > 0) {
				PlayerDB_AddItem(Client, Client->Uin, ItemId, ItemNum, AvailPeriod, false);
				{
					BYTE* buf = new BYTE[8192]; if (!buf) { return; }
					BYTE* p = buf;
					size_t len;

					Write32(p, Client->Uin); // Uin
					Write32(p, Client->Uin); // SrcUin
					Write16(p, 1);	 // ItemNum
					{
						for (size_t i = 0; i < 1; i++)
						{
							BYTE* pItemInfo = p;
							Write16(pItemInfo, 0); // len

							Write32(pItemInfo, ItemId);
							Write32(pItemInfo, ItemNum);
							Write32(pItemInfo, AvailPeriod);
							Write8(pItemInfo, 0);
							Write32(pItemInfo, (DWORD)time(nullptr));
							Write32(pItemInfo, 0);
							Write16(pItemInfo, 0); // ItemType
							len = pItemInfo - p;
							Set16(p, (WORD)len);
							p += len;
						}
					}
					Write16(p, 0); // AttachLen
					Write16(p, 0); // AddKartNum
					Write8(p, 0); // IncRedPacketNum

					len = p - buf;
					SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
				}
			}

		}

	}
	//printf("AwardIdx:%d\n", AwardIdx);

}






void ResponseGetGuildList(ClientNode* Client)
{

	char* GuildName = NULL;
	char* newname = NULL;
	int GuildCount = 0;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, 0); //StartIdx
	Write32(p, 0); //TotalCount

	BYTE* pGuildCount = p;
	Write32(p, 0); //GuildCount

	sql = "SELECT * FROM GuildList;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			GuildCount++;
			GuildName = (char*)sqlite3_column_text(stmt, 1);
			newname = myutf8trans(GuildName);
			{ //GuildDescInfo
				BYTE* pGuildDescInfo = p;
				Write16(pGuildDescInfo, 0); //len

				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 0)); //GuildID
				memset(pGuildDescInfo, 0, 17);
				if (newname)
				{
					memcpy(pGuildDescInfo, newname, strlen(newname));
					delete[] newname;
					newname = NULL;
				}
				pGuildDescInfo += 17;
				Write32(pGuildDescInfo, GuildCount);//Level 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 2)); //Score
				Write32(pGuildDescInfo, 0); //CreateTime
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 3)); //Attribute
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 4));//MaxMember 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 5)); //CurrentMember
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 6)); //Prosperity
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 7)); //Level 
				{ //GuildEnlistCond
					BYTE* pGuildEnlistCond = pGuildDescInfo;
					Write16(pGuildEnlistCond, 0); //len 

					Write32(pGuildEnlistCond, 0); //ProsperityCondition
					Write32(pGuildEnlistCond, 0); //JoinTotalCondition
					Write32(pGuildEnlistCond, 0); //HonorCondition
					Write32(pGuildEnlistCond, 0); //CharmCondition
					Write32(pGuildEnlistCond, 0); //DanceExpCondition
					Write32(pGuildEnlistCond, 0); //SkillPointCondition
					Write32(pGuildEnlistCond, 0); //ExpLevelCondition
					Write32(pGuildEnlistCond, 0); //ApplyExpLevelCondition

					Write8(pGuildEnlistCond, sqlite3_column_int(stmt, 10)); //EnlistType

					len = pGuildEnlistCond - pGuildDescInfo;
					Set16(pGuildDescInfo, (WORD)len);
					pGuildDescInfo += len;
				}
				Write8(pGuildDescInfo, 0); //SubType
				{ //CardOtherInfo
					BYTE* pCardOtherInfo = pGuildDescInfo;
					Write16(pCardOtherInfo, 0); //len

					Write32(pCardOtherInfo, 0); //MainZone1
					Write32(pCardOtherInfo, 0); //MainZone2
					Write32(pCardOtherInfo, 0); //MainMode1
					Write32(pCardOtherInfo, 0); //MainMode2
					Write32(pCardOtherInfo, 0); //OtherInterest1
					Write32(pCardOtherInfo, 0); //OtherInterest2

					len = pCardOtherInfo - pGuildDescInfo;
					Set16(pGuildDescInfo, (WORD)len);
					pGuildDescInfo += len;
				}
				Write16(pGuildDescInfo, 0); //DescLen
				Write32(pGuildDescInfo, 0); //WeekProsper
				Write32(pGuildDescInfo, 0); //GuildQQGroup
				Write8(pGuildDescInfo, 0); //RecommendType
				Write16(pGuildDescInfo, 0); //FriendNums
				Write16(pGuildDescInfo, 0); //DCRecommendIndex

				len = pGuildDescInfo - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set32(pGuildCount, GuildCount);

	Write16(p, 0); //ResultID
	Write16(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 15004, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetGuildList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT StartIdx = Read32(p);
	UINT GuildCount = Read32(p);
	ResponseGetGuildList(Client);
}


void ResponseCreateGuild(ClientNode* Client, char* GuildName, int GuildID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	memset(p, 0, 17);
	memcpy(p, GuildName, 17);
	p += 17;
	Write32(p, GuildID); //GuildID
	Write16(p, 0); //ResultID
	Write16(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 15000, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestCreateGuild(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	if (!isDBtHasItem(Client, 11362, 1))
	{
		ResponseStartGame(Client, "车队徽章不足创建失败!");
		return;
	}
	BYTE* p = Body; WORD len;
	char NickName[17] = { 0 };
	char GuildName[17] = { 0 };
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	memcpy(NickName, p, 17);
	p += 17;
	memcpy(GuildName, p, 17);
	p += 17;
	//UINT Guid = Read32(p);
	int GuildID = 0;
	//char* newNickName = NULL;
	//newNickName = G2U(NickName);
	char* newGuildname = NULL;
	newGuildname = G2U(GuildName);

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BOOL HasGuild = 0;

	sql = "SELECT 1 FROM GuildInfo where Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			HasGuild = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (HasGuild)
	{
		return;
	}
	HasGuild = 0;
	sql = "SELECT 1 FROM GuildList where Name=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		if (newGuildname)
		{
			sqlite3_bind_text(stmt, 1, newGuildname, strlen(newGuildname), SQLITE_TRANSIENT);
		}
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			HasGuild = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (!HasGuild)
	{

		NotifyUseItemResult2(Client, 11362, 1);
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
		sql = "insert into GuildList(name,Score,Attribute,MaxMember,CurrentMember,Prosperity,Level,TeamAddition,RankLevel,LeaderUin) values(?,1,33,30,1,1,1,1,1,?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			if (newGuildname)
			{
				sqlite3_bind_text(stmt, 1, newGuildname, strlen(newGuildname), SQLITE_TRANSIENT);
				delete[] newGuildname;
			}
			sqlite3_bind_int(stmt, 2, Uin);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		sql = "SELECT ID from GuildList where LeaderUin=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				GuildID = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		sql = "insert into GuildInfo(Uin,GuildID,Duty) values(?,?,0);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, GuildID);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

		Client->GuildDuty = 0;
		Client->GuildID = GuildID;
		memcpy(Client->GuildName, GuildName, 17);//更新内存
		ResponseCreateGuild(Client, GuildName, GuildID);
	}
	else
	{
		ResponseStartGame(Client, "车队已存在创建失败!");
	}

}

void NotifyApplyJoinGuild(ClientNode* Client, ClientNode* SrcClient)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, SrcClient->Uin); //ApplyUin
	memcpy(p, SrcClient->NickName, 17);
	p += 17;
	Write32(p, 0); //RandomFlag
	Write32(p, SrcClient->Uin); //ExpLevel
	Write8(p, 0); //ApplyType
	Write8(p, 0); //RecommendType

	len = p - buf;
	SendToClient(Client, 15208, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestApplyJoinGuild(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;
	char GuildName[17] = { 0 };
	char ApplyNickName[17] = { 0 };
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	memcpy(GuildName, p, 17);
	p += 17;
	memcpy(ApplyNickName, p, 17);
	p += 17;
	UINT Guid = Read32(p);


	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	UINT LeaderUin = 0;
	sql = "SELECT LeaderUin FROM GuildList where ID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Guid);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			LeaderUin = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	ClientNode* Leader = GetClient(LeaderUin);
	if (!Leader)
	{
		ResponseStartGame(Client, "车队队长不在线!");
	}
	else
	{
		ResponseStartGame(Client, "申请成功");
		NotifyApplyJoinGuild(Leader, Client);
	}


}
void NotifyAddToGuildResult(ClientNode* Client, ClientNode* SrcClient)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //ApplyUin

	memcpy(p, Client->NickName, 17);
	p += 17;
	memcpy(p, SrcClient->GuildName, 17);
	p += 17;
	Write32(p, SrcClient->GuildID); //GuildID
	Write16(p, 7); //Duty
	Write32(p, 0); //Right
	Write32(p, 0); //Medal
	Write32(p, SrcClient->Uin); //LeaderUin
	Write16(p, 0); //YesterdayMaxOnline
	Write32(p, 0); //LastSingleLoginTime
	Write16(p, 0); //GuildLevel
	Write32(p, 0); //WonderLandID
	Write16(p, 0); //WonderLandDuty
	Write32(p, 0); //ApproverUin
	Write8(p, 0); //ApplyType

	len = p - buf;
	SendToClient(Client, 15210, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestReplyJoinGuild(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;
	char ApplyNickName[17] = { 0 };
	UINT ApplyUin = Read32(p);
	memcpy(ApplyNickName, p, 17);
	p += 17;
	UINT ReplyUin = Read32(p);
	short ResultID = Read16(p);
	USHORT ReasonLen = Read16(p);
	UINT RandomFlag = Read32(p);
	int OperationChannelType = Read32(p);
	UCHAR ApplyType = Read8(p);
	UCHAR RecommendType = Read8(p);
	BOOL CanJoin = 0;
	sql = "select 1 from GuildList where ID=? and MaxMember>CurrentMember;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->GuildID);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			CanJoin = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (!CanJoin)
	{
		return;
	}

	BOOL HasGuild = 0;
	sql = "SELECT 1 FROM GuildInfo where Uin=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, ApplyUin);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			HasGuild = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (HasGuild)
	{
		return;
	}
	if (ResultID)
	{
		sql = "BEGIN"; //开始事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

		sql = "insert into GuildInfo(Uin,GuildID,Duty) values(?,?,7);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, ApplyUin);
			sqlite3_bind_int(stmt, 2, Client->GuildID);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		sql = "UPDATE GuildList SET CurrentMember=CurrentMember+1 WHERE ID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->GuildID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		BOOL IsMax = 0;
		sql = "select 1 from GuildList where ID=? and MaxMember<=CurrentMember;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->GuildID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				IsMax = 1;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (IsMax)
		{
			sql = "UPDATE GuildList SET EnlistType=3 WHERE ID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->GuildID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		sql = "COMMIT"; //提交事务
		result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	}
	ClientNode* ApplyClient = GetClient(ApplyUin);
	if (ApplyClient)
	{
		if (ResultID)
		{
			NotifyAddToGuildResult(ApplyClient, Client);
			ApplyClient->GuildDuty = 7;
			ApplyClient->GuildID = Client->GuildID;
			memcpy(ApplyClient->GuildName, Client->GuildName, 17);//更新内存
		}
		else
		{
			ResponseStartGame(ApplyClient, "车队队长拒绝你的申请!");
		}
	}



}



void ResponseRemoveMember(ClientNode* Client, UINT DstUin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, DstUin); //DstUin
	Write16(p, 0); //ResultID
	Write16(p, 0); //ReasonLen
	Write32(p, 0); //AddCash
	memset(p, 0, 17);
	p += 17;
	memset(p, 0, 17);
	p += 17;
	Write32(p, 0); //OperationChannelType
	Write32(p, 0); //Contribute

	len = p - buf;
	SendToClient(Client, 15002, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void NotifyRemoveMember(ClientNode* Client, UINT Uin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write32(p, Client->Uin); //DstUin
	memcpy(p, Client->GuildName, 17);
	p += 17;
	memcpy(p, Client->NickName, 17);
	p += 17;
	Write32(p, Client->GuildID); //Guid
	Write32(p, 0); //AddCash
	Client->GuildID = 0;
	Client->GuildDuty = 0;
	memset(Client->GuildName, 0, 17);
	len = p - buf;
	SendToClient(Client, 15202, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestRemoveMember(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT DstUin = Read32(p);
	//int OperationChannelType = Read32(p);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "DELETE FROM GuildInfo  WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, DstUin);
		sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	sql = "UPDATE GuildList SET CurrentMember=CurrentMember-1,EnlistType=2 WHERE ID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->GuildID);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	ResponseRemoveMember(Client, DstUin);
	ClientNode* DstClient = GetClient(DstUin);
	if (DstClient)
	{
		NotifyRemoveMember(DstClient, Uin);
	}



}





void ResponseGuildDetail(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	char* NickName = NULL;
	char* newname = NULL;
	int MemNumber = 0;

	Write32(p, Client->Uin); // Uin
	{						 // GuildDescInfo
		BYTE* pGuildDescInfo = p;
		Write16(pGuildDescInfo, 0); // len

		Write32(pGuildDescInfo, Client->GuildID);					  // GuildID
		memset(pGuildDescInfo, 0, 17);//GuildName[]
		memcpy(pGuildDescInfo, Client->GuildName, 17);
		pGuildDescInfo += 17;
		{													  // LeaderInfo
			BYTE* pLeaderInfo = pGuildDescInfo;
			Write16(pLeaderInfo, 0); // len

			sql = "SELECT GI.Uin,B.NickName FROM GuildInfo GI join BaseInfo B on GI.Uin=B.Uin where GI.Duty=0 and GI.GuildID=?;";
			result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->GuildID);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					Write32(pLeaderInfo, sqlite3_column_int(stmt, 0));						 // Uin
					NickName = (char*)sqlite3_column_text(stmt, 1);
					newname = myutf8trans(NickName);
					if (newname)
					{
						memset(pLeaderInfo, 0, 17);//NickName[]
						memcpy(pLeaderInfo, newname, strlen(newname));
						pLeaderInfo += 17;
						delete[] newname;
						newname = NULL;
					}
					Write16(pLeaderInfo, 0);								 // Duty
					Write8(pLeaderInfo, 1);									 // OnlineFlag
					Write32(pLeaderInfo, 0);								 // LastLogin
					Write32(pLeaderInfo, 0);								 // MemProsperity
					Write32(pLeaderInfo, 0);								 // LastEnlistedTime
					Write8(pLeaderInfo, 1);									 // EnlistFlag
					Write16(pLeaderInfo, 0);								 // WonderLandDuty
					Write32(pLeaderInfo, 0);								 // TotalWlDegree
					Write32(pLeaderInfo, 0);								 // WeeklyWlDegree
					Write32(pLeaderInfo, 0);								 // Donate
					Write32(pLeaderInfo, 0);								 // SeasonZhanxun
					Write32(pLeaderInfo, 0);								 // WeeklyContributeValue
					Write32(pLeaderInfo, 0);								 // WeeklyProsperContributeValue
					Write32(pLeaderInfo, 0);								 // MonthlyProsperContributeValue
					Write32(pLeaderInfo, 0);								 // CommonParas[]
					Write32(pLeaderInfo, 0);								 // TimeJoinedGuild
					Write8(pLeaderInfo, 0);									 // AppliedChampionship


				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;


			len = pLeaderInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		sql = "SELECT RankLevel,Score,Attribute,MaxMember,CurrentMember,TeamAddition,Prosperity,Level FROM GuildList where ID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->GuildID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{

				Write16(pGuildDescInfo, 0);		// NotesLen
				Write16(pGuildDescInfo, 0);		// DescLen 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 0));		// Level
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 1)); // Score 
				Write32(pGuildDescInfo, 0);		// CreateTime
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 2));		// Attribute 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 3));	// MaxMember 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 4));	// CurrentMember
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 5));	// TeamAddition 
				Write16(pGuildDescInfo, 0);		// YesterdayMaxOnline
				Write16(pGuildDescInfo, 0);		// HistoryMaxOnline
				Write32(pGuildDescInfo, 0);		// HistoryMaxOnlineTime
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 6)); // Prosperity
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 7));		// Level

			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;



		{								// GuildEnlistCond
			BYTE* pGuildEnlistCond = pGuildDescInfo;
			Write16(pGuildEnlistCond, 0); // len

			Write32(pGuildEnlistCond, 0); // ProsperityCondition
			Write32(pGuildEnlistCond, 0); // JoinTotalCondition
			Write32(pGuildEnlistCond, 0); // HonorCondition
			Write32(pGuildEnlistCond, 0); // CharmCondition
			Write32(pGuildEnlistCond, 0); // DanceExpCondition
			Write32(pGuildEnlistCond, 0); // SkillPointCondition
			Write32(pGuildEnlistCond, 0); // ExpLevelCondition
			Write32(pGuildEnlistCond, 0); // ApplyExpLevelCondition
			Write8(pGuildEnlistCond, 0);  // EnlistType

			len = pGuildEnlistCond - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		Write8(pGuildDescInfo, 0);		 // NewGuildType
		Write32(pGuildDescInfo, 0); // GuildQQGroup
		{								 // WorkDayActiveTimeSeg
			BYTE* pWorkDayActiveTimeSeg = pGuildDescInfo;
			Write16(pWorkDayActiveTimeSeg, 0); // len

			Write16(pWorkDayActiveTimeSeg, 0); // BeginTimeInt
			Write16(pWorkDayActiveTimeSeg, 0); // EndTimeInt

			len = pWorkDayActiveTimeSeg - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		{ // WeekendActiveTimeSeg
			BYTE* pWeekendActiveTimeSeg = pGuildDescInfo;
			Write16(pWeekendActiveTimeSeg, 0); // len

			Write16(pWeekendActiveTimeSeg, 0); // BeginTimeInt
			Write16(pWeekendActiveTimeSeg, 0); // EndTimeInt

			len = pWeekendActiveTimeSeg - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		Write32(pGuildDescInfo, 0); // LastEnlistTime
		Write8(pGuildDescInfo, 0);	// EnlistNum
		Write32(pGuildDescInfo, 0); // LastModGuildNameTime
		Write32(pGuildDescInfo, 0); // WonderLandID
		Write32(pGuildDescInfo, 0); // UiCurDonate
		Write32(pGuildDescInfo, 0); // LastDayCheerValue
		Write32(pGuildDescInfo, 0); // LastDayCheerCnt
		{							// BorderMatchInfo
			BYTE* pBorderMatchInfo = pGuildDescInfo;
			Write16(pBorderMatchInfo, 0); // len

			Write32(pBorderMatchInfo, 0); // Honor
			Write32(pBorderMatchInfo, 0); // SeasonHonor
			Write32(pBorderMatchInfo, 0); // SeasonZhanxunFirstUin
			Write32(pBorderMatchInfo, 0); // SeasonZhanxun
			Write8(pBorderMatchInfo, 0);  // SeasonZhanxunFirstNickName[]

			len = pBorderMatchInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		{ // CardOtherInfo
			BYTE* pCardOtherInfo = pGuildDescInfo;
			Write16(pCardOtherInfo, 0); // len

			Write32(pCardOtherInfo, 0); // MainZone1
			Write32(pCardOtherInfo, 0); // MainZone2
			Write32(pCardOtherInfo, 0); // MainMode1
			Write32(pCardOtherInfo, 0); // MainMode2
			Write32(pCardOtherInfo, 0); // OtherInterest1
			Write32(pCardOtherInfo, 0); // OtherInterest2

			len = pCardOtherInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}

		len = pGuildDescInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	BYTE* pMemberNum = p;
	Write16(p, 0); // MemberNum
	sql = "SELECT GI.Uin,GI.Duty,GI.MemProsperity,B.NickName FROM GuildInfo GI join BaseInfo B on GI.Uin=B.Uin where GuildID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->GuildID);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			MemNumber++;
			{ // Member
				BYTE* pMember = p;
				Write16(pMember, 0); // len

				Write32(pMember, sqlite3_column_int(stmt, 0));							 // Uin
				NickName = (char*)sqlite3_column_text(stmt, 3);
				newname = myutf8trans(NickName);
				if (newname)
				{
					memset(pMember, 0, 17);//NickName[]
					memcpy(pMember, newname, strlen(newname));
					pMember += 17;
					delete[] newname;
					newname = NULL;
				}
				Write16(pMember, sqlite3_column_int(stmt, 1));								 // Duty
				Write8(pMember, 1);									 // OnlineFlag
				Write32(pMember, 0);								 // LastLogin
				Write32(pMember, sqlite3_column_int(stmt, 2));								 // MemProsperity
				Write32(pMember, 0);								 // LastEnlistedTime
				Write8(pMember, 0);									 // EnlistFlag
				Write16(pMember, 0);								 // WonderLandDuty
				Write32(pMember, 0);								 // TotalWlDegree
				Write32(pMember, 0);								 // WeeklyWlDegree
				Write32(pMember, 0);								 // Donate
				Write32(pMember, 0);								 // SeasonZhanxun
				Write32(pMember, 0);								 // WeeklyContributeValue
				Write32(pMember, 0);								 // WeeklyProsperContributeValue
				Write32(pMember, 0);								 // MonthlyProsperContributeValue
				Write32(pMember, 0);								 // CommonParas[]
				Write32(pMember, 0);								 // TimeJoinedGuild
				Write8(pMember, 0);									 // AppliedChampionship

				len = pMember - p;
				Set16(p, (WORD)len);
				p += len;
			}

		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set16(pMemberNum, MemNumber);

	Write16(p, 0); // LogNum
	{ //Duty
		BYTE* pDuty = p;
		Write16(pDuty, 0); //len

		Write16(pDuty, 0xa3bf); //Dutys 
		{ //AutoPromLimit
			BYTE* pAutoPromLimit = pDuty;
			Write16(pAutoPromLimit, 0); //len

			Write32(pAutoPromLimit, 0); //ScoreLimit
			Write32(pAutoPromLimit, 0); //ProsperityLimit

			len = pAutoPromLimit - pDuty;
			Set16(pDuty, (WORD)len);
			pDuty += len;
		}
		{ //ApplyPromLimit
			BYTE* pApplyPromLimit = pDuty;
			Write16(pApplyPromLimit, 0); //len

			Write32(pApplyPromLimit, 0); //ScoreLimit
			Write32(pApplyPromLimit, 0); //ProsperityLimit

			len = pApplyPromLimit - pDuty;
			Set16(pDuty, (WORD)len);
			pDuty += len;
		}
		Write8(pDuty, 0); //DutyTitle[]

		len = pDuty - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); // ResultID
	Write16(p, 0); // ReasonLen
	Write32(p, 0); // Contribute[]
	Write32(p, 0); // SelfJoinGuildTime
	Write16(p, 0); // SelfApplyDuty
	Write8(p, 0);  // HasAward
	Write32(p, 0); // CurrentOnLineGuildMembers
	Write32(p, 0); // LastWeekProsper

	len = p - buf;
	SendToClient(Client, 15003, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGuildDetail(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT Sort = Read32(p);

	ResponseGuildDetail(Client);
}


void ResponseFindGuild(ClientNode* Client, int GuildID, char* GuildName)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* NickName = NULL;
	char* newname = NULL;
	Write32(p, Client->Uin); //Uin
	{ //GuildDescInfo
		BYTE* pGuildDescInfo = p;
		Write16(pGuildDescInfo, 0); //len

		Write32(pGuildDescInfo, GuildID); //GuildID
		memset(pGuildDescInfo, 0, 17);//GuildName[]
		memcpy(pGuildDescInfo, GuildName, 17);
		pGuildDescInfo += 17;
		{ //LeaderInfo
			BYTE* pLeaderInfo = pGuildDescInfo;
			Write16(pLeaderInfo, 0); //len
			sql = "SELECT GI.Uin,B.NickName FROM GuildInfo GI join BaseInfo B on GI.Uin=B.Uin where GI.Duty=0 and GI.GuildID=?;";
			result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, GuildID);
				if (sqlite3_step(stmt) == SQLITE_ROW)
				{
					Write32(pLeaderInfo, sqlite3_column_int(stmt, 0));						 // Uin
					NickName = (char*)sqlite3_column_text(stmt, 1);
					newname = myutf8trans(NickName);
					if (newname)
					{
						memset(pLeaderInfo, 0, 17);//NickName[]
						memcpy(pLeaderInfo, newname, strlen(newname));
						pLeaderInfo += 17;
						delete[] newname;
						newname = NULL;
					}
					Write16(pLeaderInfo, 0);								 // Duty
					Write8(pLeaderInfo, 1);									 // OnlineFlag
					Write32(pLeaderInfo, 0);								 // LastLogin
					Write32(pLeaderInfo, 0);								 // MemProsperity
					Write32(pLeaderInfo, 0);								 // LastEnlistedTime
					Write8(pLeaderInfo, 1);									 // EnlistFlag
					Write16(pLeaderInfo, 0);								 // WonderLandDuty
					Write32(pLeaderInfo, 0);								 // TotalWlDegree
					Write32(pLeaderInfo, 0);								 // WeeklyWlDegree
					Write32(pLeaderInfo, 0);								 // Donate
					Write32(pLeaderInfo, 0);								 // SeasonZhanxun
					Write32(pLeaderInfo, 0);								 // WeeklyContributeValue
					Write32(pLeaderInfo, 0);								 // WeeklyProsperContributeValue
					Write32(pLeaderInfo, 0);								 // MonthlyProsperContributeValue
					Write32(pLeaderInfo, 0);								 // CommonParas[]
					Write32(pLeaderInfo, 0);								 // TimeJoinedGuild
					Write8(pLeaderInfo, 0);									 // AppliedChampionship


				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;




			len = pLeaderInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		sql = "SELECT RankLevel,Score,Attribute,MaxMember,CurrentMember,TeamAddition,Prosperity,Level FROM GuildList where ID=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, GuildID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{

				Write16(pGuildDescInfo, 0);		// NotesLen 
				Write16(pGuildDescInfo, 0);		// DescLen 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 0));		// Level
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 1)); // Score 
				Write32(pGuildDescInfo, 0);		// CreateTime
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 2));		// Attribute 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 3));	// MaxMember 
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 4));	// CurrentMember
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 5));	// TeamAddition 
				Write16(pGuildDescInfo, 0);		// YesterdayMaxOnline
				Write16(pGuildDescInfo, 0);		// HistoryMaxOnline
				Write32(pGuildDescInfo, 0);		// HistoryMaxOnlineTime
				Write32(pGuildDescInfo, sqlite3_column_int(stmt, 6)); // Prosperity
				Write16(pGuildDescInfo, sqlite3_column_int(stmt, 7));		// Level

			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		{ //GuildEnlistCond
			BYTE* pGuildEnlistCond = pGuildDescInfo;
			Write16(pGuildEnlistCond, 0); //len

			Write32(pGuildEnlistCond, 0); //ProsperityCondition
			Write32(pGuildEnlistCond, 0); //JoinTotalCondition
			Write32(pGuildEnlistCond, 0); //HonorCondition
			Write32(pGuildEnlistCond, 0); //CharmCondition
			Write32(pGuildEnlistCond, 0); //DanceExpCondition
			Write32(pGuildEnlistCond, 0); //SkillPointCondition
			Write32(pGuildEnlistCond, 0); //ExpLevelCondition
			Write32(pGuildEnlistCond, 0); //ApplyExpLevelCondition
			Write8(pGuildEnlistCond, 0); //EnlistType

			len = pGuildEnlistCond - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		Write8(pGuildDescInfo, 0); //NewGuildType
		Write32(pGuildDescInfo, 0); //GuildQQGroup
		{ //WorkDayActiveTimeSeg
			BYTE* pWorkDayActiveTimeSeg = pGuildDescInfo;
			Write16(pWorkDayActiveTimeSeg, 0); //len

			Write16(pWorkDayActiveTimeSeg, 0); //BeginTimeInt
			Write16(pWorkDayActiveTimeSeg, 0); //EndTimeInt

			len = pWorkDayActiveTimeSeg - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		{ //WeekendActiveTimeSeg
			BYTE* pWeekendActiveTimeSeg = pGuildDescInfo;
			Write16(pWeekendActiveTimeSeg, 0); //len

			Write16(pWeekendActiveTimeSeg, 0); //BeginTimeInt
			Write16(pWeekendActiveTimeSeg, 0); //EndTimeInt

			len = pWeekendActiveTimeSeg - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		Write32(pGuildDescInfo, 0); // LastEnlistTime
		Write8(pGuildDescInfo, 0);	// EnlistNum
		Write32(pGuildDescInfo, 0); // LastModGuildNameTime
		Write32(pGuildDescInfo, 0); // WonderLandID
		Write32(pGuildDescInfo, 0); // UiCurDonate
		Write32(pGuildDescInfo, 0); // LastDayCheerValue
		Write32(pGuildDescInfo, 0); // LastDayCheerCnt
		{ //BorderMatchInfo
			BYTE* pBorderMatchInfo = pGuildDescInfo;
			Write16(pBorderMatchInfo, 0); //len

			Write32(pBorderMatchInfo, 0); //Honor
			Write32(pBorderMatchInfo, 0); //SeasonHonor
			Write32(pBorderMatchInfo, 0); //SeasonZhanxunFirstUin
			Write32(pBorderMatchInfo, 0); //SeasonZhanxun
			Write8(pBorderMatchInfo, 0); //SeasonZhanxunFirstNickName[]

			len = pBorderMatchInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}
		{ //CardOtherInfo
			BYTE* pCardOtherInfo = pGuildDescInfo;
			Write16(pCardOtherInfo, 0); //len

			Write32(pCardOtherInfo, 0); //MainZone1
			Write32(pCardOtherInfo, 0); //MainZone2
			Write32(pCardOtherInfo, 0); //MainMode1
			Write32(pCardOtherInfo, 0); //MainMode2
			Write32(pCardOtherInfo, 0); //OtherInterest1
			Write32(pCardOtherInfo, 0); //OtherInterest2

			len = pCardOtherInfo - pGuildDescInfo;
			Set16(pGuildDescInfo, (WORD)len);
			pGuildDescInfo += len;
		}

		len = pGuildDescInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //ResultID
	Write16(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 15009, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestFindGuild(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;
	char GuildName[17] = { 0 };
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	memcpy(GuildName, p, 17);
	p += 17;
	int GuildID = Read32(p);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	if (strcmp(GuildName, "\x00") == 0)
	{
		return;
	}
	else
	{
		char* newGuildname = NULL;
		newGuildname = G2U(GuildName);


		sql = "SELECT ID FROM GuildList where Name=?;";
		result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			if (newGuildname)
			{
				sqlite3_bind_text(stmt, 1, newGuildname, strlen(newGuildname), SQLITE_TRANSIENT);
				delete[] newGuildname;
			}
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				GuildID = sqlite3_column_int(stmt, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}


	ResponseFindGuild(Client, GuildID, GuildName);
}
void NotifyClientUpdateNobleInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	{						 // NobleInfo
		BYTE* pNobleInfo = p;
		Write16(pNobleInfo, 0); // len

		Write32(pNobleInfo, Client->NobleID);	// NobleID
		Write8(pNobleInfo, Client->NobleLevel);		// NobleLevel
		Write32(pNobleInfo, Client->NoblePoint);	// NoblePoint
		Write32(pNobleInfo, -1); // NobleLeftDays

		len = pNobleInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 961, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientUpdateEmperorInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	Write8(p, 0);			 // OpenType
	{						 // EmperorInfo
		BYTE* pEmperorInfo = p;
		Write16(pEmperorInfo, 0); // len

		Write8(pEmperorInfo, Client->EmperorLevel);		// EmperorLevel
		Write32(pEmperorInfo, Client->EmperorPoint);	// EmperorPoint
		Write32(pEmperorInfo, -1); // EmperorLeftDays
		Write8(pEmperorInfo, 10);	// EmperorGrowRate

		len = pEmperorInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // EmperorOtherInfo
		BYTE* pEmperorOtherInfo = p;
		Write16(pEmperorOtherInfo, 0); // len

		Write32(pEmperorOtherInfo, 0); // ExpiredTime
		Write8(pEmperorOtherInfo, 0);  // ShowExpireTips

		len = pEmperorOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 978, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientUpdateLoverVipInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	{						 // LoverVipBaseInfo
		BYTE* pLoverVipBaseInfo = p;
		Write16(pLoverVipBaseInfo, 0); // len

		Write8(pLoverVipBaseInfo, Client->LoverVipLevel);  // LoverVipLevel
		Write32(pLoverVipBaseInfo, Client->LoverVipPoint); // LoverVipPoint
		Write8(pLoverVipBaseInfo, 10);			   // GrowRate

		len = pLoverVipBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // LoverVipOtherInfo
		BYTE* pLoverVipOtherInfo = p;
		Write16(pLoverVipOtherInfo, 0); // len

		Write32(pLoverVipOtherInfo, -1); // LoverVipLeftDays
		Write8(pLoverVipOtherInfo, 0);				   // CanReceiveGift
		Write8(pLoverVipOtherInfo, 0);				   // ShowExpireTips

		len = pLoverVipOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 13800, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientUpdateGuildVipInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	{						 // BaseInfo
		BYTE* pBaseInfo = p;
		Write16(pBaseInfo, 0); // len

		Write8(pBaseInfo, Client->GuildVipLevel);  // GuildVipLevel
		Write32(pBaseInfo, Client->GuildVipPoint); // GuildVipPoint

		len = pBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ // OtherInfo
		BYTE* pOtherInfo = p;
		Write16(pOtherInfo, 0); // len

		Write32(pOtherInfo, -1); // GuildVipLeftDays
		Write8(pOtherInfo, 0);				   // CanReceiveGift

		len = pOtherInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 12031, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyClientUpdatePersonalGardenBaseInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write32(p, Client->Uin); // Uin
	{			   // BaseInfo
		BYTE* pBaseInfo = p;
		Write16(pBaseInfo, 0); // len

		Write8(pBaseInfo, Client->GardenLevel);		  // GardenLevel
		Write32(pBaseInfo, Client->GardenPoint);	  // GardenPoint
		Write8(pBaseInfo, 10);				  // GrowRate
		Write32(pBaseInfo, -1); // GardenExpireTime
		{									  // SimpleInfo
			BYTE* pSimpleInfo = pBaseInfo;
			Write16(pSimpleInfo, 0); // len
			Write32(pSimpleInfo, 0); // WeekPopularity
			Write32(pSimpleInfo, 0); // TotalPopularity
			Write32(pSimpleInfo, 0); // LastUpdatePopularityTime
			Write8(pSimpleInfo, 0);	 // PrivateType
			len = pSimpleInfo - pBaseInfo;
			Set16(pBaseInfo, (WORD)len);
			pBaseInfo += len;
		}

		len = pBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 20301, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void RequestUseItem(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	int ItemID = Read32(p);
	//UINT DstUin = Read32(p);
	//bool AttachDataLen = Read8(p);
	//UCHAR OpType = Read8(p);
	//UINT Para = Read32(p);
	//UCHAR MultiUseFlag = Read8(p);
	//int MultiUseNum = Read32(p);

	if (!isDBtHasItem(Client, ItemID, 1))
	{
		ResponseStartGame(Client, "道具不足请稍候再试!");
		return;
	}
	if (ItemID == 63555)
	{ // 钻皇
		if (Client->EmperorLevel >= 1)
		{
			//成长
			Client->EmperorPoint += 100;
			NotifyClientUpdateEmperorInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET EmperorPoint=EmperorPoint+100 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03钻皇成长值增加100点!");
		}
		else
		{
			//开通
			Client->EmperorLevel++;
			Client->EmperorPoint = 10;
			NotifyClientUpdateEmperorInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET EmperorLevel=1,EmperorPoint=10 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03开通钻皇成功!");
		}
	}
	else if (ItemID == 30450)
	{ // 车队贵族
		if (Client->GuildVipLevel >= 1)
		{
			//成长
			Client->GuildVipPoint += 100;
			NotifyClientUpdateGuildVipInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET GuildVipPoint=GuildVipPoint+100 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03车队贵族成长值增加100点!");

		}
		else
		{
			//开通
			Client->GuildVipLevel++;
			Client->GuildVipPoint = 10;
			NotifyClientUpdateGuildVipInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET GuildVipLevel=1,GuildVipPoint=10 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03开通车队贵族成功!");
		}
	}
	else if (ItemID == 27137)
	{ // 皇权贵族
		if (Client->NobleLevel >= 1)
		{
			//成长
			Client->NoblePoint += 100;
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
			NotifyClientUpdateNobleInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET NobleLevel=?,NoblePoint=NoblePoint+100 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->NobleLevel);
				sqlite3_bind_int(stmt, 2, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03皇族成长值增加100点!");
		}
		else
		{
			//开通
			Client->NobleLevel++;
			Client->NoblePoint = 10;
			NotifyClientUpdateNobleInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET NobleLevel=1,NoblePoint=10 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03开通皇族成功!");
		}
	}
	else if (ItemID == 31964)
	{ // 情侣贵族
		if (Client->LoverVipLevel >= 1)
		{
			//成长
			Client->LoverVipPoint += 100;
			NotifyClientUpdateLoverVipInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET LoverVipPoint=LoverVipPoint+100 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03情侣贵族成长值增加100点!");
		}
		else
		{
			//开通
			Client->LoverVipLevel++;
			Client->LoverVipPoint = 10;
			NotifyClientUpdateLoverVipInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET LoverVipLevel=1,LoverVipPoint=10 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03开通情侣贵族成功!");
		}
	}
	else if (ItemID == 63505)
	{
		if (Client->GardenLevel >= 1)
		{
			Client->GardenPoint += 100;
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
			NotifyClientUpdatePersonalGardenBaseInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET GardenLevel=?,GardenPoint=GardenPoint+100 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->GardenLevel);
				sqlite3_bind_int(stmt, 2, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03后花园成长值增加100点!");
		}
		else
		{
			Client->GardenLevel++;
			Client->GardenPoint = 10;
			NotifyClientUpdatePersonalGardenBaseInfo(Client);
			if (sqlite3_prepare_v2(PlayerDB, "UPDATE Player SET GardenLevel=1,GardenPoint=10 WHERE Uin = ?;", -1, &stmt, NULL) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->Uin);
				sqlite3_step(stmt);
			}
			ResponseStartGame(Client, "/C03开通后花园成功!");
		}
	}
	NotifyUseItemResult2(Client, ItemID, 1);
}
//选择皮肤
NOINLINE void RequestSaveShapeRefitNewJ(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	printf("RequestSaveShapeRefitNew	Hex:%s\n", pMsg);*/

	UCHAR CurRefitItemCount = 0;
	UINT RefitItemID[4]{ 0 };
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT KartItemID = Read32(Body);//切换赛车ID
	UCHAR RefitItemNum = Read8(Body);//外改数量
	for (size_t i = 0; i < RefitItemNum; i++) {
		RefitItemID[i] = Read32(Body);
		if (RefitItemID[i] > 1) {
			++CurRefitItemCount;
		}
	}
	UINT ShapeSuitID = Read32(Body);//切换赛车皮肤ID
	UCHAR LegendSuitLevel = 0;//切换赛车传奇皮肤等级
	UINT LegendSuitLevelChoice = 0;//切换赛车传奇皮肤等级标志
	UINT ShapeLegendSuitID = 0;//切换赛车传奇皮肤ID
	UINT SkinSuitID = 0;
	bool Result = false;
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;

	if (KartItemID < 10020) {
		return;
	}

	//printf("RequestSaveShapeRefitNew ShapeSuitID:%d RefitItemNum:%d\n", ShapeSuitID, RefitItemNum);

	//判断是否有改装数据
	sql = "SELECT KartID  FROM KartRefit WHERE Uin=? AND KartID=?;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
		while (true) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartItemID);
			if (sqlite3_step(stmt) == SQLITE_ROW) {
				unsigned int uKartID = sqlite3_column_int(stmt, 0);
				if (uKartID >= 10020) {
					Result = true;
				}
			}
			break;
		}
	}
	sqlite3_finalize(stmt);
	stmt = nullptr;

	if (Result == false) {
		sql = "INSERT INTO KartRefit(Uin,KartID) VALUES (?,?);";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartItemID);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;
	}

	Result = false;

	//先判断是玩家切换皮肤 还是 外改 
	if (CurRefitItemCount >= 1)
	{//外改数据
		ShapeSuitID = 0;
	}
	else
	{
		//再判断玩家切换的是传奇皮肤还是普通皮肤 还是取消皮肤
		if (MolKartSkin::IsLegendSuit(ShapeSuitID)) {
			LegendSuitLevel = 10;
			ShapeLegendSuitID = ShapeSuitID;
			sql = "SELECT LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
			if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, KartItemID);
				if (sqlite3_step(stmt) == SQLITE_ROW) {
					LegendSuitLevelChoice = sqlite3_column_int(stmt, 0);
					const int LegendShapeLevel = MolKartSkin::GetLegendShapeLevel(LegendSuitLevelChoice);
					if (LegendShapeLevel == 0) {
						LegendSuitLevelChoice = 1920;
						//ShapeSuitID = 118729;
						ShapeSuitID = MolKartSkin::GetLegendShapeID(ShapeSuitID, 10);

					}
					else {
						ShapeSuitID = MolKartSkin::GetLegendShapeID(ShapeSuitID, LegendShapeLevel);
					}

				}
			}
			sqlite3_finalize(stmt);
			stmt = nullptr;
		}
		//判断是否为机甲皮肤
		SkinSuitID = MolKartSkin::GettheMechSkinId(ShapeSuitID);
		if (SkinSuitID > 0) {
			LegendSuitLevel = 5;
			LegendSuitLevelChoice = 32;
			ShapeLegendSuitID = ShapeSuitID;
		}


	}

	//printf("RequestSaveShapeRefitNew ShapeSuitID:%d ShapeLegendSuitID:%d\n", ShapeSuitID, ShapeLegendSuitID);

	Client->KartSkinID = ShapeSuitID;

	//更新赛车数据
	sql = "UPDATE KartRefit SET KartHeadRefitItemID=?,KartTailRefitItemID=?,KartFlankRefitItemID=?,KartTireRefitItemID=?,ShapeSuitID=?,LegendSuitLevel=?,LegendSuitLevelChoice=?,ShapeLegendSuitID=?,SkinSuitID=? WHERE Uin=? AND KartID=?;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, RefitItemID[0]);//车头
		sqlite3_bind_int(stmt, 2, RefitItemID[1]);//尾翼
		sqlite3_bind_int(stmt, 3, RefitItemID[2]);//侧翼
		sqlite3_bind_int(stmt, 4, RefitItemID[3]);//车胎

		sqlite3_bind_int(stmt, 5, ShapeSuitID);//赛车皮肤ID
		sqlite3_bind_int(stmt, 6, LegendSuitLevel);//赛车传奇皮肤等级
		sqlite3_bind_int(stmt, 7, LegendSuitLevelChoice);//赛车传奇皮肤等级标志
		sqlite3_bind_int(stmt, 8, ShapeLegendSuitID);//赛车传奇皮肤ID
		sqlite3_bind_int(stmt, 9, SkinSuitID);//赛车皮肤

		sqlite3_bind_int(stmt, 10, Uin);
		sqlite3_bind_int(stmt, 11, KartItemID);
		sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = nullptr;




	//通知客户端赛车数据
	ResponseSaveShapeRefitNew(Client, KartItemID, ShapeSuitID);
	//通知房间其他人此玩家更换赛车数据
	NotifyChangeSuitItemStatus(Client, ShapeSuitID, KartItemID);


	//ResponseSaveShapeRefitNewMech(Client, KartItemID, ShapeSuitID);

}


void ResponseSaveShapeRefitNew(ClientNode* Client, CONST UINT KartID, CONST UINT ShapeSuitID)
{
	CONST UINT Uin = Client->Uin;
	CONST UINT uKartID = KartID;
	CONST UINT uShapeSuitID = ShapeSuitID;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	bool Result = false;
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;

	sql = "select * from KartRefit where Uin=? and KartID=? limit 0,1;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, uKartID);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Result = true;
		}
	}

	if (Result == false) {
		sqlite3_finalize(stmt);
		stmt = nullptr;
		return;
	}


	//UINT ShapeSuitID = sqlite3_column_int(stmt, 29);
	UCHAR LegendSuitLevel = sqlite3_column_int(stmt, 20);
	UINT LegendSuitLevelChoice = sqlite3_column_int(stmt, 21);
	UINT ShapeLegendSuitID = sqlite3_column_int(stmt, 22);
	UINT SkinSuitID = sqlite3_column_int(stmt, 23);

	//printf("ResponseSaveShapeRefitNew Uin:%d uKartID:%d uShapeSuitID:%d LegendSuitLevel:%d LegendSuitLevelChoice:%d ShapeLegendSuitID:%d\n",
	//	Uin, uKartID, uShapeSuitID, LegendSuitLevel, LegendSuitLevelChoice, ShapeLegendSuitID);
	if (SkinSuitID < 1)
		SkinSuitID = uShapeSuitID;

	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen

	Write32(p, uKartID); //KartItemID
	{ //KartRefitExInfo
		BYTE* pKartRefitExInfo = p;
		Write16(pKartRefitExInfo, 0); //len

		Write8(pKartRefitExInfo, 3); //SpeedRefitStar
		Write8(pKartRefitExInfo, 3); //JetRefitStar
		Write8(pKartRefitExInfo, 3); //SJetRefitStar
		Write8(pKartRefitExInfo, 3); //AccuRefitStar
		Write8(pKartRefitExInfo, 10); //SpeedAddRatio
		Write8(pKartRefitExInfo, 10); //JetAddRatio
		Write8(pKartRefitExInfo, 10); //SJetAddRatio
		Write8(pKartRefitExInfo, 10); //AccuAddRatio

		len = pKartRefitExInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 4); //RefitItemNum

	Write32(p, sqlite3_column_int(stmt, 10)); //RefitItemID[]
	Write32(p, sqlite3_column_int(stmt, 11)); //RefitItemID[]
	Write32(p, sqlite3_column_int(stmt, 12)); //RefitItemID[]
	Write32(p, sqlite3_column_int(stmt, 13)); //RefitItemID[]

	Write32(p, uShapeSuitID); //ShapeSuitID
	{ //RefitClientInfo
		BYTE* pRefitClientInfo = p;
		Write16(pRefitClientInfo, 0); //len

		Write32(pRefitClientInfo, Uin); //Uin
		Write32(pRefitClientInfo, uKartID); //KartId
		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 2)); //RefitCout

		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 3)); //MaxFlags
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 4)); //WWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 5)); //SpeedWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 6)); //JetWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 7)); //SJetWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 8)); //AccuWeight

		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 9)); //ShapeRefitCount
		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 10)); //KartHeadRefitItemID
		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 11)); //KartTailRefitItemID
		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 12)); //KartFlankRefitItemID
		Write32(pRefitClientInfo, sqlite3_column_int(stmt, 13)); //KartTireRefitItemID
		{ //KartRefitExInfo
			BYTE* pKartRefitExInfo = pRefitClientInfo;
			Write16(pKartRefitExInfo, 0); //len

			Write8(pKartRefitExInfo, 3); //SpeedRefitStar
			Write8(pKartRefitExInfo, 3); //JetRefitStar
			Write8(pKartRefitExInfo, 3); //SJetRefitStar
			Write8(pKartRefitExInfo, 3); //AccuRefitStar
			Write8(pKartRefitExInfo, 10); //SpeedAddRatio
			Write8(pKartRefitExInfo, 10); //JetAddRatio
			Write8(pKartRefitExInfo, 10); //SJetAddRatio
			Write8(pKartRefitExInfo, 10); //AccuAddRatio

			len = pKartRefitExInfo - pRefitClientInfo;
			Set16(pRefitClientInfo, (WORD)len);
			pRefitClientInfo += len;
		}
		Write32(pRefitClientInfo, 0); //SecondRefitCount

		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 16)); //Speed2Weight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 17)); //DriftVecWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 18)); //AdditionalZSpeedWeight
		Write16(pRefitClientInfo, sqlite3_column_int(stmt, 15)); //AntiCollisionWeight
		Write16(pRefitClientInfo, 0); //LuckyValue
		Write16(pRefitClientInfo, 0); //RefitLuckyValueMaxWeight

		Write32(pRefitClientInfo, SkinSuitID); //ShapeSuitID
		Write8(pRefitClientInfo, LegendSuitLevel); //LegendSuitLevel
		Write32(pRefitClientInfo, LegendSuitLevelChoice); //LegendSuitLevelChoice
		Write32(pRefitClientInfo, ShapeLegendSuitID); //ShapeLegendSuitID

		len = pRefitClientInfo - p;
		Set16(p, (WORD)len);
		p += len;

	}

	len = p - buf;
	SendToClient(Client, 316, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

	sqlite3_finalize(stmt);
	stmt = nullptr;
}

NOINLINE void RequestSaveShapeRefitNew(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	printf("RequestSaveShapeRefitNew	Hex:%s\n", pMsg);*/
	//std::unique_lock<std::shared_mutex> lock(RefitDataMutex); //在执行写操作前获取独占锁


	UCHAR CurRefitItemCount = 0;
	UINT RefitItemID[4]{ 0 };
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT KartItemID = Read32(Body);//切换赛车ID
	UCHAR RefitItemNum = Read8(Body);//外改数量

	/*{
		auto ServerLogger = spdlog::get("SpeedServer_logger");
		ServerLogger->info("[玩家切换皮肤][Uin:{:d}][赛车ID:{:d}][外改数量:{:d}]", Client->Uin, KartItemID, RefitItemNum);

	}*/
	if (RefitItemNum > 4) {
		return;
	}
	for (size_t i = 0; i < RefitItemNum; i++) {
		RefitItemID[i] = Read32(Body);
		if (RefitItemID[i] > 1) {
			++CurRefitItemCount;
		}
	}
	UINT ShapeSuitID = Read32(Body);//切换赛车皮肤ID
	UCHAR LegendSuitLevel = 0;//切换赛车传奇皮肤等级
	UINT LegendSuitLevelChoice = 0;//切换赛车传奇皮肤等级标志
	UINT ShapeLegendSuitID = 0;//切换赛车传奇皮肤ID
	UINT SkinSuitID = 0;
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;
	bool hasRefitData = false; // 标记是否有改装数据


	/*printf("RequestSaveShapeRefitNew \n");
	myThreadFunction(nullptr);*/


	if (KartItemID < 10020) {
		return;
	}

	sql = "SELECT 1 FROM KartRefit WHERE Uin = ? AND KartID = ?;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL) == SQLITE_OK) {

		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, KartItemID);

		if (sqlite3_step(stmt) == SQLITE_ROW) {
			hasRefitData = true;// 检查是否存在改装数据
		}

		sqlite3_finalize(stmt);
		stmt = nullptr;
	}


	//先判断是玩家切换皮肤 还是 外改 
	if (CurRefitItemCount >= 1) {
		//外改数据
		ShapeSuitID = 0;
	}
	else {
		//再判断玩家切换的是传奇皮肤还是普通皮肤 还是取消皮肤
		if (MolKartSkin::IsLegendSuit(ShapeSuitID)) {
			LegendSuitLevel = 10;
			ShapeLegendSuitID = ShapeSuitID;

			if (hasRefitData) {
				// 准备查询赛车传奇皮肤等级选择的SQL语句
				sql = "SELECT LegendSuitLevelChoice FROM KartRefit WHERE Uin=? AND KartID=?;";
				if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) != SQLITE_OK) {
					sqlite3_finalize(stmt); // 无论查询结果如何，都需要释放stmt资源
					std::cerr << "[RequestSaveShapeRefitNew2]准备查询语句失败: " << sqlite3_errmsg(PlayerDB) << std::endl;
					return;
				}

				// 绑定参数到预编译语句
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, KartItemID);

				// 执行查询并处理结果
				if (sqlite3_step(stmt) == SQLITE_ROW) {
					LegendSuitLevelChoice = sqlite3_column_int(stmt, 0);
					const int LegendShapeLevel = MolKartSkin::GetLegendShapeLevel(LegendSuitLevelChoice);

					// 使用三目运算符同时处理 ShapeSuitID 和 LegendSuitLevelChoice 的更新
					ShapeSuitID = MolKartSkin::GetLegendShapeID(ShapeSuitID, LegendShapeLevel == 0 ? 10 : LegendShapeLevel);
					LegendSuitLevelChoice = LegendShapeLevel == 0 ? 1920 : LegendSuitLevelChoice;
				}

				// 清理资源
				sqlite3_finalize(stmt); // 无论查询结果如何，都需要释放stmt资源
				stmt = nullptr; // 重置指针以供后续使用
			}
			else {

				ShapeSuitID = MolKartSkin::GetLegendShapeID(ShapeSuitID, LegendSuitLevel);
				LegendSuitLevelChoice = 1920;
			}

		}
		/*if (SkinSuitID = MolKartSkin::GettheMechSkinId(ShapeSuitID); SkinSuitID > 0) */
		if (SkinSuitID = MolKartSkin::GettheMechSkinId(ShapeSuitID); SkinSuitID > 0) {
			LegendSuitLevel = 5;
			LegendSuitLevelChoice = 32;
			ShapeLegendSuitID = ShapeSuitID;
		}

	}

	//开始事务
	if (sqlite3_exec(PlayerDB, "BEGIN", NULL, NULL, NULL) == SQLITE_OK) {
		// 根据是否有改装数据进行相应的数据库操作
		if (!hasRefitData) {
			// 不存在改装数据，执行插入操作
			sql = "INSERT INTO KartRefit (Uin,KartID) VALUES (?,?);";
			if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL) == SQLITE_OK) {
				// 绑定需要插入的数据
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, KartItemID);
				sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = nullptr;
		}


		// 准备更新赛车数据的SQL语句
		sql = "UPDATE KartRefit SET KartHeadRefitItemID=?, KartTailRefitItemID=?, KartFlankRefitItemID=?, "
			"KartTireRefitItemID=?, ShapeSuitID=?, LegendSuitLevel=?, LegendSuitLevelChoice=?, "
			"ShapeLegendSuitID=?, SkinSuitID=? WHERE Uin=? AND KartID=?;";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL) == SQLITE_OK) {
			// 绑定参数到预编译语句
			sqlite3_bind_int(stmt, 1, RefitItemID[0]); // 车头
			sqlite3_bind_int(stmt, 2, RefitItemID[1]); // 尾翼
			sqlite3_bind_int(stmt, 3, RefitItemID[2]); // 侧翼
			sqlite3_bind_int(stmt, 4, RefitItemID[3]); // 车胎
			if (KartItemID == 123512 || KartItemID == 126345 || KartItemID == 130538 || KartItemID == 133722)
			{
				/*123512
				126345
				130538
				126345
				133722*/
				sqlite3_bind_int(stmt, 5, SkinSuitID);//赛车皮肤ID
				sqlite3_bind_int(stmt, 6, LegendSuitLevel);//赛车传奇皮肤等级
				sqlite3_bind_int(stmt, 7, LegendSuitLevelChoice);//赛车传奇皮肤等级标志
				sqlite3_bind_int(stmt, 8, ShapeLegendSuitID);//赛车传奇皮肤ID
				sqlite3_bind_int(stmt, 9, SkinSuitID);//赛车皮肤
			}
			else {
				sqlite3_bind_int(stmt, 5, ShapeSuitID);//赛车皮肤ID
				sqlite3_bind_int(stmt, 6, LegendSuitLevel);//赛车传奇皮肤等级
				sqlite3_bind_int(stmt, 7, LegendSuitLevelChoice);//赛车传奇皮肤等级标志
				sqlite3_bind_int(stmt, 8, ShapeLegendSuitID);//赛车传奇皮肤ID
				sqlite3_bind_int(stmt, 9, SkinSuitID);//赛车皮肤
			}


			sqlite3_bind_int(stmt, 10, Uin);
			sqlite3_bind_int(stmt, 11, KartItemID);

			sqlite3_step(stmt);// 执行预编译语句

		}
		sqlite3_finalize(stmt); // 清理预编译语句资源
		stmt = nullptr;

		//提交事务
		sqlite3_exec(PlayerDB, "COMMIT", NULL, NULL, NULL);
	}

	Client->KartSkinID = ShapeSuitID;

	//通知客户端赛车数据
	ResponseSaveShapeRefitNew(Client, KartItemID, ShapeSuitID);
	//通知房间其他人此玩家更换赛车数据
	NotifyChangeSuitItemStatus(Client, ShapeSuitID, KartItemID);

}

void NotifyChangeSuitItemStatus(ClientNode* Client, CONST UINT ShapeSuitID, CONST UINT KartID)
{
	UINT Uin = Client->Uin;
	UINT uShapeSuitID = ShapeSuitID;
	UINT uKartID = KartID;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	RoomNode* PlayerRoom = GetRoom(Client->RoomID);
	if (PlayerRoom == nullptr) {
		return;
	}


	bool Result = false;
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;

	sql = "select * from KartRefit where Uin=? and KartID=? limit 0,1;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, uKartID);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			Result = true;
		}
	}

	if (Result == false) {
		sqlite3_finalize(stmt);
		stmt = nullptr;
		return;
	}

	//printf("NotifyChangeSuitItemStatus	Uin:%d ShapeSuitID:%d KartID:%d \n", Uin, uShapeSuitID, uKartID);


	UINT ItemID = 0;
	UINT OtherAttribute = 0;
	UINT SkinSuitID = sqlite3_column_int(stmt, 23);
	if (SkinSuitID < 1)
		SkinSuitID = uShapeSuitID;

	if (ShapeSuitID > 1) {
		if (ShapeSuitID == 123513)
		{
			ItemID = 123238; //ShapeSuitID
			OtherAttribute = 0x58000000;
		}
		/*if (KartItemID == 123512 || KartItemID == 126355 || KartItemID == 130539 || KartItemID == 133683 || KartItemID == 133723)*/
		else if (ShapeSuitID == 126355) { ItemID = 127437;  OtherAttribute = 0x58000000; }
		else if (ShapeSuitID == 130539) { ItemID = 130800;  OtherAttribute = 0x58000000; }
		else if (ShapeSuitID == 133683) { ItemID = 133686;  OtherAttribute = 0x58000000; }
		else if (ShapeSuitID == 133723) { ItemID = 133726;  OtherAttribute = 0x58000000; }
		else
		{
			ItemID = ShapeSuitID; //ShapeSuitID
			OtherAttribute = 0x58000000;
		}

	}
	else {

		ItemID = uKartID;
		OtherAttribute = 0x50000000;
	}

	Write32(p, Uin);
	Write16(p, 1);
	for (size_t i = 0; i < 1; i++)
	{

		BYTE* pItemStatus = p;
		Write16(pItemStatus, 0); //len

		Write32(pItemStatus, ItemID);//ItemID
		Write32(pItemStatus, 1); //ItemNum
		Write32(pItemStatus, -1); //AvailPeriod
		Write8(pItemStatus, 1); //Status
		Write32(pItemStatus, (DWORD)time(nullptr)); //ObtainTime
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
		//Write16(pKartRefitInfo, 0); //len

		//Write32(pKartRefitInfo, Uin); //Uin
		//Write32(pKartRefitInfo, uKartID); //KartId
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 2)); //RefitCout
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 3)); //MaxFlags
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 4)); //WWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 5)); //SpeedWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 6)); //JetWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 7)); //SJetWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 8)); //AccuWeight
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 9)); //ShapeRefitCount
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 10)); //KartHeadRefitItemID
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 11)); //KartTailRefitItemID
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 12)); //KartFlankRefitItemID
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 13)); //KartTireRefitItemID
		//Write32(pKartRefitInfo, 0); //SecondRefitCount
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 17)); //Speed2Weight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 18)); //DriftVecWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 19)); //AdditionalZSpeedWeight
		//Write16(pKartRefitInfo, sqlite3_column_int(stmt, 16)); //AntiCollisionWeight
		//Write16(pKartRefitInfo, 0); //LuckyValue
		//Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 19)); //ShapeSuitID
		//Write8(pKartRefitInfo, sqlite3_column_int(stmt, 20)); //LegendSuitLevel
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 21)); //LegendSuitLevelChoice
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 22)); //ShapeLegendSuitID
		//Write32(pKartRefitInfo, sqlite3_column_int(stmt, 23)); //ShapeLegendSuitID
		Write16(pKartRefitInfo, 0);						// len
		Write32(pKartRefitInfo, Uin);					// Uin
		Write32(pKartRefitInfo, uKartID);				// KartId
		Write32(pKartRefitInfo, 99);					// RefitCout
		Write16(pKartRefitInfo, 0);						// MaxFlags
		Write16(pKartRefitInfo, 0);						// WWeight
		Write16(pKartRefitInfo, 0);						// SpeedWeight
		Write16(pKartRefitInfo, 0);						// JetWeight
		Write16(pKartRefitInfo, 0);						// SJetWeight
		Write16(pKartRefitInfo, 0);						// AccuWeight
		Write32(pKartRefitInfo, 0);						// ShapeRefitCount
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 10));	// KartHeadRefitItemID
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 11));	// KartTailRefitItemID
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 12));	// KartFlankRefitItemID
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 13));	// KartTireRefitItemID
		Write32(pKartRefitInfo, 0);						// SecondRefitCount
		Write16(pKartRefitInfo, 0);						// Speed2Weight
		Write16(pKartRefitInfo, 0);						// DriftVecWeight
		Write16(pKartRefitInfo, 0);						// AdditionalZSpeedWeight
		Write16(pKartRefitInfo, 0);						// AntiCollisionWeight
		Write16(pKartRefitInfo, 0);						// LuckyValue
		Write16(pKartRefitInfo, 0);						// RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 14));			// ShapeSuitID
		Write8(pKartRefitInfo, sqlite3_column_int(stmt, 20));		// LegendSuitLevel
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 21)); // LegendSuitLevelChoice
		Write32(pKartRefitInfo, sqlite3_column_int(stmt, 22));		// ShapeLegendSuitID
		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	sqlite3_finalize(stmt);
	stmt = nullptr;


	Write8(p, 0); //ChangeType
	Write8(p, 0); //EquipNiChangItemNum

	len = p - buf;

	for (char i = 0; i < 6; i++) {
		auto& RoomPlayer = PlayerRoom->Player[i];
		if (RoomPlayer && RoomPlayer != Client) {

			SendToClient(RoomPlayer, 527, buf, len, RoomPlayer->RoomID, FE_ROOM, RoomPlayer->ConnID, Notify);
		}
	}

}
void RequestShapeLegendOperate_old(ClientNode* Client, BYTE* Body, size_t BodyLen) {//皮肤进阶
	BYTE* buf = new BYTE[8192]; if (!buf) { return; }; BYTE* p = buf; size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UCHAR OpType = Read8(Body);
	int ShapeID = Read32(Body);
	UCHAR ShapeLevel = Read8(Body);
	int NewShowChoice = Read32(Body);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int KartID = 0;
	int SkinLevel = 0;
	int lantuid = 0;
	int nengyuanid = 0;
	YAML::Node Level;
	ItemInfo Items[1]{};
	std::string Reason = "";

	if (ShapeID == 127359) {
		KartID = 12720;
		lantuid = 126538;
		nengyuanid = 126540;
		Level = YAML::LoadFile(".\\KartSkin\\127359.yml");
	}
	else if (ShapeID == 120246) {
		KartID = 74362;
		lantuid = 116759;
		nengyuanid = 116761;
		Level = YAML::LoadFile(".\\KartSkin\\120246.yml");
	}
	else if (ShapeID == 127360) {
		KartID = 90945;
		lantuid = 127350;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\127360.yml");
	}
	else if (ShapeID == 132203) {
		KartID = 70047;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\132203.yml");
	}
	else if (ShapeID == 136715) {
		KartID = 11376;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\136715.yml");
	}
	else if (ShapeID == 130539) {
		KartID = 130538;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\130539.yml");
	}
	else if (ShapeID == 126355) {
		KartID = 126345;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\126355.yml");
	}
	else if (ShapeID == 133683) {
		KartID = 126345;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\133683.yml");
	}
	else if (ShapeID == 123513) {
		KartID = 123512;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\123513.yml");
	}
	else if (ShapeID == 133723) {
		KartID = 133722;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\133723.yml");
	}
	if (OpType == 1) {
		if (PlayerDB_GetItemNum(Uin, lantuid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["lantu"].as<int>() && PlayerDB_GetItemNum(Uin, nengyuanid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>()) { //PlayerDB_GetItemNum(Uin, nengyuanid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>() ||
			/*Reason = "/C01骚年材料不足！！!";
			ResponseSystemMSG(Client, Reason.c_str());*/
			ResponseStartGame(Client, "升级失败 材料不足!");
			return;
			ShapeLevel = 0;

		}
		else {

			PlayerDB_Reduce(Uin, lantuid, Level["ShapeSuitLevel"][ShapeLevel - 1]["lantu"].as<int>());

			Items[0].ItemID = lantuid;
			Items[0].ItemNum = PlayerDB_GetItemNum(Uin, lantuid);
			Items[0].AvailPeriod = 0;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;
			NotifyClientAddItem(Client, 1, Items);

			PlayerDB_Reduce(Uin, nengyuanid, Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>());
			Items[0].ItemID = nengyuanid;
			Items[0].ItemNum = PlayerDB_GetItemNum(Uin, nengyuanid);
			Items[0].AvailPeriod = 0;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;
			NotifyClientAddItem(Client, 1, Items);

			if (ShapeLevel == 1) {
				PlayerDB_AddItem(Client, Uin, ShapeID, 1, -1, false);
				Items[0].ItemID = ShapeID;
				Items[0].ItemNum = 1;
				Items[0].AvailPeriod = -1;
				Items[0].ObtainTime = Time;
				Items[0].Status = 0;
				Items[0].OtherAttribute = 0;
				Items[0].ItemType = 0;

				NotifyLoginMoreInfo(Client, 1, Items, false);
				NotifyClientAddItem(Client, 1, Items);

			}
			sql = "UPDATE KartRefit SET LegendSuitLevel=? WHERE Uin=? and KartID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, ShapeLevel);
				sqlite3_bind_int(stmt, 2, Uin);
				sqlite3_bind_int(stmt, 3, KartID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		/*if (ShapeLevel == 1) {
			PlayerDB_AddItem(Uin, ShapeID, 1, -1, false);
			Items[0].ItemID = ShapeID;
			Items[0].ItemNum = 1;
			Items[0].AvailPeriod = -1;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;

			NotifyLoginMoreInfo(Client, 1, Items, false);
			NotifyClientAddItem(Client, 1, Items);

		}
		sql = "UPDATE KartRefit SET LegendSuitLevel=? WHERE Uin=? and KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, ShapeLevel);
			sqlite3_bind_int(stmt, 2, Uin);
			sqlite3_bind_int(stmt, 3, KartID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;*/
	}
	//更换形态
	if (OpType == 2) {
		/*Z_DEBUG("皮肤id % d\n", ShapeID);
		Z_DEBUG("车id % d\n", KartID);
		Z_DEBUG("传奇选择 % d\n", NewShowChoice);*/
		if (KartID == 130538 && ShapeID == 130539) {//奥莉娜
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 126345 && ShapeID == 126355) {//大河
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 14) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 30) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 126345 && ShapeID == 133683) {//烟雨
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 133722 && ShapeID == 133723) {//哈雷特
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 123512 && ShapeID == 123513) {//猴子
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 14) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 30) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else {
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 4) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 16) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 48) {
				SkinLevel = 5;
			}
			else if (NewShowChoice == 112) {
				SkinLevel = 6;
			}
			else if (NewShowChoice == 128) {
				SkinLevel = 7;
			}
			else if (NewShowChoice == 384) {
				SkinLevel = 8;
			}
			else if (NewShowChoice == 896) {
				SkinLevel = 9;
			}
			else {
				SkinLevel = 10;
			}
		}

		sql = "UPDATE KartRefit SET ShapeSuitID=?,LegendSuitLevelChoice=?,ShapeLegendSuitID=? WHERE Uin=? and KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>());
			sqlite3_bind_int(stmt, 2, NewShowChoice);
			sqlite3_bind_int(stmt, 3, ShapeID);
			sqlite3_bind_int(stmt, 4, Uin);
			sqlite3_bind_int(stmt, 5, KartID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		sql = "SELECT LegendSuitLevel  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				ShapeLevel = sqlite3_column_int(stmt, 0);
			}

		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		//皮肤切换处理2.0
		if (Client->KartID == KartID) {
			ItemStatus* aItemStatus = (ItemStatus*)malloc(sizeof(ItemStatus) * 2);

			if (ShapeID != 0) {
				//不为0则为切皮肤
				//切为无s标志的皮肤车
				aItemStatus[0].ItemID = KartID;
				aItemStatus[0].NewStatus = 0;
				aItemStatus[1].ItemID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				aItemStatus[1].NewStatus = 1;
				Client->SkinID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				Client->OrgKartId = KartID;
				ClientNode* temp = GetClient(Client->Uin);
				temp->SkinID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				temp->OrgKartId = KartID;
			}
			else {
				//为0则为切原车
				aItemStatus[0].ItemID = KartID;
				aItemStatus[0].NewStatus = 0;
				aItemStatus[1].ItemID = Client->SkinID;
				aItemStatus[1].NewStatus = 1;
				//Client->SkinID = 0;
				Client->OrgKartId = 10020;
				ClientNode* temp = GetClient(Client->Uin);
				//temp->SkinID = 0;
				//temp->OrgKartId = 0;
			}




			RoomNode* Room = GetRoom(Client->RoomID);
			if (!Room)
			{
				// NotifyChangeItemStatus(Client, Client->Uin, 2, aItemStatus);
			}
			else
			{
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient && RoomClient != Client) {
						NotifyChangeItemStatus2(RoomClient, Client->Uin, 2, aItemStatus);
						if (ShapeID != 0) {
							//切回带皮肤带s标的原车
							aItemStatus[0].ItemID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
							aItemStatus[0].NewStatus = 0;
							aItemStatus[1].ItemID = KartID;
							aItemStatus[1].NewStatus = 1;
						}
						else {
							aItemStatus[0].ItemID = Client->SkinID;
							aItemStatus[0].NewStatus = 0;
							aItemStatus[1].ItemID = KartID;
							aItemStatus[1].NewStatus = 1;
							Client->SkinID = 0;
							Client->OrgKartId = 0;
							ClientNode* temp = GetClient(Client->Uin);
							temp->SkinID = 0;
							temp->OrgKartId = 0;
						}
						NotifyChangeItemStatus2(RoomClient, Client->Uin, 2, aItemStatus);

					}

				}
			}
		}
		// 到这里皮肤就处理完了
	}



	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write8(p, OpType); //OpType
	Write16(p, 10); //ShapeNum 用户皮肤等级
	//for (size_t i = 0; i < 0; i++)
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 120246); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 74362);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 127359); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 12720);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 127360); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 90945);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 132203); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 70047);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 136715); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 11376);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 133683); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 126345);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 126355); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 126345);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 130539); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 130538);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 133723); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 133722);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 123513); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 123512);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, ShapeID); //ShapeID外形ID
	Write8(p, ShapeLevel); //ShapeLevel


	//特殊段落(写法草懒得优化)
	if (OpType == 2) {
		Write8(p, 1); //HasRefit
		{
			BYTE* pRefitClientInfo = p;
			Write16(pRefitClientInfo, 0); //len

			Write32(pRefitClientInfo, Uin); //Uin
			Write32(pRefitClientInfo, KartID); //KartId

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

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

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
			Write32(pRefitClientInfo, Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>()); //ShapeSuitID
			Write8(pRefitClientInfo, ShapeLevel); //LegendSuitLevel
			Write32(pRefitClientInfo, NewShowChoice); //LegendSuitLevelChoice
			Write32(pRefitClientInfo, ShapeID); //ShapeLegendSuitID.

			len = pRefitClientInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	else {
		Write8(p, 2); //HasRefit

		for (size_t i = 0; i < 2; i++)
		{//RefitClientInfo
			if (i == 1) {
				KartID = 12720;
			}
			else {
				KartID = 74362;
			}
			BYTE* pRefitClientInfo = p;
			Write16(pRefitClientInfo, 0); //len

			Write32(pRefitClientInfo, Uin); //Uin
			Write32(pRefitClientInfo, KartID); //KartId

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

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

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
			Write32(pRefitClientInfo, 0); //ShapeSuitID
			Write8(pRefitClientInfo, 0); //LegendSuitLevel
			Write32(pRefitClientInfo, 0); //LegendSuitLevelChoice
			Write32(pRefitClientInfo, 0); //ShapeLegendSuitID.

			len = pRefitClientInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}




	Write32(p, NewShowChoice); //NewShowChoice
	Write32(p, 0); //DirectMaxLevelShapeID 直接最大级别形状ID
	Write32(p, 0); //DirectMaxShapePreLevel 直接最大形状预级别

	len = p - buf;
	SendToClient(Client, 319, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}

void RequestShapeLegendOperate(ClientNode* Client, BYTE* Body, size_t BodyLen) {//皮肤进阶
	BYTE* buf = new BYTE[8192]; if (!buf) { return; }; BYTE* p = buf; size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UCHAR OpType = Read8(Body);
	int ShapeID = Read32(Body);
	UCHAR ShapeLevel = Read8(Body);
	int NewShowChoice = Read32(Body);
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int KartID = 0;
	int SkinLevel = 0;
	int lantuid = 0;
	int nengyuanid = 0;
	YAML::Node Level;
	ItemInfo Items[1]{};
	std::string Reason = "";

	if (ShapeID == 127359) {
		KartID = 12720;
		lantuid = 126538;
		nengyuanid = 126540;
		Level = YAML::LoadFile(".\\KartSkin\\127359.yml");
	}
	else if (ShapeID == 120246) {
		KartID = 74362;
		lantuid = 116759;
		nengyuanid = 116761;
		Level = YAML::LoadFile(".\\KartSkin\\120246.yml");
	}
	else if (ShapeID == 127360) {
		KartID = 90945;
		lantuid = 127350;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\127360.yml");
	}
	else if (ShapeID == 132203) {
		KartID = 70047;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\132203.yml");
	}
	else if (ShapeID == 136715) {
		KartID = 11376;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\136715.yml");
	}
	else if (ShapeID == 130539) {
		KartID = 130538;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\130539.yml");
	}
	else if (ShapeID == 126355) {
		KartID = 126345;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\126355.yml");
	}
	else if (ShapeID == 133683) {
		KartID = 126345;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\133683.yml");
	}
	else if (ShapeID == 123513) {
		KartID = 123512;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\123513.yml");
	}
	else if (ShapeID == 133723) {
		KartID = 133722;
		lantuid = 136709;
		nengyuanid = 127353;
		Level = YAML::LoadFile(".\\KartSkin\\133723.yml");
	}
	if (OpType == 1) {
		if (PlayerDB_GetItemNum(Uin, lantuid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["lantu"].as<int>() && PlayerDB_GetItemNum(Uin, nengyuanid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>()) { //PlayerDB_GetItemNum(Uin, nengyuanid) < Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>() ||
			/*Reason = "/C01骚年材料不足！！!";
			ResponseSystemMSG(Client, Reason.c_str());*/
			ResponseStartGame(Client, "升级失败 材料不足!");
			return;
			ShapeLevel = 0;

		}
		else {

			PlayerDB_Reduce(Uin, lantuid, Level["ShapeSuitLevel"][ShapeLevel - 1]["lantu"].as<int>());

			Items[0].ItemID = lantuid;
			Items[0].ItemNum = PlayerDB_GetItemNum(Uin, lantuid);
			Items[0].AvailPeriod = 0;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;
			NotifyClientAddItem(Client, 1, Items);

			PlayerDB_Reduce(Uin, nengyuanid, Level["ShapeSuitLevel"][ShapeLevel - 1]["nengyuan"].as<int>());
			Items[0].ItemID = nengyuanid;
			Items[0].ItemNum = PlayerDB_GetItemNum(Uin, nengyuanid);
			Items[0].AvailPeriod = 0;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;
			NotifyClientAddItem(Client, 1, Items);

			if (ShapeLevel == 1) {
				PlayerDB_AddItem(Client, Uin, ShapeID, 1, -1, false);
				Items[0].ItemID = ShapeID;
				Items[0].ItemNum = 1;
				Items[0].AvailPeriod = -1;
				Items[0].ObtainTime = Time;
				Items[0].Status = 0;
				Items[0].OtherAttribute = 0;
				Items[0].ItemType = 0;

				NotifyLoginMoreInfo(Client, 1, Items, false);
				NotifyClientAddItem(Client, 1, Items);

			}
			sql = "UPDATE KartRefit SET LegendSuitLevel=? WHERE Uin=? and KartID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, ShapeLevel);
				sqlite3_bind_int(stmt, 2, Uin);
				sqlite3_bind_int(stmt, 3, KartID);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
		/*if (ShapeLevel == 1) {
			PlayerDB_AddItem(Uin, ShapeID, 1, -1, false);
			Items[0].ItemID = ShapeID;
			Items[0].ItemNum = 1;
			Items[0].AvailPeriod = -1;
			Items[0].ObtainTime = Time;
			Items[0].Status = 0;
			Items[0].OtherAttribute = 0;
			Items[0].ItemType = 0;

			NotifyLoginMoreInfo(Client, 1, Items, false);
			NotifyClientAddItem(Client, 1, Items);

		}
		sql = "UPDATE KartRefit SET LegendSuitLevel=? WHERE Uin=? and KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, ShapeLevel);
			sqlite3_bind_int(stmt, 2, Uin);
			sqlite3_bind_int(stmt, 3, KartID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;*/
	}
	//更换形态
	if (OpType == 2) {
		/*Z_DEBUG("皮肤id % d\n", ShapeID);
		Z_DEBUG("车id % d\n", KartID);
		Z_DEBUG("传奇选择 % d\n", NewShowChoice);*/
		if (KartID == 130538 && ShapeID == 130539) {//奥莉娜
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 126345 && ShapeID == 126355) {//大河
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 14) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 30) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 126345 && ShapeID == 133683) {//烟雨
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 133722 && ShapeID == 133723) {//哈雷特
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 24) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else if (KartID == 123512 && ShapeID == 123513) {//猴子
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 6) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 14) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 30) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 32) {
				SkinLevel = 5;
			}
		}
		else {
			if (NewShowChoice == 2) {
				SkinLevel = 1;
			}
			else if (NewShowChoice == 4) {
				SkinLevel = 2;
			}
			else if (NewShowChoice == 8) {
				SkinLevel = 3;
			}
			else if (NewShowChoice == 16) {
				SkinLevel = 4;
			}
			else if (NewShowChoice == 48) {
				SkinLevel = 5;
			}
			else if (NewShowChoice == 112) {
				SkinLevel = 6;
			}
			else if (NewShowChoice == 128) {
				SkinLevel = 7;
			}
			else if (NewShowChoice == 384) {
				SkinLevel = 8;
			}
			else if (NewShowChoice == 896) {
				SkinLevel = 9;
			}
			else {
				SkinLevel = 10;
			}
		}

		sql = "UPDATE KartRefit SET ShapeSuitID=?,LegendSuitLevelChoice=?,ShapeLegendSuitID=? WHERE Uin=? and KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>());
			sqlite3_bind_int(stmt, 2, NewShowChoice);
			sqlite3_bind_int(stmt, 3, ShapeID);
			sqlite3_bind_int(stmt, 4, Uin);
			sqlite3_bind_int(stmt, 5, KartID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		sql = "SELECT LegendSuitLevel  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, KartID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				ShapeLevel = sqlite3_column_int(stmt, 0);
			}

		}
		sqlite3_finalize(stmt);
		stmt = NULL;


		//皮肤切换处理2.0
		if (Client->KartID == KartID) {
			ItemStatus* aItemStatus = (ItemStatus*)malloc(sizeof(ItemStatus) * 2);

			if (ShapeID != 0) {
				//不为0则为切皮肤
				//切为无s标志的皮肤车
				aItemStatus[0].ItemID = KartID;
				aItemStatus[0].NewStatus = 0;
				aItemStatus[1].ItemID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				aItemStatus[1].NewStatus = 1;
				Client->SkinID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				Client->OrgKartId = KartID;
				ClientNode* temp = GetClient(Client->Uin);
				temp->SkinID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
				temp->OrgKartId = KartID;
			}
			else {
				//为0则为切原车
				aItemStatus[0].ItemID = KartID;
				aItemStatus[0].NewStatus = 0;
				aItemStatus[1].ItemID = Client->SkinID;
				aItemStatus[1].NewStatus = 1;
				//Client->SkinID = 0;
				Client->OrgKartId = 10020;
				ClientNode* temp = GetClient(Client->Uin);
				//temp->SkinID = 0;
				//temp->OrgKartId = 0;
			}




			RoomNode* Room = GetRoom(Client->RoomID);
			if (!Room)
			{
				// NotifyChangeItemStatus(Client, Client->Uin, 2, aItemStatus);
			}
			else
			{
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient && RoomClient != Client) {
						NotifyChangeItemStatus2(RoomClient, Client->Uin, 2, aItemStatus);
						if (ShapeID != 0) {
							//切回带皮肤带s标的原车
							aItemStatus[0].ItemID = Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>();
							aItemStatus[0].NewStatus = 0;
							aItemStatus[1].ItemID = KartID;
							aItemStatus[1].NewStatus = 1;
						}
						else {
							aItemStatus[0].ItemID = Client->SkinID;
							aItemStatus[0].NewStatus = 0;
							aItemStatus[1].ItemID = KartID;
							aItemStatus[1].NewStatus = 1;
							Client->SkinID = 0;
							Client->OrgKartId = 0;
							ClientNode* temp = GetClient(Client->Uin);
							temp->SkinID = 0;
							temp->OrgKartId = 0;
						}
						NotifyChangeItemStatus2(RoomClient, Client->Uin, 2, aItemStatus);

					}

				}
			}
		}
		// 到这里皮肤就处理完了
	}



	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen
	Write8(p, OpType); //OpType
	Write16(p, 10); //ShapeNum 用户皮肤等级
	//for (size_t i = 0; i < 0; i++)
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 120246); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 74362);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 127359); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 12720);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 127360); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 90945);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 132203); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 70047);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 136715); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 11376);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 133683); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 126345);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 126355); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 126345);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 130539); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 130538);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 133723); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 133722);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //ShapeInfo
		BYTE* pShapeInfo = p;
		Write16(pShapeInfo, 0); //len
		Write32(pShapeInfo, 123513); //ShapeID
		sql = "SELECT LegendSuitLevel,LegendSuitLevelChoice  FROM KartRefit WHERE Uin=? AND KartID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, 123512);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				Write8(pShapeInfo, sqlite3_column_int(stmt, 0)); //ShapeLevel
				Write32(pShapeInfo, sqlite3_column_int(stmt, 1));
			}
			else {
				Write8(pShapeInfo, 0); //ShapeLevel
				Write32(pShapeInfo, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		len = pShapeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, ShapeID); //ShapeID外形ID
	Write8(p, ShapeLevel); //ShapeLevel


	//特殊段落(写法草懒得优化)
	if (OpType == 2) {
		Write8(p, 1); //HasRefit
		{
			BYTE* pRefitClientInfo = p;
			Write16(pRefitClientInfo, 0); //len

			Write32(pRefitClientInfo, Uin); //Uin
			Write32(pRefitClientInfo, KartID); //KartId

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

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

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
			Write32(pRefitClientInfo, Level["ShapeSuitLevel"][SkinLevel - 1]["SuitID"].as<int>()); //ShapeSuitID
			Write8(pRefitClientInfo, ShapeLevel); //LegendSuitLevel
			Write32(pRefitClientInfo, NewShowChoice); //LegendSuitLevelChoice
			Write32(pRefitClientInfo, ShapeID); //ShapeLegendSuitID.

			len = pRefitClientInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}
	else {
		Write8(p, 2); //HasRefit

		for (size_t i = 0; i < 2; i++)
		{//RefitClientInfo
			if (i == 1) {
				KartID = 12720;
			}
			else {
				KartID = 74362;
			}
			BYTE* pRefitClientInfo = p;
			Write16(pRefitClientInfo, 0); //len

			Write32(pRefitClientInfo, Uin); //Uin
			Write32(pRefitClientInfo, KartID); //KartId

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

				Write8(pKartRefitExInfo, 3); //SpeedRefitStar
				Write8(pKartRefitExInfo, 3); //JetRefitStar
				Write8(pKartRefitExInfo, 3); //SJetRefitStar
				Write8(pKartRefitExInfo, 3); //AccuRefitStar
				Write8(pKartRefitExInfo, 10); //SpeedAddRatio
				Write8(pKartRefitExInfo, 10); //JetAddRatio
				Write8(pKartRefitExInfo, 10); //SJetAddRatio
				Write8(pKartRefitExInfo, 10); //AccuAddRatio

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
			Write32(pRefitClientInfo, 0); //ShapeSuitID
			Write8(pRefitClientInfo, 0); //LegendSuitLevel
			Write32(pRefitClientInfo, 0); //LegendSuitLevelChoice
			Write32(pRefitClientInfo, 0); //ShapeLegendSuitID.

			len = pRefitClientInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
	}




	Write32(p, NewShowChoice); //NewShowChoice
	Write32(p, 0); //DirectMaxLevelShapeID 直接最大级别形状ID
	Write32(p, 0); //DirectMaxShapePreLevel 直接最大形状预级别

	len = p - buf;
	SendToClient(Client, 319, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}


NOINLINE void Request_Beta87_ReqSelfHeadAndHeadShokInfo(ClientNode* Client, BYTE* Body)
{
	Body += 39;
	double readValue = ReadValue(Body);
	double intValue = 0;
	bool isQQhead = Client->SetUseQQHead == 0 ? true : false;
	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	//Head
	WriteRequestHead(p, Client->Uin);
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		{

			BYTE* pData = WriteBodyHead(pBody, readValue);
			{//STHandInfo				
				BYTE* pSTHandInfoLen = WriteLenValueStart(pData);
				BYTE* pSTHandInfo = pData;

				WriteTextValue(pSTHandInfo, "Uin", Client->Uin);
				WriteText(pSTHandInfo, "ActiveHeadIdList", 16);
				WriteLenValue(pSTHandInfo, 0);
				WriteText(pSTHandInfo, "EquipBackPlateId", 16);
				{//装备
					BYTE* pEquipBackPlateInfolen = WriteLenValueStart(pSTHandInfo);
					BYTE* pEquipBackPlateInfo = pSTHandInfo;

					WriteTextValue(pEquipBackPlateInfo, "Id", Client->EquipBackPlateId);
					WriteTextValue(pEquipBackPlateInfo, "LastActiveTime", -1);
					WriteTextValue(pEquipBackPlateInfo, "ExpirationTime", -1);

					WriteLenValueEnd(pSTHandInfo, pEquipBackPlateInfo, pEquipBackPlateInfolen);
				}

				if (isQQhead == true) {
					WriteText(pSTHandInfo, "QQHeadUrlInfo", 13);
					BYTE* pQQHeadUrlInfoLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pQQHeadUrlInfo = pSTHandInfo;
					{
						WriteKeyValue(pQQHeadUrlInfo, 0, Client->Uin);
						WriteTextValue(pQQHeadUrlInfo, "FaceFlag", 60);
						WriteTextValue(pQQHeadUrlInfo, "SysID", 0);
						WriteTextValue(pQQHeadUrlInfo, "FaceType", 1);
						WriteText(pQQHeadUrlInfo, "URL");
						WriteText(pQQHeadUrlInfo, Client->QQHeadUrl, 105);
						WriteTextValue(pQQHeadUrlInfo, "TimeStamp", (DWORD)time(nullptr));
					}

					WriteLenValueEnd(pSTHandInfo, pQQHeadUrlInfo, pQQHeadUrlInfoLen);
					WriteTextValue(pSTHandInfo, "UseQQHead", 1);
				}
				else {
					WriteText(pSTHandInfo, "QQHeadUrlInfo");
					WriteLenValue(pSTHandInfo, 0);
					WriteTextValue(pSTHandInfo, "UseQQHead", 0);
				}
				WriteText(pSTHandInfo, "EquipHeadId");
				{//EquipHeadInfo 装备头像信息
					BYTE* pEquipHeadInfolen = WriteLenValueStart(pSTHandInfo);
					BYTE* pEquipHeadInfo = pSTHandInfo;

					WriteKeyValue(pEquipHeadInfo, 3, Client->SetUseQQHead);
					WriteKeyValue(pEquipHeadInfo, 4, -1);
					WriteKeyValue(pEquipHeadInfo, 5, -1);
					WriteTextValue(pEquipHeadInfo, "QQHeadLegallyTime", 0);
					WriteLenValueEnd(pSTHandInfo, pEquipHeadInfo, pEquipHeadInfolen);
				}
				WriteText(pSTHandInfo, "EquipHeadShokId");
				{//EquipHeadShokIdInfo	装备头像框信息
					BYTE* pEquipHeadShokIdInfoLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pEquipHeadShokIdInfo = pSTHandInfo;

					WriteKeyValue(pEquipHeadShokIdInfo, 3, Client->SetUseQQKuang);
					WriteKeyValue(pEquipHeadShokIdInfo, 4, -1);
					WriteKeyValue(pEquipHeadShokIdInfo, 5, -1);
					WriteLenValueEnd(pSTHandInfo, pEquipHeadShokIdInfo, pEquipHeadShokIdInfoLen);

				}
				WriteText(pSTHandInfo, "ActiveHeadShokIdList");
				{//ActiveHeadShokIdListInfo 拥有的头像框列表信息
					BYTE* pActiveHeadShokIdListInfoLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pHeadShokIdListInfo = pSTHandInfo;

					constexpr unsigned int ActiveHeadShokIdList[] = {
						2,//16周年头像框
						4,//涂抹大乱斗头像框
						5,//巅峰赛头像框
						6,//龙之传人头像框
						7,//青龙占星头像框
						8,//烛龙弄焰头像框
						9,//冰夷踏浪头像框
						10,//应龙驭风头像框
						11,//极星木兰头像框
						12,//雷诺之力头像框
						13,//四君子头像框
						14,//2023冠军头像框
						15,//2023亚军头像框
						16,//2023季军头像框
						17,//机械青龙王头像框
						18,//三海神龙头像框
						19,//龙腾九霄
						20,//罗小黑头像框
						21,//罗小黑头像框
						22,//罗小黑头像框
						23,//罗小黑头像框
						24,//孔明头像框
						25,//樱花头像框
						26,//小黄鸭头像框
						27,//雾山五行头像框
						28,//神奥丁头像框
						29,//北欧众神头像框
					};
					double HeadShokIndex = 1;
					constexpr unsigned int HeadShokNums = sizeof(ActiveHeadShokIdList) / sizeof(ActiveHeadShokIdList[0]); //

					for (size_t i = 0; i < HeadShokNums; i++) {
						//HeadShokIdInfo
						BYTE* pHeadShokIdInfo = pHeadShokIdListInfo;

						WriteValue(pHeadShokIdInfo, HeadShokIndex);

						{//HeadShokInfo
							BYTE* pHeadShokIdInfoLen = WriteLenValueStart(pHeadShokIdInfo);
							BYTE* pHeadShokInfo = pHeadShokIdInfo;
							WriteKeyValue(pHeadShokInfo, 3, ActiveHeadShokIdList[i]);
							WriteKeyValue(pHeadShokInfo, 4, 0);
							WriteKeyValue(pHeadShokInfo, 5, 0);

							WriteLenValueEnd(pHeadShokIdInfo, pHeadShokInfo, pHeadShokIdInfoLen);
						}

						len = pHeadShokIdInfo - pHeadShokIdListInfo;
						pHeadShokIdListInfo += len;
						++HeadShokIndex;
					}

					WriteLenValueEnd(pSTHandInfo, pHeadShokIdListInfo, pActiveHeadShokIdListInfoLen);

				}
				WriteText(pSTHandInfo, "ActiveBackPlateIdList");
				{//ActiveBackPlateIdListInfo 拥有的社交框信息
					BYTE* pActiveBackPlateListInfoLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pHeadShokIdListInfo = pSTHandInfo;

					constexpr unsigned int ActiveBackPlateIdList[] = {
						1,//默认面板
						2,//小樱面板
						3,
						4,
						5,
						6,
						7,
						8,
						9,
					};
					double HeadShokIndex = 1;
					constexpr unsigned int HeadShokNums = sizeof(ActiveBackPlateIdList) / sizeof(ActiveBackPlateIdList[0]); //

					for (size_t i = 0; i < HeadShokNums; i++) {
						//HeadShokIdInfo
						BYTE* pHeadShokIdInfo = pHeadShokIdListInfo;

						WriteValue(pHeadShokIdInfo, HeadShokIndex);

						{//HeadShokInfo
							BYTE* pHeadShokInfo = pHeadShokIdInfo;

							Write8(pHeadShokInfo, 253);//FD	
							BYTE* pHeadShokIdInfoLen = pHeadShokInfo;
							Write32(pHeadShokInfo, 0);//HeadShokIdInfo len 33

							WriteKeyValue(pHeadShokInfo, 3, ActiveBackPlateIdList[i]);
							WriteKeyValue(pHeadShokInfo, 4, 0);
							WriteKeyValue(pHeadShokInfo, 5, 0);

							len = pHeadShokInfo - pHeadShokIdInfo;
							Set32(pHeadShokIdInfoLen, len - 5);
							pHeadShokIdInfo += len;
						}

						len = pHeadShokIdInfo - pHeadShokIdListInfo;
						pHeadShokIdListInfo += len;
						++HeadShokIndex;
					}

					WriteLenValueEnd(pSTHandInfo, pHeadShokIdListInfo, pActiveBackPlateListInfoLen);
				}

				WriteTextValue(pSTHandInfo, "ResultID", 0);

				WriteLenValueEnd(pData, pSTHandInfo, pSTHandInfoLen);
			}
			WriteBodyHeadEnd(pBody, pData);
		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}

void NotifyChangeItemStatus3(ClientNode* Client, ClientNode* MyClient)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, MyClient->Uin);

	Write16(p, 1);
	for (size_t i = 0; i < 1; i++)
	{
		BYTE* pItemStatus = p;
		Write16(pItemStatus, 0); //len

		if (MyClient->KartSkinID != 0)
		{
			Write32(pItemStatus, MyClient->KartSkinID);
		}
		else
		{
			Write32(pItemStatus, MyClient->KartID);
		}


		Write32(pItemStatus, 1); //ItemNum
		Write32(pItemStatus, -1); //AvailPeriod
		Write8(pItemStatus, 1); //Status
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
NOINLINE void Beta87_ReqHeadAndHeadShokAvatarCfg(ClientNode* Client, BYTE* Body)
{
	Body += 40;
	double readValue = ReadValue(Body);
	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	//Head
	WriteRequestHead(p, Client->Uin);
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		{
			BYTE* pData = WriteBodyHead(pBody, readValue);
			WriteValue(pData, 1);
			WriteF9(pData);
			{//STHandInfo				
				BYTE* pSTHandInfoLen = WriteLenValueStart(pData);
				BYTE* pSTHandInfo = pData;

				WriteText(pSTHandInfo, "m_stHeadShokCfg");
				{
					BYTE* pHeadShokCfgLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pHeadShokCfg = pSTHandInfo;

					{
						WriteValue(pHeadShokCfg, 1);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteText(pHeadShok, "m_chAcquisitionChannel");
						WriteText(pHeadShok);
						WriteTextValue(pHeadShok, "m_uchDefault", 1);
						WriteTextValue(pHeadShok, "m_chDesc", 2);
						WriteTextValue(pHeadShok, "m_ushHeadId", 1);
						WriteTextTwo(pHeadShok, "m_chHeadName", "取消装备头像框");

						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 2);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "16周年庆活动获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "粉紫爱心于顶端闪烁，引人注目，赛博朋克风的幻彩圆环增添活力！");
						WriteKeyValue(pHeadShok, 5, 2);
						WriteKeyText(pHeadShok, 6, "16周年头像框");

						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 3);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与涂抹大乱斗获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "绚烂的色彩不经意交融，看似随意，实则充满艺术感，青春气息扑面而来。");
						WriteKeyValue(pHeadShok, 5, 4);
						WriteKeyText(pHeadShok, 6, "涂抹大乱斗头像框");

						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 4);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "巅峰赛季结算获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "钛银拼接纯金外框彰显机械感，好似王者登临，立于极速之巅，更显尊贵霸气。");
						WriteKeyValue(pHeadShok, 5, 5);
						WriteKeyText(pHeadShok, 6, "巅峰赛头像框");

						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 5);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与车王手册获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "红色龙头威猛无比，龙目如珠似玉，随风飘飞的金麟象征蒸蒸日上，坚定守护泱泱华夏。");
						WriteKeyValue(pHeadShok, 5, 6);
						WriteKeyText(pHeadShok, 6, "龙之传人头像框");
						WriteText(pHeadShok, "m_iNeedBelongItemList");
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135172);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 6);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与山海神龙获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "天地之灵汇聚，神木逐渐生长，风云变幻，雷电交织，神力灌注，神龙诞于山林。");
						WriteKeyValue(pHeadShok, 5, 7);
						WriteKeyText(pHeadShok, 6, "青龙占星头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135165);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 7);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与山海神龙获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "炽焰在神力的浇灌下现出龙形，凶猛非常，幽色焰火隐隐燃烧，为之蓄力。");
						WriteKeyValue(pHeadShok, 5, 8);
						WriteKeyText(pHeadShok, 6, "烛龙弄焰头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135167);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 8);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与山海神龙获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "风起云涌，迅速汇聚一处幻作龙形，蕴含其中的神力乍现，掀起飓风似焰。");
						WriteKeyValue(pHeadShok, 5, 10);
						WriteKeyText(pHeadShok, 6, "应龙驭风头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135166);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 9);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与山海神龙获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "浪涛翻涌呈现一片祥瑞之象，神龙遨游其中掀起层层浪花，惠泽万物。");
						WriteKeyValue(pHeadShok, 5, 9);
						WriteKeyText(pHeadShok, 6, "冰夷踏浪头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135168);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 10);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与木兰活动获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "持剑可卫国保家，别簪可贤惠持家，以小小身躯凭借坚定意志成就一代传奇。");
						WriteKeyValue(pHeadShok, 5, 11);
						WriteKeyText(pHeadShok, 6, "极星木兰头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 136725);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 11);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与雷因的装甲车间获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "雷诺重工倾力打造而成，专属深绿一眼便知其所属，瞩目的标识置于顶端异常坚定。");
						WriteKeyValue(pHeadShok, 5, 12);
						WriteKeyText(pHeadShok, 6, "雷诺之力头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 136722);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 12);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与国风四君子获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "春风抚落梅花瓣，吹到了坚毅的青竹周围，不知不觉间菊花盛开，兰花于一侧恬静美好。");
						WriteKeyValue(pHeadShok, 5, 13);
						WriteKeyText(pHeadShok, 6, "四君子头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 129288);
							WriteValue(pNeedBelong, 2);
							WriteValue(pNeedBelong, 132211);
							WriteValue(pNeedBelong, 3);
							WriteValue(pNeedBelong, 133688);
							WriteValue(pNeedBelong, 4);
							WriteValue(pNeedBelong, 135170);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}


						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 13);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "2023车王冠军获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "深红宝石蕴藏着选手们的热情与心血，金冠稳固戴于顶端，这份荣誉无可磨灭。");
						WriteKeyValue(pHeadShok, 5, 14);
						WriteKeyText(pHeadShok, 6, "2023冠军头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 14);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "2023车王亚军获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "深蓝宝石象征深不可测的能量，尚未完全被发掘，银冠加冕，亦是对实力的肯定。");
						WriteKeyValue(pHeadShok, 5, 15);
						WriteKeyText(pHeadShok, 6, "2023亚军头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 15);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "2023车王季军获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "金铜打磨得十分光滑，波光流转间是一次赛事的纪念，亦是对未来生活的勉励。");
						WriteKeyValue(pHeadShok, 5, 16);
						WriteKeyText(pHeadShok, 6, "2023季军头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 16);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与神龙召唤获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "坚毅的眼神令人无处可逃也不敢直视，以大地之力铸成青环，守护一方圣土。");
						WriteKeyValue(pHeadShok, 5, 17);
						WriteKeyText(pHeadShok, 6, "机械青龙王头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 136604);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 17);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与山海神龙获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "山海变换，四龙终汇聚，神力聚集不可抵挡，圣洁的神光引人探究。");
						WriteKeyValue(pHeadShok, 5, 18);
						WriteKeyText(pHeadShok, 6, "山海神龙头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 135165);
							WriteValue(pNeedBelong, 2);
							WriteValue(pNeedBelong, 135166);
							WriteValue(pNeedBelong, 3);
							WriteValue(pNeedBelong, 135167);
							WriteValue(pNeedBelong, 4);
							WriteValue(pNeedBelong, 135168);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 18);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "获得龙腾九霄后获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "青色闪电附着，巨龙的眼睛，深邃如宇宙，幽光四射，散发龙族威严霸气。");
						WriteKeyValue(pHeadShok, 5, 19);
						WriteKeyText(pHeadShok, 6, "龙腾九霄头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 136712);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 19);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与罗小黑活动获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "一侧绿芽悄然绽放，充满生机，罗小黑休憩于一旁，一片春意盎然。");
						WriteKeyValue(pHeadShok, 5, 20);
						WriteKeyText(pHeadShok, 6, "罗小黑头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 20);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "获得终极烈焰新星-孔明后获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "以孔明羽扇纶巾为灵感冶炼而成，银框图样融合道法精神，白鹤羽扇化作轻羽落在两侧，蓝色晶钻点缀，定能闪耀赛场。");
						WriteKeyValue(pHeadShok, 5, 24);
						WriteKeyText(pHeadShok, 6, "孔明头像框");
						WriteKeyIndex(pHeadShok, 20);
						{
							BYTE* pNeedBelongLen = WriteLenValueStart(pHeadShok);
							BYTE* pNeedBelong = pHeadShok;
							WriteValue(pNeedBelong, 1);
							WriteValue(pNeedBelong, 138418);

							WriteLenValueEnd(pHeadShok, pNeedBelong, pNeedBelongLen);
						}
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 21);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与小樱的风之牌获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "纯银圆框闪耀煜煜光辉，好似魔法旋转萦绕。");
						WriteKeyValue(pHeadShok, 5, 25);
						WriteKeyText(pHeadShok, 6, "木之本樱头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 22);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "参与贵妃羞花活动获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "贵妃醉酒,贵妃羞花。");
						WriteKeyValue(pHeadShok, 5, 23);
						WriteKeyText(pHeadShok, 6, "玉环头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 23);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "获得墨影青龙-赛车后获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "贵妃醉酒,贵妃羞花。");
						WriteKeyValue(pHeadShok, 5, 22);
						WriteKeyText(pHeadShok, 6, "墨影青龙头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 24);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "获得青龙战姬-赛车后获得");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "贵妃醉酒,贵妃羞花。");
						WriteKeyValue(pHeadShok, 5, 21);
						WriteKeyText(pHeadShok, 6, "青龙战姬头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 26);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "天蓝与灿烂黄还有蔚蓝的涂料交织在一起");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "小黄鸭");
						WriteKeyValue(pHeadShok, 5, 26);
						WriteKeyText(pHeadShok, 6, "小黄鸭头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 27);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "雾山五行联动专属头像框。");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "雾山五行");
						WriteKeyValue(pHeadShok, 5, 27);
						WriteKeyText(pHeadShok, 6, "雾山五行头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 28);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "神秘符号中心宝石，金紫蓝光环环绕，翅膀星芒映辉煌。");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "北欧众神");
						WriteKeyValue(pHeadShok, 5, 28);
						WriteKeyText(pHeadShok, 6, "北欧众神头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 29);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "星辰漫天，遨游天地。");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "神·奥丁头像框");
						WriteKeyValue(pHeadShok, 5, 29);
						WriteKeyText(pHeadShok, 6, "神·奥丁头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 30);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "在头像框的顶部和底部，各有一个类似叶子形状的设计，颜色为绿色和黄色相间，增添了一种自然和生机勃勃的感觉。");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "神·奥丁头像框");
						WriteKeyValue(pHeadShok, 5, 30);
						WriteKeyText(pHeadShok, 6, "维舞清歌头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}
					{
						WriteValue(pHeadShokCfg, 31);
						BYTE* pHeadShokLen = WriteLenValueStart(pHeadShokCfg);
						BYTE* pHeadShok = pHeadShokCfg;
						WriteKeyText(pHeadShok, 1, "大耳狗头像框");
						WriteKeyValue(pHeadShok, 3, 1);
						WriteKeyText(pHeadShok, 4, "大耳狗头像框");
						WriteKeyValue(pHeadShok, 5, 31);
						WriteKeyText(pHeadShok, 6, "大耳狗头像框");
						WriteLenValueEnd(pHeadShokCfg, pHeadShok, pHeadShokLen);
					}


					WriteLenValueEnd(pSTHandInfo, pHeadShokCfg, pHeadShokCfgLen);

				}
				WriteText(pSTHandInfo, "m_stHeadCfg");
				{
					BYTE* pHeadCfgLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pHeadCfg = pSTHandInfo;

					{
						WriteValue(pHeadCfg, 1);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "可爱靓丽的Q版小橘子，具有特殊羁绊能力，给予无限祝福。让开朗率真的小橘子陪在你左右，助你驰骋赛场，勇夺桂冠。");
						WriteKeyValue(pHead, 5, 1);
						WriteKeyText(pHead, 6, "Q版小橘子");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 2);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "帅气精致的Q版白勇太，对赛车有着极致的热情，拥有成为飞车大陆第一高手的梦想，与他相伴，一起驰骋飞车大陆。");
						WriteKeyValue(pHead, 5, 2);
						WriteKeyText(pHead, 6, "Q版白勇太");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 3);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "镜，集美貌与智慧于一身，是极星动力现任代言人，飞车大陆四大车神之一，与她为伴是成为车王的开始。");
						WriteKeyValue(pHead, 5, 3);
						WriteKeyText(pHead, 6, "Q版镜");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 4);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "玥，一位实力深不可测的赛车手，有着无畏一切的勇气，有着对赛车一往无前的执着，与玥为伴，终将璀璨。");
						WriteKeyValue(pHead, 5, 4);
						WriteKeyText(pHead, 6, "Q版玥");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 5);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "帅气高冷的西泽尔，是特洛伊工业现任代言人，飞车大陆四大车神之一，至高车技，无人可比，有他相伴，成为车神指日可待！");
						WriteKeyValue(pHead, 5, 5);
						WriteKeyText(pHead, 6, "Q版西泽尔");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 6);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "流火女王库洛迪卡，清纯可爱的外表下隐藏着一颗竞技的心，历经无数场实战，无一败绩，与她为伴，未来不可估量。");
						WriteKeyValue(pHead, 5, 6);
						WriteKeyText(pHead, 6, "Q版库洛迪卡");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 7);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "聪明绝顶的穆尼克拉是阿尔法科技现任代言人，飞车大陆四大车神之一，擅用科技改装，是每一位车手的福音。");
						WriteKeyValue(pHead, 5, 7);
						WriteKeyText(pHead, 6, "Q版穆尼克拉");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 8);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "雷因，雷诺重工现任代言人，飞车大陆四大车神之一，拥有无畏一切的勇气，精通赛车改装，是每一位车手都想相交的车神。");
						WriteKeyValue(pHead, 5, 8);
						WriteKeyText(pHead, 6, "Q版雷因");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 9);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "帅气精致的脸庞俘获众多异性，这是为高玩车手打造的专属头像，提高运气，助你在对抗中化险为夷。");
						WriteKeyValue(pHead, 5, 9);
						WriteKeyText(pHead, 6, "帅哥头像");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 10);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "可爱脸庞衬托灵动眼眸，一颦一笑百媚丛生，令异性为之倾倒，是女子赛车手的专属头像，内含车神祈福之力，助你在对局中一往无前。");
						WriteKeyValue(pHead, 5, 10);
						WriteKeyText(pHead, 6, "靓女头像");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}
					{
						WriteValue(pHeadCfg, 11);
						BYTE* pHeadLen = WriteLenValueStart(pHeadCfg);
						BYTE* pHead = pHeadCfg;
						WriteKeyText(pHead, 1, "免费获得");
						WriteKeyValue(pHead, 3, 1);
						WriteKeyText(pHead, 4, "飞车之旅，畅享速度与柔情，唯美留言，诠释挚爱与自由。");
						WriteKeyValue(pHead, 5, 11);
						WriteKeyText(pHead, 6, "QQ飞车");


						WriteLenValueEnd(pHeadCfg, pHead, pHeadLen);
					}


					WriteLenValueEnd(pSTHandInfo, pHeadCfg, pHeadCfgLen);

				}
				WriteText(pSTHandInfo, "m_stBackPlateCfg");
				{
					BYTE* pBackPlateCfgLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pBackPlateCfg = pSTHandInfo;

					{
						WriteValue(pBackPlateCfg, 1);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "自动获得");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "默认名片底板");
						WriteKeyValue(pBackPlate, 5, 1);
						WriteKeyText(pBackPlate, 6, "默认");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}
					{
						WriteValue(pBackPlateCfg, 2);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "参与樱之魔法牌活动获得");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "小樱手持魔杖，身着白天鹅礼服，可爱优雅，头戴水晶冠，扬起自信的微笑，是最耀眼的存在，每时每刻都会被吸引视线。");
						WriteKeyValue(pBackPlate, 5, 2);
						WriteKeyText(pBackPlate, 6, "百变小樱名片底板");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}

					{
						WriteValue(pBackPlateCfg, 3);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "定制~");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "闻人翊悬性格随性、张扬，带点痞气，表面亦正亦邪，实则非常正义，重情重义。~");
						WriteKeyValue(pBackPlate, 5, 3);
						WriteKeyText(pBackPlate, 6, "雾山五行名片底板");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}

					{
						WriteValue(pBackPlateCfg, 4);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "定制~");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "免费获得~");
						WriteKeyValue(pBackPlate, 5, 4);
						WriteKeyText(pBackPlate, 6, "新疆名片底板");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}


					{
						WriteValue(pBackPlateCfg, 5);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "定制~");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "大大的彩虹从云端中探出，给予最热烈的希冀与美好，兴高采烈的软萌大耳狗举着小手向你打招呼，好似邀请你回归一场童梦的狂欢。");
						WriteKeyValue(pBackPlate, 5, 5);
						WriteKeyText(pBackPlate, 6, "大耳狗名片底板");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}


					{
						WriteValue(pBackPlateCfg, 6);
						BYTE* pBackPlateLen = WriteLenValueStart(pBackPlateCfg);
						BYTE* pBackPlate = pBackPlateCfg;
						WriteKeyText(pBackPlate, 1, "定制");
						WriteKeyValue(pBackPlate, 3, 1);
						WriteKeyText(pBackPlate, 4, "定制");
						WriteKeyValue(pBackPlate, 5, 99);
						WriteKeyText(pBackPlate, 6, "定制");


						WriteLenValueEnd(pBackPlateCfg, pBackPlate, pBackPlateLen);
					}


					WriteLenValueEnd(pSTHandInfo, pBackPlateCfg, pBackPlateCfgLen);

				}


				WriteLenValueEnd(pData, pSTHandInfo, pSTHandInfoLen);
			}
			WriteBodyHeadEnd(pBody, pData);
		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;

}
NOINLINE void Beta87_ReqHeadAndHeadShokActiveItemCfg(ClientNode* Client, BYTE* Body)
{
	Body += 44;
	double readValue = ReadValue(Body);
	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	struct ActiveHeadItemList // 自动喇叭喊话
	{
		int ActivePeriod;
		int ActiveHeadId;
		int ActiveItemId;
	};
	ActiveHeadItemList ActiveHeadItemListCfg[] =
	{
		{-1,1,138047},
		{-1,2,138048},
		{-1,3,138049},
		{-1,4,138050},
		{-1,5,138051},
		{-1,6,138052},
		{-1,7,138053},
		{-1,8,138054},
		{-1,9,138055},
		{-1,10,138056},
	};
	UINT ActiveHeadtNum = sizeof(ActiveHeadItemListCfg) / sizeof(ActiveHeadItemListCfg[0]);
	ActiveHeadItemList ActiveHeadShokItemListCfg[] =
	{
		{-1,2,138057},
		{-1,4,138059},
		{-1,5,138060},
		{-1,6,138061},
		{-1,7,138062},
		{-1,8,138063},
		{-1,10,138064},
		{-1,11,138066},
		{-1,12,138067},
		{-1,14,138069},
		{-1,15,138070},
		{-1,16,138071},
		{-1,16,138071},
		{-1,17,138072},
		{-1,18,138073},
		{-1,19,139768},
		{-1,20,139769},
		{-1,24,139773},
		{-1,25,139774},
		{-1,26,144320},
		{-1,27,144321},
		{-1,28,144515},
		{-1,29,144516},
		{-1,29,147937},
	};
	UINT ActiveHeadShoktNum = sizeof(ActiveHeadShokItemListCfg) / sizeof(ActiveHeadShokItemListCfg[0]);

	//Head
	WriteRequestHead(p, Client->Uin);
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		{
			BYTE* pData = WriteBodyHead(pBody, readValue);
			WriteF9(pData);
			{
				BYTE* pSTHandInfoLen = WriteLenValueStart(pData);
				BYTE* pSTHandInfo = pData;
				WriteText(pSTHandInfo, "m_stActiveHeadItemList");
				{//ActiveHeadItemList
					BYTE* pActiveHeadLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pActiveHead = pSTHandInfo;
					for (size_t i = 0; i < ActiveHeadtNum; i++) {
						if (i == 0) {
							WriteValue(pActiveHead, i + 1);
							WriteLenValue(pActiveHead, 80);
							WriteTextValue(pActiveHead, "m_iActivePeriod", ActiveHeadItemListCfg[i].ActivePeriod);
							WriteTextValue(pActiveHead, "m_uiActiveHeadId", ActiveHeadItemListCfg[i].ActiveHeadId);
							WriteTextValue(pActiveHead, "m_uiActiveItemId", ActiveHeadItemListCfg[i].ActiveItemId);
						}
						else {
							WriteValue(pActiveHead, i + 1);
							WriteLenValue(pActiveHead, 33);
							WriteKeyValue(pActiveHead, 1, ActiveHeadItemListCfg[i].ActivePeriod);
							WriteKeyValue(pActiveHead, 2, ActiveHeadItemListCfg[i].ActiveHeadId);
							WriteKeyValue(pActiveHead, 3, ActiveHeadItemListCfg[i].ActiveItemId);
						}
					}
					WriteLenValueEnd(pSTHandInfo, pActiveHead, pActiveHeadLen);
				}


				WriteText(pSTHandInfo, "m_stActiveHeadShokItemList");
				{//ActiveHeadShok
					BYTE* pActiveHeadShokLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pActiveHeadShok = pSTHandInfo;
					for (size_t i = 0; i < ActiveHeadShoktNum; i++) {
						WriteValue(pActiveHeadShok, i + 1);
						WriteLenValue(pActiveHeadShok, 33);
						WriteKeyValue(pActiveHeadShok, 1, ActiveHeadShokItemListCfg[i].ActivePeriod);
						WriteKeyValue(pActiveHeadShok, 2, ActiveHeadShokItemListCfg[i].ActiveHeadId);
						WriteKeyValue(pActiveHeadShok, 3, ActiveHeadShokItemListCfg[i].ActiveItemId);
					}
					WriteLenValueEnd(pSTHandInfo, pActiveHeadShok, pActiveHeadShokLen);
				}



				WriteText(pSTHandInfo, "m_stActiveBackPlateItemList");
				{//ActiveBackPlate
					BYTE* pActiveBackPlateLen = WriteLenValueStart(pSTHandInfo);
					BYTE* pActiveBackPlate = pSTHandInfo;
					{
						WriteValue(pActiveBackPlate, 1);
						WriteLenValue(pActiveBackPlate, 33);
						WriteKeyValue(pActiveBackPlate, 1, -1);
						WriteKeyValue(pActiveBackPlate, 2, 2.0);
						WriteKeyValue(pActiveBackPlate, 3, 140027);
					}
					WriteLenValueEnd(pSTHandInfo, pActiveBackPlate, pActiveBackPlateLen);
				}
				WriteLenValueEnd(pData, pSTHandInfo, pSTHandInfoLen);
			}
			WriteBodyHeadEnd(pBody, pData);
		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}
NOINLINE void Request_Beta87_ReqOpHeadAndHeadShok(ClientNode* Client, BYTE* Body)
{
	Body += 33;
	UINT Parameter1 = Read32(Body);
	UINT Parameter2 = Read32(Body);
	Body += 1;
	UINT Parameter3 = Read32(Body);
	UINT Parameter4 = Read32(Body);
	Body += 1;
	double ChangeType = ReadValue(Body);//1 更换头像 2 更换头像框 3 底板
	double HeadValue = ReadValue(Body);//切换的头像id
	if (HeadValue > 100) {//恢复头像框和底板
		//Client->SetUseQQHead = 1;
		//Client->SetUseQQKuang = 1;
		//Client->EquipBackPlateId = 1;
		//PlayerDB_SetHeadInfo(Client);
	}
	else if (ChangeType == 2) {
		Client->SetUseQQKuang = HeadValue;
		PlayerDB_SetHeadInfo(Client);
	}
	else if (ChangeType == 1) {
		Client->SetUseQQHead = HeadValue;
		PlayerDB_SetHeadInfo(Client);
	}
	else if (ChangeType == 3) {
		Client->EquipBackPlateId = HeadValue;
		PlayerDB_SetHeadInfo(Client);
	}


	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Client->Uin); //Uin
		Write32(pHead, (DWORD)time(nullptr)); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len

		{
			BYTE* pData = pBody;
			Write16(pData, 0); //MsgLen

			memset(pData, 0, 20);
			memcpy(pData, "DispatchCoResponse", 18);
			pData += 20;

			Write8(pData, 246);//F6
			Write32(pData, Parameter1);
			Write32(pData, Parameter2);

			Write8(pData, 246);//F6
			Write32(pData, 0);
			Write32(pData, 0);


			len = pData - pBody;
			//printf("Request_Power_GetStatus Uin:%d len:%d\n", Client->Uin, len);

			Set16(pBody, (WORD)len - 2);
			pBody += len;

		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	/*char* pMsg = EByteToHexUA2((const unsigned char*)buf, len);
	printf("Request_Beta87_GetLoginCfg	Hex:%s\n", pMsg);*/

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}

NOINLINE void Request_Beta87_ReqSetOrUnSetUseQQHead(ClientNode* Client, BYTE* Body)
{
	//更换头像
	Body += 35;
	UINT Parameter1 = Read32(Body);
	UINT Parameter2 = Read32(Body);
	Body += 1;
	double retValue1 = Kget<double>(Body, 0);//1 切换QQ头像 0普通头像
	if (retValue1 == 1) {//切换QQ头像
		Client->SetUseQQHead = 0;
		PlayerDB_SetHeadInfo(Client);
	}
	//printf("Request_Beta87_ReqSetOrUnSetUseQQHead	Parameter1:%d Parameter2:%d Parameter3:%d Parameter4:%d\n", Parameter1, Parameter2, Parameter3, Parameter4);

	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Client->Uin); //Uin
		Write32(pHead, (DWORD)time(nullptr)); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len

		{
			BYTE* pData = pBody;
			Write16(pData, 0); //MsgLen

			memset(pData, 0, 20);
			memcpy(pData, "DispatchCoResponse", 18);
			pData += 20;

			Write8(pData, 246);//F6
			Write32(pData, Parameter1);
			Write32(pData, Parameter2);

			Write8(pData, 246);//F6
			Write32(pData, 0);
			Write32(pData, 0);


			len = pData - pBody;
			//printf("Request_Power_GetStatus Uin:%d len:%d\n", Client->Uin, len);

			Set16(pBody, (WORD)len - 2);
			pBody += len;

		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	/*char* pMsg = EByteToHexUA2((const unsigned char*)buf, len);
	printf("Request_Beta87_GetLoginCfg	Hex:%s\n", pMsg);*/

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
}

NOINLINE void Request_Beta87_ReqBatchHeadAndHeadShokInfo(ClientNode* Client, BYTE* Body)
{
	Body += 40;
	double readValue1 = ReadValue(Body);
	Body += 2;
	int MsgLen = Read16(Body);
	UINT UINItem = MsgLen / 18;
	Body += 1;
	//1查找好友 10红人 可以合并
	if (UINItem != 99999999)
	{

		double readValue2 = ReadValue(Body);
		double readValue3 = ReadValue(Body);
		UINT uintValue = static_cast<UINT>(readValue3);
		std::vector<PlayerInfo> playerInfo;
		PlayerDB_SeleteBaseInfoHead(uintValue, playerInfo);
		if (playerInfo.size() == 0) return;
		double intValue = 0;
		bool isQQhead = playerInfo[0].UserHeads == 0 ? true : false;
		std::vector<BYTE> buf(819200); BYTE* p = buf.data(); WORD len;
		//Head
		WriteRequestHead(p, Client->Uin);
		{ //Body
			BYTE* pBody = p;
			Write16(pBody, 0); //len
			{
				BYTE* pData = WriteBodyHead(pBody, readValue1);
				{//STHandInfo				
					BYTE* pSTHandInfoLen = WriteLenValueStart(pData);
					BYTE* pSTHandInfo = pData;
					WriteValue(pSTHandInfo, readValue2);

					BYTE* pSTHandInfoLen2 = WriteLenValueStart(pSTHandInfo);
					BYTE* pSTHandInfo2 = pSTHandInfo;
					WriteText(pSTHandInfo2, "Uin");

					WriteValue(pSTHandInfo2, readValue3);

					WriteText(pSTHandInfo2, "EquipHeadId");
					{
						BYTE* pEquipBackPlateInfolen = WriteLenValueStart(pSTHandInfo2);
						BYTE* pEquipBackPlateInfo = pSTHandInfo2;

						WriteTextValue(pEquipBackPlateInfo, "Id", playerInfo[0].UserHeads);
						WriteTextValue(pEquipBackPlateInfo, "LastActiveTime", -1);
						WriteTextValue(pEquipBackPlateInfo, "ExpirationTime", -1);
						WriteTextValue(pEquipBackPlateInfo, "QQHeadLegallyTime", 0);
						WriteLenValueEnd(pSTHandInfo2, pEquipBackPlateInfo, pEquipBackPlateInfolen);

					}

					WriteText(pSTHandInfo2, "EquipHeadShokId");
					{//EquipHeadShokIdInfo	装备头像框信息
						BYTE* pEquipHeadShokIdInfoLen = WriteLenValueStart(pSTHandInfo2);
						BYTE* pEquipHeadShokIdInfo = pSTHandInfo2;

						WriteKeyValue(pEquipHeadShokIdInfo, 2, playerInfo[0].UserHeadsBox);
						WriteKeyValue(pEquipHeadShokIdInfo, 3, -1);
						WriteKeyValue(pEquipHeadShokIdInfo, 4, -1);
						WriteLenValueEnd(pSTHandInfo2, pEquipHeadShokIdInfo, pEquipHeadShokIdInfoLen);

					}
					WriteText(pSTHandInfo2, "EquipBackPlateId");
					{
						BYTE* pEquipBackPlateInfolen = WriteLenValueStart(pSTHandInfo2);
						BYTE* pEquipBackPlateInfo = pSTHandInfo2;

						WriteKeyValue(pEquipBackPlateInfo, 2, playerInfo[0].UserFloor);
						WriteKeyValue(pEquipBackPlateInfo, 3, -1);
						WriteKeyValue(pEquipBackPlateInfo, 4, -1);
						WriteLenValueEnd(pSTHandInfo2, pEquipBackPlateInfo, pEquipBackPlateInfolen);
					}
					if (isQQhead == true) {
						WriteText(pSTHandInfo2, "QQHeadUrlInfo", 13);
						BYTE* pQQHeadUrlInfoLen = WriteLenValueStart(pSTHandInfo2);
						BYTE* pQQHeadUrlInfo = pSTHandInfo2;
						{
							WriteKeyValue(pQQHeadUrlInfo, 0, readValue3);
							WriteTextValue(pQQHeadUrlInfo, "FaceFlag", 60);
							WriteTextValue(pQQHeadUrlInfo, "SysID", 0);
							WriteTextValue(pQQHeadUrlInfo, "FaceType", 1);
							WriteText(pQQHeadUrlInfo, "URL");

							// 替换 QQ 号
							std::string url = qqurl;
							size_t pos = url.find("QQ号");
							if (pos != std::string::npos) {
								url.replace(pos, 3, playerInfo[0].qqNumber); // 3 是 "QQ号" 的长度
							}

							WriteText(pQQHeadUrlInfo, url.c_str(), 105);
							WriteTextValue(pQQHeadUrlInfo, "TimeStamp", (DWORD)time(nullptr));
						}

						WriteLenValueEnd(pSTHandInfo2, pQQHeadUrlInfo, pQQHeadUrlInfoLen);
						WriteTextValue(pSTHandInfo2, "UseQQHead", 1);
					}
					else {
						WriteText(pSTHandInfo2, "QQHeadUrlInfo");
						WriteLenValue(pSTHandInfo2, 0);
						WriteTextValue(pSTHandInfo2, "UseQQHead", 0);
					}

					WriteLenValueEnd(pSTHandInfo, pSTHandInfo2, pSTHandInfoLen2);

					WriteLenValueEnd(pData, pSTHandInfo2, pSTHandInfoLen);
				}
				WriteBodyHeadEnd(pBody, pData);
			}

			len = pBody - p;
			Set16(p, (WORD)len);
			p += len;
		}

		len = p - buf.data();

		SendToClient(Client, 24251, buf.data(), len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	}
}



NOINLINE void Request_Beta87_ReqGetQQUrlHead(ClientNode* Client, BYTE* Body)
{
	Body += 28;
	double readValue = ReadValue(Body);
	std::vector<BYTE> buf(819200); BYTE* p = buf.data(); WORD len;
	//Head
	WriteRequestHead(p, Client->Uin);
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len
		{
			BYTE* pData = WriteBodyHead(pBody, readValue);
			{
				BYTE* pQQHeadUrlInfoLen = WriteLenValueStart(pData);
				BYTE* pQQHeadUrlInfo = pData;

				WriteTextValue(pQQHeadUrlInfo, "Uin", Client->Uin);
				WriteTextValue(pQQHeadUrlInfo, "FaceFlag", 60);
				WriteTextValue(pQQHeadUrlInfo, "SysID", 0);
				WriteTextValue(pQQHeadUrlInfo, "FaceType", 1);
				WriteText(pQQHeadUrlInfo, "URL");
				//WriteText(pQQHeadUrlInfo, "https://q.qlogo.cn/headimg_dl?dst_uin=1111111&spec=100&img_type=1", 105);
				WriteText(pQQHeadUrlInfo, Client->QQHeadUrl, 105);
				WriteTextValue(pQQHeadUrlInfo, "TimeStamp", (DWORD)time(nullptr));

				WriteLenValueEnd(pData, pQQHeadUrlInfo, pQQHeadUrlInfoLen);
			}
			WriteBodyHeadEnd(pBody, pData);
		}

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf.data();
	//PrintfBody(Client, 24251, buf.data(), len);
	SendToClient(Client, 24251, buf.data(), len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

NOINLINE int CarTreasureCfgData(BYTE*& pData, double& intValue) {

	int len = 0;
	{
		Write8(pData, 246);//F6
		intValue = 1;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 253);//FD	
		Write32(pData, 0x000000b1);//消息数据长度 InfoLen
		len += 0x000000b1;
		Write8(pData, 250);//FA
		Write8(pData, 7);//len
		memcpy(pData, "itemNum", 7);
		pData += 7;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->ItemNum;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 8);//len
		memcpy(pData, "itemType", 8);
		pData += 8;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->ItemType;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 12);//len
		memcpy(pData, "iAvailPeriod", 12);
		pData += 12;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->AvailPeriod;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置


		Write8(pData, 250);//FA
		Write8(pData, 12);//len
		memcpy(pData, "iCanExchange", 12);
		pData += 12;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->CanExchange;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 15);//len
		memcpy(pData, "iOtherAttribute", 15);
		pData += 15;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->OtherAttribute;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 6);//len
		memcpy(pData, "itemId", 6);
		pData += 6;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->ItemId;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 12);//len
		memcpy(pData, "iProbability", 12);
		pData += 12;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->iProbability;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置

		Write8(pData, 250);//FA
		Write8(pData, 17);//len
		memcpy(pData, "iExchangePieceNum", 17);
		pData += 17;

		Write8(pData, 246);//F6
		intValue = CarTreasures->Treasures[0]->ExchangePieceNum;
		std::memcpy(pData, &intValue, sizeof(double));
		pData += sizeof(double);  // 移动到下一个数据的位置
	}
	for (size_t i = 1; i < CarTreasures->Treasures.size(); i++)
	{
		if (GetItemType(CarTreasures->Treasures[i]->ItemId) == EAIT_CAR || CarTreasures->Treasures[i]->ExchangePieceNum > 0) {
			Write8(pData, 246);  // F6
			intValue = i + 1;  // Param_f6=2.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 253); // FD
			Write32(pData, 0x00000058);  // Param_fd28=00000058
			len += 0x00000058;
			Write8(pData, 251);  // FB
			Write8(pData, 3);  // Param_fb=3
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemNum; // Param_f6=1.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 4);  // Param_fb=4
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemType; // Param_f6=1.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 5);  // Param_fb=5
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->AvailPeriod; // Param_f6=360.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 6);  // Param_fb=6
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->CanExchange; // Param_f6=0.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 7);  // Param_fb=7
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->OtherAttribute; // Param_f6=1.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 8);  // Param_fb=8
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemId; // Param_f6=129099.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 9);  // Param_fb=9
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->iProbability; // Param_f6=10.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 10); // Param_fb=10
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ExchangePieceNum; // Param_f6=20.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);
		}
		else {
			Write8(pData, 246);  // F6
			intValue = i + 1;  // Param_f6=2.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 253); // FD
			Write32(pData, 0x0000004d);  // Param_fd28=0000004d
			len += 0x0000004d;
			Write8(pData, 251);  // FB
			Write8(pData, 3);  // Param_fb=3
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemNum; // Param_f6=1.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 4);  // Param_fb=4
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemType; // Param_f6=0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 5);  // Param_fb=5
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->AvailPeriod; // Param_f6=0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 8);  // Param_fb=8
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ItemId; // Param_f6=21977.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 9);  // Param_fb=9
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->iProbability; // Param_f6=14000.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 6);  // Param_fb=6
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->OtherAttribute; // Param_f6=0.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);

			Write8(pData, 251);  // FB
			Write8(pData, 7);  // Param_fb=7
			Write8(pData, 246); // F6
			intValue = CarTreasures->Treasures[i]->ExchangePieceNum; // Param_f6=0.0
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);
		}

	}
	return len;
}
NOINLINE void RequestGetCarTreasureNoSelfSelectCfg(ClientNode* Client, BYTE* Body)
{
	//
	Body += 42;
	UINT Parameter1 = Read32(Body);
	UINT Parameter2 = Read32(Body);

	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	{ //Head
		BYTE* pHead = p;
		Write16(pHead, 0); //len

		Write32(pHead, Client->Uin); //Uin
		Write32(pHead, (DWORD)time(nullptr)); //Time
		Write8(pHead, 0); //Version
		Write8(pHead, 0); //Compress
		Write8(pHead, 0); //OptLength

		len = pHead - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //Body
		BYTE* pBody = p;
		Write16(pBody, 0); //len

		{
			BYTE* pData = pBody;
			Write16(pData, 0); //MsgLen

			memset(pData, 0, 20);
			memcpy(pData, "DispatchCoResponse", 18);
			pData += 20;

			Write8(pData, 246);
			Write32(pData, Parameter1);
			Write32(pData, Parameter2);

			Write8(pData, 246);
			Write32(pData, 0);
			Write32(pData, 0);

			Write8(pData, 253);//FD	
			int ComItemTableNum = PlayerDB_SelectComItemTableNum(Client);
			int Num = 4583;
			int AddNum = 0;
			if (ComItemTableNum == 1) {
				AddNum += 95;
			}
			else if (ComItemTableNum > 1) {
				AddNum += 95;
				AddNum += 69 * (ComItemTableNum - 1);
			}
			BYTE* pPetNum = pData;
			Write32(pData, 0);//消息数据长度 InfoLen
			Set32(pPetNum, Num + AddNum);//消息数据长度 InfoLen

			Write8(pData, 250);//FA
			Write8(pData, 11);//len
			memcpy(pData, "iCostItemID", 11);
			pData += 11;

			Write8(pData, 246);//F6
			double intValue = 99662;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 10);//len
			memcpy(pData, "iCloseDate", 10);
			pData += 10;

			Write8(pData, 246);//F6
			intValue = 20240430;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 14);//len
			memcpy(pData, "award_poll_cfg", 14);
			pData += 14;

			Write8(pData, 253);//FD	
			BYTE* pCarTreasureNum = pData;
			//Write32(pData, 0x000010d3);//消息数据长度 InfoLen
			Write32(pData, 0);//消息数据长度 InfoLen
			int CfgLen = CarTreasureCfgData(pData, intValue);
			Set32(pCarTreasureNum, (WORD)(CfgLen + 588));





			Write8(pData, 250);//FA
			Write8(pData, 9);//len
			memcpy(pData, "iOpenTime", 9);
			pData += 9;
			Write8(pData, 246);//F6
			intValue = 0;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 20);//len
			memcpy(pData, "iExchangePieceItemID", 20);
			pData += 20;
			Write8(pData, 246);//F6
			intValue = 94880;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 16);//len
			memcpy(pData, "RetDecpItemTable", 16);
			pData += 16;

			Write8(pData, 253); //FD
			Write32(pData, 0);

			Write8(pData, 250);//FA
			Write8(pData, 15);//len
			memcpy(pData, "RetRecItemTable", 15);
			pData += 15;

			Write8(pData, 253); //FD
			Write32(pData, 0);

			Write8(pData, 250);//FA
			Write8(pData, 10);//len
			memcpy(pData, "iCloseTime", 10);
			pData += 10;
			Write8(pData, 246);//F6
			intValue = 235959;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 15);//len
			memcpy(pData, "RetComItemTable", 15);
			pData += 15;

			if (ComItemTableNum > 0)
			{
				Write8(pData, 253); //FD 
				Write32(pData, AddNum);
				PlayerDB_SelectComItemTable(Client, pData, intValue);
			}
			else
			{//如果没有暂存就走这个
				Write8(pData, 253); //FD
				Write32(pData, 0);
			}

			Write8(pData, 250);//FA
			Write8(pData, 16);//len
			memcpy(pData, "iCaostNumTenTime", 16);
			pData += 16;
			Write8(pData, 246);//F6
			intValue = 10;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 15);//len
			memcpy(pData, "iCostNumOneTime", 15);
			pData += 15;
			Write8(pData, 246);//F6
			intValue = 1;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置

			Write8(pData, 250);//FA
			Write8(pData, 9);//len
			memcpy(pData, "iOpenDate", 9);
			pData += 9;
			Write8(pData, 246);//F6
			intValue = 20240401;
			std::memcpy(pData, &intValue, sizeof(double));
			pData += sizeof(double);  // 移动到下一个数据的位置


			len = pData - pBody;
			Set16(pBody, (WORD)len);
			pBody += len;

		}

		Write16(pBody, 0x0000);

		len = pBody - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;

	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;


}

NOINLINE int GetRate(int Ran) {
	for (auto& obj : CarTreasures->TreasureMap) {
		if (Ran <= obj.first) {
			return obj.first;
		}
	}
}
NOINLINE int GetRate2(int Ran) {
	for (auto& obj : CarTreasures->PtTreasureMap) {
		if (Ran <= obj.first) {
			return obj.first;
		}
	}
}
static unsigned char acdatatest[] = {
  0x00, 0x0D, 0xAF, 0x9E, 0x9A, 0x79, 0x66, 0x24, 0x82, 0x90, 0x00, 0x00, 0x00, 0x00, 0xD8, 0x00, 0xD4, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73,
  0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2A, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFD, 0x00, 0x00, 0x00, 0xA9,
  0xFA, 0x0D, 0x6D, 0x5F, 0x61, 0x73, 0x74, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x6E, 0x66, 0x6F, 0xFD, 0x00, 0x00, 0x00, 0x68, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFD,
  0x00, 0x00, 0x00, 0x5A, 0xFA, 0x0E, 0x6D, 0x5F, 0x69, 0x41, 0x76, 0x61, 0x69, 0x6C, 0x50, 0x65, 0x72, 0x69, 0x6F, 0x64, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x86, 0x40, 0xFA,
  0x0D, 0x6D, 0x5F, 0x75, 0x73, 0x68, 0x49, 0x74, 0x65, 0x6D, 0x54, 0x79, 0x70, 0x65, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x0A, 0x6D, 0x5F, 0x69, 0x49, 0x74,
  0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x09, 0x6D, 0x5F, 0x69, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x44, 0xF6, 0x00, 0x00, 0x00, 0x00,
  0xF0, 0xD8, 0xFE, 0x40, 0xFA, 0x0A, 0x6D, 0x5F, 0x73, 0x49, 0x74, 0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x3F, 0xFA, 0x0D, 0x6D, 0x5F, 0x69,
  0x53, 0x75, 0x70, 0x65, 0x72, 0x4D, 0x6F, 0x6E, 0x65, 0x79, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x31
};
static unsigned char acduobaoquanbugou[] = {
   0x00, 0x0D, 0x6D, 0x28, 0xC0, 0x2B, 0x66, 0x24, 0xEE, 0x14, 0x00, 0x00, 0x00, 0x00, 0x85, 0x00, 0x81, 0x44, 0x69, 0x73, 0x70, 0x61, 0x74, 0x63, 0x68, 0x43, 0x6F, 0x52, 0x65, 0x73,
  0x70, 0x6F, 0x6E, 0x73, 0x65, 0x00, 0x00, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x43, 0x40, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x5E, 0x40, 0xFD, 0x00, 0x00, 0x00, 0x56,
  0xFA, 0x0A, 0x6D, 0x5F, 0x73, 0x49, 0x74, 0x65, 0x6D, 0x4E, 0x75, 0x6D, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0D, 0x6D, 0x5F, 0x69, 0x53, 0x75, 0x70, 0x65,
  0x72, 0x4D, 0x6F, 0x6E, 0x65, 0x79, 0xF6, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0A, 0x6D, 0x5F, 0x69, 0x43, 0x6F, 0x75, 0x70, 0x6F, 0x6E, 0x73, 0xF6, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFA, 0x0D, 0x6D, 0x5F, 0x61, 0x73, 0x74, 0x49, 0x74, 0x65, 0x6D, 0x49, 0x6E, 0x66, 0x6F, 0xFD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
NOINLINE void RequestGetCarTreasureNoSelfSelectAward(ClientNode* Client, BYTE* Body)
{
	//
	Body += 44;
	UINT Parameter1 = Read32(Body);
	UINT Parameter2 = Read32(Body);
	Body += 1;
	UINT Parameter3 = Read32(Body);
	UINT Parameter4 = Read32(Body);
	Body += 1;
	UINT Parameter5 = Read32(Body);
	UINT Parameter6 = Read32(Body);
	Body += 1;
	UINT Parameter7 = Read32(Body);
	Body += 1;
	double retValue1 = Kget<double>(Body, 0);
	Body += 9;
	UINT Parameter8 = Read32(Body);
	Body += 10;
	double retValue2 = Kget<double>(Body, 0);
	Body += 22;
	double retValue3 = Kget<double>(Body, 0);
	Body += 17;
	double retValue4 = Kget<double>(Body, 0);


	//if (Parameter6 == 0x0000F03F && PlayerDB_GetItemNum(Client->Uin, 99662) >= 1)
	//{
	//	{
	//		PlayerDB_Reduce(Client->Uin, 99662, 1);
	//		NotifyUseItemResult(Client, 99662, 1, PlayerDB_GetItemNum(Client->Uin, 99662));
	//	}
	//	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	//	{ //Head
	//		BYTE* pHead = p;
	//		Write16(pHead, 0); //len

	//		Write32(pHead, Client->Uin); //Uin
	//		Write32(pHead, (DWORD)time(nullptr)); //Time
	//		Write8(pHead, 0); //Version
	//		Write8(pHead, 0); //Compress
	//		Write8(pHead, 0); //OptLength

	//		len = pHead - p;
	//		Set16(p, (WORD)len);
	//		p += len;
	//	}
	//	{ //Body
	//		BYTE* pBody = p;
	//		Write16(pBody, 0); //len

	//		{
	//			BYTE* pData = pBody;
	//			Write16(pData, 0); //MsgLen

	//			memset(pData, 0, 20);
	//			memcpy(pData, "DispatchCoResponse", 18);
	//			pData += 20;
	//			CarTreasureInfo* Temp = NULL;
	//			{

	//				int IndexId;
	//				{
	//					int randomID;
	//					std::random_device rd;
	//					std::mt19937 eng(rd());
	//					std::uniform_int_distribution<int> dis(1, CarTreasures->MaxRate);
	//					randomID = dis(eng);
	//					IndexId = GetRate(randomID);
	//				}
	//				{
	//					int randomID = 0;
	//					if (CarTreasures->TreasureMap[IndexId].size() > 1) {
	//						std::random_device rd;
	//						std::mt19937 eng(rd());
	//						std::uniform_int_distribution<int> dis(1, CarTreasures->TreasureMap[IndexId].size() - 1);
	//						randomID = dis(eng);
	//					}

	//					Temp = CarTreasures->TreasureMap[IndexId][randomID];
	//				}
	//				if (!Temp) {
	//					return;
	//				}
	//			}
	//			PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
	//			
	//			Write8(pData, 246);
	//			Write32(pData, Parameter1);
	//			Write32(pData, Parameter2);

	//			Write8(pData, 246);
	//			Write32(pData, 0);
	//			Write32(pData, 0);

	//			Write8(pData, 253);//FD	
	//			Write32(pData, 0x000000BE);

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "m_sItemNum", 10);
	//			pData += 10;

	//			Write8(pData, 246);//F6
	//			double intValue = 1;
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 13);//len
	//			memcpy(pData, "m_iSuperMoney", 13);
	//			pData += 13;

	//			Write8(pData, 246);//F6
	//			intValue = 0;
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "m_iCoupons", 10);
	//			pData += 10;

	//			Write8(pData, 246);//F6
	//			intValue = 0;
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 13);//len
	//			memcpy(pData, "m_astItemInfo", 13);
	//			pData += 13;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0x00000068);

	//			{ 
	//				Write8(pData, 246);//F6
	//				intValue = 1;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 253); //FD
	//				Write32(pData, 0x0000005A);

	//				Write8(pData, 250);//FA
	//				Write8(pData, 14);//len
	//				memcpy(pData, "m_iAvailPeriod", 14);
	//				pData += 14;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->AvailPeriod;  
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 13);//len
	//				memcpy(pData, "m_ushItemType", 13);
	//				pData += 13;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->ItemType;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 10);//len
	//				memcpy(pData, "m_iItemNum", 10);
	//				pData += 10;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->ItemNum;  //数量
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 9);//len
	//				memcpy(pData, "m_iItemID", 9);
	//				pData += 9;
	//				intValue = Temp->ItemId;
	//				Write8(pData, 246);//F6
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置
	//			}
	//			Write8(pData, 253); //FD
	//			Write32(pData, 0x0000001E);

	//			Write8(pData, 250);//FA
	//			Write8(pData, 6);//len
	//			memcpy(pData, "Conpus", 6);
	//			pData += 6;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0);

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "SuperMoney", 10);
	//			pData += 10;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0);


	//			len = pData - pBody;
	//			Set16(pBody, (WORD)len);
	//			pBody += len;
	//		}

	//		Write16(pBody, 0xFD7D);

	//		len = pBody - p;
	//		Set16(p, (WORD)len);
	//		p += len;
	//	}

	//	len = p - buf;

	//	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	//	delete[] buf;
	//}
	//else if (Parameter6 == 0x00002440 && PlayerDB_GetItemNum(Client->Uin, 99662) >= 10)
	//{
	//	{
	//		PlayerDB_Reduce(Client->Uin, 99662, 10);
	//		NotifyUseItemResult(Client, 99662, 10, PlayerDB_GetItemNum(Client->Uin, 99662));
	//	}
	//	BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
	//	{ //Head
	//		BYTE* pHead = p;
	//		Write16(pHead, 0); //len

	//		Write32(pHead, Client->Uin); //Uin
	//		Write32(pHead, (DWORD)time(nullptr)); //Time
	//		Write8(pHead, 0); //Version
	//		Write8(pHead, 0); //Compress
	//		Write8(pHead, 0); //OptLength

	//		len = pHead - p;
	//		Set16(p, (WORD)len);
	//		p += len;
	//	}
	//	{ //Body
	//		BYTE* pBody = p;
	//		Write16(pBody, 0); //len

	//		{
	//			BYTE* pData = pBody;
	//			Write16(pData, 0); //MsgLen

	//			memset(pData, 0, 20);
	//			memcpy(pData, "DispatchCoResponse", 18);
	//			pData += 20;

	//			Write8(pData, 246);
	//			Write32(pData, Parameter1);
	//			Write32(pData, Parameter2);

	//			Write8(pData, 246);
	//			Write32(pData, 0);
	//			Write32(pData, 0);

	//			Write8(pData, 253);//FD	
	//			Write32(pData, 0x000002C8);//消息数据长度 InfoLen

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "m_sItemNum", 10);
	//			pData += 10;

	//			Write8(pData, 246);//F6
	//			double intValue = 10;   //总的获奖物品数目
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 13);//len
	//			memcpy(pData, "m_iSuperMoney", 13);
	//			pData += 13;

	//			Write8(pData, 246);//F6
	//			intValue = 0;
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "m_iCoupons", 10);
	//			pData += 10;

	//			Write8(pData, 246);//F6
	//			intValue = 0;
	//			std::memcpy(pData, &intValue, sizeof(double));
	//			pData += sizeof(double);  // 移动到下一个数据的位置

	//			Write8(pData, 250);//FA
	//			Write8(pData, 13);//len
	//			memcpy(pData, "m_astItemInfo", 13);
	//			pData += 13;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0x00000272);
	//			CarTreasureInfo* Temp = NULL;
	//			{

	//				{
	//					int randomID;
	//					if (CarTreasures->JPTreasures.size() == 1) {
	//						randomID = 0;
	//					}
	//					else {
	//						std::random_device rd;
	//						std::mt19937 eng(rd());

	//						std::uniform_int_distribution<int> dis(0, CarTreasures->JPTreasures.size() - 1);
	//						randomID = dis(eng);
	//					}

	//					Temp = CarTreasures->JPTreasures[randomID];
	//				}
	//				if (!Temp) {
	//					return;
	//				}

	//			}
	//			{//十连抽第一个物品作为极品奖励，单独放奖池
	//				Write8(pData, 246);//F6
	//				intValue = 1;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 253); //FD
	//				Write32(pData, 0x0000005A);

	//				Write8(pData, 250);//FA
	//				Write8(pData, 14);//len
	//				memcpy(pData, "m_iAvailPeriod", 14);
	//				pData += 14;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->AvailPeriod; //期限
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 13);//len
	//				memcpy(pData, "m_ushItemType", 13);
	//				pData += 13;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->ItemType;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 10);//len
	//				memcpy(pData, "m_iItemNum", 10);
	//				pData += 10;

	//				Write8(pData, 246);//F6
	//				intValue = Temp->ItemNum;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置

	//				Write8(pData, 250);//FA
	//				Write8(pData, 9);//len
	//				memcpy(pData, "m_iItemID", 9);
	//				pData += 9;

	//				Write8(pData, 246);//F6     //第一个物品
	//				intValue = Temp->ItemId; //物品id
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置 第一个结束
	//			}
	//			PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
	//			for (size_t i = 0; i < 9;i++) {//十连抽后续奖励，次品
	//				{

	//					int IndexId;
	//					{
	//						int randomID;
	//						std::random_device rd;
	//						std::mt19937 eng(rd());
	//						std::uniform_int_distribution<int> dis(1, CarTreasures->MaxRate2);
	//						randomID = dis(eng);
	//						IndexId = GetRate2(randomID);
	//					}
	//					{
	//						if (CarTreasures->PtTreasureMap[IndexId].size() == 1) {
	//							Temp = CarTreasures->PtTreasureMap[IndexId][0];
	//						}
	//						else {
	//							int randomID;
	//							std::random_device rd;
	//							std::mt19937 eng(rd());
	//							std::uniform_int_distribution<int> dis(0, CarTreasures->PtTreasureMap[IndexId].size() - 1);
	//							randomID = dis(eng);
	//							Temp = CarTreasures->PtTreasureMap[IndexId][randomID];
	//						}

	//					}
	//					if (!Temp) {
	//						return;
	//					}
	//				}
	//				PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
	//				Write8(pData, 246);//F6
	//				intValue = 2 + i;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);

	//				Write8(pData, 253); //FD
	//				Write32(pData, 0x0000002C);

	//				Write8(pData, 251);//FB   
	//				Write8(pData, 4);//标签4，为期限
	//				Write8(pData, 246);//F6
	//				intValue = Temp->AvailPeriod; //期限
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);
	//				Write8(pData, 251);//FB
	//				Write8(pData, 5);
	//				Write8(pData, 246);//F6
	//				intValue = 0;
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);
	//				Write8(pData, 251);//FB
	//				Write8(pData, 6);
	//				Write8(pData, 246);//F6
	//				intValue = Temp->ItemNum;//数量
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);
	//				Write8(pData, 251);//FB
	//				Write8(pData, 7);

	//				Write8(pData, 246);//F6     //第二个物品
	//				intValue = Temp->ItemId; //物品id
	//				std::memcpy(pData, &intValue, sizeof(double));
	//				pData += sizeof(double);  // 移动到下一个数据的位置 第二个结束
	//			}
	//			Write8(pData, 253); //FD
	//			Write32(pData, 0x0000001E);

	//			Write8(pData, 250);//FA
	//			Write8(pData, 6);//len
	//			memcpy(pData, "Conpus", 6);
	//			pData += 6;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0);

	//			Write8(pData, 250);//FA
	//			Write8(pData, 10);//len
	//			memcpy(pData, "SuperMoney", 10);
	//			pData += 10;

	//			Write8(pData, 253); //FD
	//			Write32(pData, 0);


	//			len = pData - pBody;
	//			Set16(pBody, (WORD)len);
	//			pBody += len;
	//		}

	//		Write16(pBody, 0x0042);

	//		len = pBody - p;
	//		Set16(p, (WORD)len);
	//		p += len;
	//	}

	//	len = p - buf;

	//	SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
	//}
	if (Parameter6 == 0x0000F03F && PlayerDB_GetItemNum(Client->Uin, CarTreasure1->CarTreasureItemID) >= CarTreasure1->CarTreasureNum1) //单次抽奖
	{
		{
			PlayerDB_Reduce(Client->Uin, CarTreasure1->CarTreasureItemID, CarTreasure1->CarTreasureNum1);
			NotifyUseItemResult(Client, CarTreasure1->CarTreasureItemID, CarTreasure1->CarTreasureNum1, PlayerDB_GetItemNum(Client->Uin, CarTreasure1->CarTreasureItemID));
		}
		BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
		{ //Head
			BYTE* pHead = p;
			Write16(pHead, 0); //len

			Write32(pHead, Client->Uin); //Uin
			Write32(pHead, (DWORD)time(nullptr)); //Time
			Write8(pHead, 0); //Version
			Write8(pHead, 0); //Compress
			Write8(pHead, 0); //OptLength

			len = pHead - p;
			Set16(p, (WORD)len);
			p += len;
		}
		{ //Body
			BYTE* pBody = p;
			Write16(pBody, 0); //len

			{
				BYTE* pData = pBody;
				Write16(pData, 0); //MsgLen

				memset(pData, 0, 20);
				memcpy(pData, "DispatchCoResponse", 18);
				pData += 20;
				CarTreasureInfo* Temp = NULL;
				{

					int IndexId;
					{
						int randomID;
						std::random_device rd;
						std::mt19937 eng(rd());
						std::uniform_int_distribution<int> dis(1, CarTreasures->MaxRate);
						randomID = dis(eng);
						IndexId = GetRate(randomID);
					}
					{
						int randomID = 0;
						if (CarTreasures->TreasureMap[IndexId].size() > 1) {
							std::random_device rd;
							std::mt19937 eng(rd());
							std::uniform_int_distribution<int> dis(1, CarTreasures->TreasureMap[IndexId].size() - 1);
							randomID = dis(eng);
						}

						Temp = CarTreasures->TreasureMap[IndexId][randomID];
					}
					if (!Temp) {
						return;
					}
				}
				PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
				//Write8(pData, 246);//F6
				//std::memcpy(pData, &retValue, sizeof(double));
				//pData += sizeof(double);  // 移动到下一个数据的位置

				//Write8(pData, 246);//F6
				//double intValue = 0;
				//std::memcpy(pData, &intValue, sizeof(double));
				//pData += sizeof(double);  // 移动到下一个数据的位置
				Write8(pData, 246);
				Write32(pData, Parameter1);
				Write32(pData, Parameter2);

				Write8(pData, 246);
				Write32(pData, 0);
				Write32(pData, 0);

				Write8(pData, 253);//FD	
				Write32(pData, 0x000000BE);//消息数据长度 InfoLen

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_sItemNum", 10);
				pData += 10;

				Write8(pData, 246);//F6
				double intValue = 1;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_iSuperMoney", 13);
				pData += 13;

				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_iCoupons", 10);
				pData += 10;

				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_astItemInfo", 13);
				pData += 13;

				Write8(pData, 253); //FD
				Write32(pData, 0x00000068);

				{ //抽奖得到的单个物品的信息
					Write8(pData, 246);//F6
					intValue = 1;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 253); //FD
					Write32(pData, 0x0000005A);

					Write8(pData, 250);//FA
					Write8(pData, 14);//len
					memcpy(pData, "m_iAvailPeriod", 14);
					pData += 14;

					Write8(pData, 246);//F6
					intValue = Temp->AvailPeriod;  //期限
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 13);//len
					memcpy(pData, "m_ushItemType", 13);
					pData += 13;

					Write8(pData, 246);//F6
					intValue = Temp->ItemType;//物品类型
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 10);//len
					memcpy(pData, "m_iItemNum", 10);
					pData += 10;

					Write8(pData, 246);//F6
					intValue = Temp->ItemNum;  //数量
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 9);//len
					memcpy(pData, "m_iItemID", 9);
					pData += 9;
					intValue = Temp->ItemId;
					Write8(pData, 246);//F6
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置
				}
				Write8(pData, 253); //FD
				Write32(pData, 0x0000001E);

				Write8(pData, 250);//FA
				Write8(pData, 6);//len
				memcpy(pData, "Conpus", 6);
				pData += 6;

				Write8(pData, 253); //FD
				Write32(pData, 0);

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "SuperMoney", 10);
				pData += 10;

				Write8(pData, 253); //FD
				Write32(pData, 0);


				len = pData - pBody;
				Set16(pBody, (WORD)len);
				pBody += len;
			}

			Write16(pBody, 0xFD7D);

			len = pBody - p;
			Set16(p, (WORD)len);
			p += len;
		}

		len = p - buf;

		SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		delete[] buf;
	}
	else if (Parameter6 == 0x00002440 && PlayerDB_GetItemNum(Client->Uin, CarTreasure1->CarTreasureItemID) >= CarTreasure1->CarTreasureNum2)
	{
		{
			PlayerDB_Reduce(Client->Uin, CarTreasure1->CarTreasureItemID, CarTreasure1->CarTreasureNum2);
			NotifyUseItemResult(Client, CarTreasure1->CarTreasureItemID, CarTreasure1->CarTreasureNum2, PlayerDB_GetItemNum(Client->Uin, CarTreasure1->CarTreasureItemID));
		}
		BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
		{ //Head
			BYTE* pHead = p;
			Write16(pHead, 0); //len

			Write32(pHead, Client->Uin); //Uin
			Write32(pHead, (DWORD)time(nullptr)); //Time
			Write8(pHead, 0); //Version
			Write8(pHead, 0); //Compress
			Write8(pHead, 0); //OptLength

			len = pHead - p;
			Set16(p, (WORD)len);
			p += len;
		}
		{ //Body
			BYTE* pBody = p;
			Write16(pBody, 0); //len

			{
				BYTE* pData = pBody;
				Write16(pData, 0); //MsgLen

				memset(pData, 0, 20);
				memcpy(pData, "DispatchCoResponse", 18);
				pData += 20;

				//Write8(pData, 246);//F6
				//std::memcpy(pData, &retValue, sizeof(double));
				//pData += sizeof(double);  // 移动到下一个数据的位置

				//Write8(pData, 246);//F6
				//double intValue = 0;
				//std::memcpy(pData, &intValue, sizeof(double));
				//pData += sizeof(double);  // 移动到下一个数据的位置
				Write8(pData, 246);
				Write32(pData, Parameter1);
				Write32(pData, Parameter2);

				Write8(pData, 246);
				Write32(pData, 0);
				Write32(pData, 0);

				Write8(pData, 253);//FD	
				Write32(pData, 0x000002C8);//消息数据长度 InfoLen

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_sItemNum", 10);
				pData += 10;

				Write8(pData, 246);//F6
				double intValue = 10;   //总的获奖物品数目
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_iSuperMoney", 13);
				pData += 13;

				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_iCoupons", 10);
				pData += 10;

				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_astItemInfo", 13);
				pData += 13;

				Write8(pData, 253); //FD
				Write32(pData, 0x00000272);
				CarTreasureInfo* Temp = NULL;
				{

					{
						int randomID;
						if (CarTreasures->JPTreasures.size() == 1) {
							randomID = 0;
						}
						else {
							std::random_device rd;
							std::mt19937 eng(rd());

							std::uniform_int_distribution<int> dis(0, CarTreasures->JPTreasures.size() - 1);
							randomID = dis(eng);
						}

						Temp = CarTreasures->JPTreasures[randomID];
					}
					if (!Temp) {
						return;
					}

				}
				{//十连抽第一个物品作为极品奖励，单独放奖池
					Write8(pData, 246);//F6
					intValue = 1;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 253); //FD
					Write32(pData, 0x0000005A);

					Write8(pData, 250);//FA
					Write8(pData, 14);//len
					memcpy(pData, "m_iAvailPeriod", 14);
					pData += 14;

					Write8(pData, 246);//F6
					intValue = Temp->AvailPeriod; //期限
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 13);//len
					memcpy(pData, "m_ushItemType", 13);
					pData += 13;

					Write8(pData, 246);//F6
					intValue = Temp->ItemType;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 10);//len
					memcpy(pData, "m_iItemNum", 10);
					pData += 10;

					Write8(pData, 246);//F6
					intValue = Temp->ItemNum;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置

					Write8(pData, 250);//FA
					Write8(pData, 9);//len
					memcpy(pData, "m_iItemID", 9);
					pData += 9;

					Write8(pData, 246);//F6     //第一个物品
					intValue = Temp->ItemId; //物品id
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置 第一个结束
				}
				//DB_Begin(PlayerEm);//开启事务
				PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
				for (size_t i = 0; i < 9; i++) {//十连抽后续奖励，次品
					{

						int IndexId;
						{
							int randomID;
							std::random_device rd;
							std::mt19937 eng(rd());
							std::uniform_int_distribution<int> dis(1, CarTreasures->MaxRate2);
							randomID = dis(eng);
							IndexId = GetRate2(randomID);
						}
						{
							if (CarTreasures->PtTreasureMap[IndexId].size() == 1) {
								Temp = CarTreasures->PtTreasureMap[IndexId][0];
							}
							else {
								int randomID;
								std::random_device rd;
								std::mt19937 eng(rd());
								std::uniform_int_distribution<int> dis(0, CarTreasures->PtTreasureMap[IndexId].size() - 1);
								randomID = dis(eng);
								Temp = CarTreasures->PtTreasureMap[IndexId][randomID];
							}

						}
						if (!Temp) {
							return;
						}
					}
					PlayerDB_AddComItemTable(Client, Temp->ItemId, Temp->AvailPeriod, Temp->ExchangePieceNum);
					Write8(pData, 246);//F6
					intValue = 2 + i;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);

					Write8(pData, 253); //FD
					Write32(pData, 0x0000002C);

					Write8(pData, 251);//FB   
					Write8(pData, 4);//标签4，为期限
					Write8(pData, 246);//F6
					intValue = Temp->AvailPeriod; //期限
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);
					Write8(pData, 251);//FB
					Write8(pData, 5);
					Write8(pData, 246);//F6
					intValue = 0;
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);
					Write8(pData, 251);//FB
					Write8(pData, 6);
					Write8(pData, 246);//F6
					intValue = Temp->ItemNum;//数量
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);
					Write8(pData, 251);//FB
					Write8(pData, 7);

					Write8(pData, 246);//F6     //第二个物品
					intValue = Temp->ItemId; //物品id
					std::memcpy(pData, &intValue, sizeof(double));
					pData += sizeof(double);  // 移动到下一个数据的位置 第二个结束
				}
				Write8(pData, 253); //FD
				Write32(pData, 0x0000001E);
				//DB_Commit(PlayerEm);//提交事务
				Write8(pData, 250);//FA
				Write8(pData, 6);//len
				memcpy(pData, "Conpus", 6);
				pData += 6;

				Write8(pData, 253); //FD
				Write32(pData, 0);

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "SuperMoney", 10);
				pData += 10;

				Write8(pData, 253); //FD
				Write32(pData, 0);


				len = pData - pBody;
				Set16(pBody, (WORD)len);
				pBody += len;
			}

			Write16(pBody, 0x0042);

			len = pBody - p;
			Set16(p, (WORD)len);
			p += len;
		}

		len = p - buf;

		SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
	}
	else if (Parameter4 == 0x0000F03F)
	{
		UBeta87_ReqHeadAndHeadShokAvatarCfg* pMsg = reinterpret_cast<UBeta87_ReqHeadAndHeadShokAvatarCfg*>(acdatatest);
		pMsg->Uin = htonl(Client->Uin);
		pMsg->Time = htonl((DWORD)time(nullptr));
		pMsg->Parameter1 = htonl(Parameter1);
		pMsg->Parameter2 = htonl(Parameter2);
		SendToClient(Client, 24251, reinterpret_cast<PBYTE>(pMsg), 231, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		PlayerDB_UpdateComItemTable(Client, retValue4, retValue3, retValue2);
		if (retValue3 > 0) {
			int AvailPeriod = retValue3 * retValue2;
			int ItemNum = retValue2;
			int ItemID = retValue4;
			PlayerDB_AddItem(Client, Client->Uin, retValue4, 1, AvailPeriod, false);
			{
				BYTE* buf = new BYTE[8192]; if (!buf) { return; }
				BYTE* p = buf;
				size_t len;

				Write32(p, Client->Uin); // Uin
				Write32(p, Client->Uin); // SrcUin
				Write16(p, ItemNum);	 // ItemNum
				{
					for (size_t i = 0; i < ItemNum; i++)
					{
						BYTE* pItemInfo = p;
						Write16(pItemInfo, 0); // len

						Write32(pItemInfo, ItemID);
						Write32(pItemInfo, ItemNum);
						Write32(pItemInfo, AvailPeriod);
						Write8(pItemInfo, 0);
						Write32(pItemInfo, 0x66248290);
						Write32(pItemInfo, 0);
						Write16(pItemInfo, 0); // ItemType
						len = pItemInfo - p;
						Set16(p, (WORD)len);
						p += len;
					}
				}
				Write16(p, 0); // AttachLen
				Write16(p, 0); // AddKartNum
				Write8(p, 0); // IncRedPacketNum

				len = p - buf;
				SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
			}
		}
		else {
			PlayerDB_AddItem(Client, Client->Uin, retValue4, 1, retValue3, false);
			{
				int AvailPeriod = retValue3;
				int ItemNum = retValue2;
				int ItemID = retValue4;
				BYTE* buf = new BYTE[8192]; if (!buf) { return; }
				BYTE* p = buf;
				size_t len;

				Write32(p, Client->Uin); // Uin
				Write32(p, Client->Uin); // SrcUin
				Write16(p, ItemNum);	 // ItemNum
				{
					for (size_t i = 0; i < ItemNum; i++)
					{
						BYTE* pItemInfo = p;
						Write16(pItemInfo, 0); // len

						Write32(pItemInfo, ItemID);
						Write32(pItemInfo, ItemNum);
						Write32(pItemInfo, AvailPeriod);
						Write8(pItemInfo, 0);
						Write32(pItemInfo, 0x66248290);
						Write32(pItemInfo, 0);
						Write16(pItemInfo, 0); // ItemType
						len = pItemInfo - p;
						Set16(p, (WORD)len);
						p += len;
					}
				}
				Write16(p, 0); // AttachLen
				Write16(p, 0); // AddKartNum
				Write8(p, 0); // IncRedPacketNum

				len = p - buf;
				SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
			}
		}

	}
	else if (Parameter4 == 0x00000040 && Parameter7 == 71)//分解
	{
		BYTE* buf = new BYTE[8192]; BYTE* p = buf; size_t len;
		UINT ExchangePieceNum = PlayerDB_GetExchangePieceNum(Client, retValue4, retValue3, retValue2);
		{ //Head
			BYTE* pHead = p;
			Write16(pHead, 0); //len

			Write32(pHead, Client->Uin); //Uin
			Write32(pHead, (DWORD)time(nullptr)); //Time
			Write8(pHead, 0); //Version
			Write8(pHead, 0); //Compress
			Write8(pHead, 0); //OptLength

			len = pHead - p;
			Set16(p, (WORD)len);
			p += len;
		}
		{//Body
			BYTE* pBody = p;
			Write16(pBody, 0); //len
			{
				BYTE* pData = pBody;
				Write16(pData, 0); //MsgLen

				memset(pData, 0, 20);
				memcpy(pData, "DispatchCoResponse", 18);
				pData += 20;

				Write8(pData, 246);
				Write32(pData, Parameter1);
				Write32(pData, Parameter2);

				Write8(pData, 246);
				Write32(pData, 0);
				Write32(pData, 0);
				Write8(pData, 253);//FD	
				Write32(pData, 0x000000a9);//消息数据长度 InfoLen

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_astItemInfo", 13);
				pData += 13;

				Write8(pData, 253); //FD
				Write32(pData, 0x00000068);

				Write8(pData, 246);//F6
				double intValue = 1;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 253); //FD
				Write32(pData, 0x0000005A);

				Write8(pData, 250);//FA
				Write8(pData, 14);//len
				memcpy(pData, "m_iAvailPeriod", 14);
				pData += 14;
				Write8(pData, 246);//F6
				intValue = 0;  //期限
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_ushItemType", 13);
				pData += 13;
				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_iItemNum", 10);
				pData += 10;
				Write8(pData, 246);//F6

				intValue = ExchangePieceNum;  //数量   需要查库看这个物品的分解数量，根据retValue4
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 9);//len
				memcpy(pData, "m_iItemID", 9);
				pData += 9;

				Write8(pData, 246);//F6
				intValue = retValue4; //物品id
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置 

				Write8(pData, 250);//FA
				Write8(pData, 10);//len
				memcpy(pData, "m_sItemNum", 10);
				pData += 10;
				Write8(pData, 246);//F6
				intValue = 1; //物品 
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 13);//len
				memcpy(pData, "m_iSuperMoney", 13);
				pData += 13;
				Write8(pData, 246);//F6
				intValue = 0; //物品
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				len = pData - pBody;
				Set16(pBody, (WORD)len);
				pBody += len;
			}
			Write16(pBody, 0xFD7D);
			len = pBody - p;
			Set16(p, (WORD)len);
			p += len;
		}
		len = p - buf;
		SendToClient(Client, 24251, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response); delete[] buf;
		PlayerDB_UpdateComItemTable(Client, retValue4, retValue3, retValue2);
		if (retValue3 > 0) {
			int AvailPeriod = 0;
			int ItemNum = ExchangePieceNum;
			int ItemID = 94880;
			PlayerDB_AddItem(Client, Client->Uin, ItemID, ItemNum, AvailPeriod, false);
			{
				BYTE* buf = new BYTE[8192]; if (!buf) { return; }
				BYTE* p = buf;
				size_t len;

				Write32(p, Client->Uin); // Uin
				Write32(p, Client->Uin); // SrcUin
				Write16(p, 1);	 // ItemNum
				int ItemSpNum = PlayerDB_GetItemNum(Client->Uin, 94880);
				{
					for (size_t i = 0; i < 1; i++)
					{
						BYTE* pItemInfo = p;
						Write16(pItemInfo, 0); // len

						Write32(pItemInfo, ItemID);
						Write32(pItemInfo, ItemSpNum);
						Write32(pItemInfo, AvailPeriod);
						Write8(pItemInfo, 0);
						Write32(pItemInfo, 0x66248290);
						Write32(pItemInfo, 0);
						Write16(pItemInfo, 0); // ItemType
						len = pItemInfo - p;
						Set16(p, (WORD)len);
						p += len;
					}
				}
				Write16(p, 0); // AttachLen
				Write16(p, 0); // AddKartNum
				Write8(p, 0); // IncRedPacketNum

				len = p - buf;
				SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
			}
		}
		else {

			{
				int AvailPeriod = 0;
				int ItemNum = ExchangePieceNum;
				int ItemID = 94880;
				PlayerDB_AddItem(Client, Client->Uin, 94880, ItemNum, AvailPeriod, false);
				BYTE* buf = new BYTE[8192]; if (!buf) { return; }
				BYTE* p = buf;
				size_t len;
				int ItemSpNum = PlayerDB_GetItemNum(Client->Uin, 94880);
				Write32(p, Client->Uin); // Uin
				Write32(p, Client->Uin); // SrcUin
				Write16(p, 1);	 // ItemNum
				{
					for (size_t i = 0; i < 1; i++)
					{
						BYTE* pItemInfo = p;
						Write16(pItemInfo, 0); // len

						Write32(pItemInfo, ItemID);
						Write32(pItemInfo, ItemSpNum);
						Write32(pItemInfo, AvailPeriod);
						Write8(pItemInfo, 0);
						Write32(pItemInfo, 0x66248290);
						Write32(pItemInfo, 0);
						Write16(pItemInfo, 0); // ItemType
						len = pItemInfo - p;
						Set16(p, (WORD)len);
						p += len;
					}
				}
				Write16(p, 0); // AttachLen
				Write16(p, 0); // AddKartNum
				Write8(p, 0); // IncRedPacketNum

				len = p - buf;
				SendToClient(Client, 529, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify); delete[] buf;
			}
		}
	}
	else if (Parameter4 == 0x00000040 && Parameter7 > 71)//全部分解
	{
		ResponseStartGame(Client, "手动分解OK？");
	}
	else
	{
		UBeta87_ReqHeadAndHeadShokAvatarCfg* pMsg = reinterpret_cast<UBeta87_ReqHeadAndHeadShokAvatarCfg*>(acduobaoquanbugou);
		pMsg->Uin = htonl(Client->Uin);
		pMsg->Time = htonl((DWORD)time(nullptr));
		pMsg->Parameter1 = htonl(Parameter1);
		pMsg->Parameter2 = htonl(Parameter2);
		SendToClient(Client, 24251, reinterpret_cast<PBYTE>(pMsg), 148, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	}

}


void RequestRankedMatchTopRaceOpt(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;

	UINT Uin = Read32(p);
	short OptType = Read16(p);
	UINT Para0 = Read32(p);
	ResponseRankedMatchTopRaceOpt(Client, OptType, Para0);
}
void ResponseRankedMatchTopRaceOpt(ClientNode* Client, short OptType, UINT Para0)
{
	//BYTE buf[65500]; BYTE* p = buf; WORD len;
	BYTE* buf = new BYTE[8192]; if (!buf) { return; }; BYTE* p = buf; WORD len;
	Write32(p, Client->Uin);//Uin
	Write16(p, 0);//ResultID
	Write16(p, OptType);//OptType
	Write32(p, Para0);//Para0
	Write8(p, 0);//ParaNum
	//Write32(p, 0);//ParaList[]
	Write8(p, 1);//HasTopRaceInfo
	for (size_t i = 0; i < 1; i++)
	{//TopRaceInfo
		BYTE* pTopRaceInfo = p;
		Write16(pTopRaceInfo, 0);//len

		Write32(pTopRaceInfo, 9999);//TopRaceScore
		Write8(pTopRaceInfo, 0);//CanCertifcJoin
		{//TopRaceCfgToClnt
			BYTE* pTopRaceCfgToClnt = pTopRaceInfo;
			Write16(pTopRaceCfgToClnt, 0);//len

			Write32(pTopRaceCfgToClnt, 0x0134d7c5);//PreviewDate
			Write32(pTopRaceCfgToClnt, 0x0134d82c);//OpenDate
			Write32(pTopRaceCfgToClnt, 0x00030d40);//CloseDate
			Write32(pTopRaceCfgToClnt, 0x0003a980);//OpenTime
			Write32(pTopRaceCfgToClnt, 0x00000000);//CloseTime
			Write32(pTopRaceCfgToClnt, 0x06010000);//ChallengeCostScore
			Write8(pTopRaceCfgToClnt, 0);//ChallengeRoundNums
			Write8(pTopRaceCfgToClnt, 0x63);//TopRaceScoreConvertRate
			Write16(pTopRaceCfgToClnt, 0);//WeekGodFrameRankLimit
			Write16(pTopRaceCfgToClnt, 0x01f4);//WeekGodAppellationRankLimit
			{//SeaonAwardCfg
				BYTE* pSeaonAwardCfg = pTopRaceCfgToClnt;
				Write16(pSeaonAwardCfg, 0);//len

				Write16(pSeaonAwardCfg, 3);//EffectAwardNum
				{//EffectAwardCfg
					BYTE* pEffectAwardCfg = pSeaonAwardCfg;
					Write16(pEffectAwardCfg, 0);//len

					Write32(pEffectAwardCfg, 2);//EffectID
					Write32(pEffectAwardCfg, 0x000001f4);//CondLimit
					Write8(pEffectAwardCfg, 1);//AwardMethod

					len = (WORD)(pEffectAwardCfg - pSeaonAwardCfg);
					Set16(pSeaonAwardCfg, len);
					pSeaonAwardCfg += len;
				}

				{//EffectAwardCfg
					BYTE* pEffectAwardCfg = pSeaonAwardCfg;
					Write16(pEffectAwardCfg, 0);//len

					Write32(pEffectAwardCfg, 3);//EffectID
					Write32(pEffectAwardCfg, 0x000003e8);//CondLimit
					Write8(pEffectAwardCfg, 1);//AwardMethod

					len = (WORD)(pEffectAwardCfg - pSeaonAwardCfg);
					Set16(pSeaonAwardCfg, len);
					pSeaonAwardCfg += len;
				}

				{//EffectAwardCfg
					BYTE* pEffectAwardCfg = pSeaonAwardCfg;
					Write16(pEffectAwardCfg, 0);//len

					Write32(pEffectAwardCfg, 1);//EffectID
					Write32(pEffectAwardCfg, 0x000005dc);//CondLimit
					Write8(pEffectAwardCfg, 1);//AwardMethod

					len = (WORD)(pEffectAwardCfg - pSeaonAwardCfg);
					Set16(pSeaonAwardCfg, len);
					pSeaonAwardCfg += len;
				}
				{//FrameAwardCfg
					BYTE* pFrameAwardCfg = pSeaonAwardCfg;
					Write16(pFrameAwardCfg, 0);//len

					Write32(pFrameAwardCfg, 5);//FrameID
					Write32(pFrameAwardCfg, 0x00021b4c);//ActiveItemID
					Write32(pFrameAwardCfg, 0x000007d0);//CondLimit
					Write8(pFrameAwardCfg, 1);//AwardMethod

					len = (WORD)(pFrameAwardCfg - pSeaonAwardCfg);
					Set16(pSeaonAwardCfg, len);
					pSeaonAwardCfg += len;
				}

				len = (WORD)(pSeaonAwardCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}
			Write8(pTopRaceCfgToClnt, 9);//ScoreGradeNum
			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x00000000);//MinScore
				Write32(pScoreCfg, 0x00000064);//MaxScore
				Write32(pScoreCfg, 0x00000000);//StartChallengeCostScore
				Write32(pScoreCfg, 0x0000000f);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000012);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000014);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000016);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000018);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff6);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffe7);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x00000065);//MinScore
				Write32(pScoreCfg, 0x000001f4);//MaxScore
				Write32(pScoreCfg, 0x00000005);//StartChallengeCostScore
				Write32(pScoreCfg, 0x0000000f);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000012);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000014);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000016);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000018);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff6);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffe7);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x000001f5);//MinScore
				Write32(pScoreCfg, 0x000003e8);//MaxScore
				Write32(pScoreCfg, 0x00000005);//StartChallengeCostScore
				Write32(pScoreCfg, 0x0000000d);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000f);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000011);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000013);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000015);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff7);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffec);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x000003e9);//MinScore
				Write32(pScoreCfg, 0x000005dc);//MaxScore
				Write32(pScoreCfg, 0x0000000a);//StartChallengeCostScore
				Write32(pScoreCfg, 0x0000000b);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000d);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000013);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000015);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff7);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffec);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x000005dd);//MinScore
				Write32(pScoreCfg, 0x000007d0);//MaxScore
				Write32(pScoreCfg, 0x0000000f);//StartChallengeCostScore
				Write32(pScoreCfg, 0x00000009);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000a);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000e);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000014);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff8);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffef);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x000007d1);//MinScore
				Write32(pScoreCfg, 0x000009c4);//MaxScore
				Write32(pScoreCfg, 0x0000000f);//StartChallengeCostScore
				Write32(pScoreCfg, 0x00000007);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000009);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000e);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000014);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffb);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff0);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x000009c5);//MinScore
				Write32(pScoreCfg, 0x00000bb8);//MaxScore
				Write32(pScoreCfg, 0x00000014);//StartChallengeCostScore
				Write32(pScoreCfg, 0x00000007);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000009);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000b);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000d);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffc);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffff1);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x00000bb9);//MinScore
				Write32(pScoreCfg, 0x00000dac);//MaxScore
				Write32(pScoreCfg, 0x00000019);//StartChallengeCostScore
				Write32(pScoreCfg, 0x00000007);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000009);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000b);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000d);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffc);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffec);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}

			{//ScoreCfg
				BYTE* pScoreCfg = pTopRaceCfgToClnt;
				Write16(pScoreCfg, 0);//len

				Write32(pScoreCfg, 0x00000dad);//MinScore
				Write32(pScoreCfg, 0x0000270f);//MaxScore
				Write32(pScoreCfg, 0x00000019);//StartChallengeCostScore
				Write32(pScoreCfg, 0x00000007);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000009);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000b);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x0000000d);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000010);//AddScoreByWinNum[]
				Write32(pScoreCfg, 0x00000000);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffff);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffe);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xfffffffc);//DecrScoreByWinNum[]
				Write32(pScoreCfg, 0xffffffec);//DecrScoreByWinNum[]

				len = (WORD)(pScoreCfg - pTopRaceCfgToClnt);
				Set16(pTopRaceCfgToClnt, len);
				pTopRaceCfgToClnt += len;
			}
			Write16(pTopRaceCfgToClnt, 0x0022);//SeasonMapNums
			Write16(pTopRaceCfgToClnt, 0x0000007a);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000007b);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000085);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000d0);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000a7);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000b5);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000b9);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000bd);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000189);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000c2);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000016c);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000d4);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000de);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000e7);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000ef);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000fe);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000010a);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000124);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000149);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000014c);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000153);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000001b4);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000007c);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000178);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000001b3);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000018a);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000018d);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000018f);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000106);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000114);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000099);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x000000c7);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x00000084);//SeasonMapID[]
			Write16(pTopRaceCfgToClnt, 0x0000011b);//SeasonMapID[]

			Write8(pTopRaceCfgToClnt, 0x1a);//MinJoinGradeLev
			Write8(pTopRaceCfgToClnt, 0);//MinJoinChildLev

			len = (WORD)(pTopRaceCfgToClnt - pTopRaceInfo);
			Set16(pTopRaceInfo, len);
			pTopRaceInfo += len;
		}
		Write8(pTopRaceInfo, 1);//HasCertifcInfo
		for (size_t i = 0; i < 1; i++)
		{//CertifcInfo
			BYTE* pCertifcInfo = pTopRaceInfo;
			Write16(pCertifcInfo, 0);//len

			Write8(pCertifcInfo, 0);//CertifctNeedMapNums
			Write8(pCertifcInfo, 0);//MaxRefreshCertifctMapCnt
			Write8(pCertifcInfo, 0);//CertifcMapSuccTag
			Write8(pCertifcInfo, 0);//LeftRefreshMapNum
			Write8(pCertifcInfo, 0);//NeedCeritfcMapNum
			Write8(pCertifcInfo, 1);
			Write16(pCertifcInfo, 1);
			//for (size_t i = 0; i < 1; i++)
			//{//CerificMapCfg
			//	BYTE* pCerificMapCfg = pCertifcInfo;
			//	Write16(pCerificMapCfg, 0);//len

			//	Write32(pCerificMapCfg, 0);//MapID
			//	Write32(pCerificMapCfg, 0);//FinTime

			//	len = (WORD)(pCerificMapCfg - pCertifcInfo);
			//	Set16(pCertifcInfo, len);
			//	pCertifcInfo += len;
			//}

			len = (WORD)(pCertifcInfo - pTopRaceInfo);
			Set16(pTopRaceInfo, len);
			pTopRaceInfo += len;
		}
		Write8(pTopRaceInfo, 0);//HasChallengeInfo
		//for (size_t i = 0; i < n; i++)
		//{//ChallengeInfo
		//	BYTE* pChallengeInfo = pTopRaceInfo;
		//	Write16(pChallengeInfo, 0);//len

		//	Write32(pChallengeInfo, 0);//ChallengeScore
		//	Write8(pChallengeInfo, 0);//ChallengeWinTag
		//	Write8(pChallengeInfo, 0);//ChallengeRound

		//	len = (WORD)(pChallengeInfo - pTopRaceInfo);
		//	Set16(pTopRaceInfo, len);
		//	pTopRaceInfo += len;
		//}
		Write8(pTopRaceInfo, 0);//FinishCertifc
		Write8(pTopRaceInfo, 0);//ReachMinJoinGradeCurSeason

		len = (WORD)(pTopRaceInfo - p);
		Set16(p, len);
		p += len;
	}
	Write32(p, 0);//SeasonRecordNum
	Write32(p, 0);//SeasonRecordNum
	Write32(p, 0);//SeasonRecordNum
	Write8(p, 0);//SeasonRecordNum
	//for (size_t i = 0; i < n; i++)
	//{//SeasonRecords
	//	BYTE* pSeasonRecords = p;
	//	Write16(pSeasonRecords, 0);//len

	//	Write32(pSeasonRecords, 0);//SeasonID
	//	Write32(pSeasonRecords, 0);//TopRaceScore
	//	Write32(pSeasonRecords, 0);//Rank
	//	Write32(pSeasonRecords, 0);//RaceNum
	//	Write32(pSeasonRecords, 0);//WinNum
	//	Write32(pSeasonRecords, 0);//TotalThreeWinNum
	//	Write32(pSeasonRecords, 0);//TotalFourWinNum
	//	Write32(pSeasonRecords, 0);//TotalFiveWinNum
	//	Write16(pSeasonRecords, 0);//MaxContinWinNum

	//	len = (WORD)(pSeasonRecords - p);
	//	Set16(p, len);
	//	p += len;
	//}

	len = (WORD)(p - buf);
	SendToClient(Client, 28435, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
	delete[] buf;
}
AuctionCfg* AuctionConfig = NULL;
void LoadAuctionCfg()
{
	int allitem = 0;
	try
	{
		AuctionConfig = new AuctionCfg;
		YAML::Node Config = YAML::LoadFile(".\\Config\\AuctionCfg.yml");
		AuctionConfig->Open = Config["Open"].as<int>();
		AuctionConfig->Content = Config["Content"].as<std::string>();

		YAML::Node AuctionCfgItems = Config["Items"];
		allitem = AuctionCfgItems.size();
		AuctionConfig->AuctionItemNum = allitem;
		AuctionConfig->AuctionItems = new AuctionItemInfo[allitem];
		memset(AuctionConfig->AuctionItems, 0, sizeof(AuctionItemInfo) * allitem);

		for (int j = 0; j < allitem; j++)
		{
			YAML::Node ItemCfg = AuctionCfgItems[j];
			AuctionConfig->AuctionItems[j].ItemID = ItemCfg["ItemId"].as<int>();
			AuctionConfig->AuctionItems[j].ItemNum = ItemCfg["ItemNum"].as<int>();
			AuctionConfig->AuctionItems[j].AvailPeriod = ItemCfg["AvailPeriod"].as<int>();
			AuctionConfig->AuctionItems[j].StartingPrice = ItemCfg["StartingPrice"].as<int>();
			AuctionConfig->AuctionItems[j].IncreasePrice = ItemCfg["IncreasePrice"].as<int>();
			AuctionConfig->AuctionItems[j].CommodityId = ItemCfg["CommodityId"].as<int>();
			AuctionConfig->AuctionItems[j].Time = ItemCfg["Time"].as<std::string>();
			ItemCfg.reset();
		}
		printf("Load AuctionCfg Success!\n");
	}
	catch (const std::exception&)
	{
		printf("Load AuctionCfg Error!\n");
	}
}

time_t StringToTimeStamp2(const char* str) {
	struct tm tm_;
	int year, month, day, hour, minute, second;
	sscanf(str, "%d-%d-%d %d:%d:%d", &year, &month, &day, &hour, &minute, &second);
	tm_.tm_year = year - 1900;
	tm_.tm_mon = month - 1;
	tm_.tm_mday = day;
	tm_.tm_hour = hour;
	tm_.tm_min = minute;
	tm_.tm_sec = second;
	tm_.tm_isdst = 0;
	time_t timeStamp = mktime(&tm_);
	return timeStamp;
}



void NotifyClientSucessAuction(ClientNode* Client, UCHAR CommodityId, int BidPrice, int ItemId, int ItemAvailPeriod, int ItemNumber)//拍卖成功
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	{ //UnpayCommodity
		BYTE* pUnpayCommodity = p;
		Write16(pUnpayCommodity, 0); //len

		Write32(pUnpayCommodity, 0); //AuctionId
		Write8(pUnpayCommodity, CommodityId); //CommodityId
		Write32(pUnpayCommodity, BidPrice); //BidPrice
		Write32(pUnpayCommodity, 0); //BidTime
		Write32(pUnpayCommodity, ItemId); //ItemId
		Write32(pUnpayCommodity, ItemAvailPeriod); //ItemAvailPeriod
		Write32(pUnpayCommodity, ItemNumber); //ItemNumber
		Write8(pUnpayCommodity, 0); //AuctionType

		len = pUnpayCommodity - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 11417, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}

void CheckAuctionTime()
{
	if (AuctionConfig->Open != 1)
	{
		return;
	}
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	time_t curTm = time(0);
	time_t timeStamp;
	int BidPrice = 0;
	int BidUin = 0;
	for (int i = 0; i < AuctionConfig->AuctionItemNum; i++)
	{
		timeStamp = StringToTimeStamp2(AuctionConfig->AuctionItems[i].Time.c_str());
		if (curTm >= timeStamp)
		{

			sql = "SELECT BidPrice,BidUin  FROM AuctionInfo  WHERE CommodityId=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, AuctionConfig->AuctionItems[i].CommodityId);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					BidPrice = sqlite3_column_int(stmt, 0);
					BidUin = sqlite3_column_int(stmt, 1);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			if (BidUin > 10000)
			{
				sql = "BEGIN"; //开始事务
				result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
				sql = "INSERT INTO AuctionUnPayInfo(BidUin,CommodityId,BidPrice,ItemId,ItemAvailPeriod,ItemNumber) VALUES(?,?,?,?,?,?);";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, BidUin);
					sqlite3_bind_int(stmt, 2, AuctionConfig->AuctionItems[i].CommodityId);
					sqlite3_bind_int(stmt, 3, BidPrice);
					sqlite3_bind_int(stmt, 4, AuctionConfig->AuctionItems[i].ItemID);
					sqlite3_bind_int(stmt, 5, AuctionConfig->AuctionItems[i].AvailPeriod);
					sqlite3_bind_int(stmt, 6, AuctionConfig->AuctionItems[i].ItemNum);
					sqlite3_step(stmt);
				}
				sqlite3_finalize(stmt);
				stmt = NULL;

				if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM AuctionInfo WHERE CommodityId=?;", -1, &stmt, NULL) == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, AuctionConfig->AuctionItems[i].CommodityId);
					sqlite3_step(stmt);
				}
				sql = "COMMIT"; //提交事务
				result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
				ClientNode* DstClient = GetClient(BidUin);
				if (DstClient)
				{
					NotifyClientSucessAuction(DstClient, AuctionConfig->AuctionItems[i].CommodityId, BidPrice, AuctionConfig->AuctionItems[i].ItemID, AuctionConfig->AuctionItems[i].AvailPeriod, AuctionConfig->AuctionItems[i].ItemNum);
				}
				BidPrice = 0;
				BidUin = 0;
			}
		}
	}
}

void ResponseGetAuctionCfg(ClientNode* Client, UINT Uin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	Write8(p, AuctionConfig->Open); //HasAuctionCfg
	for (size_t i = 0; i < AuctionConfig->Open; i++)
	{ //AuctionCfg
		BYTE* pAuctionCfg = p;
		Write16(pAuctionCfg, 0); //len

		Write32(pAuctionCfg, 0); //Version
		Write32(pAuctionCfg, 0); //AuctionId
		Write32(pAuctionCfg, 0); //BeginTime
		Write32(pAuctionCfg, 0); //CalcTime
		Write32(pAuctionCfg, 0); //EndTime
		Write8(pAuctionCfg, AuctionConfig->AuctionItemNum); //CommodityNumber
		for (size_t j = 0; j < AuctionConfig->AuctionItemNum; j++)
		{ //CommodityCfg
			BYTE* pCommodityCfg = pAuctionCfg;
			Write16(pCommodityCfg, 0); //len

			Write32(pCommodityCfg, AuctionConfig->AuctionItems[j].ItemID); //ItemId
			Write32(pCommodityCfg, AuctionConfig->AuctionItems[j].AvailPeriod); //ItemAvailPeriod
			Write32(pCommodityCfg, AuctionConfig->AuctionItems[j].ItemNum); //ItemNumber
			Write32(pCommodityCfg, AuctionConfig->AuctionItems[j].StartingPrice); //StartingPrice 
			Write32(pCommodityCfg, AuctionConfig->AuctionItems[j].IncreasePrice); //IncreasePrice 
			Write8(pCommodityCfg, AuctionConfig->AuctionItems[j].CommodityId); //CommodityId
			Write8(pCommodityCfg, 0); //DescLen

			len = pCommodityCfg - pAuctionCfg;
			Set16(pAuctionCfg, (WORD)len);
			pAuctionCfg += len;
		}
		Write32(pAuctionCfg, 0); //PreviewTime
		Write8(pAuctionCfg, 0); //AuctionType

		len = pAuctionCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, AuctionConfig->Open); //HasBulletin 
	for (size_t i = 0; i < AuctionConfig->Open; i++)
	{ //Bulletin
		BYTE* pBulletin = p;
		Write16(pBulletin, 0); //len

		Write32(pBulletin, 0); //Version
		Write8(pBulletin, AuctionConfig->Content.length()); //ContentLen
		memcpy(pBulletin, AuctionConfig->Content.c_str(), AuctionConfig->Content.length());
		pBulletin += AuctionConfig->Content.length();
		len = pBulletin - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //LeftTime 
	Write8(p, AuctionConfig->Open); //hasBegan 
	Write32(p, 0); //QBCouponsID
	Write8(p, 0); //LastAuctionType

	len = p - buf;
	SendToClient(Client, 11411, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestGetAuctionCfg(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT ClientAuctionCfgVersion = Read32(p);
	UINT ClientBulletinVersion = Read32(p);
	UINT ClientAuctionId = Read32(p);
	ResponseGetAuctionCfg(Client, Uin);
}

void ResponseGetParticipateAuction(ClientNode* Client, UINT Uin)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int UnPayNumber = 0;
	int CurParticipateNumber = 0;
	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	BYTE* pUnPayNumber = p;
	Write8(p, 0); //UnPayNumber


	sql = "select * from AuctionUnPayInfo where BidUin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			UnPayNumber++;
			{ //UnPayCommodity
				BYTE* pUnPayCommodity = p;
				Write16(pUnPayCommodity, 0); //len

				Write32(pUnPayCommodity, 0); //AuctionId
				Write8(pUnPayCommodity, sqlite3_column_int(stmt, 1)); //CommodityId
				Write32(pUnPayCommodity, sqlite3_column_int(stmt, 2)); //BidPrice
				Write32(pUnPayCommodity, 0); //BidTime
				Write32(pUnPayCommodity, sqlite3_column_int(stmt, 3)); //ItemId
				Write32(pUnPayCommodity, sqlite3_column_int(stmt, 4)); //ItemAvailPeriod
				Write32(pUnPayCommodity, sqlite3_column_int(stmt, 5)); //ItemNumber
				Write8(pUnPayCommodity, 0); //AuctionType

				len = pUnPayCommodity - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set8(pUnPayNumber, UnPayNumber);


	BYTE* pCurParticipateNumber = p;
	Write8(p, 0); //CurParticipateNumber
	sql = "select CommodityId from AuctionInfo where BidUin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			CurParticipateNumber++;
			{ //CurParticipate
				BYTE* pCurParticipate = p;
				Write16(pCurParticipate, 0); //len

				Write32(pCurParticipate, 0); //AuctionId
				Write8(pCurParticipate, sqlite3_column_int(stmt, 0)); //CommodityId

				len = pCurParticipate - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	Set8(pCurParticipateNumber, CurParticipateNumber);


	len = p - buf;
	SendToClient(Client, 11412, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetParticipateAuction(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetParticipateAuction(Client, Uin);
}

void ResponsePayAuctionCommodity(ClientNode* Client, UINT Uin, UCHAR CommodityId)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	Write32(p, 0); //AuctionId
	Write8(p, CommodityId); //CommodityId
	Write8(p, 0); //AuctionType

	len = p - buf;
	SendToClient(Client, 11418, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestPayAuctionCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;



	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT AuctionId = Read32(p);
	UCHAR CommodityId = Read8(p);
	int BidPrice = 0;
	ItemInfo Item = { 0 };
	sql = " SELECT BidPrice,ItemId,ItemAvailPeriod,ItemNumber FROM AuctionUnPayInfo WHERE CommodityId=? and BidUin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, CommodityId);
		sqlite3_bind_int(stmt, 2, Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			BidPrice = sqlite3_column_int(stmt, 0);
			Item.ItemID = sqlite3_column_int(stmt, 1);
			Item.AvailPeriod = sqlite3_column_int(stmt, 2);
			Item.ItemNum = sqlite3_column_int(stmt, 3);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (Client->SuperMoney <= BidPrice)
	{
		ResponseStartGame(Client, "点券不足!");
		return;
	}
	Client->SuperMoney -= BidPrice;
	NotifyClientUpdateMoneyExp(Client);

	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sql = "UPDATE BaseInfo SET SuperMoney=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->SuperMoney);
		sqlite3_bind_int(stmt, 2, Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM AuctionUnPayInfo WHERE CommodityId=? and BidUin=?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, CommodityId);
		sqlite3_bind_int(stmt, 2, Uin);
		sqlite3_step(stmt);
	}

	Item.ItemNum = PlayerDB_AddItem(Client, Client->Uin, Item.ItemID, Item.ItemNum, Item.AvailPeriod, 0);
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);

	NotifyClientAddItem(Client, 1, &Item);
	ResponsePayAuctionCommodity(Client, Uin, CommodityId);
}


void ResponseGetCurAuctionInfo(ClientNode* Client, UINT Uin)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* NickName = NULL;
	char* newname = NULL;
	int AuctionNumber = 0;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	Write32(p, 0); //AuctionId
	BYTE* pAuctionNumber = p;
	Write8(p, 0); //AuctionNumber
	sql = " SELECT A.BidUin,A.BidPrice,A.BidNumber,CommodityId,B.NickName  FROM AuctionInfo A join BaseInfo B on A.BidUin=B.Uin;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{
			AuctionNumber++;
			NickName = (char*)sqlite3_column_text(stmt, 4);
			newname = myutf8trans(NickName);

			{ //CurAuctionInfo
				BYTE* pCurAuctionInfo = p;
				Write16(pCurAuctionInfo, 0); //len

				Write32(pCurAuctionInfo, sqlite3_column_int(stmt, 0)); //BidUin
				Write32(pCurAuctionInfo, sqlite3_column_int(stmt, 1)); //BidPrice
				Write32(pCurAuctionInfo, sqlite3_column_int(stmt, 2)); //BidNumber
				Write8(pCurAuctionInfo, sqlite3_column_int(stmt, 3)); //CommodityId
				Write8(pCurAuctionInfo, 17); //NameLength
				memset(pCurAuctionInfo, 0, 17);
				if (newname)
				{
					memcpy(pCurAuctionInfo, newname, strlen(newname));
					delete[] newname;
					newname = NULL;
				}
				pCurAuctionInfo += 17;
				len = pCurAuctionInfo - p;
				Set16(p, (WORD)len);
				p += len;
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Set8(pAuctionNumber, AuctionNumber);

	len = p - buf;
	SendToClient(Client, 11413, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetCurAuctionInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetCurAuctionInfo(Client, Uin);
}

void ResponseGetAuctionList(ClientNode* Client, UINT Uin)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* NickName = NULL;
	char* newname = NULL;
	int ListSize = 0;
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	Write32(p, 0); //AuctionId
	BYTE* pListSize = p;
	Write16(p, 0); //ListSize

	sql = "SELECT A.BidUin,A.BidPrice,A.CommodityId,B.NickName  FROM AuctionUnPayInfo A join BaseInfo B on A.BidUin=B.Uin;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW)
		{

			NickName = (char*)sqlite3_column_text(stmt, 3);
			newname = myutf8trans(NickName);
			{ //HistoryList
				BYTE* pHistoryList = p;
				Write16(pHistoryList, 0); //len

				Write32(pHistoryList, sqlite3_column_int(stmt, 0)); //BidUin
				Write32(pHistoryList, sqlite3_column_int(stmt, 1)); //BidPrice
				Write8(pHistoryList, sqlite3_column_int(stmt, 2)); //CommodityId
				Write8(pHistoryList, 17); //NameLength
				memset(pHistoryList, 0, 17);
				if (newname)
				{
					memcpy(pHistoryList, newname, strlen(newname));
					delete[] newname;
					newname = NULL;
				}
				pHistoryList += 17;
				Write32(pHistoryList, ListSize); //SeqId

				len = pHistoryList - p;
				Set16(p, (WORD)len);
				p += len;
			}
			ListSize++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	Set16(pListSize, ListSize);
	len = p - buf;
	SendToClient(Client, 11414, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetAuctionList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT StartSeqId = Read32(p);
	ResponseGetAuctionList(Client, Uin);
}



void ResponseBidAuctionCommodity(ClientNode* Client, UINT Uin, UCHAR CommodityId, UINT BidPrice, int BidNumber, short Result)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, Result); //Result
	Write32(p, 0); //AuctionId
	{ //CurAunctionInfo
		BYTE* pCurAunctionInfo = p;
		Write16(pCurAunctionInfo, 0); //len

		Write32(pCurAunctionInfo, Uin); //BidUin
		Write32(pCurAunctionInfo, BidPrice); //BidPrice
		Write32(pCurAunctionInfo, BidNumber); //BidNumber
		Write8(pCurAunctionInfo, CommodityId); //CommodityId
		Write8(pCurAunctionInfo, 17); //NameLength
		memcpy(pCurAunctionInfo, Client->NickName, 17);
		pCurAunctionInfo += 17;

		len = pCurAunctionInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 11415, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestBidAuctionCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT AuctionId = Read32(p);
	UCHAR CommodityId = Read8(p);
	int BidPrice = Read32(p);

	int BidPriceSql = 0;
	int BidNumberSql = 0;
	int hasBid = 1;
	time_t curTm = time(0);
	time_t timeStamp = StringToTimeStamp2(AuctionConfig->AuctionItems[CommodityId].Time.c_str());
	if (curTm >= timeStamp)
	{
		ResponseBidAuctionCommodity(Client, Uin, CommodityId, BidPrice, 0, 1);
		ResponseStartGame(Client, "该商品拍卖时间已截止!");
		return;
	}

	char HasUnPay = 0;
	sql = "SELECT 1 FROM AuctionUnPayInfo  WHERE BidUin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			HasUnPay = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (HasUnPay)
	{
		ResponseBidAuctionCommodity(Client, Uin, CommodityId, BidPrice, 0, 1);
		ResponseStartGame(Client, "请先购买竞拍成功的商品后再进行出价!");
		return;
	}



	sql = "SELECT BidPrice,BidNumber FROM AuctionInfo  WHERE CommodityId=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, CommodityId);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			BidPriceSql = sqlite3_column_int(stmt, 0);
			BidNumberSql = sqlite3_column_int(stmt, 1);
		}
		else
		{
			hasBid = 0;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (!hasBid)
	{
		sql = "INSERT INTO AuctionInfo(BidUin,BidPrice,BidNumber,CommodityId) VALUES(?,?,?,?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, BidPrice);
			sqlite3_bind_int(stmt, 3, 1);
			sqlite3_bind_int(stmt, 4, CommodityId);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		ResponseBidAuctionCommodity(Client, Uin, CommodityId, BidPrice, 1, 0);
		return;
	}




	if (BidPriceSql > BidPrice)
	{
		ResponseBidAuctionCommodity(Client, Uin, CommodityId, BidPrice, 0, 1);
		ResponseStartGame(Client, "竞拍失败,请刷新价格后再试!");
		return;
	}

	sql = "UPDATE AuctionInfo SET BidUin=?,BidPrice=?,BidNumber=? WHERE CommodityId=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, BidPrice);
		sqlite3_bind_int(stmt, 3, BidNumberSql + 1);
		sqlite3_bind_int(stmt, 4, CommodityId);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	ResponseBidAuctionCommodity(Client, Uin, CommodityId, BidPrice, BidNumberSql + 1, 0);
}

void ResponseGetSingleAuctionInfo(ClientNode* Client, UINT Uin, UINT BidUin, int BidPrice, int BidNumber, UCHAR CommodityId, char* NickName)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //Result
	Write32(p, 0); //AuctionId
	Write8(p, 1); //HasAuctionInfo
	for (size_t i = 0; i < 1; i++)
	{ //CurAuctionInfo
		BYTE* pCurAuctionInfo = p;
		Write16(pCurAuctionInfo, 0); //len

		Write32(pCurAuctionInfo, BidUin); //BidUin
		Write32(pCurAuctionInfo, BidPrice); //BidPrice
		Write32(pCurAuctionInfo, BidNumber); //BidNumber
		Write8(pCurAuctionInfo, CommodityId); //CommodityId
		Write8(pCurAuctionInfo, strlen(NickName)); //NameLength
		memcpy(pCurAuctionInfo, NickName, strlen(NickName));
		pCurAuctionInfo += strlen(NickName);

		len = pCurAuctionInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 11419, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetSingleAuctionInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BYTE* p = Body; WORD len;
	char Temp[16] = { 0 };
	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	UINT AuctionId = Read32(p);
	UCHAR CommodityId = Read8(p);

	UINT BidUin = 0;
	int BidPrice = 0;
	int BidNumber = 0;
	char* NickName = NULL;
	char* newname = NULL;
	sql = " SELECT A.BidUin,A.BidPrice,A.BidNumber,B.NickName  FROM AuctionInfo A join BaseInfo B on A.BidUin=B.Uin WHERE CommodityId=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, CommodityId);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			BidUin = sqlite3_column_int(stmt, 0);
			BidPrice = sqlite3_column_int(stmt, 1);
			BidNumber = sqlite3_column_int(stmt, 2);
			NickName = (char*)sqlite3_column_text(stmt, 3);
			newname = myutf8trans(NickName);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (BidUin == 0)
	{
		sql = " SELECT A.BidUin,A.BidPrice,B.NickName  FROM AuctionUnPayInfo A join BaseInfo B on A.BidUin=B.Uin WHERE CommodityId=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, CommodityId);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				BidUin = sqlite3_column_int(stmt, 0);
				BidPrice = sqlite3_column_int(stmt, 1);
				NickName = (char*)sqlite3_column_text(stmt, 2);
				newname = myutf8trans(NickName);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		if (BidUin == 0)
		{
			memcpy(Temp, "暂无信息", 8);
			ResponseGetSingleAuctionInfo(Client, Uin, BidUin, BidPrice, BidNumber, CommodityId, Temp);
			return;
		}
	}
	if (newname)
	{
		ResponseGetSingleAuctionInfo(Client, Uin, BidUin, BidPrice, BidNumber, CommodityId, newname);
		delete[] newname;
	}
}
void ResponseC2SReceiveTimesExperience(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	INT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT ReceiveTime = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 0);			// Result
	Write32(p, 1583430970); // SurplusTime
	Write32(p, 1683430970); // UseSurplusTime

	len = p - buf;
	SendToClient(Client, 20040, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseC2SFrostThawTimesExperience(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT Action = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 0); // Result

	len = p - buf;
	SendToClient(Client, 20041, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

int UpdateMoneyExp;
// 经验加成
void ResponseC2SGetTimesExperienceInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);


	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	//Client->DanceExp += 0;//增加舞力
	if (Client->Experience < 82000000 && UpdateMoneyExp == 1)
	{
		Client->Experience += 2500000;//+10000经验
	}
	//printf("Experience=%d", Client->Experience);

	//Client->Money += 0;//+1000酷比
	sql = "UPDATE BaseInfo SET Experience=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->Experience);
		//sqlite3_bind_int(stmt, 2, Client->Money);
	//	sqlite3_bind_int(stmt, 3, Client->DanceExp);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


	len = p - buf;

	SendToClient(Client, 20042, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestUpdateCustomMapList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	{ // CustomMapList
		BYTE* pCustomMapList = p;
		len = Read16(pCustomMapList);
		//printf("程序运行到这了1");
		UINT RandType = Read8(pCustomMapList);
		UINT MapNum = Read8(pCustomMapList);
		for (int i = 0; i < MapNum; i++)
		{
			Read32(pCustomMapList);
		}
		UINT MapType = Read8(pCustomMapList);

		p += len;
		ResponseUpdateCustomMapList(Client);
	}
}

void ResponseUpdateCustomMapList(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Client->Uin); // Uin
	Write16(p, 0);			 // ResultID

	len = p - buf;
	//printf("程序运行到这了2");
	//SendToClient(Client, 1651, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);//1651msgID 不对吧
	SendToClient(Client, 11216, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);//1651msgID 不对吧
}
//终极魔法阵

int MagicHousetempinfo1(ClientNode* Client, DWORD Uin, DWORD ItemID, int Received)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	BOOL isExist = FALSE;


	//	int Received = 0;
		//int* temp = &Received;

		//先查询是否有这个物品

	sql = "SELECT ItemNum FROM Item  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			isExist = TRUE;
			count = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (isExist)
	{
		Received = 1;
		return(Received);
	}
	else
	{
		Received = 0;
		return(Received);
	}

}

void RequestGetMagicHouseInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	//printf("ResponseGetMagicHouseInfo	Hex:%s\n", pMsg);

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT MagicHouseID = Read32(Body);
	int temp = 500;
	//printf("ResponseGetMagicHouseInfo MagicHouseID:%d\n", MagicHouseID);

	Write32(p, Uin);		// Uin
	Write16(p, 0);			// ResultID
	Write8(p, 1);			// OpenStat
	Write8(p, 0);			// ReceiveAllAward
	Write32(p, 1678084039); // OpenStartTime  开放开始时间
	Write32(p, 3382237639); // OpenEndTime    打开结束时间
	Write16(p, MagicHousenum);			// AwardNums  12会弹出魔法宝盒



	//size_t numItems = sizeof(MagicHouseItems) / sizeof(MagicHouseItems.[]);

	for (size_t i = 0; i < MagicHousenum; i++)
	{
		int Received = 0;
		//配置的物品数量
		Received = MagicHousetempinfo1(Client, Client->Uin, MagicHouseItems[i].ItemID, Received);


		{ // AwardItemInfo
			BYTE* pAwardItemInfo = p;
			Write16(pAwardItemInfo, 0); // len
			//printf("Received:%d\n", Received);

			Write32(pAwardItemInfo, MagicHouseItems[i].ItemID); // ItemID 配置的物品数量
			Write32(pAwardItemInfo, MagicHouseItems[i].ItemNum);		// ItemNum
			Write32(pAwardItemInfo, MagicHouseItems[i].AvailPeriod);	// AvailPeriod
			Write16(pAwardItemInfo, Received);		// Received    被承认的 开始为0  1为以获得  先查询是否已经获得这个物品 获得了就把这个值赋值成1，没有就还是0
			Write16(pAwardItemInfo, i);		// AwardIndex
			Write16(pAwardItemInfo, MagicHouseItems[i].ItemType);		// ItemType

			len = pAwardItemInfo - p;
			Set16(p, (WORD)len);
			p += len;

		}
	}
	Write32(p, MagicHouse4->MagicHouseNum);			  // CostCallOnItemNums  限时折扣张数 开启需要的道具数量
	Write32(p, 4);//Write32(p, 4);// MagicHouseID 4是终极魔法阵 2 是钻石魔法阵 1是高级魔法阵
	Write32(p, 0);			  // TimeRemain 折扣多少秒后消失
	Write32(p, 0);			  // SaveItemNum //福利 总共节省召唤卡 张数
	Write8(p, 0);			  // TipsFlag 未知 不是1 会出现 福利提示
	Write32(p, MagicHouse4->MagicHouseNum);			  // CostCallOnItemNumsBeforDiscount 本次参与需要的召唤卡数量
	Write32(p, MagicHouse4->MagicHouseItemID);		  // CallOnItemID
	len = p - buf;


	SendToClient(Client, 24470, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

}




ItemInfo MagicHouse;
//ItemInfo *MagicHouse1 = &MagicHouse;

void ResponseMagicHouseCallOn(ClientNode* Client, BYTE* Body, size_t BodyLen)
{


	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT MagicHouseID = Read32(Body);
	int temp = MagicHouse4->MagicHouseNum;




	/*printf("ResponseMagicHouseCallOn MagicHouseID:%d\n", MagicHouseID);*/

	Write32(p, Uin); // Uin
	Write16(p, 0);	 // ResultID
	Write32(p, 0);	 // CostCallOnItemNums
	// Write32(p, 93343); //CallOnItemID  83073 76965 32867  93343

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	int Received = 0;

	const size_t MAX_ITEMS2 = 50;
	//MagicHouse MagicHouse1[MAX_ITEMS2]{};
	ItemInfo MagicHouse1[MAX_ITEMS2]{ 0 };
	size_t Items5 = 0;

	//size_t numItems = sizeof(MagicHouseItems) / sizeof(MagicHouseItems[0]);

	for (size_t i = 0; i < MagicHousenum; i++)
	{
		BOOL isExist = FALSE;
		//Received = 0;

		DWORD ItemID = MagicHouseItems[i].ItemID;
		sql = "SELECT ItemNum FROM Item WHERE Uin=? AND ItemID=?;";
		//printf("ItemID:%d\n", ItemID);
		//printf("Items522=%d\n", Items5);
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW) {
				isExist = TRUE;
			}
		}

		if (isExist)
		{
			Received = 1;
		}
		else
		{
			Items5++;
			MagicHouse1[Items5].ItemID = MagicHouseItems[i].ItemID;
			MagicHouse1[Items5].ItemNum = MagicHouseItems[i].ItemNum;
			MagicHouse1[Items5].AvailPeriod = MagicHouseItems[i].AvailPeriod;
			MagicHouse1[Items5].ItemType = MagicHouseItems[i].ItemType;
			//printf("I=%d\n", i);
			//printf("MagicHouseItems[i].ItemID1111=%d\n", MagicHouseItems[i].ItemID);
			//printf("Items5=%d\n", Items5);

		}
		sqlite3_finalize(stmt);
		stmt = NULL;

	}

	int l;

	int n = 50;

	int randomNumbers[50] = { NULL };  // 存储生成的随机数 
	int count2 = 0;  // 当前已生成的随机数个数 

	srand(time(NULL));  // 初始化随机数种子 


	while (count2 < Items5) {
		int randomNumber = rand() % Items5 + 1;  // 生成随机数 
		int i;
		// 检查生成的随机数是否已经存在于数组中 
		int exists = 0;
		for (i = 0; i < count2; i++) {
			if (randomNumbers[i] == randomNumber) {
				exists = 1;
				break;
			}
		}

		// 如果不存在，则添加到数组中 
		if (!exists) {
			randomNumbers[count2] = randomNumber;
			count2++;
		}
		l = randomNumbers[i];
	}

	/*
		{ // AwardInfo
			BYTE* pAwardInfo = p;
			Write16(pAwardInfo, 0); // len

			Write32(pAwardInfo, 129099); // ItemID
			Write32(pAwardInfo, 1);		// ItemNums
			Write32(pAwardInfo, -1);	// AvailPeriod
			Write16(pAwardInfo, 1);		// Received
			Write16(pAwardInfo, 0);		// AwardIndex
			Write16(pAwardInfo, 2);		// ItemType

			len = pAwardInfo - p;
			Set16(p, (WORD)len);
			p += len;
		}
		*/
	if (Items5 == 0)
	{
		ResponseStartGame(Client, "恭喜你已经获得全部奖励!");
		return;
	}

	else
	{

		if (!isDBtHasItem(Client, MagicHouse4->MagicHouseItemID, temp))
		{
			std::string number = std::to_string(temp);
			std::string reason = MagicHouse4->MagicHouseItemName + "不足" + number + "个";
			ResponseStartGame(Client, reason.c_str());
			//ResponseStartGame(Client, "缺少召唤卡，请购买后参与!");
			return;
		}
		NotifyUseItemResult2(Client, MagicHouse4->MagicHouseItemID, temp);
		// AwardInfo
		BYTE* pAwardInfo = p;
		Write16(pAwardInfo, 0); // len

		Write32(pAwardInfo, MagicHouse1[l].ItemID); // ItemID
		Write32(pAwardInfo, MagicHouse1[l].ItemNum);		// ItemNums
		Write32(pAwardInfo, MagicHouse1[l].AvailPeriod);	// AvailPeriod
		Write16(pAwardInfo, 1);		// Received
		Write16(pAwardInfo, 0);		// AwardIndex
		Write16(pAwardInfo, MagicHouse1[l].ItemType);		// ItemType

		len = pAwardInfo - p;
		Set16(p, (WORD)len);
		p += len;

		PlayerDB_AddItem(Client, Client->Uin, MagicHouse1[l].ItemID, MagicHouse1[l].ItemNum, MagicHouse1[l].AvailPeriod, MagicHouse1[l].ItemType);
		NotifyClientAddItem(Client, MagicHouse1[l].ItemNum, &MagicHouse1[l]);
	}

	Write8(p, 0);			  // ReceiveAllAward  获得所有奖项
	Write32(p, 4);
	//Write32(p, 4); // MagicHouseID
	Write32(p, temp);			  // CostCallOnItemNumsBeforDiscount  本次参与需要的召唤卡数量
	Write8(p, 0);			  // IsFree  是免费的

	len = p - buf;

	SendToClient(Client, 24471, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);


}

//终极魔法阵 兑换商店

int MagicHouseExchangeShopinfo1(ClientNode* Client, DWORD Uin, DWORD ItemID, int Flag)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	BOOL isExist = FALSE;


	sql = "SELECT ItemNum FROM Item  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			isExist = TRUE;
			count = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (isExist)
	{
		Flag = 1;
		return(Flag);
	}
	else
	{
		Flag = 0;
		return(Flag);
	}

}


void ResponseGetExchangeShopInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	//printf("ResponseGetExchangeShopInfo	Hex:%s\n", pMsg);

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	int Flag = 0;



	Write16(p, 0); // ResultID
	for (size_t j = 0; j < 3; j++) //只能是3
	{
		BYTE* pExchangeItemList = p;
		Write16(pExchangeItemList, 0);	   // len
		Write32(pExchangeItemList, CostExchangeItemID); // ExchangeItemID

		switch (j)
		{

		case 0:
			Write16(pExchangeItemList, MagicHouseExchangeShopCar->Num);	   // Num 好像也只能是20
			for (size_t i = 0; i < MagicHouseExchangeShopCar->Num; i++)  //好像也只能是20
			{ // ExchangeItem
				Flag = 0;
				Flag = MagicHouseExchangeShopinfo1(Client, Client->Uin, MagicHouseExchangeShopCar->MagicHouseItems[i].ItemID, Flag);

				BYTE* pExchangeItem = pExchangeItemList;
				Write16(pExchangeItem, 0); // len

				Write32(pExchangeItem, MagicHouseExchangeShopCar->MagicHouseItems[i].ItemID); // ItemID
				Write32(pExchangeItem, MagicHouseExchangeShopCar->MagicHouseItems[i].ItemNum);		// ItemNum
				Write32(pExchangeItem, MagicHouseExchangeShopCar->MagicHouseItems[i].AvailPeriod);		// AvailPeriod
				Write32(pExchangeItem, MagicHouseExchangeShopCar->MagicHouseItems[i].ComsumeItemNum);		// CostExchangeItemNum 兑换需要数量 
				Write8(pExchangeItem, Flag);		// Flag  是否已经兑换  1为已兑换 0为未兑换  抽奖事前应查询物品 使这个值为1


				len = pExchangeItem - pExchangeItemList;
				Set16(pExchangeItemList, (WORD)len);
				pExchangeItemList += len;
			}
			break;

		case 1:
			Write16(pExchangeItemList, MagicHouseExchangeShopPet->Num);	   // Num 好像也只能是20
			for (size_t i = 0; i < MagicHouseExchangeShopPet->Num; i++)  //好像也只能是20
			{ // ExchangeItem

				Flag = 0;
				Flag = MagicHouseExchangeShopinfo1(Client, Client->Uin, MagicHouseExchangeShopPet->MagicHouseItems[i].ItemID, Flag);

				BYTE* pExchangeItem = pExchangeItemList;
				Write16(pExchangeItem, 0); // len

				Write32(pExchangeItem, MagicHouseExchangeShopPet->MagicHouseItems[i].ItemID); // ItemID
				Write32(pExchangeItem, MagicHouseExchangeShopPet->MagicHouseItems[i].ItemNum);		// ItemNum
				Write32(pExchangeItem, MagicHouseExchangeShopPet->MagicHouseItems[i].AvailPeriod);		// AvailPeriod
				Write32(pExchangeItem, MagicHouseExchangeShopPet->MagicHouseItems[i].ComsumeItemNum);		// CostExchangeItemNum 兑换需要数量 
				Write8(pExchangeItem, Flag);		// Flag  是否已经兑换  1为已兑换 0为未兑换  抽奖事前应查询物品 使这个值为1

				len = pExchangeItem - pExchangeItemList;
				Set16(pExchangeItemList, (WORD)len);
				pExchangeItemList += len;
			}
			break;

		case 2:
			Write16(pExchangeItemList, MagicHouseExchangeShopSeat->Num);	   // Num 好像也只能是20
			for (size_t i = 0; i < MagicHouseExchangeShopSeat->Num; i++)  //好像也只能是20
			{ // ExchangeItem
				Flag = 0;
				Flag = MagicHouseExchangeShopinfo1(Client, Client->Uin, MagicHouseExchangeShopSeat->MagicHouseItems[i].ItemID, Flag);

				BYTE* pExchangeItem = pExchangeItemList;
				Write16(pExchangeItem, 0); // len

				Write32(pExchangeItem, MagicHouseExchangeShopSeat->MagicHouseItems[i].ItemID); // ItemID
				Write32(pExchangeItem, MagicHouseExchangeShopSeat->MagicHouseItems[i].ItemNum);		// ItemNum
				Write32(pExchangeItem, MagicHouseExchangeShopSeat->MagicHouseItems[i].AvailPeriod);		// AvailPeriod
				Write32(pExchangeItem, MagicHouseExchangeShopSeat->MagicHouseItems[i].ComsumeItemNum);		// CostExchangeItemNum 兑换需要数量 
				Write8(pExchangeItem, Flag);		// Flag  是否已经兑换  1为已兑换 0为未兑换  抽奖事前应查询物品 使这个值为1


				len = pExchangeItem - pExchangeItemList;
				Set16(pExchangeItemList, (WORD)len);
				pExchangeItemList += len;
			}
			break;

		}




		len = pExchangeItemList - p;
		Set16(p, (WORD)len);
		p += len;

	}


	Write32(p, 1678084039); // OpenStartTime
	Write32(p, 1698084039); // OpenEndTime

	len = p - buf;
	SendToClient(Client, 24786, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void ResponseDoShopExchange(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	/*char* pMsg = EByteToHexUA2((const unsigned char*)Body, BodyLen);
	printf("ResponseDoShopExchange	Hex:%s\n", pMsg);*/

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	// ExchangeInfo
	len = Read16(Body);
	UINT ItemID = Read32(Body);
	UINT ItemNum = Read32(Body);
	UINT AvailPeriod = Read32(Body);
	UINT CostExchangeItemNum = Read32(Body);
	BYTE Flag = Read8(Body);
	BYTE ExchangeShopType = Read8(Body);
	std::string  CostExchangeItemName = GetItemName(CostExchangeItemID);
	std::string reason = "你的【" + CostExchangeItemName + "】不足!";
	if (!isDBtHasItem(Client, CostExchangeItemID, CostExchangeItemNum))
	{
		ResponseStartGame(Client, reason.c_str());
		return;
	}
	NotifyUseItemResult2(Client, CostExchangeItemID, CostExchangeItemNum);

	//printf("CostExchangeItemNum::%d\n", CostExchangeItemNum);
	//printf("ExchangeShopType::%d\n", ExchangeShopType);

	Write16(p, 0); // ResultID
	{			   // AwardItemInfo
		BYTE* pAwardItemInfo = p;
		Write16(pAwardItemInfo, 0); // len

		Write32(pAwardItemInfo, 0); // Exp
		Write32(pAwardItemInfo, 0); // Money
		Write32(pAwardItemInfo, 0); // SuperMoney
		Write16(pAwardItemInfo, 0); // ItemNum
		/*for (size_t i = 0; i < 0; i++)
		{ // ItemInfo
			BYTE* pItemInfo = pAwardItemInfo;
			Write16(pItemInfo, 0); // len

			Write32(pItemInfo, 0); // ItemID
			Write32(pItemInfo, 0); // ItemNum
			Write32(pItemInfo, 0); // AvailPeriod
			Write8(pItemInfo, 0);  // Status
			Write32(pItemInfo, 0); // ObtainTime
			Write32(pItemInfo, 0); // OtherAttribute
			Write16(pItemInfo, 0); // ItemType

			len = pItemInfo - pAwardItemInfo;
			Set16(pAwardItemInfo, (WORD)len);
			pAwardItemInfo += len;
		}
		Write32(pAwardItemInfo, 0); // Coupons
		Write32(pAwardItemInfo, 0); // GuildPoint
		Write32(pAwardItemInfo, 0); // LuckMoney
		Write8(pAwardItemInfo, 0);	// ExtendInfoNum
		for (size_t i = 0; i < 0; i++)
		{ // ExtendInfoAward
			BYTE* pExtendInfoAward = pAwardItemInfo;
			Write16(pExtendInfoAward, 0); // len

			Write16(pExtendInfoAward, 0); // Key
			Write32(pExtendInfoAward, 0); // AddValue
			Write32(pExtendInfoAward, 0); // TotalValue
			Write8(pExtendInfoAward, 0);  // ShowPriority
			Write16(pExtendInfoAward, 0); // BuyNeedScore
			Write8(pExtendInfoAward, 0);  // OneMatchMaxNum

			len = pExtendInfoAward - pAwardItemInfo;
			Set16(pAwardItemInfo, (WORD)len);
			pAwardItemInfo += len;
		}*/
		Write32(pAwardItemInfo, 0); // SpeedCoin

		len = pAwardItemInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	{ // ExchangeInfo
		BYTE* pExchangeInfo = p;
		Write16(pExchangeInfo, 0); // len

		Write32(pExchangeInfo, ItemID);				 // ItemID
		Write32(pExchangeInfo, ItemNum);			 // ItemNum
		Write32(pExchangeInfo, AvailPeriod);		 // AvailPeriod
		Write32(pExchangeInfo, CostExchangeItemNum); // CostExchangeItemNum
		Write8(pExchangeInfo, Flag);				 // Flag

		len = pExchangeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write8(p, ExchangeShopType); // ExchangeShopType 1为赛车 2为宠物  3为座椅

	PlayerDB_AddItem(Client, Client->Uin, ItemID, ItemNum, AvailPeriod, false);
	ItemInfo itemInfo;
	itemInfo.ItemID = ItemID;
	itemInfo.ItemNum = ItemNum;
	itemInfo.AvailPeriod = AvailPeriod;
	itemInfo.Status = 0; // 假设 Status 的默认值为 0，您可以根据实际情况进行修改
	itemInfo.ObtainTime = time(0); // 设置获取时间为当前时间
	itemInfo.OtherAttribute = 0; // 假设 OtherAttribute 的默认值为 0，您可以根据实际情况进行修改
	itemInfo.ItemType = 0; // 假设 ItemType 的默认值为 0，您可以根据实际情况进行修改
	NotifyClientAddItem(Client, ItemNum, &itemInfo);

	len = p - buf;
	SendToClient(Client, 24787, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


BYTE* NotifyBroadcast(BYTE*& ptr, UINT BCFlag, UINT ConTime, UINT DisplayFlag, std::string news)
{
	BYTE* pData = ptr;
	size_t len;
	{
		BYTE* pBroadcastInfo = pData;
		Write16(pBroadcastInfo, 0); // len

		Write8(pBroadcastInfo, BCFlag);	// BCFlag
		Write16(pBroadcastInfo, ConTime); // ConTime
		Write16(pBroadcastInfo, strlen(news.c_str())); // ContentLen
		memcpy(pBroadcastInfo, news.c_str(), strlen(news.c_str()));
		pBroadcastInfo += strlen(news.c_str());

		Write32(pBroadcastInfo, 0); // BroadcastType
		Write8(pBroadcastInfo, DisplayFlag);	// DisplayFlag
		Write32(pBroadcastInfo, 0); // ID1
		Write32(pBroadcastInfo, 0); // ID2
		Write16(pBroadcastInfo, 0); // AttachLen

		len = pBroadcastInfo - pData;
		Set16(pData, (WORD)len);
		pData += len;
	}
	return pData;
}

void NotifyBroadcast17() {
	std::vector<BYTE> buf(819200);
	BYTE* p = buf.data();
	size_t len;

	int onlineNum = Clients.size();
	char message[1000];
	std::sprintf(message, "当前服务器在线人数：%d\n在线玩家名称：", onlineNum);
	auto it = Clients.begin();
	size_t count = 0;
	while (it != Clients.end()) {
		ClientNode* clientNode = it->second;
		if (count > 0) {
			strcat(message, ", ");
		}
		strcat(message, clientNode->NickName);
		++it;
		++count;
	}

	if (strlen(message) + 64 >= buf.size())
		return; // 超出缓冲区，跳过这个广播

	len = NotifyBroadcast(p, 17, 10, 0, message) - buf.data();

	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			SendToClient(DstClient, 541, buf.data(), len, DstClient->ConnID, FE_PLAYER, DstClient->ConnID, Notify);
		}
		iter++;
	}
}
std::string ccname;
void NotifyBroadcast18() {
	std::vector<BYTE> buf(819200); BYTE* p = buf.data(); size_t len;   //置顶广播
	std::string news = ""+ccname+"";

	if (news.length() + 64 >= buf.size())
		return; // 超出缓冲区，跳过这个广播
	len = NotifyBroadcast(p, 17, 10, 0, news) - buf.data();

	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			SendToClient(DstClient, 541, buf.data(), len, DstClient->ConnID, FE_PLAYER, DstClient->ConnID, Notify);
		}
		iter++;
	}
}

void NotifyBroadcast19() {
	std::vector<BYTE> buf(819200); BYTE* p = buf.data(); size_t len;   //置顶广播
	std::string news = "你爹已开启边境双倍荣誉，开启时间为 " + std::to_string(begin_time) + " 点至 " + std::to_string(end_time) + " 点";

	if (news.length() + 64 >= buf.size())
		return; // 超出缓冲区，跳过这个广播
	len = NotifyBroadcast(p, 17, 10, 0, news) - buf.data();

	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			SendToClient(DstClient, 541, buf.data(), len, DstClient->ConnID, FE_PLAYER, DstClient->ConnID, Notify);
		}
		iter++;
	}
}
