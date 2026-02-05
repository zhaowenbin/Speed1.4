#pragma once
#include "Message.h"

#ifdef ZingSpeed
constexpr int MaxRoomName = 66;
#else
constexpr int MaxRoomName = 22;
#endif


class RoomNode;
typedef void(WINAPI* RoomOnTimer)(RoomNode*);
struct BetInfo {
	UINT uin;
	std::string betType;
	int quantity;
	char* NickName;
}; 
class RoomNode
{
public:
	bool allPlayersHaveBet;
	std::vector<BetInfo> betInfoVector;
	int ws;
	bool isUnderdogRace;
	UINT ID;
	UINT RoomType;
	UINT GameType;
	std::atomic<UINT> RankCount;
	char Name[MaxRoomName];
	USHORT CreateRoomType;
	USHORT ServerMatchType;
	USHORT TeamMatchType;
	USHORT TSceneID;

	USHORT RoomOwnerID;
	USHORT ServerID;
	USHORT BaseGameMode;
	USHORT SubGameMode;

	UCHAR Status;
	UCHAR PresetOBNum;
	UCHAR AllowAutoStart;
	UCHAR TalkRoomBGID;

	BYTE SeatNum;
	BYTE CurrentPlayerNum;
	USHORT Flag;//标志位
	char Password[16] = { 0 };//房间密码
	ClientNode* Player[6] = { 0 };
	char SeatState[6] = { 1 };//座位状态
	HANDLE Timer;
	RoomOnTimer Callback;//RoomNode* 指针 
	BYTE ChatRoomType;
	std::string GVoiceRoomName;
	CMatchBanMapInfo* MatchBanMapInfo;
	//
	UINT MapID;
	class
	{
	public:
		char Season;
		char Timeslot;
		char Weather;
	} STDynamicInfo;

	//Dance
	int SceneID;
	int MusicID;

	//
	//char BorderFlag;
	USHORT matchQueueType;
	char CountDownFlag = 0;
	char ranknumber = 0;
	DWORD dwStart;
	DWORD dwEnd;
	bool IsCountDown;
	int Israce = 0; //比赛模式 0关闭 1开启
	int openjingsai = 0;
	int openjingsai6 = 0;
	int openjingsai1 = 0;
	DWORD RaceMode2RandomCarID;
	std::vector<DWORD> RaceMode2PlayerCarIDs;
};
RoomNode* GetRoom(long RoomID);
RoomNode* GetBorderRoom(long RoomID);
void LoadRegisterBoxCfg();
void LeaveRoom(ClientNode* Client, short LeaveType);
void LeaveBorderRoom(ClientNode* Client, short LeaveType);
void PrintRoom();
void CreateRoomTimer(RoomNode* Room, int Timeout, RoomOnTimer Callback);
void NotifyBugletTalk2(const char* Content, short clength, char BugletType);
void NotifyChangeRoomOwner2(ClientNode* Client, UINT RoomID, UINT NewRoomOwnerID, UINT ChangeType);
void ResponseChangeRoomName(ClientNode* Client, char* NewRoomName);
void NotifyChangeRoomName(ClientNode* Client, char* NewRoomName);
void RequestGetRoomList(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseGetRoomList(ClientNode* Client, USHORT BaseGameMode, USHORT SubGameMode, RoomNode** AllRooms, int RoomNum, int StartRoomIdx);
void StartSingleGame(ClientNode* Client, BYTE* Body);
void RequestCreateRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseCreateRoom(ClientNode* Client, RoomNode* Room, BYTE ChatRoomType);
void ResponseCreateRoomNew(ClientNode* Client, RoomNode* Room);
void RequestEnterRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseEnterRoom(ClientNode* Client, RoomNode* Room, char SeatID,BOOL HasMoreInfo,char index);
void ResponseEnterRoomnEW2(ClientNode* Client, RoomNode* Room, UCHAR SeatID);
void NotifyEnterRoom(ClientNode* Client, RoomNode* Room, ClientNode* RoomClient, char SeatID);
void NotifyEnterRoomNew(ClientNode* Client, RoomNode* Room, UCHAR SeatID);
void RequestLeaveRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseLeaveRoom(ClientNode* Client, short LeaveType);
void NotifyLeaveRoom(ClientNode* Client, UINT uin, char SeatID, bool IsChangeRoomOwner, short NewRoomOwnerID, short LeaveType);
void KickAllPlayerOutGame(ClientNode* DstClient);
void RequestStartGame(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseStartGame(ClientNode* Client, const char* Reason);
void NotifyClientAddItem1(ClientNode* Client, UINT ItemNum, ItemInfo* Items);
void RequestChangeMap(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeMap(ClientNode* Client, RoomNode* Room);
void NotifyChangeMap(ClientNode* Client, UINT Uin, RoomNode* Room);
void ResponseGetInviteList(ClientNode* Client, BYTE* Body, size_t BodyLen);

void RequestChangeSeatState(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeSeatState(ClientNode* Client, BYTE SeatID, BYTE SeatState);
void RequestChangeRoomOwner(ClientNode* Client, BYTE* Body, size_t BodyLen);
void RequestKickFromRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseKickFromRoom(ClientNode* Client, UINT DstUin);
void RequestChangeReadyState(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseChangeReadyState(ClientNode* Client, bool ReadyState);

void RequestTalk(ClientNode* Client, BYTE* Body, size_t BodyLen);
void ResponseTalk(ClientNode* Client, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin);
void NotifyTalk(ClientNode* Client, ClientNode* RoomClient, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content);
void RequestSendPwdRedEnvelope3(ClientNode* Client, char* Content);
void KickPlayerOutGameAndBan(ClientNode* Client, int BeKickUin, int banTime);
void KickPlayerOutGame(ClientNode* Client, int BeKickUin);
void NotifyGameBegin(ClientNode* Client, ClientNode* Player[], RoomNode* Room);
void NotifyTalk2(ClientNode* Client, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content);
void checkAndUpdateGMIfExpired(ClientNode* Client);
void notifyGMAlmostExpired(ClientNode* Client);
std::string utf8ToGbk(const std::string& utf8Str);