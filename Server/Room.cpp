#include "Room.h"
#include "Map.h"
#include <time.h>
#include <map>
#include "Database.h"
#include <set>
#include "Item.h"
std::deque<ClientNode*> RankedMatchQueue;
std::deque<ClientNode*> BorderMatchQueue;
extern std::mt19937 globalGen;
extern std::uniform_int_distribution<DWORD> globalDis;
std::recursive_mutex RankedQueueMutex;
std::recursive_mutex BorderQueueMutex;
void RequestEnterMatchRoom(ClientNode* Client, BYTE* Body, size_t BodyLen);
std::map<long, RoomNode*> Rooms;
std::map<long, RoomNode*> BorderRooms;
extern std::unordered_map<UINT, Item*> Items;
//extern std::vector<DWORD> LoadedItemIDs; // 用于存储所有加载的Item的ID
HANDLE TimerQueue = CreateTimerQueue();
//BYTE chewangkaoyan[100] = { 0 };
BYTE shumiaoyunshu[100] = { 0 };
extern std::vector<DWORD> LoadedItemIDs1;
extern std::vector<DWORD> LoadedItemIDs2;
BYTE baofengtiaozhan[2048] = { 0 };
int baofengmap[5] = { 137,118,120,108,135 };
void WINAPI OnDanceTimer(RoomNode* Room);
extern UINT GetRandMap(short MapID);
extern int PlayerDB_UpdateBaseInfofps(UINT Uin);
extern int PlayerDB_UpdateBaseInfofps1(UINT Uin);
std::recursive_mutex Mutex;
extern std::recursive_mutex ClientMutex;
long SeqRoomID = 100;
//extern DWORD WINAPI OnSingleOver(PVOID Client);
void NotifyChangeReadyState(ClientNode* Client, UINT Uin, bool State);
void NotifyChangeSeatState(ClientNode* Client, char SeatID, char SeatState);
extern void WINAPI OnBegin(RoomNode* Room);
extern UINT GetRandMap(short MapID);
extern std::string GetItemName(UINT ItemID); // 全部
std::recursive_mutex EnterRoomMutex;
extern char registerflag;
extern char NickName;
extern char UnlockFPS;
extern char propflag;
//单挑
extern UINT itemid1;
extern UINT num;
//四人赛
extern UINT itemiddd;
extern UINT numberdd1;
extern UINT numberdd2;
extern UINT numberdd3;
extern UINT numberdd4;

//六人赛
extern UINT itemidddd;
extern UINT numberddd1;
extern UINT numberddd2;
extern UINT numberddd3;
extern UINT numberddd4;
extern UINT numberddd5;
extern UINT numberddd6;
extern std::set<int> GetItemUinList;  //自助获取道具权限Uin列表
extern std::set<int> AdminUinList;  //管理员Uin列表
extern std::set<int> NotKickUinList;  //免踢Uin列表
extern std::set<int> PopMessageUinList;  //全服弹窗消息权限
extern ClientNode* GetClient(long Uin);
extern void NotifyGameNPCInfo(ClientNode* Client);
extern void RequestEnter3DRoom(ClientNode* Client);
void NotifyChangeRoomOwner(ClientNode* Client, RoomNode* Room);
extern UINT DanceTime;
extern UINT SyncTime;
extern sqlite3* PlayerDB;
extern std::map<long, ClientNode*> Clients;
extern MAPPOOL* RankMap;
std::string extractQQ(const char* content)
{

	// 找到 "绑定qq" 的位置
	const char* prefix = "绑定qq";
	const char* start = std::strstr(content, prefix);

	// 如果没有找到返回空字符串
	if (!start) return "";

	// 移动指针到 QQ 号的起始位置
	start += std::strlen(prefix);

	// 读取数字直到遇到非数字字符或达到十位
	std::string qq;
	while (std::isdigit(*start) && qq.size() < 10) {
		qq += *start;
		start++;
	}

	return qq;
}
int numbertype;
void NotifyBugletTalk2(const char* Content, short clength, char BugletType)   //系统消息
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	
	sql = "UPDATE BaseInfo SET BugletTalk=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, 1);
		sqlite3_bind_int(stmt, 2, 10001);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
	Write8(p, 1); //BugletNum
	for (size_t i = 0; i < 1; i++)
	{ //BugletInfo
		BYTE* pBugletInfo = p;
		Write16(pBugletInfo, 0); //len

		Write32(pBugletInfo, 10001); //SrcUin
		memset(pBugletInfo, 0, 17);

		memcpy(pBugletInfo, "系统消息", 17);

		pBugletInfo += 17;
		//WriteString(pBugletInfo, 0); //SrcNickName[]

		memset(pBugletInfo, 0, 17);//SrcGuildName[]
		pBugletInfo += 17;
		Write8(pBugletInfo, 0); //Gender
		Write16(pBugletInfo, clength); //ContentLength
		memcpy(pBugletInfo, Content, clength);
		pBugletInfo += clength;


		Write8(pBugletInfo, BugletType); //BugletType
		Write32(pBugletInfo, 0); //Identify
		Write16(pBugletInfo, 0x0107); //VipFlag
		memset(pBugletInfo, 0, 18); //Contentid[]
		pBugletInfo += 18;
		{ //NobleInfo
			BYTE* pNobleInfo = pBugletInfo;
			Write16(pNobleInfo, 0); //len

			Write32(pNobleInfo, 0); //NobleID
			Write8(pNobleInfo, 7); //NobleLevel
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

			Write8(pEmperorInfo, 1); //EmperorLevel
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
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	std::map<long, ClientNode*>::iterator iter = Clients.begin();
	while (iter != Clients.end())
	{
		ClientNode* DstClient = iter->second;
		if (DstClient)
		{
			SendToClient(DstClient, numbertype, buf, len, DstClient->ConnID, FE_PLAYER, DstClient->ConnID, Notify);  //368师徒消息
		}
		iter++;
	}

}



void NotifyBugletTalk(ClientNode* Client, const char* Content, short clength, char BugletType)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	Client->BugletTalk += 1;
	sql = "UPDATE BaseInfo SET BugletTalk=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->BugletTalk);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (PopMessageUinList.count(Client->Uin))
	{
		//获取所有在线的客户端
		std::map<long, ClientNode*>::iterator iter = Clients.begin();
		//遍历通知客户端
		while (iter != Clients.end())
		{
			ClientNode* DstClient = iter->second;
			if (DstClient)
			{
				ResponseStartGame(DstClient, Content);
			}
			iter++;
		}
		return;
	}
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
	

		Write8(pBugletInfo, BugletType); //BugletType
		Write32(pBugletInfo, 0); //Identify
		Write16(pBugletInfo, 0x0107); //VipFlag
		memset(pBugletInfo, 0, 18); //Contentid[]
		pBugletInfo += 18;
		{ //NobleInfo
			BYTE* pNobleInfo = pBugletInfo;
			Write16(pNobleInfo, 0); //len

			Write32(pNobleInfo, 0); //NobleID
			Write8(pNobleInfo, 7); //NobleLevel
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

			Write8(pEmperorInfo, 1); //EmperorLevel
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
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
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

void QuickbugLeaveGame(ClientNode* Client)
{
	SendToClient(Client, 514, (const BYTE*)"\x00\x00\x00\x00", 4, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
	RoomNode* Room = NULL;
	if (Client->RoomID != 0)
	{
		Room = GetRoom(Client->RoomID);
	}
	if (Room)
	{
		if (Room->CurrentPlayerNum == 1)
		{//单人退出直接到房间
			if (Room->ChatRoomType == 6)
			{
				//进入3d房间
				ResponseCreateRoom(Client, Room, 6);
				RequestEnter3DRoom(Client);
			}
			if (Room->Timer)
			{
				if (DeleteTimerQueueTimer(TimerQueue, Room->Timer, INVALID_HANDLE_VALUE))
				{
					Room->Timer = NULL;
				}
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
	LeaveBorderRoom(Client, 0);
	Client->TaskID = 0;
	Client->IsFinish = FALSE;
	Client->IsReady == FALSE;
}



void NotifyUpdateKartSkillStoneInfo2(ClientNode* Client, int KartID)  //两颗四级宝石
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//UINT skillstoneid[2] = { 21980,21986};
	UINT skillstoneid[2] = { 21980,21986 };
	Write32(p, Client->Uin); //Uin
	
	 //KartStoneInfo
	BYTE* pKartStoneInfo = p;
	Write16(pKartStoneInfo, 0); //len
	Write32(pKartStoneInfo, KartID); //KartID
	Write32(pKartStoneInfo, 2); //StoneGrooveNum
	for (int i = 0; i <2; i++)
	{
		BYTE* pStoneGrooveInfo = pKartStoneInfo;
		Write16(pStoneGrooveInfo, 0); //len

		Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
		Write32(pStoneGrooveInfo, skillstoneid[i]); //SkillStoneID

		len = pStoneGrooveInfo - pKartStoneInfo;
		Set16(pKartStoneInfo, (WORD)len);
		pKartStoneInfo += len;
	}
	len = pKartStoneInfo - p;
	Set16(p, (WORD)len);
	p += len;
	len = p - buf;
	SendToClient(Client, 906, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyUpdateKartSkillStoneInfo3(ClientNode* Client, int KartID) //三颗六级宝石
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//UINT skillstoneid[2] = { 21980,21986};
	UINT skillstoneid[3] = { 21988,21982,21994};
	Write32(p, Client->Uin); //Uin

	//KartStoneInfo
	BYTE* pKartStoneInfo = p;
	Write16(pKartStoneInfo, 0); //len
	Write32(pKartStoneInfo, KartID); //KartID
	Write32(pKartStoneInfo, 3); //StoneGrooveNum
	for (int i = 0; i < 3; i++)
	{
		BYTE* pStoneGrooveInfo = pKartStoneInfo;
		Write16(pStoneGrooveInfo, 0); //len

		Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
		Write32(pStoneGrooveInfo, skillstoneid[i]); //SkillStoneID

		len = pStoneGrooveInfo - pKartStoneInfo;
		Set16(pKartStoneInfo, (WORD)len);
		pKartStoneInfo += len;
	}
	len = pKartStoneInfo - p;
	Set16(p, (WORD)len);
	p += len;
	len = p - buf;
	SendToClient(Client, 906, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyUpdateKartSkillStoneInfo4(ClientNode* Client, int KartID) //三颗四级宝石
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//UINT skillstoneid[2] = { 21980,21986};
	UINT skillstoneid[3] = { 21980,21986,21992 };
	Write32(p, Client->Uin); //Uin

	//KartStoneInfo
	BYTE* pKartStoneInfo = p;
	Write16(pKartStoneInfo, 0); //len
	Write32(pKartStoneInfo, KartID); //KartID
	Write32(pKartStoneInfo, 3); //StoneGrooveNum
	for (int i = 0; i < 3; i++)
	{
		BYTE* pStoneGrooveInfo = pKartStoneInfo;
		Write16(pStoneGrooveInfo, 0); //len

		Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
		Write32(pStoneGrooveInfo, skillstoneid[i]); //SkillStoneID

		len = pStoneGrooveInfo - pKartStoneInfo;
		Set16(pKartStoneInfo, (WORD)len);
		pKartStoneInfo += len;
	}
	len = pKartStoneInfo - p;
	Set16(p, (WORD)len);
	p += len;
	len = p - buf;
	SendToClient(Client, 906, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void NotifyUpdateKartSkillStoneInfo5(ClientNode* Client, int KartID) //五颗六级宝石
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//UINT skillstoneid[2] = { 21980,21986};
	UINT skillstoneid[5] = { 21982,21988,21994,22000,22006 };
	Write32(p, Client->Uin); //Uin

	//KartStoneInfo
	BYTE* pKartStoneInfo = p;
	Write16(pKartStoneInfo, 0); //len
	Write32(pKartStoneInfo, KartID); //KartID
	Write32(pKartStoneInfo, 5); //StoneGrooveNum
	for (int i = 0; i < 5; i++)
	{
		BYTE* pStoneGrooveInfo = pKartStoneInfo;
		Write16(pStoneGrooveInfo, 0); //len

		Write32(pStoneGrooveInfo, 0); //StoneUseOccaType
		Write32(pStoneGrooveInfo, skillstoneid[i]); //SkillStoneID

		len = pStoneGrooveInfo - pKartStoneInfo;
		Set16(pKartStoneInfo, (WORD)len);
		pKartStoneInfo += len;
	}
	len = pKartStoneInfo - p;
	Set16(p, (WORD)len);
	p += len;
	len = p - buf;
	SendToClient(Client, 906, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void WINAPI OnPrepareTest(RoomNode* Room)
{

	
	
	UINT time = 0;
	char PlayerNum = Room->CurrentPlayerNum;
	ClientNode* RoomClient;
	BOOL AllReady = TRUE;
	while (time < SyncTime)
	{
		for (char i = 0; i < 6; i++)
		{
			RoomClient = Room->Player[i];
			if (RoomClient)
			{
				if (RoomClient->IsReady == FALSE)
				{
					AllReady = FALSE;
				}
			}
		}
		if (AllReady)
		{
			break;//所有人准备好就马上跳出循环否则继续等待
		}
		AllReady = TRUE;
		time += 1000;
		Sleep(1000);//每休眠一秒进行一次验证 超时自动跳出
	}
	for (char i = 0; i < 6; i++)
	{
		if (PlayerNum == 0)
		{
			return;//防止房间删除后没人了还继续执行后续代码
		}
		RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient->IsReady == TRUE)
			{
				//等待所有人准备 同步跳舞动作 跳舞动作必须一样 否则卡起步 再发送性能数据
				//NotifyKartPhysParam(RoomClient, Room->Player);
				NotifyEncryptedMsg(RoomClient);
			}
			else
			{
				//NotifyKartPhysParam(RoomClient, Room->Player);
				NotifyEncryptedMsg(RoomClient);
				SendToClient(RoomClient, 514, (const BYTE*)"\x00\x00\x00\x00", 4, RoomClient->GameID, FE_GAMELOGIC, RoomClient->ConnID, Notify);
				if (Room->ChatRoomType == 6)
				{
					//异常退出3d房间
					ResponseCreateRoom(RoomClient, Room, 0);
				}
				//LeaveOutdoor(RoomClient);
				LeaveRoom(RoomClient, 0);//异常退出房间
				PlayerNum--;
			}
		}
	}
	
	CreateRoomTimer(Room, DanceTime, OnBegin);//游戏开始跳舞的时间 0直接跳过

}
RoomNode* GetBorderRoom(long RoomID)
{
	RoomNode* Room = NULL;
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	auto iter = BorderRooms.find(RoomID);
	if (iter != BorderRooms.end())
	{
		Room = iter->second;
	}
	else
	{
	
	}
	return Room;


}
RoomNode* NewBorderRoom()
{
	RoomNode* Room = new RoomNode;
	if (!Room)
	{
		return NULL;
	}
	memset(Room, 0, sizeof(RoomNode));
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	SeqRoomID++;
	Room->ID = SeqRoomID;
	BorderRooms[Room->ID] = Room;//多线程单读map可以不锁 同时读写map一定要锁 
	return Room;
}


RoomNode* NewRoom()
{
	RoomNode* Room = new RoomNode;
	if (!Room)
	{
		return NULL;
	}
	memset(Room, 0, sizeof(RoomNode));
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	SeqRoomID++;
	Room->ID = SeqRoomID;
	Rooms[Room->ID] = Room;//多线程单读map可以不锁 同时读写map一定要锁 
	
	return Room;
}


RoomNode* GetRoom(long RoomID)
{
	RoomNode* Room = NULL;
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	//DWORD dwStart = GetTickCount64(); //取windows启动到现在的流逝时间(毫秒)
	auto iter = Rooms.find(RoomID);
	if (iter != Rooms.end())
	{
		Room = iter->second;
	}
	else
	{
		//Room = iter->second;
		//printf("无效的房间ID:%d\n", RoomID);//产生房间错误如边境 3d休闲 竞速等会产生空指针
		//最好都提前执行LeaveRoom
	}
	//DWORD dwUsed = GetTickCount64() - dwStart; //计算该函数所消耗的时间
	//printf("Room Search lost:%d ms\n", dwUsed);
	return Room;
	
	
}
void PrintRoom()
{
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	std::map<long, RoomNode*>::iterator iter;
	iter = Rooms.begin();
	while (iter != Rooms.end())
	{
		RoomNode* Room = iter->second;
		printf("RoomID:%d, ", Room->ID);
		printf("BaseGameMode:%d, ", Room->BaseGameMode);
		printf("SubGameMode:%d, ", Room->SubGameMode);
		printf("ServerID:%d, ", Room->ServerID);
		printf("RoomOwnerID:%d, ", Room->RoomOwnerID);
		printf("Name:%s\n", Room->Name);
		printf("Flag:%d, ", Room->Flag);
		printf("Password:%s\n", Room->Password);
		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient)
			{
				printf("\tPlayerID:%d, SeatID:%d\n", RoomClient->ConnID, i);
			}
		}
		iter++;
	}
}

VOID WINAPI OnTimer(PVOID p, BOOLEAN b)
{
	RoomNode* Room = reinterpret_cast<RoomNode*>(p);
	if (Room) {
		if (DeleteTimerQueueTimer(TimerQueue, Room->Timer, nullptr)) {
			Room->Timer = nullptr;
		}
		Room->Timer = nullptr;
		Room->Callback(Room);
	}

	
}

void CreateRoomTimer(RoomNode* Room, int Timeout, RoomOnTimer Callback)
{
	Room->Callback = Callback;
	CreateTimerQueueTimer(&Room->Timer, TimerQueue, OnTimer, Room, Timeout, 0, WT_EXECUTEDEFAULT);
}

//房间排序
bool CompareRoomNode(const RoomNode* room1, const RoomNode* room2)
{
	// 若room1的Callback为空，room2的Callback不为空，则room1排在room2前面
	if (room1->Callback == nullptr && room2->Callback != nullptr)
		return true;
	// 若room1的Callback不为空，room2的Callback为空，则room1排在room2后面
	if (room1->Callback != nullptr && room2->Callback == nullptr)
		return false;
	// 若room1的BaseGameMode为19，而room2的BaseGameMode不为19，则room1排在room2后面(紫钻练习场房间排最后)
	if (room1->BaseGameMode == 19 && room2->BaseGameMode != 19)
		return false;
	// 若room1的BaseGameMode不为19，而room2的BaseGameMode为19，则room1排在room2前面(紫钻练习场房间排最后)
	if (room1->BaseGameMode != 19 && room2->BaseGameMode == 19)
		return true;
	// 当两个RoomNode对象的Callback都为空时，按照ID从大到小排序
	return room1->ID > room2->ID;
}

void RequestGetRoomList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	USHORT StartRoomIdx = Read16(Body);//索引0 6 8
	USHORT GetRoomNum = Read16(Body);//0x18 一次性读取24个房间
	USHORT BaseGameMode = Read16(Body);
	USHORT SubGameMode = Read16(Body);
	BYTE FBLev = Read8(Body);
	BYTE FBSeason = Read8(Body);
	BYTE RoomFlag = Read8(Body);
	std::lock_guard<std::recursive_mutex> lg(Mutex);
	std::map<long, RoomNode*>::iterator iter = Rooms.begin();;
	RoomNode* AllRooms[60];
	int RoomNum = 0;
	int index = 0;
	while (iter != Rooms.end())
	{
		if (RoomNum == GetRoomNum)
		{
			//hasMore = TRUE;
			break;
		}
		if (index < StartRoomIdx)
		{
			index++;
			iter++;
			continue;
		}
		RoomNode* Room = iter->second;
		if (Room->BaseGameMode == 4)
		{
			index++;
			iter++;
			continue;
		}
		else if (Client->ServerID != 256 && Room->BaseGameMode == 18)
		{
			index++;
			iter++;
			continue;
		}
		else if (Client->ServerID == 256 && Room->BaseGameMode != 18)
		{
			index++;
			iter++;
			continue;
		}
		AllRooms[RoomNum] = Room;
		RoomNum++;
		index++;
		iter++;
	}
	// 对AllRooms进行排序
	std::sort(AllRooms, AllRooms + RoomNum, CompareRoomNode);
	ResponseGetRoomList(Client, BaseGameMode, SubGameMode, AllRooms, RoomNum, StartRoomIdx);
	
	/*if (1 < 2)
	{
		NotifyBugletTalk2("房主输入‘比赛模式’开启比赛模式，房间里人输入‘ob’开启观战模式", 100, 12);


	}*/
}
void ResponseGetRoomList(ClientNode* Client, USHORT BaseGameMode, USHORT SubGameMode, RoomNode** AllRooms, int RoomNum, int StartRoomIdx)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	Write16(p, 0); //ResultID

	Write16(p, 0); //CurTotalRoomNum
	Write16(p, StartRoomIdx); //StartIdx

	Write16(p, RoomNum); //RoomNum
	{
		for (int i = 0; i < RoomNum; i++)
		{
			RoomNode* Room = AllRooms[i];
			BYTE* pRooms = p;
			Write16(pRooms, 0); //len

			Write16(pRooms, Room->ID); //RoomID
			Write16(pRooms, Room->BaseGameMode); //BaseGameMode
			Write16(pRooms, Room->SubGameMode); //SubGameMode
			Write8(pRooms, Room->CurrentPlayerNum); //CurrentPlayerNum
			Write8(pRooms, Room->SeatNum); //TotalSeatNum
			Write8(pRooms, Room->Status);
			Write32(pRooms, Room->MapID); //MapID
			Write16(pRooms, Room->Flag); //Flag

			memcpy(pRooms, Room->Name, MaxRoomName); //RoomName
			pRooms += MaxRoomName;

			Write8(pRooms, 0); //HasFBInfo
			Write8(pRooms, 0); //SpeFlag
			Write32(pRooms, 0); //RoomNo
			Write16(pRooms, 0); //SvrId
			//if(Room->ChatRoomType==0x6)
				//Write16(pRooms, 0x190); //SceneID

			Write16(pRooms, Room->TSceneID); //SceneID
			Write8(pRooms, 0); //CurrentOBNum
			Write8(pRooms, Room->PresetOBNum); //TotalOBNum
			Write8(pRooms, 0); //SpecialActivityStatus
			Write8(pRooms, Room->AllowAutoStart); //AllowAutoStart
			Write32(pRooms, 0); //Gender
			Write32(pRooms, 0); //LocaleCode
			Write8(pRooms, Room->TalkRoomBGID); //TalkRoomBGID
			Write8(pRooms, 0); //SpecialActivityIDNum
			Write8(pRooms, 0); //SpecialActivityInfoNum
			Write8(pRooms, 0); //ValueNum
			Write8(pRooms, 0); //ParaNum
			Write32(pRooms, 0); //GSvrRoomNo

			memset(pRooms, 0, 20);
			pRooms += 20;

			len = pRooms - p;
			Set16(p, (WORD)len);
			p += len;
	}
}


	Write8(p, 0); //ReasonLen

	Write16(p, BaseGameMode); //BaseGameMode
	Write16(p, SubGameMode); //SubGameMode
	Write8(p, 0); //FBAvailableLev
	Write8(p, 0); //FBLev
	Write8(p, 0); //FBSeason

	Write16(p, 0); //ChannelStatus
	Write8(p, 0); //RoomFlag

	len = p - buf;
	SendToClient(Client, 102, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Response);
}

std::string generateRandomNumber() {  //房间语音
	std::string randomNumber;
	for (int i = 0; i < 10; ++i) {
		randomNumber += std::to_string(std::rand() % 10);
	}
	return randomNumber;
}

void RequestCreateRoom(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	RequestCancelMatch(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	LeaveOutdoor(Client);
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	USHORT BaseGameMode = Read16(Body);
	//if (BaseGameMode == 1 || BaseGameMode == 2 || BaseGameMode == 19)
	//{
	//}
	//else
	//{
	//	ResponseStartGame(Client, "暂未开放");
	//	return;
	//}
	
	USHORT SubGameMode = Read16(Body);
	if (BaseGameMode == 4)
	{
		SubGameMode = 1;//舞蹈固定1
	}
#ifdef ZingSpeed
	char* RoomName = (char*)Body;
	Body += MaxRoomName;

	BYTE SeatNum = Read8(Body);
	BYTE Flag = Read8(Body);
#else
	USHORT Flag = Read16(Body);
	Flag += 4;//皇族
	Flag += 8;//车队贵族
	Flag += 256;//魅力达人
	Flag += 128;//情侣房间
	char* RoomName = (char*)Body;
	if (BaseGameMode == 19)
	{
		strcpy(RoomName, "紫钻练习场房间");
	}
	/*for (int i = 0; i < 22; i++)
	{
		if (Body[i] != 0)
		{
			break;
		}
		else if (Body[21] == 0&&i==21)
		{
			//房间创建失败 不能空名字 
			return;
		}
	}*/
	Body += MaxRoomName;

	BYTE SeatNum = Read8(Body);
#endif

	char Password[16];
	memcpy(Password, Body, 16);
	Body += 16;
	

	BYTE IsNewerOpen = Read8(Body);
	BYTE FBSeason = Read8(Body);
	BYTE Contex = Read8(Body);
	BYTE FBLev = Read8(Body);

#ifndef ZingSpeed
	BYTE SpeFlag = Read8(Body);

	BYTE MoreInfoNum = Read8(Body);
	for (BYTE i = 0; i < MoreInfoNum; i++)
	{
		//m_astMoreInfos[].m_iTaskID
		Body += Get16(Body);
	}

	USHORT CreateRoomType = Read16(Body);
	USHORT ServerMatchType = Read16(Body);
	USHORT TeamMatchType = Read16(Body);
	BYTE ChatRoomType = Read8(Body);
	USHORT SceneID = Read16(Body);
	BYTE PresetOBNum = Read8(Body);
	BYTE AllowAutoStart = Read8(Body);
	BYTE TalkRoomBGID = Read8(Body);

	BYTE ValueNum = Read8(Body);
	for (BYTE i = 0; i < ValueNum; i++)
	{
		//m_aiEnterRoomValue[]
		Read32(Body);
	}
#endif

	auto ServerLogger = spdlog::get("SpeedServer_logger");
	//ServerLogger->info("[玩家创建房间]");
	ServerLogger->info("[玩家创建房间][Uin:{:d}]]", Client->Uin);


	RoomNode* Room = NewRoom();
	if (!Room)
	{
		return;
	}
	Room->Status = 1;
	Room->BaseGameMode = BaseGameMode;
	Room->SubGameMode = SubGameMode;
	Room->GVoiceRoomName = 1 + "-" + std::to_string(Client->Uin) + "-" + generateRandomNumber(); //房间语音
	strcpy_s(Room->Name, RoomName);
	Room->ServerID = Client->ServerID;
	Room->RoomOwnerID = Client->ConnID;
	Client->RoomID = Room->ID;
	Room->SeatNum = SeatNum;
	Room->CurrentPlayerNum = 1;
	Room->Flag = Flag;
	memcpy(Room->Password, Password, 16);
	Room->ChatRoomType = ChatRoomType;
	for (char i = 0; i < 6; i++)
	{
		Room->Player[i] = nullptr;
		Room->SeatState[i] = 1;
	}
	Room->Player[0] = Client;
	Client->ReadyState = 0;//0 是准备 1是取消准备
	Client->ChatRoomID = -1;

	//=====================================================================

	if (BaseGameMode == 40 && SubGameMode == 2){//组队排位赛
		
		Room->SeatNum = 6;
		Room->MapID = 16;//荣耀排位赛随机
		Room->RoomType = 201;
		Room->GameType = 112;//组队排位
		Room->CreateRoomType = CreateRoomType;
		Room->ServerMatchType = ServerMatchType;
		Room->TeamMatchType = TeamMatchType;
		Room->ChatRoomType = ChatRoomType;
		Room->TSceneID = SceneID;
		Room->PresetOBNum = PresetOBNum;
		Room->AllowAutoStart = AllowAutoStart;
		Room->TalkRoomBGID = TalkRoomBGID;

		//Room->IsSelectMatchMap = false;
		Client->PlayerRoom = reinterpret_cast<DWORD*>(Room);

		ResponseCreateRoomNew(Client, Room);
		return;

	}


	//=====================================================================

	if (BaseGameMode == 0x2e)//龙晶大闯关
	{
		const char* buf1 = "\x00\x00\x00\x01\x00\x2e\x00\x01\x06\x00\xb4\xf3\xbc\xd2\xd2\xbb\xc6\xf0\xcc\xf4\xd5\xbd\xbc\xab\xcf\xde\xa3\xa1\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x64\x70\x64\x1c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x08\x47\x7e\x1d\x00\x00\x00\x00\x01\x00\x11\x00\x00\x00\x00\x00\x04\x01\x01\x00\x08\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x0f\x24\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x0f\x24\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x17\x31\x2d\x31\x38\x37\x32\x34\x37\x33\x37\x36\x37\x2d\x31\x36\x38\x35\x30\x38\x37\x32\x36\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x72\x69";
		SendToClient(Client, 103, (BYTE*)buf1, 207, Client->ServerID, FE_GAMESVRD, Client->ConnID, Response);
	}
	else
	{
		ResponseCreateRoom(Client, Room, ChatRoomType);
		//设置观战
		SendToClient(Client, 134, (BYTE*)"\x00\x00\x00\x00", 4, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
		if (ChatRoomType == 0x6)
		{


			
			
			
			RequestEnter3DRoom(Client);
			
		}
	}	
}
void ResponseCreateRoom(ClientNode* Client, RoomNode* Room,BYTE ChatRoomType)
{

	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write16(p, Room->ID); //RoomID
	Write16(p, Room->BaseGameMode); //BaseGameMode
	Write16(p, Room->SubGameMode); //SubGameMode
#ifdef ZingSpeed
	memcpy(p, Room->Name, MaxRoomName); //RoomName
	p += MaxRoomName;

	Write8(p, Room->SeatNum); //SeatNum
	Write8(p, (BYTE)Room->Flag); //Flag
#else
	Write16(p, 0x18c); //Flag 皇族 情侣贵族房间标志

	memcpy(p, Room->Name, MaxRoomName); //RoomName
	p += MaxRoomName;

	Write8(p, Room->SeatNum); //SeatNum
#endif // ZingSpeed


	Write8(p, 0); //SeatID
	Write8(p, 0); //TeamID

	Write8(p, 0); //ReasonLen


	Write8(p, 0); //LoverRaceOrPro

	Write32(p, Room->MapID); //MapID
	Write8(p, 0); //DebutOrX5
	Write32(p, (DWORD)time(nullptr)); //ServerTime
	Write32(p, 0); //PreKnowMapID
	Write32(p, 0); //PreKnownMusicID

	Write8(p, 0); //HasFBInfo
	/*
m_astFBInfo[%d].m_bAvailableLev
m_astFBInfo[%d].m_bLev
m_astFBInfo[%d].m_bSubLev
m_astFBInfo[%d].m_iBossID
m_astFBInfo[%d].m_bFBSeason
	*/

	Write32(p, 0); //HasFBInfoGuildScoreInNextGame
	Write8(p, 0); //HasFBInfoContex
	Write16(p, 0); //GuildScoreAlreadyAward
	Write16(p, 0); //GuildScoreTotalAward
#ifndef ZingSpeed
	Write8(p, 0xa); //HasFBInfoSpeFlag
	Write32(p, Room->ID); //RoomNo

	Write8(p, 0); //MoreInfoNum
	/*
m_astMoreInfos[%d].m_iTaskID
	*/


	Write16(p, 0); //RaceCardNums
	/*
m_astRaceCardAddValueInfo[%d].m_uiRaceCardID
m_astRaceCardAddValueInfo[%d].m_uiAddValue
	*/

	Write16(p, 0); //CreateRoomType
	Write16(p, 0); //ServerMatchType
	Write16(p, 0); //TeamMatchType
	Write8(p, ChatRoomType); //ChatRoomType 3d房间是6
	if (ChatRoomType == 6)
	{
		Write16(p, 0x190);
	}
	else
	{
		Write16(p, 0); //SceneID 0x190
	}
	
	Write8(p, 0); //PresetOBNum
	Write8(p, 0); //AllowAutoStart
	Write8(p, 0); //TalkRoomBGID
	Write16(p, 0); //Role

	Write8(p, 0); //ParaNum
	//ParaList[]

	Write8(p, 0); //ValueNum
	//EnterRoomValue[]

	Write32(p, 0); //PlayerEquipKartID
	Write32(p, 0); //RankedMatchTestDriveKartID
	//Write8(p, 0); //GVoiceRoomNameLen
	WriteString(p, Room->GVoiceRoomName.c_str(), strlen(Room->GVoiceRoomName.c_str())); //GVoiceRoomNameLen //房间语音
	Write8(p, 0); //GVoiceReasonLen
	Write8(p, 0); //TDCExcluItemNum
	//TDCExclusiveItemID[]

	Write8(p, 0); //TestKartGameType
	Write32(p, 0); //GameTestKartID

	Write8(p, 0); //HasStarsFightingInfo
	/*
m_stStarsFightingInfo[%d].m_iStar
m_stStarsFightingInfo[%d].m_iStarVal
m_stStarsFightingInfo[%d].m_iStarsFightingStarLevel
	*/

	Write8(p, 0); //HasYuLeJiaNianHuaInfo
	/*
m_stYuLeJiaNianHuaInfo[%d].m_uiMode
m_stYuLeJiaNianHuaInfo[%d].m_uiScore
m_stYuLeJiaNianHuaInfo[%d].m_uchRankRangNum
m_stYuLeJiaNianHuaInfo[%d].m_auiRankRange[%d]
m_stYuLeJiaNianHuaInfo[%d].m_uchRankScoreNum
m_stYuLeJiaNianHuaInfo[%d].m_auiRankScore[%d]
m_stYuLeJiaNianHuaInfo[%d].m_uchInRecommend
m_stYuLeJiaNianHuaInfo[%d].m_uchInDoubleScore
	*/
#endif

	len = p - buf;
	SendToClient(Client, 103, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Response);
}
void ResponseCreateRoomNew(ClientNode* Client, RoomNode* Room)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	Write16(p, Room->ID); //RoomID	房间ID
	Write16(p, Room->BaseGameMode); //BaseGameMode	基本游戏模式
	Write16(p, Room->SubGameMode); //SubGameMode	子游戏模式
	Write16(p, Room->Flag); //Flag	标志	Room->Flag	140

	memcpy(p, Room->Name, MaxRoomName); //RoomName	房间昵称
	p += MaxRoomName;

	Write8(p, Room->SeatNum); //SeatNum	座位数数量
	Write8(p, Client->SeatID); //SeatID	座位ID
	Write8(p, 0); //TeamID	团队ID
	Write8(p, 0); //ReasonLen
	Write8(p, 0); //LoverRaceOrPro	情人赛或职业赛

	Write32(p, Room->MapID); //MapID	地图ID
	Write8(p, 0); //DebutOrX5		调试或X5
	Write32(p, (DWORD)time(nullptr)); //ServerTime
	Write32(p, 0); //PreKnowMapID		已知地图ID
	Write32(p, 0); //PreKnownMusicID	已知音乐ID

	Write8(p, 0); //HasFBInfo	FB信息

	Write32(p, 2); //HasFBInfoGuildScoreInNextGame		在下一场比赛中获得FB信息公会分数
	Write8(p, 0); //HasFBInfoContex
	Write16(p, 0); //GuildScoreAlreadyAward
	Write16(p, 20); //GuildScoreTotalAward
	Write8(p, 0); //HasFBInfoSpeFlag	SpeFlag
	Write32(p, 0x0064405F); //RoomNo		RoomNo 12345678 6510190

	Write8(p, 0); //MoreInfoNum	更多信息数量

	Write16(p, 0); //RaceCardNums 比赛卡数量

	Write16(p, Room->CreateRoomType); //CreateRoomType	创建房间类型
	Write16(p, Room->ServerMatchType); //ServerMatchType 服务器匹配类型
	Write16(p, Room->TeamMatchType); //TeamMatchType  团队比赛类型
	Write8(p, Room->ChatRoomType); //ChatRoomType	  聊天室类型	
	Write16(p, Room->TSceneID); //SceneID			   场景ID		1537	Room->TSceneID
	Write8(p, Room->PresetOBNum); //PresetOBNum			预设OB编号
	Write8(p, Room->AllowAutoStart); //AllowAutoStart	允许自动开始
	Write8(p, Room->TalkRoomBGID); //TalkRoomBGID		语音室BGID	Room->TalkRoomBGID
	Write16(p, 0); //Role	角色
	Write8(p, 0); //ParaNum

	Write8(p, 0); //ValueNum

	Write32(p, 0); //PlayerEquipKartID		玩家装备赛车ID
	Write32(p, 0); //RankedMatchTestDriveKartID			排名赛试驾卡丁车ID
	Write8(p, 0); //GVoiceRoomNameLen
	Write8(p, 0); //GVoiceReasonLen
	Write8(p, 0); //TDCExcluItemNum
	Write8(p, 0); //TestKartGameType	测试赛车游戏类型
	Write32(p, 0); //GameTestKartID	游戏测试KartID
	Write8(p, 0); //HasStarsFightingInfo	星光信息
	Write8(p, 0); //HasYuLeJiaNianHuaInfo 有余乐嘉年华信息
	Write8(p, 0);//

	len = p - buf;
	SendToClient(Client, 103, buf, len, Client->ServerID, FE_GAMESVRD, Client->ConnID, Response);
}
void RequestEnterInvitedRoom(ClientNode* Client, RoomNode* Room)
{
	if (Room->Callback != NULL || Room->CurrentPlayerNum == 6 || Room->SeatNum == Room->CurrentPlayerNum)
	{
		return;
	}
	for (int i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient == 0 && Room->SeatState[i] == 1)
		{
			Client->SeatID = i;
			Client->RoomID = Room->ID;
			Client->ReadyState = 1;
			Room->Player[i] = Client;
			Room->CurrentPlayerNum++;
			Client->ChatRoomID = -1;

			if (Room->ChatRoomType == 6)
			{
				//进入3d房间
				ResponseCreateRoom(Client, Room, 6);
				RequestEnter3DRoom(Client);
				NotifyChangeRoomOwner(Client, Room);
			}
			else
			{
				ResponseEnterRoom(Client, Room, i, 0, 0);//回复进入房间让自己看到其他人的信息
			}

			//通知其它玩家
			for (char i2 = 0; i2 < 6; i2++)
			{
				ClientNode* RoomClient = Room->Player[i2];
				if (RoomClient && RoomClient != Client)
				{

					NotifyEnterRoom(RoomClient, Room, Client, i);
					NotifyEnterRoom(Client, Room, RoomClient, i2);
					BOOL existingPlayerOBState = RoomClient->OBState;
					NotifyChangeOBState(Client, existingPlayerOBState, RoomClient->Uin);
				}
			}
			for (char i3 = 0; i3 < 6; i3++)
			{
				ClientNode* RoomClient = Room->Player[i3];
				if (RoomClient && RoomClient != Client)
				{
					NotifyChangeReadyState(RoomClient, Client->Uin, Client->ReadyState);
					NotifyChangeReadyState(Client, RoomClient->Uin, RoomClient->ReadyState);
				}
			}
			for (char i4 = 0; i4 < 6; i4++)
			{
				if (Room->SeatState[i4] == 0)
				{
					NotifyChangeSeatState(Client, i4, 0);//座位状态变化
				}
			}
			//通知其它玩家

			break;
		}
		for (int i = 0; i < 6; i++)
		{

			// 更新观战人数
			int observingCount = std::count_if(Room->Player, Room->Player + 6, [](ClientNode* rc) {
				return rc && rc->OBState == 1;
				});

		}
		// 如果有新玩家进入且当前有玩家尝试开启观战，重新判断观战人数限制
		bool isSomeoneTryingToEnableOB = false;
		if (Client->OBState == 1)
		{
			isSomeoneTryingToEnableOB = true;
		}

		int updatedObservingCount = std::count_if(Room->Player, Room->Player + 6, [](ClientNode* rc) {
			return rc && rc->OBState == 1;
			});
	}
}

void RequestEnterRoom(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	RequestCancelMatch(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	LeaveOutdoor(Client);
	//printf("RequestEnterRoom\n");
	//请求进入房间 
	//自行添加验证密码和游戏过程能否进入
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	USHORT RoomID = Read16(Body);

	char Password[16] = { 0 };
	memcpy(Password, Body, 16);
	Body += 16;
	

	BYTE InviteType = Read8(Body);
	UINT InviterUin = Read32(Body);
	BOOL HasMoreInfo = FALSE;

	RoomNode* Room = GetRoom(RoomID);
	if (!Room)
	{
		ResponseStartGame(Client, "该房间已不存在！");
		return;
	}
	std::lock_guard<std::recursive_mutex> lg(EnterRoomMutex);//进房锁
	if (Room->Callback != NULL)
	{
		ResponseStartGame(Client, "该房间已开始游戏！");
		return;
	}
	if (Room->CurrentPlayerNum == 6 || Room->SeatNum == Room->CurrentPlayerNum)
	{
		ResponseStartGame(Client, "该房间人数已满！");
		return;
	}

	if (!AdminUinList.count(Client->Uin))  //不是管理员，则校验房间密码
	{
		//TODO 第一位密码未校验
		for (int i = 0; i < 15; i++)
		{
			if (Password[i + 1] != Room->Password[i + 1])
			{    //默认传0x30
				//从第1位开始比较 0位不管
				ResponseStartGame(Client, "房间密码输入错误!");
				return;
			}
		}
	}
	//==============================================


	if (Room->GameType == 112){
		for (UCHAR i = 0; i < 6; i++) {
			UCHAR SeatStatus = Room->SeatState[i];
			auto& RoomClient = Room->Player[i];
			if (RoomClient == nullptr && SeatStatus == 1) {
				Client->RoomID = RoomID;
				Client->SeatID = i;
				Client->PlayerRoom = reinterpret_cast<DWORD*>(Room);
				Client->ReadyState = 1;//玩家准备是0 1是未准备
				Room->Player[i] = Client;
				Room->CurrentPlayerNum++;

				ResponseEnterRoomnEW2(Client, Room, i);
				//通知其他人有玩家进入房间
				NotifyEnterRoomNew(Client, Room, i);

				return;
			}

		}
		return;
	}



	//==============================================
	
	for (int i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient == 0&&Room->SeatState[i]==1)
		{
			Client->SeatID = i;
			Client->RoomID = RoomID;
			Client->ReadyState = 1;
			Room->Player[i] = Client;
			Room->CurrentPlayerNum++;
			Client->ChatRoomID = -1;


			if (Room->ChatRoomType == 6)
			{
				//进入3d房间
				ResponseCreateRoom(Client, Room, 6);
				RequestEnter3DRoom(Client);
				NotifyChangeRoomOwner(Client, Room);
			}
			else
			{
				ResponseEnterRoom(Client, Room, i, 0, 0);//回复进入房间让自己看到其他人的信息
				if (Room->Israce == 1) {
					Client->isRace = 1;
					ResponseStartGame(Client, "该房间已开启比赛模式！");
				}
				if (Room->Israce == 2) {
					Client->isRace = 2;
					ResponseStartGame(Client, "该房间已开启随机赛车模式！");
				}
				if (Room->ws == 1) {
					Client->Ws = 1;
					ResponseStartGame(Client, "该房间已开启猜尾数模式！");
				}
				if (Room->openjingsai == 1 ) {
					Client->Openjingsai == 1;
					std::string strnumber1 = std::to_string(numberdd1); 
					std::string strnumber2 = std::to_string(numberdd2); 
					std::string strnumber3 = std::to_string(numberdd3); 
					std::string strnumber4 = std::to_string(numberdd4); 
					std::string itemname = GetItemName(itemiddd);
					std::string reason = "该房间已四人开启竞赛模式，道具为/C04【" + itemname + "】/C00,第一名获得/C04【" + strnumber1 + "】/C00,第二名获得/C04【" + strnumber2 + "】/C00，第三名获得/C04【" + strnumber3 + "】/C00，未完成和最后一名扣/C04【" + strnumber4 + "】";
					ResponseStartGame(Client, reason.c_str());
				}
				if (Room->openjingsai1 == 1) {
					Client->Openjingsai1 == 1;
					std::string strnumber1 = std::to_string(num);
					std::string itemname = GetItemName(itemid1);
					std::string reason = "该房间已开启单挑，道具为/C04【" + itemname + "】/C00,第一名获得/C04【" + strnumber1 + "】/C00,第二扣除/C04【" + strnumber1 + "】";
					ResponseStartGame(Client, reason.c_str());
				}
				if (Room->openjingsai6 == 1) {
					Client->Openjingsai6 == 1;
					std::string strnumber1 = std::to_string(numberddd1);
					std::string strnumber2 = std::to_string(numberddd2);
					std::string strnumber3 = std::to_string(numberddd3);
					std::string strnumber4 = std::to_string(numberddd4);
					std::string strnumber5 = std::to_string(numberddd5);
					std::string strnumber6 = std::to_string(numberddd6);
					std::string itemname = GetItemName(itemidddd);
					std::string reason = "该房间已六人开启竞赛模式，道具为/C04【" + itemname + "】/C00,第一名得【" + strnumber1 + "】/C00,第二名得/C04【" + strnumber2 + "】/C00，第三/C04【" + strnumber3 + "】/C00，第四名/C04【" + strnumber4 + "】/C00，第五名/C04【" + strnumber5 + "】/C00，其他扣/C04【" + strnumber6 + "】/C00";
					ResponseStartGame(Client, reason.c_str());
				}
			}
			//设置观战
			SendToClient(Client, 134, (BYTE*)"\x00\x00\x00\x00", 4, Client->ConnID, FE_PLAYER, Client->ConnID, Response);

			
			//通知其它玩家
			for (char i2 = 0; i2 < 6; i2++)
			{
				ClientNode* RoomClient = Room->Player[i2];
				if (RoomClient && RoomClient != Client)
				{
				
					NotifyEnterRoom(RoomClient, Room, Client, i);
					NotifyEnterRoom(Client, Room, RoomClient, i2);
					BOOL existingPlayerOBState = RoomClient->OBState;
					NotifyChangeOBState(Client, existingPlayerOBState, RoomClient->Uin);
				}
			} 
			//更新观战人数
			int observingCount = std::count_if(Room->Player, Room->Player + 6, [](ClientNode* rc) {
				return rc && rc->OBState == 1;
				});


			//通知其它玩家
			
			break;
		}
	}
}

void ResponseEnterRoom(ClientNode* Client, RoomNode* Room, char SeatID, BOOL HasMoreInfo, char index)
{
	//printf("ResponseEnterRoom\n");
	//回复进入房间
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write16(p, Room->ID); //RoomID
	Write16(p, Room->BaseGameMode); //BaseGameMode
	Write16(p, Room->SubGameMode); //SubGameMode


	memcpy(p, Room->Name, MaxRoomName); //RoomName
	p += MaxRoomName;

	Write8(p, 6); //SeatNum 固定写当前6个座位可用
#ifdef ZingSpeed
	Write8(p, (BYTE)Room->Flag); //Flag
#else
	Write16(p, 0x18c); //Flag
#endif

	Write8(p, SeatID); //SeatID
	Write8(p, 0); //TeamID
	Write32(p, Room->MapID); //MapID
	Write16(p, Room->RoomOwnerID); //RoomOwnerID

	//SeatStatus[6]
	for (size_t i = 0; i < 6; i++)
	{
		Write8(p, 2);//写6个座位的座位状态 0显示x 
		//Write8(p, 1);
	}

	//BYTE* pPlayerCount = p;
	Write8(p, 0); //PlayerCount //写其他玩家信息 多了看不到
	/*int PlayerCount = 0;
	for (int i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient != Client)
			{
			   PlayerCount++;
			   WriteVisbleInfo(RoomClient, p, RoomClient->Uin, RoomClient->SeatID, RoomClient->ConnID); //NewPlayerInfo
			   break;
			}
		}
	}
	Set8(pPlayerCount, PlayerCount);*/

	Write8(p, 0); //ReasonLen
	Write8(p, 0); //PlayerCount2

	Write16(p, 0); //KartNum


	Write8(p, 0); //LoverRaceOrPro

	{ //STDynamicInfo
		BYTE* pSTDynamicInfo = p;
		Write16(pSTDynamicInfo, 0); //len

		Write8(pSTDynamicInfo, Room->STDynamicInfo.Season);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Timeslot);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Weather);

		len = pSTDynamicInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //PreKnowMapID
	Write8(p, 0); //HasMoreInfo
	Write32(p, 0); //MapSubID

	Write8(p, 0); //HasFBInfo

	Write32(p, 0); //GuildScoreInNextGame
	Write16(p, 0); //GuildScoreAlreadyAward
	Write16(p, 0); //GuildScoreTotalAward

	Write8(p, 0); //SpeFlag
	Write8(p, 0); //MapNum

	Write32(p, Room->ID); //RoomNo
	Write16(p, 0); //SvrId
	Write16(p, 0); //RaceCardNums

	Write16(p, 0); //CreateRoomType
	Write16(p, 0); //ServerMatchType
	Write16(p, 0); //TeamMatchType
	Write16(p, 0); //MatchedRoomType
	Write8(p, 0); //InviteType
	Write8(p, 0); //HasWeRelayRoomInfo

	Write8(p, 0); //RoomFlag
	Write8(p, 0); //MaxOBNum
	Write8(p, 0); //AllowAutoStart
	Write8(p, 0); //HasLMInfo

	Write8(p, 0); //TalkRoomBGID
	Write16(p, 0); //Role
	Write8(p, 0); //ParaNum
	//Write32(p, 0); //ParaList[]
	{ //RoomInfoChange
		BYTE* pRoomInfoChange = p;
		Write16(pRoomInfoChange, 0); //len

		Write32(pRoomInfoChange, 0); //TeamJumpLevel
		Write32(pRoomInfoChange, 0); //RoomBGID

		len = pRoomInfoChange - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //PlayerEquipKartID
	Write32(p, 0); //RankedMatchTestDriveKartID
	Write8(p, 0); //FirstlyTipMap
	WriteString(p, Room->GVoiceRoomName.c_str(), strlen(Room->GVoiceRoomName.c_str())); //GVoiceRoomNameLen //房间语音
	Write8(p, 0); //GVoiceReasonLen
	Write8(p, 0); //TDCExcluItemNum
	//Write32(p, 0); //TDCExclusiveItemID[]
	Write8(p, 0); //TestKartGameType
	Write32(p, 0); //GameTestKartID
	Write8(p, 0); //HasStarsFightingInfo

	Write8(p, 0); //HasYuLeJiaNianHuaInfo

	len = p - buf;
	SendToClient(Client, 104, buf, len, Room->ID, FE_ROOM, Client->ConnID, Response);
}
void ResponseEnterRoomnEW2(ClientNode* Client, RoomNode* Room, UCHAR SeatID)
{
	BYTE buf[28192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //m_nResultID
	Write16(p, Room->ID); //m_nRoomID
	Write16(p, Room->BaseGameMode); //m_sBaseGameMode
	Write16(p, Room->SubGameMode); //m_sSubGameMode

	memcpy(p, Room->Name, MaxRoomName); //m_szRoomName[MAXROOMNAMELEN]
	p += MaxRoomName;

	Write8(p, Room->SeatNum); //m_bSeatNum
	Write16(p, Room->Flag); //m_bFlag
	Write8(p, SeatID); //m_bSeatID
	Write8(p, 0); //m_bTeamID
	Write32(p, Room->MapID); //m_iMapID
	Write16(p, Room->RoomOwnerID); //m_nRoomOwnerID

	//Room->SeatStatus[6] m_bSeatStatus[MAXSEATNUMINROOM]	座椅状态
	for (UCHAR i = 0; i < 6; i++) {
		//Write8(p, 2);//
		Write8(p, Room->SeatState[i]);
	}
	BYTE* pPlayerCount = p;
	Write8(p, 0); //m_bPlayerCount
	int PlayerCount = 0;
	for (char i = 0; i < 6; i++) {
		auto& RoomClient = Room->Player[i];
		if (RoomClient) {
			PlayerCount++;

			WriteVisbleInfo(RoomClient, p, RoomClient->Uin, i, RoomClient->ConnID); //PlayerRoomVisibleInfo
		}
	}
	Set8(pPlayerCount, PlayerCount);

	Write8(p, 0); //ReasonLen
	Write8(p, 0); //PlayerCount2
	/*
m_astPlayerRelationInfo[].m_uiSrcUin
m_astPlayerRelationInfo[].m_iRelationFlag
m_astPlayerRelationInfo[].m_uiRelationUin
m_astPlayerRelationInfo[].m_szRelationNickname[]:
m_astPlayerRelationInfo[].m_u32EngageTime
m_astPlayerRelationInfo[].m_uiNextCanBookingTimeLimit
m_astPlayerRelationInfo[].m_uiBeginHoneyMoonTime
m_astPlayerRelationInfo[].m_uiEndHoneyMoonTime
m_astPlayerRelationInfo[].m_bEngageFlag

	for (size_t i = 0; i < n; i++)
	{ //PlayerRelationInfo
		BYTE* pPlayerRelationInfo = p;
		Write16(pPlayerRelationInfo, 0); //len

		Write32(pPlayerRelationInfo, 0); //SrcUin
		Write32(pPlayerRelationInfo, 0); //RelationFlag
		Write32(pPlayerRelationInfo, 0); //RelationUin
		WriteString(pPlayerRelationInfo, 0); //RelationNickName[]
		Write32(pPlayerRelationInfo, 0); //EngageTime
		Write32(pPlayerRelationInfo, 0); //NextCanBookingTimeLimit
		Write32(pPlayerRelationInfo, 0); //BeginHoneyMoonTime
		Write32(pPlayerRelationInfo, 0); //EndHoneyMoonTime
		Write8(pPlayerRelationInfo, 0); //EngageFlag

		len = pPlayerRelationInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	//SSSSSSSSSSSSSSSSSSS
	USHORT KartCount = 0;
	BYTE* pKartNum = p;
	Write16(p, 0); //KartNum  PlayerCount
	/*
m_astKartRefitInfo[].m_uiUin
m_astKartRefitInfo[].m_iKartId
m_astKartRefitInfo[].m_iRefitCout
m_astKartRefitInfo[].m_shMaxFlags
m_astKartRefitInfo[].m_shWWeight
m_astKartRefitInfo[].m_shSpeedWeight
m_astKartRefitInfo[].m_shJetWeight
m_astKartRefitInfo[].m_shSJetWeight
m_astKartRefitInfo[].m_shAccuWeight
m_astKartRefitInfo[].m_iShapeRefitCount
m_astKartRefitInfo[].m_iKartHeadRefitItemID
m_astKartRefitInfo[].m_iKartTailRefitItemID
m_astKartRefitInfo[].m_iKartFlankRefitItemID
m_astKartRefitInfo[].m_iKartTireRefitItemID
	*/

	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;


	for (size_t i = 0; i < 6; i++)
	{ //KartRefitInfo
		ClientNode* CurPlayer = Room->Player[i];
		if (!CurPlayer) {
			continue;
		}
		UINT Uin = CurPlayer->Uin;
		UINT uKartID = CurPlayer->KartID;

	
		sql = "select * from KartRefit where Uin=? and KartID=? limit 0,1;";
		if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, uKartID);
			if (sqlite3_step(stmt) == SQLITE_ROW) {

				UINT uShapeSuitID = sqlite3_column_int(stmt, 14);
				UINT uSkinSuitID = sqlite3_column_int(stmt, 23);
				if (uSkinSuitID > 1)
					uShapeSuitID = uSkinSuitID;


				{ //KartRefitInfo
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


	Write8(p, 0); //LoverRaceOrPro

	{ //STDynamicInfo
		BYTE* pSTDynamicInfo = p;
		Write16(pSTDynamicInfo, 0); //len

		Write8(pSTDynamicInfo, Room->STDynamicInfo.Season);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Timeslot);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Weather);

		len = pSTDynamicInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //PreKnowMapID
	Write8(p, 0); //HasMoreInfo
	Write32(p, 0); //MapSubID

	Write8(p, 0); //HasFBInfo
	/*
m_astFBInfo[].m_bAvailableLev
m_astFBInfo[].m_bLev
m_astFBInfo[].m_bSubLev
m_astFBInfo[].m_iBossID
m_astFBInfo[].m_bFBSeason
	*/
	Write32(p, 0); //GuildScoreInNextGame
	Write16(p, 0); //GuildScoreAlreadyAward
	Write16(p, 0); //GuildScoreTotalAward


	Write8(p, 0); //SpeFlag
	Write8(p, 0); //MapNum

	Write32(p, 0); //RoomNo
	Write16(p, 0); //SvrId
	Write16(p, 0); //RaceCardNums

	Write16(p, Room->CreateRoomType); //CreateRoomType
	Write16(p, Room->ServerMatchType); //ServerMatchType
	Write16(p, Room->TeamMatchType); //TeamMatchType
	Write16(p, Room->ServerMatchType); //MatchedRoomType
	Write8(p, 0); //InviteType
	Write8(p, 0); //HasWeRelayRoomInfo

	Write8(p, 0); //RoomFlag
	Write8(p, Room->PresetOBNum); //MaxOBNum
	Write8(p, Room->AllowAutoStart); //AllowAutoStart
	Write8(p, 0); //HasLMInfo

	Write8(p, Room->TalkRoomBGID); //TalkRoomBGID
	Write16(p, 0); //Role
	Write8(p, 0); //ParaNum
	//Write32(p, 0); //ParaList[]
	{ //RoomInfoChange
		BYTE* pRoomInfoChange = p;
		Write16(pRoomInfoChange, 0); //len

		Write32(pRoomInfoChange, 0); //TeamJumpLevel
		Write32(pRoomInfoChange, 0); //RoomBGID

		len = pRoomInfoChange - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //PlayerEquipKartID
	Write32(p, 0); //RankedMatchTestDriveKartID
	Write8(p, 0); //FirstlyTipMap
	Write8(p, 0); //GVoiceRoomNameLen
	Write8(p, 0); //GVoiceReasonLen
	Write8(p, 0); //TDCExcluItemNum
	//Write32(p, 0); //TDCExclusiveItemID[]
	Write8(p, 0); //TestKartGameType
	Write32(p, 0); //GameTestKartID
	Write8(p, 0); //HasStarsFightingInfo

	Write8(p, 0); //HasYuLeJiaNianHuaInfo

	len = p - buf;
	SendToClient(Client, 104, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);
}
void NotifyEnterRoomNew(ClientNode* Client, RoomNode* Room, UCHAR SeatID)
{
	BYTE buf[18192]; BYTE* p = buf; size_t len;
	UINT Uin = Client->Uin;
	UINT uKartID = Client->KartID;
	UINT uConnID = Client->ConnID;
	UCHAR uSeatID = SeatID;
	USHORT uRoomID = Room->ID;
	USHORT KartCount = 0;


	Write16(p, uRoomID); //RoomID

	WriteVisbleInfo(Client, p, Uin, uSeatID, uConnID); //NewPlayerInfo

	{ //PlayerRelationInfo //玩家关系信息
		BYTE* pPlayerRelationInfo = p;
		Write16(pPlayerRelationInfo, 0); //len


		Write32(pPlayerRelationInfo, Uin); //SrcUin
		Write32(pPlayerRelationInfo, 0); //RelationFlag	关系标志 3
		Write32(pPlayerRelationInfo, 0); //RelationUin	关系Uin

		char RelationNickName[MaxNickName] = "";
		memcpy(pPlayerRelationInfo, RelationNickName, MaxNickName);
		pPlayerRelationInfo += MaxNickName;

		Write32(pPlayerRelationInfo, 0); //EngageTime
		Write32(pPlayerRelationInfo, 0); //NextCanBookingTimeLimit
		Write32(pPlayerRelationInfo, 0); //BeginHoneyMoonTime
		Write32(pPlayerRelationInfo, 0); //EndHoneyMoonTime
		Write8(pPlayerRelationInfo, 0); //EngageFlag


		len = pPlayerRelationInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}


	BYTE* pKartNum = p;
	Write16(p, 0); //KartNum
	/*
m_astKartRefitInfo[].m_uiUin
m_astKartRefitInfo[].m_iKartId
m_astKartRefitInfo[].m_iRefitCout
m_astKartRefitInfo[].m_shMaxFlags
m_astKartRefitInfo[].m_shWWeight
m_astKartRefitInfo[].m_shSpeedWeight
m_astKartRefitInfo[].m_shJetWeight
m_astKartRefitInfo[].m_shSJetWeight
m_astKartRefitInfo[].m_shAccuWeight
m_astKartRefitInfo[].m_iShapeRefitCount
m_astKartRefitInfo[].m_iKartHeadRefitItemID
m_astKartRefitInfo[].m_iKartTailRefitItemID
m_astKartRefitInfo[].m_iKartFlankRefitItemID
m_astKartRefitInfo[].m_iKartTireRefitItemID
	*/
	const char* sql = nullptr;
	sqlite3_stmt* stmt = nullptr;

	sql = "select * from KartRefit where Uin=? and KartID=? limit 0,1;";
	if (sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, nullptr) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, uKartID);
		if (sqlite3_step(stmt) == SQLITE_ROW) {

			UINT uShapeSuitID = sqlite3_column_int(stmt, 14);
			UINT uSkinSuitID = sqlite3_column_int(stmt, 23);
			if (uSkinSuitID > 1)
				uShapeSuitID = uSkinSuitID;

			{ //KartRefitInfo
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
	}

	sqlite3_finalize(stmt);
	stmt = nullptr;

	Set16(pKartNum, KartCount);


	{ //RoomInfoChange
		BYTE* pRoomInfoChange = p;
		Write16(pRoomInfoChange, 0); //len

		Write32(pRoomInfoChange, 0); //TeamJumpLevel
		Write32(pRoomInfoChange, 0); //RoomBGID

		len = pRoomInfoChange - p;
		Set16(p, (WORD)len);
		p += len;
	}


	len = p - buf;

	for (size_t j = 0; j < 6; j++) {
		auto& CurPlayer = Room->Player[j];
		if (CurPlayer && CurPlayer != Client) {
			SendToClient(CurPlayer, 500, buf, len, CurPlayer->RoomID, FE_ROOM, CurPlayer->ConnID, Notify);
		}

	}

	//SendToClient(Client, 500, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Notify);
}
void NotifyEnterRoom_old(ClientNode* Client, RoomNode* Room, ClientNode* RoomClient, char SeatID)
{

	//printf("NotifyEnterRoom\n");
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	
	

	Write16(p, Room->ID); //RoomID

	WriteVisbleInfo(RoomClient,p, RoomClient->Uin, SeatID, RoomClient->ConnID); //NewPlayerInfo

	{ //PlayerRelationInfo
		BYTE* pPlayerRelationInfo = p;
		Write16(pPlayerRelationInfo, 0); //len


		Write32(pPlayerRelationInfo, RoomClient->Uin); //SrcUin
		
		Write32(pPlayerRelationInfo, 0); //RelationFlag
		
		Write32(pPlayerRelationInfo, 0); //RelationUin

		memset(pPlayerRelationInfo, 0, MaxNickName);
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
	
	Write16(p, 1); //KartNum
	{ //KartRefitInfo
		BYTE* pKartRefitInfo = p;
		Write16(pKartRefitInfo, 0); //len

		Write32(pKartRefitInfo, RoomClient->Uin); //Uin
		Write32(pKartRefitInfo, RoomClient->KartID); //KartId
		Write32(pKartRefitInfo, 0); //RefitCout
		Write16(pKartRefitInfo, 0); //MaxFlags
		Write16(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.WWeight); //WWeight
		Write16(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.SpeedWeight); //SpeedWeight
		Write16(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.JetWeight); //JetWeight
		Write16(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.SJetWeight); //SJetWeight
		Write16(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.AccuWeight); //AccuWeight
		Write32(pKartRefitInfo, 0); //ShapeRefitCount
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.KartHeadRefitItemID); //KartHeadRefitItemID
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.KartTailRefitItemID); //KartTailRefitItemID
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.KartFlankRefitItemID); //KartFlankRefitItemID
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.KartTireRefitItemID); //KartTireRefitItemID
		Write32(pKartRefitInfo, 0); //SecondRefitCount
		Write16(pKartRefitInfo, 0); //Speed2Weight
		Write16(pKartRefitInfo, 0); //DriftVecWeight
		Write16(pKartRefitInfo, 0); //AdditionalZSpeedWeight
		Write16(pKartRefitInfo, 0); //AntiCollisionWeight
		Write16(pKartRefitInfo, 0); //LuckyValue
		Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.ShapeSuitID); //ShapeSuitID
		Write8(pKartRefitInfo, 10); //LegendSuitLevel
		Write32(pKartRefitInfo, 1111); //LegendSuitLevelChoice
		Write32(pKartRefitInfo, RoomClient->ClientKartRefitItemInfo.ShapeSuitID); //ShapeLegendSuitID

		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //RoomInfoChange
		BYTE* pRoomInfoChange = p;
		Write16(pRoomInfoChange, 0); //len

		Write32(pRoomInfoChange, 0); //TeamJumpLevel
		Write32(pRoomInfoChange, 0); //RoomBGID

		len = pRoomInfoChange - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 500, buf, len, Room->ID, FE_ROOM, Client->ConnID, Notify);
}
void NotifyEnterRoom(ClientNode* Client, RoomNode* Room, ClientNode* RoomClient, char SeatID)
{

	//printf("NotifyEnterRoom\n");
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;



	Write16(p, Room->ID); //RoomID

	WriteVisbleInfo(RoomClient, p, RoomClient->Uin, SeatID, RoomClient->ConnID); //NewPlayerInfo

	{ //PlayerRelationInfo
		BYTE* pPlayerRelationInfo = p;
		Write16(pPlayerRelationInfo, 0); //len


		Write32(pPlayerRelationInfo, RoomClient->Uin); //SrcUin

		Write32(pPlayerRelationInfo, 0); //RelationFlag

		Write32(pPlayerRelationInfo, 0); //RelationUin

		memset(pPlayerRelationInfo, 0, MaxNickName);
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

	Write16(p, 1); //KartNum
	for (size_t i = 0; i < 1; i++)
	{ //KartRefitInfo
		BYTE* pKartRefitInfo = p;
		Write16(pKartRefitInfo, 0); //len


		const char* sql = nullptr;
		sqlite3_stmt* stmt = nullptr;
		//sqlite3* PlayerDB2;
		int RefitCout = 0;
		short MaxFlags = 0;
		short WWeight = 0;
		short SpeedWeight = 0;
		short JetWeight = 0;
		short SJetWeight = 0;
		short AccuWeight = 0;
		int ShapeRefitCount = 0;
		int KartHeadRefitItemID = 0;
		int KartTailRefitItemID = 0;
		int KartFlankRefitItemID = 0;
		int KartTireRefitItemID = 0;
		int AntiCollisionWeight = 0;//防护
		int SecondRefitCount = 0;//进阶改装次数
		int Speed2Weight = 0;//推进系统
		int DriftVecWeight = 0;//离合系统
		int AdditionalZSpeedWeight = 0;//平衡系统
		int ShapeSuitID = 0;
		int LegendSuitLevel = 0;
		int LegendSuitLevelChoice = 0;
		int ShapeLegendSuitID = 0;

		sql = "SELECT RefitCout,MaxFlags,WWeight,SpeedWeight,JetWeight,SJetWeight,AccuWeight,ShapeRefitCount,KartHeadRefitItemID,KartTailRefitItemID,KartFlankRefitItemID,KartTireRefitItemID,AntiCollisionWeight,SecondRefitCount,Speed2Weight,DriftVecWeight,AdditionalZSpeedWeight,ShapeSuitID,LegendSuitLevel,LegendSuitLevelChoice,ShapeLegendSuitID  FROM KartRefit WHERE Uin=? AND KartID=?;";
		if (sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL) == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, RoomClient->Uin);
			sqlite3_bind_int(stmt, 2, RoomClient->KartID);
			if (sqlite3_step(stmt) == SQLITE_ROW)
			{
				RefitCout = sqlite3_column_int(stmt, 0);
				MaxFlags = sqlite3_column_int(stmt, 1);
				WWeight = sqlite3_column_int(stmt, 2);
				SpeedWeight = sqlite3_column_int(stmt, 3);
				JetWeight = sqlite3_column_int(stmt, 4);
				SJetWeight = sqlite3_column_int(stmt, 5);
				AccuWeight = sqlite3_column_int(stmt, 6);

				ShapeRefitCount = sqlite3_column_int(stmt, 7);
				KartHeadRefitItemID = sqlite3_column_int(stmt, 8);
				KartTailRefitItemID = sqlite3_column_int(stmt, 9);
				KartFlankRefitItemID = sqlite3_column_int(stmt, 10);
				KartTireRefitItemID = sqlite3_column_int(stmt, 11);
				AntiCollisionWeight = sqlite3_column_int(stmt, 12);

				SecondRefitCount = sqlite3_column_int(stmt, 13);
				/*SecondRefitCount = 0;*/
				Speed2Weight = sqlite3_column_int(stmt, 14);
				DriftVecWeight = sqlite3_column_int(stmt, 15);
				AdditionalZSpeedWeight = sqlite3_column_int(stmt, 16);

				ShapeSuitID = sqlite3_column_int(stmt, 17);
				LegendSuitLevel = sqlite3_column_int(stmt, 18);
				LegendSuitLevelChoice = sqlite3_column_int(stmt, 19);
				ShapeLegendSuitID = sqlite3_column_int(stmt, 20);

			}
		}
		else
		{
			printf("NotifyEnterRoom 001 %s\n", sqlite3_errmsg(Client->PlayerDB2));
		}
		sqlite3_finalize(stmt);
		stmt = nullptr;

		Write32(pKartRefitInfo, RoomClient->Uin); //Uin
		Write32(pKartRefitInfo, RoomClient->KartID); //KartId
		Write32(pKartRefitInfo, RefitCout); //RefitCout
		Write16(pKartRefitInfo, MaxFlags); //MaxFlags
		Write16(pKartRefitInfo, WWeight); //WWeight
		Write16(pKartRefitInfo, SpeedWeight); //SpeedWeight
		Write16(pKartRefitInfo, JetWeight); //JetWeight
		Write16(pKartRefitInfo, SJetWeight); //SJetWeight
		Write16(pKartRefitInfo, AccuWeight); //AccuWeight
		Write32(pKartRefitInfo, ShapeRefitCount); //ShapeRefitCount
		Write32(pKartRefitInfo, KartHeadRefitItemID); //KartHeadRefitItemID
		Write32(pKartRefitInfo, KartTailRefitItemID); //KartTailRefitItemID
		Write32(pKartRefitInfo, KartFlankRefitItemID); //KartFlankRefitItemID
		Write32(pKartRefitInfo, KartTireRefitItemID); //KartTireRefitItemID
		Write32(pKartRefitInfo, SecondRefitCount); //SecondRefitCount
		Write16(pKartRefitInfo, Speed2Weight); //Speed2Weight
		Write16(pKartRefitInfo, DriftVecWeight); //DriftVecWeight
		Write16(pKartRefitInfo, AdditionalZSpeedWeight); //AdditionalZSpeedWeight
		Write16(pKartRefitInfo, AntiCollisionWeight); //AntiCollisionWeight
		Write16(pKartRefitInfo, 0); //LuckyValue
		Write16(pKartRefitInfo, 0); //RefitLuckyValueMaxWeight
		Write32(pKartRefitInfo, ShapeSuitID); //ShapeSuitID          皮肤ID
		Write8(pKartRefitInfo, LegendSuitLevel); //LegendSuitLevel   皮肤等级
		Write32(pKartRefitInfo, LegendSuitLevelChoice); //LegendSuitLevelChoice  传奇皮肤等级
		Write32(pKartRefitInfo, ShapeLegendSuitID); //ShapeLegendSuitID			 传奇皮肤ID	

		len = pKartRefitInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	{ //RoomInfoChange
		BYTE* pRoomInfoChange = p;
		Write16(pRoomInfoChange, 0); //len

		Write32(pRoomInfoChange, 0); //TeamJumpLevel
		Write32(pRoomInfoChange, 0); //RoomBGID

		len = pRoomInfoChange - p;
		Set16(p, (WORD)len);
		p += len;
	}
	len = p - buf;
	SendToClient(Client, 500, buf, len, Room->ID, FE_ROOM, Client->ConnID, Notify);
}

void RequestLeaveRoom(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	short LeaveType = 0;
#ifndef ZingSpeed
	LeaveType = Read16(Body);//正常是0 客户端某些时候会自动请求该消息导致退房错误 
	//BYTE LeaveRoomReason = Read8(Body);
#endif
	//普通房间强制观战后防止自动退出
	if (Client->OBState == 1 && Client->ChatRoomID == -1)
	{
		RoomNode* Room = GetRoom(Client->RoomID);
		//防止观战状态强制退出 会请求2次
		if (Room)
		{
			//if (Client->AutoLeave != 1)//保证每局只触发自动退出一次释放资源
			//{
			//	ResponseLeaveRoom(Client, 0);
			//	Client->AutoLeave = 1;
			//	return;
			//}
			ResponseEnterRoom(Client, Room, Client->SeatID, 0, 0);
			for (char j = 0; j < 6; j++)
			{
				ClientNode* RoomClient2 = Room->Player[j];
				if (RoomClient2 && RoomClient2 != Client)
				{
					NotifyEnterRoom(Client, Room, RoomClient2, RoomClient2->SeatID);
				}
			}
			SendToClient(Client, 134, (BYTE*)"\x00\x00\x01\x00", 4, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
			ResponseStartGame(Client,"请关闭观战模式再退出房间");
			return;
		}
	}
	if (LeaveType == 0&&Client->BorderRoomID == 0)//防止匹配自动退出
	{
		LeaveRoom(Client, 0);
		LeaveOutdoor(Client);
	}	
	
	Client->PlayerRoom = nullptr;



}
void LeaveRoom(ClientNode* Client, short LeaveType)
{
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
			if (RoomClient == Client)
			{
				ResponseLeaveRoom(Client, LeaveType);
				RoomClient->ReadyState = 1;
				//RoomClient->OBState = 0;
				RoomClient->TaskID = 0;
				RoomClient->RoomID = 0;
				
				Room->Player[i] = NULL;
				Room->CurrentPlayerNum--;
				//新增：清理该离开玩家在房间里的下注记录
				auto it = Room->betInfoVector.begin();
				while (it != Room->betInfoVector.end())
				{
					if (it->uin == Client->Uin)
					{
						it = Room->betInfoVector.erase(it);
					}
					else
					{
						++it;
					}
				}
				BOOL IsRoomOwner = FALSE;
				short NewRoomOwnerID = Room->RoomOwnerID;
				// 更新观战状态统计
				int observingCount = 0;
				for (char i2 = 0; i2 < 6; i2++)
				{
					RoomClient = Room->Player[i2];
					if (RoomClient && RoomClient->OBState == 1)
					{
						observingCount++;
					}
				}
				if (NewRoomOwnerID == Client->ConnID)
				{
					IsRoomOwner = TRUE;
					for (char i2 = 0; i2 < 6; i2++)
					{
						RoomClient = Room->Player[i2];
						if (RoomClient)
						{
							NewRoomOwnerID = RoomClient->ConnID; //转让房主
							RoomClient->ReadyState = 0;//设置准备状态
							break;
						}
					}
				}
				Room->RoomOwnerID = NewRoomOwnerID;

				//通知其它玩家
				int n = 0;
				for (char i2 = 0; i2 < 6; i2++)
				{
					RoomClient = Room->Player[i2];
					if (RoomClient)
					{
						NotifyLeaveRoom(RoomClient, Client->Uin, i, IsRoomOwner, NewRoomOwnerID, LeaveType);
						NotifyChangeOBState(RoomClient, RoomClient->OBState, RoomClient->Uin); // 通知其他玩家观战状态可能有变化
						n++;
					}
				}

				if (n == 0)
				{
					if (Room->Timer)
					{
						if (DeleteTimerQueueTimer(TimerQueue, Room->Timer, INVALID_HANDLE_VALUE))
						{
							Room->Timer = NULL;
						}
					}
				
					std::lock_guard<std::recursive_mutex> lg(Mutex);
					Rooms.erase(Room->ID);
					delete Room;
					//Room = NULL;
				}
				break;

			}
		}
	}
}
void LeaveBorderRoom(ClientNode* Client, short LeaveType)
{
	RoomNode* Room = GetBorderRoom(Client->BorderRoomID);
	if (!Room)
	{
		return;
	}
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient == Client)
			{
				ResponseLeaveRoom(RoomClient, LeaveType);
				RoomClient->ReadyState = 1;
				RoomClient->TaskID = 0;
				RoomClient->IsFinish = 0;
				RoomClient->BorderRoomID = 0;
				Room->Player[i] = NULL;
				Room->CurrentPlayerNum--;

				//通知其它玩家
				int n = 0;
				for (char i2 = 0; i2 < 6; i2++)
				{
					RoomClient = Room->Player[i2];
					if (RoomClient)
					{
						NotifyLeaveRoom(RoomClient, Client->Uin, i, 0, 0, LeaveType);
						n++;
					}
				}

				if (n == 0)
				{
					if (Room->Timer)
					{
						if (DeleteTimerQueueTimer(TimerQueue, Room->Timer, INVALID_HANDLE_VALUE))
						{
							Room->Timer = NULL;
						}
					}

					std::lock_guard<std::recursive_mutex> lg(Mutex);
					BorderRooms.erase(Room->ID);
					delete Room;//清理边境房间
				}
				break;
			}
		}
	}
}
void ResponseLeaveRoom(ClientNode* Client, short LeaveType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write8(p, 0); //ReasonLen

#ifndef ZingSpeed
	Write16(p, LeaveType); //LeaveType
	Write16(p, 0); //BaseGameMode
	Write16(p, 0); //SubGameMode
	Write8(p, 1); //IsLeaveGVoice  //房间语音
#endif

	len = p - buf;
	SendToClient(Client, 105, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);
}
void NotifyLeaveRoom(ClientNode* Client, UINT Uin, char SeatID, bool IsChangeRoomOwner, short NewRoomOwnerID, short LeaveType)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, Client->RoomID); //RoomID
	Write32(p, Uin); //Uin
	Write8(p, SeatID); //SeatID
	Write8(p, IsChangeRoomOwner); //IsChangeRoomOwner
	Write16(p, NewRoomOwnerID); //NewRoomOwnerID

#ifdef ZingSpeed
	Write8(p, 0); //Flag
#else
	Write16(p, 0); //Flag
#endif
	
	Write8(p, 0); //HasFBInfo
	/*
m_astFBInfo[].m_bAvailableLev
m_astFBInfo[].m_bLev
m_astFBInfo[].m_bSubLev
m_astFBInfo[].m_iBossID
m_astFBInfo[].m_bFBSeason
	*/

	len = p - buf;
	SendToClient(Client, 501, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}


void NotifyBorderPlayerInfo(ClientNode* Client,RoomNode* BorderRoom)
{
	BYTE *buf=new BYTE[16384]; 
	BYTE* p = buf; size_t len;
	Write32(p, BorderRoom->BaseGameMode); //BaseMode
	Write32(p, BorderRoom->SubGameMode); //SubMode
	Write8(p, BorderRoom->CurrentPlayerNum); //PlayerCount
	for (size_t i = 0; i < 6; i++)
	{ //PlayerRoomVisibleInfo
		ClientNode* RoomClient = BorderRoom->Player[i];
		if (RoomClient)
		{
			WriteVisbleInfo(RoomClient, p, RoomClient->Uin, 0, 0);
		}
	}
	Write16(p, 0); 
	
	if (Client->TaskID == 0xFFFD||Client->TaskID==0)
	{
		memcpy(p, "\x00\x00\x00\x00\x00", 5);
		p += 5;
	}
	else if (Client->TaskID == 0xFFFC)
	{
		memcpy(p, "\x00\x00\x01\x00\x1e\x00\x01\x98\x99\x00\x01\x98\xa3\x00\x01\x98\x99\x00\x01\x98\xa3\x00\x00\x00\x00\x00\x00\x27\x3d\x00\x00\x27\x30\x00\x00", 35);
		p +=35;
	}
	
	len = p - buf;
	
	SendToClient(Client, 548, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	delete[] buf;
}
void NotifyRankedMatchBanMapInfo(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;
	{ //BanMapCfg
		BYTE* pBanMapCfg = p;
		Write16(pBanMapCfg, 0); //len

		Write32(pBanMapCfg, 0); //GradeLevelLimit
		Write32(pBanMapCfg, 4); //ChooseTime
		Write32(pBanMapCfg, 4); //ShowTime
		Write32(pBanMapCfg, 8); //TotalMapNum
		Write32(pBanMapCfg, 1); //ChooseMapNum
		Write32(pBanMapCfg, 0); //BonusScore
		Write32(pBanMapCfg, 0); //PinnacleBattleTotalMapNum
		Write32(pBanMapCfg, 0); //PinnacleBattleChooseMapNum

		len = pBanMapCfg - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 8); //MapNum
	for(char i=0;i<8;i++)
	{ //MapInfo
		BYTE* pMapInfo = p;
		Write16(pMapInfo, 0); //len

		Write32(pMapInfo,RankMap->MapID[rand()%RankMap->Size]); //MapID
		Write32(pMapInfo, 0); //Status
		Write8(pMapInfo, 0); //ThemeMapOrNot
		Write8(pMapInfo, 0); //SeasonNewMapOrNot
		Write8(pMapInfo, 0); //PinnacleBattleMapOrNot
		Write16(pMapInfo, 0); //TotalBeBannedNums
		Write16(pMapInfo, 0); //FinalRandBanMapType

		len = pMapInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //Type

	len = p - buf;
	SendToClient(Client, 25009, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
	
}

void WINAPI OnBorderRace(RoomNode* Room)
{
	Room->dwStart = GetTickCount();
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			NotifyRaceBegin(RoomClient);
			//SendToClient(RoomClient, 28241, (BYTE*)"\x00\x00\x27\x11\x00\x00\x14\x00\x00\x00\x63\x00\x00\x00\x00\x00\x00\x00", 18, RoomClient->GameID, FE_GAMELOGIC, RoomClient->ConnID, Notify);
			
		}
	}
}
DWORD GetCorrectKartID(ClientNode* RoomClient, RoomNode* Room) //获取随机赛车的id，方便装宝石
{
	if (Room->Israce == 2)  // 判断是否开启随机赛车
	{
		
		char clientIndex = 0;
		for (char i = 0; i < 6; i++)
		{
			if (Room->Player[i] == RoomClient)
			{
				clientIndex = i;
				break;
			}
		}
		return Room->RaceMode2PlayerCarIDs[clientIndex];
	}
	return RoomClient->KartID;
}

void WINAPI OnBorderGame(RoomNode* Room)
{
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{ 
			DWORD kartID = GetCorrectKartID(RoomClient, Room);
			RoomClient->MsgSequence = -1;
			
			if (RoomClient->GlobalStone == 1)
			{
				
				NotifyUpdateKartSkillStoneInfo2(RoomClient, kartID);
			}
			if (RoomClient->GlobalStone == 2)
			{
				
				NotifyUpdateKartSkillStoneInfo3(RoomClient, kartID);//三颗六级宝石
			}
			if (RoomClient->GlobalStone == 3)
			{ 
				
				NotifyUpdateKartSkillStoneInfo4(RoomClient, kartID);//三颗四级宝石
			}
			if (RoomClient->GlobalStone == 4)
			{ 
				
				NotifyUpdateKartSkillStoneInfo5(RoomClient, kartID);//五颗六级宝石
			}
			if (RoomClient->GlobalStone == 5)
			{  
				NotifyUpdateKartSkillStoneInfo2(RoomClient, kartID);//颗六级宝石
			}
			NotifyGameBegin(RoomClient, Room->Player, Room);
			//NotifyEncryptedMsg(RoomClient);
			NotifyGameNPCInfo(RoomClient);
			//NotifyKartPhysParam(RoomClient, NULL);
			NotifyEncryptedMsg(RoomClient);
			
		}
	}
	
	//跳舞并同步加载
	CreateRoomTimer(Room, 16000, OnBorderRace);
	
}
void WINAPI OnNotifyPlayerInfo(RoomNode* Room)
{
	int time = 0;
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			NotifyBorderPlayerInfo(RoomClient,Room);
			if (RoomClient->TaskID == 0xFFFC)
			{
				time = 3000;
				NotifyRankedMatchBanMapInfo(RoomClient);//排位禁图

			}
			else
			{
				time = 1000;
			}
		}
	}

	//开始游戏
	CreateRoomTimer(Room, time, OnBorderGame);

}

void WINAPI OnMatchResult(RoomNode* Room)
{
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			NotifyMatchResult(RoomClient, Room->matchQueueType);
		}
	}
	//等待EnterMatchRoom 并发送NotifyBorderPlayerInfo
	CreateRoomTimer(Room, 1000, OnNotifyPlayerInfo);

}


void RankedMatchBeginTest()
{
	std::lock_guard<std::recursive_mutex> lg(RankedQueueMutex);
	int dequesize = RankedMatchQueue.size();
	//printf("RankedMatchQueueSize:%d\n", dequesize);
	if (dequesize >= 2)
	{
		RoomNode* RankedRoom = NewBorderRoom();
		if (!RankedRoom)
		{
			return;
		}
		RankedRoom->BaseGameMode = 0x28;
		RankedRoom->SubGameMode = 1;
		//随机地图
		RankedRoom->matchQueueType = 0xa;
		RankedRoom->MapID = GetRandMap(16);//排位地图池
		for (int i = 0; i < dequesize; i++)
		{
			if (i == 6|| RankedMatchQueue.empty())
			{
				break;
			}
			ClientNode* Client = RankedMatchQueue.front();
			RankedRoom->Player[i] = Client;//用户加入排位房间
			Client->GameID = 2;
			Map* pMap = GetMap(RankedRoom->MapID);
			if (pMap)
			{
				Client->MapCompatibilityMode = false;
				Client->EndCheckPoint = pMap->End;
				Client->TotalRound = pMap->Round;
				Client->Loop = pMap->Loop;
			}
			else
			{
				Client->MapCompatibilityMode = true;
				Client->EndCheckPoint = 0;
				Client->TotalRound = 1;
				Client->Loop = false;
			}
			Client->MapID = RankedRoom->MapID;
			Client->FinishTime = 0;
			Client->Round = 0;
			Client->PassedCheckPoint = 0;
			Client->IsFinish = FALSE;
			//Client->IsReady = FALSE;
			Client->IsReady = TRUE;
			Client->BorderRoomID = RankedRoom->ID;
			RankedRoom->CurrentPlayerNum++;
			RankedMatchQueue.pop_front();;//队列删除用户
		}
		CreateRoomTimer(RankedRoom, 1000, OnMatchResult);
	}
}

void BorderMatchBeginTest()
{
	std::lock_guard<std::recursive_mutex> lg(BorderQueueMutex);

	int dequesize = BorderMatchQueue.size();
	//printf("BorderMatchQueueSize:%d\n", dequesize);
	if (dequesize >= 2)
	{
		RoomNode* BorderRoom = NewBorderRoom();
		if (!BorderRoom)
		{
			return;
		}
		BorderRoom->SubGameMode=BorderRoom->BaseGameMode = 0x1;
		//随机地图
		BorderRoom->matchQueueType = 0x0;
		BorderRoom->MapID = GetRandMap(5);//边境地图池
		for (int i = 0; i < dequesize; i++)
		{
			if (i == 6|| BorderMatchQueue.empty())
			{
				break;
			}
			ClientNode* Client = BorderMatchQueue.front();
			
			BorderRoom->Player[i] = Client;//用户加入排位房间
			Client->GameID = 2;
			Map* pMap = GetMap(BorderRoom->MapID);
			if (pMap)
			{
				Client->MapCompatibilityMode = false;
				Client->EndCheckPoint = pMap->End;
				Client->TotalRound = pMap->Round;
				Client->Loop = pMap->Loop;
			}
			else
			{
				Client->MapCompatibilityMode = true;
				Client->EndCheckPoint = 0;
				Client->TotalRound = 1;
				Client->Loop = false;
			}
			Client->MapID = BorderRoom->MapID;
			Client->FinishTime = 0;
			Client->Round = 0;
			Client->PassedCheckPoint = 0;
			Client->IsFinish = FALSE;
			//Client->IsReady = FALSE;
			Client->IsReady = TRUE;
			Client->BorderRoomID = BorderRoom->ID;
			BorderRoom->CurrentPlayerNum++;
			BorderMatchQueue.pop_front();//队列删除用户
		}
		CreateRoomTimer(BorderRoom, 1000, OnMatchResult);
	}
}

void ResponseEnterMatchRoom(ClientNode* Client)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //resultId
	Write8(p, 0); //reasonLen

	Write8(p, 0); //HasMemoryRaceInfo
	//
	len = p - buf;
	SendToClient(Client, 20082, buf, len, Client->ServerID, FE_PLAYER, Client->ServerID, Response);

}
void RequestEnterMatchRoom(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//UINT uin = Read32(Body);
	//UINT time = Read32(Body);
	//Un roomId = ReadUn(Body);

	ResponseEnterMatchRoom(Client);
}






void ResponseStartRankedGame(ClientNode* Client, USHORT matchQueueType, UINT MapID)
{
	RequestCancelMatch(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	LeaveOutdoor(Client);
	Client->TaskID = 0xFFFC;
	ResponseAddToMatchQueue(Client, matchQueueType);
	std::lock_guard<std::recursive_mutex> lg(RankedQueueMutex);
	RankedMatchQueue.push_front(Client);
}

void ResponseStartBorderGame(ClientNode* Client, USHORT matchQueueType, UINT MapID)
{
	RequestCancelMatch(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	LeaveOutdoor(Client);
	ResponseAddToMatchQueue(Client, matchQueueType);
	Client->TaskID = 0xFFFD;
	std::lock_guard<std::recursive_mutex> lg(BorderQueueMutex);
	BorderMatchQueue.push_front(Client);

}

void ResponseStartQuickMatchGame(ClientNode* Client, USHORT matchQueueType, UINT MapID)
{
	RequestCancelMatch(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	LeaveOutdoor(Client);
	ResponseAddToMatchQueue(Client, matchQueueType);
	//单人

	RoomNode* BorderRoom = NewBorderRoom();
	if (!BorderRoom)
	{
		return;
	}
	if (matchQueueType == 0xa)
	{
		BorderRoom->BaseGameMode = 0x28;
		BorderRoom->SubGameMode = 1;
	}
	else
	{
		BorderRoom->BaseGameMode = BorderRoom->SubGameMode = 1;
	}

	//随机地图
	BorderRoom->matchQueueType = matchQueueType;
	BorderRoom->MapID = GetRandMap(0);//全随地图池
	//加入房间
	memset(Client->NpcFinishInfo, 0, sizeof(NpcRacerFinishInfo) * 6);
	for (char i = 0; i < 6; i++)
	{
		if (!BorderRoom->Player[i])//空位
		{

			BorderRoom->Player[i] = Client;
			BorderRoom->CurrentPlayerNum++;
			if (MapID != 0)
			{
				BorderRoom->MapID = MapID;
			}
			if (BorderRoom->matchQueueType == 0)
				Client->TaskID = 0xFFFD;
			else if (BorderRoom->matchQueueType == 0xa)
				Client->TaskID = 0xFFFC;
			else if (BorderRoom->matchQueueType == 0x1)//普通立即竞速
				Client->TaskID = 0xFFFB;
			Client->GameID = 2;
			Map* pMap = GetMap(BorderRoom->MapID);
			if (pMap)
			{
				Client->MapCompatibilityMode = false;
				Client->EndCheckPoint = pMap->End;
				Client->TotalRound = pMap->Round;
				Client->Loop = pMap->Loop;
			}
			else
			{
				Client->MapCompatibilityMode = true;
				Client->EndCheckPoint = 0;
				Client->TotalRound = 1;
				Client->Loop = false;
			}
			Client->MapID = BorderRoom->MapID;
			Client->FinishTime = 0;
			Client->Round = 0;
			Client->PassedCheckPoint = 0;
			Client->IsFinish = FALSE;
			Client->IsReady = TRUE;
			Client->BorderRoomID = BorderRoom->ID;
			for (char i2 = 1; i2 < 6; i2++)
			{
				Client->NpcFinishInfo[i2].NpcID = i2;//初始化NPCID
			}
			break;
			break;
		}
	}
	CreateRoomTimer(BorderRoom, 1000, OnMatchResult);

}

void StartSingleGame(ClientNode* Client, BYTE* Body)
{

	BYTE buf[8192]; BYTE* p = buf; size_t len;
	//const char* buf2;
	int TaskID = Read32(Body);
	UINT MapID = Read32(Body);
	Client->TaskID = TaskID;
	if (TaskID != 0x06a5)
	{
		RequestCancelMatch(Client);
		LeaveRoom(Client, 0);
		LeaveBorderRoom(Client, 0);
		LeaveOutdoor(Client);
	}
	//printf("TaskID:%d\n", Client->TaskID);
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		MapID = GetRandMap(0);
	}
	else
	{
		if (Room->MapID < 100)
		{
			MapID = GetRandMap(0);
		}
		else
		{
			MapID = Room->MapID;
		}
	}

	if (TaskID == 0x49) //暴风随机
	{
		//int i = rand() % 5 ;
		MapID = baofengmap[Client->OptIndex];
		if (Client->OptIndex <= 0)
			Client->OptIndex = 4;
		else
			Client->OptIndex -= 1;
		
		
	}
	Map* pMap = GetMap(MapID);
	Client->GameID = 0;
	Client->IsReady = TRUE;
	if (pMap)
	{
		Client->MapCompatibilityMode = false;
		Client->EndCheckPoint = pMap->End;
		Client->TotalRound = pMap->Round;
		Client->Loop = pMap->Loop;
	}
	else
	{
		Client->MapCompatibilityMode = true;
		Client->EndCheckPoint = 0;
		Client->TotalRound = 1;
		Client->Loop = false;
	}
	Client->MapID = MapID;
	Client->FinishTime = 0;
	Client->Round = 0;
	Client->PassedCheckPoint = 0;
	if (TaskID == 0x06a5)
	{
		//int MapID = Read32(Body);
		//UCHAR Level = Read8(Body);
		//printf("TaskID：%d MapID：%d\n", TaskID, MapID);
		Write32(p, 0xea60); //NormalLoadTime
		Write32(p, TaskID); //TaskID
		Write32(p, MapID); //MapID
		//MapHash[]
		memset(p, 0, 32);
		p += 32;
		Write32(p, 0); //GameID
		Write32(p, (DWORD)time(nullptr)); //Seed
		Write16(p, Client->TotalRound); //TotalMapRound pMap可能空指针
		Write32(p, 0); //TimeLimit
		Write32(p, 0); //MaxNPCDistance
		Write16(p, 0); //InitPropNum
		Write16(p, 0); //NpcNum
	
		Write32(p, 0); //PlayerItemNum
	
		Write8(p, 0); //SyncCarNum
	
		Write8(p, 0); //PlayerNum
	
		Write8(p, 0); //FeedBackEnabled
		Write16(p, 0); //PropID
		Write32(p, 0); //PropIndex
		Write16(p, 0); //PropNum
		Write16(p, 0); //LogicType
		Write8(p, 0); //MapCheckpointFileIndex
		Write32(p, 0); //Duration
		Write32(p, 0); //BeginCDTime
		Write32(p, 0); //PropInteval
		len = p - buf;
		SendToClient(Client, 530, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
	}
	else if (TaskID == 0x49)
	{
	BYTE* pp = baofengtiaozhan;
	pp += 8;
	//rand()%(b-a+1) +a 
	Write32(pp, MapID);
	pp += 40;
	Write16(pp, Client->TotalRound);
	SendToClient(Client, 530, baofengtiaozhan, 1928, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
	}
	else if (TaskID == 0x6e)//树苗
	{
		BYTE* pp = shumiaoyunshu;
		pp += 8;
		Write32(pp, MapID);
		pp += 40;
		Write16(pp, Client->TotalRound);
		SendToClient(Client, 530, shumiaoyunshu, 98, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
	}
	/*else if (TaskID == 0x48)//车王考验
	{
	BYTE* pp = chewangkaoyan;
	pp += 8;
	Write32(pp, MapID);
	pp += 40;
	Write16(pp, Client->TotalRound);
	Write32(pp, 0x2FFFD);//timelimit
	SendToClient(Client, 530, chewangkaoyan, 98, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);

	}*/
	
	
	//NotifyKartPhysParam(Client, NULL);
	NotifyEncryptedMsg(Client);
	
	
	SendToClient(Client, 531, (BYTE*)"\x00\x00", 2, Client->GameID, FE_GAMELOGIC, Client->ConnID, Notify);
	
}

void WINAPI OnStart(RoomNode* Room)
{
	
}
int xiazhu;
void RequestStartGame(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		return;
	}
	if (Room->Israce == 2)   //重新获取随机值
	{
		Room->RaceMode2PlayerCarIDs.clear();
		for (int i = 0; i < Room->CurrentPlayerNum; ++i)
		{
			auto randomIndex = globalDis(globalGen) % LoadedItemIDs2.size();
			DWORD randomCarID = LoadedItemIDs2[randomIndex];
			Room->RaceMode2PlayerCarIDs.push_back(randomCarID);
		}
	}
	if (Room->ws == 1) {
		std::vector<std::string> playersWithoutEnoughItemsNickName;  // 用于收集道具不足的玩家Uin
		bool allPlayersHaveEnoughItems = true;  // 标记是否所有玩家都有足够道具用于下注

		// 记录玩家下注的数量
		int betPlayerCount = 0;
		for (const auto& betInfo : Room->betInfoVector) {
			betPlayerCount++;
			// 这里假设通过betInfo.quantity对应的物品ID是固定的（比如设为1001，实际需根据业务逻辑调整）
			//int xiazhu = 1001;
			if (!isDBtHasItem(Client, xiazhu, betInfo.quantity)) {
				allPlayersHaveEnoughItems = false;
				// 获取道具不足的玩家Uin并添加到向量中
				playersWithoutEnoughItemsNickName.push_back(betInfo.NickName);
			}
		}

		if (!allPlayersHaveEnoughItems) {
			std::string itemname = GetItemName(xiazhu);
			std::stringstream sss;
			sss << "房间内开启了猜尾数模式，但以下玩家的【" << itemname << "】数量不足！玩家名称为：";

			for (size_t i = 0; i < playersWithoutEnoughItemsNickName.size(); ++i) {
				if (i > 0) {
					sss << "、";
				}
				sss << "【" << playersWithoutEnoughItemsNickName[i] << "】";
			}
			std::string reason = sss.str();

			// 通知房间内所有玩家
			for (int i = 0; i < Room->CurrentPlayerNum; ++i) {
				ClientNode* currentPlayer = Room->Player[i];
				if (currentPlayer) {
					ResponseStartGame(currentPlayer, reason.c_str());
				}
			}
			return;
		}

		if (betPlayerCount == Room->CurrentPlayerNum) {
			Room->allPlayersHaveBet = true;
		}
		else if (Room->allPlayersHaveBet == false) {
			std::string responseMsg = "下注人数不等于当前房间玩家人数，无法开始游戏，请等待所有玩家下注后再尝试";
			ResponseStartGame(Client, responseMsg.c_str());
			return;
		}
		else {
			std::string responseMsg = "下注人数不等于当前房间玩家人数，无法开始游戏，请等待所有玩家下注后再尝试";
			ResponseStartGame(Client, responseMsg.c_str());
			return;
		}
	}
	//每次开始游戏进行校验
	if (Room->openjingsai1 == 1)
	{
		//防止开四人竞赛模式后退出房间
		if (Room->CurrentPlayerNum != 2)
		{
			ResponseStartGame(Client, "房间人数不是2人无法开始游戏");
			return;
		}

		bool allPlayersHaveEnoughItems = true;
		std::vector<std::string> playersWithoutItems;
		for (int i = 0; i < Room->CurrentPlayerNum; ++i) {
			ClientNode* currentPlayer = Room->Player[i];
			if (currentPlayer && !isDBtHasItem(currentPlayer, itemid1, num)) {
				allPlayersHaveEnoughItems = false;
				playersWithoutItems.push_back(currentPlayer->NickName);
			}
		}
		if (!allPlayersHaveEnoughItems)
		{
			std::string strnumber = std::to_string(num);
			std::string itemname = GetItemName(itemid1);
			std::string NickName = Client->NickName;
			std::stringstream sss;
			sss << "房间内开启了单挑，但是有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开始游戏！！ 玩家名称为：";

			for (size_t i = 0; i < playersWithoutItems.size(); ++i)
			{
				if (i > 0)
				{
					sss << "、";
				}
				sss << "【" << playersWithoutItems[i] << "】";
			}
			std::string reason = sss.str();
			// 通知房间内所有玩家
			for (int i = 0; i < Room->CurrentPlayerNum; ++i)
			{
				ClientNode* currentPlayer = Room->Player[i];
				if (currentPlayer)
				{
					ResponseStartGame(currentPlayer, reason.c_str());

				}
			}
			return;
		}
	}
	if (Room->openjingsai6 == 1)
	{
		if (Room->CurrentPlayerNum != 6)
		{
			ResponseStartGame(Client, "房间人数不是6人无法开始游戏");
			return;
		}
		bool allPlayersHaveEnoughItems = true;
		std::vector<std::string> playersWithoutItems;
		for (int i = 0; i < Room->CurrentPlayerNum; ++i) {
			ClientNode* currentPlayer = Room->Player[i];
			if (currentPlayer && !isDBtHasItem(currentPlayer, itemidddd, numberddd6)) {
				allPlayersHaveEnoughItems = false;
				playersWithoutItems.push_back(currentPlayer->NickName);
			}
		}
		if (!allPlayersHaveEnoughItems)
		{
			std::string strnumber = std::to_string(numberddd6);
			std::string itemname = GetItemName(itemidddd);
			std::string NickName = Client->NickName;
			std::stringstream sss;
			sss << "房间内开启了6人竞赛模式，但是有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开始游戏！！ 玩家名称为：";

			for (size_t i = 0; i < playersWithoutItems.size(); ++i)
			{
				if (i > 0)
				{
					sss << "、";
				}
				sss << "【" << playersWithoutItems[i] << "】";
			}
			std::string reason = sss.str();
			// 通知房间内所有玩家
			for (int i = 0; i < Room->CurrentPlayerNum; ++i)
			{
				ClientNode* currentPlayer = Room->Player[i];
				if (currentPlayer)
				{
					ResponseStartGame(currentPlayer, reason.c_str());

				}
			}
			return;
		}
	}
	if (Room->openjingsai == 1) 
	{
		//防止开四人竞赛模式后退出房间
		if(Room->CurrentPlayerNum!=4)
		{
			ResponseStartGame(Client,"房间人数不是4人无法开始游戏");
			return;
		}

		bool allPlayersHaveEnoughItems = true;
		std::vector<std::string> playersWithoutItems; 
		for (int i = 0; i < Room->CurrentPlayerNum; ++i) { 
			ClientNode* currentPlayer = Room->Player[i]; 
			if (currentPlayer && !isDBtHasItem(currentPlayer, itemiddd, numberdd4)) { 
				allPlayersHaveEnoughItems = false;
				playersWithoutItems.push_back(currentPlayer->NickName); 
			}
		}
		if (!allPlayersHaveEnoughItems)
		{
			std::string strnumber = std::to_string(numberdd4);
			std::string itemname = GetItemName(itemiddd);
			std::string NickName = Client->NickName;
			std::stringstream sss;
			sss << "房间内开启了4人竞赛模式，但是有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开始游戏！！ 玩家名称为：";

			for (size_t i = 0; i < playersWithoutItems.size(); ++i)
			{
				if (i > 0)
				{
					sss << "、";
				}
				sss << "【" << playersWithoutItems[i] << "】";
			}
			std::string reason = sss.str();
			// 通知房间内所有玩家
			for (int i = 0; i < Room->CurrentPlayerNum; ++i)
			{
				ClientNode* currentPlayer = Room->Player[i];
				if (currentPlayer)
				{
					ResponseStartGame(currentPlayer, reason.c_str());
					
				}
			}
			return;
		}
	}
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient->ReadyState == 1 && Room->RoomOwnerID != RoomClient->ConnID)
			{
				ResponseStartGame(Client, "玩家未准备!");
				return;
			}
		
		}
	}
	if (Room->Callback)
	{
		ResponseStartGame(Client, "游戏进行中,无法开始!");
		return;//防止重复点击开始bug
	}

	Room->Callback = OnStart;//设置回调
	Room->ranknumber = 0;//排名
	Room->CountDownFlag = 0;
	if (Room->BaseGameMode == 4) //舞蹈
	{
		if (Room->SceneID == 0)
		{
			Room->SceneID = 17;
		}

		if (Room->MusicID < 10)
		{
			Room->MusicID = 35;
		}

		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient)
			{
				RoomClient->GameID = 1;
				RoomClient->IsReady = FALSE;
				RoomClient->IsFinish = FALSE;

				RoomClient->Scores = 0;
				NotifyDanceGameBegin(RoomClient, Room);
			}
		}
		CreateRoomTimer(Room, DanceMusicDuration(Room->MusicID), OnDanceTimer);
	}
	else
	{
		UINT MapID = Room->MapID;
		if (MapID < 100) //随机
		{
		

			
			MapID = GetRandMap(MapID);
			
			
		}
		if (MapID == 419 || MapID == 155 || MapID == 156|| MapID == 451)
		{
			ResponseStartGame(Client, "该地图无法开始游戏!");
			return;
		}
		Map* pMap = GetMap(MapID);
		if (!pMap)
		{
#ifndef ZingSpeed
			//ResponseStartGame(Client, "未配置此地图!稍后尝试兼容模式...");

			auto ServerLogger = spdlog::get("SpeedServer_logger");
			ServerLogger->info("[未配置的地图][Uin:{:d}][ConnID:{:d}][MapID:{:d}]", Client->Uin, Client->ConnID, MapID);

			printf("请配置 MapID:%d\n", MapID);
			//Sleep(1);
			fflush(stdout);
#else
			//ResponseStartGame(Client, "未配置此地图!");
			printf("请配置 MapID:%d\n", MapID);
			return;
#endif
		}

		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient)
			{
				//RoomClient->AutoLeave = 0;		
				RoomClient->GameID = 2;
				RoomClient->IsReady = FALSE;
				RoomClient->IsFinish = FALSE;
				RoomClient->IsRefitItem = false;
				if (pMap)
				{
					RoomClient->MapCompatibilityMode = false;
					RoomClient->EndCheckPoint = pMap->End;
					RoomClient->TotalRound = pMap->Round;
					RoomClient->Loop = pMap->Loop;
				}
				else
				{
					RoomClient->MapCompatibilityMode = true;
					RoomClient->EndCheckPoint = 0;
					RoomClient->TotalRound = 1;
					RoomClient->Loop = false;
				}
				RoomClient->MapID = MapID;
				RoomClient->FinishTime = 0;
				RoomClient->Round = 0;
				RoomClient->PassedCheckPoint = 0;
				RoomClient->MsgSequence = -1;
				DWORD kartID = GetCorrectKartID(RoomClient, Room);
				if (RoomClient->GlobalStone == 1)
				{
					
					NotifyUpdateKartSkillStoneInfo2(RoomClient, kartID);
				}
				if (RoomClient->GlobalStone == 2)
				{
					NotifyUpdateKartSkillStoneInfo3(RoomClient, kartID);
				}
				if (RoomClient->GlobalStone == 3)
				{
					NotifyUpdateKartSkillStoneInfo4(RoomClient, kartID);
				}
				if (RoomClient->GlobalStone == 4)
				{
					NotifyUpdateKartSkillStoneInfo5(RoomClient, kartID);
				}
				if (RoomClient->GlobalStone == 5)
				{
					NotifyUpdateKartSkillStoneInfo2(RoomClient, kartID);
				}
				if (Room->ChatRoomType == 6)
				{
					LeaveOutdoor(RoomClient);//离开3d房休闲区防止卡起步
				}
				NotifyGameBegin(RoomClient, Room->Player, Room);
				//发送kartphys之前等待所有人准备 同步跳舞动作 跳舞动作必须一样 否则卡起步
				
				//NotifyKartPhysParam(RoomClient, Room->Player);
				
				
			}
		}
		CreateRoomTimer(Room, 6000, OnPrepareTest);//验证准备状态
	

	}
	

}
void ResponseStartGame(ClientNode* Client, const char* Reason)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, -1); //ResultID

	len = strlen(Reason);
	// 检查Reason字符串中是否存在意外的\0字符，除了结尾的正常结束符
	bool hasUnexpectedNull = false;
	for (size_t i = 0; i < len; ++i) {
		if (Reason[i] == '\0') {
			hasUnexpectedNull = true;
			break;
		}
	}
	if (hasUnexpectedNull) {
		std::cerr << "Reason字符串中存在意外的\\0字符，可能导致消息内容不完整！" << std::endl;
	}
	// 后续代码保持不变，继续写入Reason字符串长度以及复制字符串内容到缓冲区等操作
	Write8(p, (BYTE)len); //ReasonLen
	memcpy(p, Reason, len);
	p += len;

	len = p - buf;
	if (len > sizeof(buf)) {
		std::cerr << "构建的消息长度超过缓冲区大小，可能导致消息截断！" << std::endl;
		// 这里可以根据实际情况决定如何处理，比如返回错误、进行适当的截断处理等 
		return;
	}
	SendToClient(Client, 110, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);
}


void RequestChangeMap(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	UINT NewMapID = Read32(Body);
	//printf("mapid:%d\n", NewMapID);
	
	/*
m_iMapSubID
	*/
	char Season = -1;
	char Timeslot = -1;
	char Weather = -1;
	{
		BYTE* pSTDynamicInfo = Body;
		USHORT len = Read16(pSTDynamicInfo);

		Season = Read8(pSTDynamicInfo);
		Timeslot = Read8(pSTDynamicInfo);
		Weather = Read8(pSTDynamicInfo);

		Body += len;
	}

	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		return;
	}
	Room->MapID = NewMapID;
	Room->STDynamicInfo.Season = Season;
	Room->STDynamicInfo.Timeslot = Timeslot;
	Room->STDynamicInfo.Weather = Weather;

	ResponseChangeMap(Client, Room);

	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient != Client)
			{
				NotifyChangeMap(RoomClient, Client->Uin, Room);
			}
		}
	}


}
void ResponseChangeMap(ClientNode* Client, RoomNode* Room)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID
	Write32(p, Room->MapID); //NewMapID
	Write8(p, 0); //ReasonLen
	Write8(p, 0); //UnLockMapCondDescNum
	//m_astUnLockMapCondDesc[].m_bDescLen

	{ //STDynamicInfo
		BYTE* pSTDynamicInfo = p;
		Write16(pSTDynamicInfo, 0); //len

		Write8(pSTDynamicInfo, Room->STDynamicInfo.Season);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Timeslot);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Weather);

		len = pSTDynamicInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write32(p, 0); //PreKnowMapID
	Write32(p, 0); //MapSubID
#ifndef ZingSpeed
	Write8(p, 0); //FirstlyTipMap
#endif

	len = p - buf;
	SendToClient(Client, 121, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Response);
}
void NotifyChangeMap(ClientNode* Client, UINT Uin, RoomNode* Room)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Uin); //Uin
	Write32(p, Room->MapID); //NewMapID

	{ //STDynamicInfo
		BYTE* pSTDynamicInfo = p;
		Write16(pSTDynamicInfo, 0); //len

		Write8(pSTDynamicInfo, Room->STDynamicInfo.Season);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Timeslot);
		Write8(pSTDynamicInfo, Room->STDynamicInfo.Weather);

		len = pSTDynamicInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write32(p, 0); //PreKnowMapID
	Write32(p, 0); //MapSubID
#ifndef ZingSpeed
	Write8(p, 0); //FirstlyTipMap
#endif

	len = p - buf;
	SendToClient(Client, 520, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}

void NotifyChangeSeatState(ClientNode* Client,char SeatID,char SeatState)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write8(p, SeatID); //SeatID
	Write8(p, SeatState); //SeatState

	len = p - buf;
	SendToClient(Client, 502, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestChangeSeatState(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	short RoomID = Read16(Body);
	BYTE SeatID = Read8(Body);
	BYTE SeatState = Read8(Body);//0关闭 1开放

	RoomNode* Room = GetRoom(RoomID);
	if (!Room)
	{
		return;
	}
	if (Client->ConnID != Room->RoomOwnerID)
	{
		return;
	}
	if (SeatState == 1)
	{
		Room->SeatState[SeatID] = 1;
		Room->SeatNum++;
	}
	else
	{
		Room->SeatState[SeatID] = 0;
		Room->SeatNum--;
	}
	ResponseChangeSeatState(Client, SeatID, SeatState);

	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient!= Client)
			{
				NotifyChangeSeatState(RoomClient, SeatID, SeatState);
			}
		}
	}

}
void ResponseChangeSeatState(ClientNode* Client, BYTE SeatID, BYTE SeatState)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write8(p, SeatID);
	Write8(p, SeatState);

	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 107, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);
}

void NotifyKickFromRoom(ClientNode* Client,UINT Uin,USHORT RoomID)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, RoomID); //RoomID
	Write32(p, Uin); //DstUin
	Write16(p, 0); //ReasonID
	Write8(p, 0); //ReasonLen
	Write16(p, 0); //BaseGameMode

	len = p - buf;
	SendToClient(Client, 503, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void RequestKickFromRoom(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	UINT DstUin = Read32(Body);
	BYTE KickReason = Read8(Body);
	
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		ResponseStartGame(Client, "你当前不在房间，无法踢人！");
		return;
	}
	if ((Client->ConnID != Room->RoomOwnerID) && !AdminUinList.count(Client->Uin))//踢人者房主判断，且不是管理员
	{
		ResponseStartGame(Client, "你不是房主和管理员，无法踢人!");
		return;
	}
	//免踢权限
	if (NotKickUinList.count(DstUin))
	{
		ResponseStartGame(Client, "该玩家免踢!你无法踢出房间!");
		return;
	}
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient->Uin == DstUin)
			{
				if (RoomClient->OBState == 1)
				{
					ResponseStartGame(Client, "无法踢出观战者!");
					return;
				}
				ResponseKickFromRoom(Client, DstUin);//踢出房间
				NotifyKickFromRoom(RoomClient, DstUin,Room->ID);
				//LeaveRoom(RoomClient, 0);
				//LeaveOutdoor(RoomClient);
				if (Room->ChatRoomType == 0)
				{
					ResponseStartGame(RoomClient, "你已被踢出房间!");
				}
				
			}
		}
	}
}
void ResponseKickFromRoom(ClientNode* Client, UINT DstUin)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write32(p, DstUin);

	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 108, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);
}


void NotifyChangeReadyState(ClientNode* Client, UINT Uin, bool State)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, Uin);
	Write8(p, State);

	len = p - buf;
	SendToClient(Client, 504, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}
void RequestChangeReadyState(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	bool ReadyState = Read8(Body);//准备是0 取消准备是1
	
	ResponseChangeReadyState(Client, ReadyState);
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room)
	{
		return;
	}
	if (ReadyState == 0)
	{
		Client->ReadyState = 0;
	}
	else if(ReadyState == 1)
	{
		Client->ReadyState = 1;
	}
	for (char i = 0; i < 6; i++)
	{
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient)
		{
			if (RoomClient != Client)
			{
				NotifyChangeReadyState(RoomClient, Client->Uin, ReadyState);
			}
		}
	}
}
void ResponseChangeReadyState(ClientNode* Client, bool ReadyState)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write8(p, ReadyState);

	Write8(p, 0); //ReasonLen


	len = p - buf;
	SendToClient(Client, 109, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);


}
int calculateObservingCount(RoomNode* Room) {
    int observingCount = 0;
    for (char i = 0; i < 6; i++) {
        ClientNode* RoomClient = Room->Player[i];
        if (RoomClient && RoomClient->OBState == 1) {
            observingCount++;
        }
    }
    return observingCount;
}

//更改OB观战状态
void ChangeOB(ClientNode* Client, int OBState)
{
	//客户端存在且在房间内
	if (Client && Client->RoomID != 0)
	{

		USHORT RoomID = Client->RoomID;
		RoomNode* Room = GetRoom(RoomID);

		if (!Room) //房间不存在
		{
			return;
		}

		if (Room->CurrentPlayerNum == 1 ) //房间内只有1人时，则不允许开启/关闭观战
		{
			ResponseStartGame(Client, "房间只有你一个人,你开观战是让鬼给你开车让你看嘛");
			if (Client->OBState == 1) // 如果当前已经开启观战，则关闭
			{
				Client->OBState = 0;
				NotifyChangeOBState(Client, Client->OBState, Client->Uin);
				ResponseStartGame(Client, "房间只有一人，可以关闭观战模式");

				// 通知房间内其他客户端（实际上没有其他客户端了，但为了确保一致性）
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient && RoomClient != Client)
					{
						NotifyChangeOBState(RoomClient, Client->OBState, Client->Uin);
						
					}
				}
			}
			
			return;
		}
		// 判断开启观战模式的人数不能大于当前房间人数
		int observingCount = 0;
		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient && RoomClient->OBState == 1)
			{
				observingCount++;
			}
		}
		if (OBState && observingCount >= Room->CurrentPlayerNum-1)
		{
			ResponseStartGame(Client, "全都开启了观战，谁给你跑车？？");
			return;
		}
		//响应客户端更改ob状态(1开启，0关闭)
		ResponseChangeOBState(Client, OBState);

		if (OBState == 1)
		{
			ResponseStartGame(Client, "已开启观战模式!!");
			Client->OBState = 1;
			Client->isObserving = true;
		}
		else
		{
			ResponseStartGame(Client, "已关闭观战模式!!");
			Client->OBState = 0;
			Client->isObserving = false;
			
		}

		//改变OB的Uin
		//int Uin = Client->Uin;

		std::string NickName = Client->NickName;
		std::string State = OBState ? "观战" : "参赛";
		std::string reason = "玩家【" + NickName + "】更改为【" + State + "】模式";


		//通知房间内其他客户端
		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient && RoomClient != Client)
			{
				NotifyChangeOBState(RoomClient, Client->OBState, Client->Uin);
				ResponseStartGame(RoomClient, reason.c_str());
			}
		}
	}
}


int is_all_digits_and_length_valid(const char* Content)
{
	size_t len = strlen(Content);

	// 检查长度是否在6位以内 
	if (len > 6 || len < 5) {
		return 2; // 长度超过6位 
	}

	// 检查每个字符是否都是数字 
	for (size_t i = 0; i < len; i++) {
		if (!isdigit(Content[i])) {
			return 0; // 存在非数字字符 
		}
	}

	return 1; // 字符串符合要求 
}
//查看gm时间
void calculateGMRemainingTime(ClientNode* Client,UINT Uin) {
	const char* selectSql = "SELECT gm_validity_time FROM Gm WHERE Uin =?;";
	sqlite3_stmt* stmt = nullptr;
	int result = sqlite3_prepare_v2(PlayerDB, selectSql, -1, &stmt, nullptr);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1,Uin);  // 假设Client结构体中有Uin成员，这里根据实际类型调整解引用获取值用于绑定参数
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			const char* validityTimeStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
			if (validityTimeStr) {
				// 将从数据库获取的时间字符串解析为tm结构体，这里假设格式为"YYYY-MM-DD HH:MM:SS"，可根据实际调整
				struct std::tm validityTimeInfo = {};
				std::sscanf(validityTimeStr, "%4d-%2d-%2d %2d:%2d:%2d", &validityTimeInfo.tm_year, &validityTimeInfo.tm_mon,
					&validityTimeInfo.tm_mday, &validityTimeInfo.tm_hour, &validityTimeInfo.tm_min,
					&validityTimeInfo.tm_sec);
				validityTimeInfo.tm_year -= 1900;  // std::tm结构体中年份需要减去1900
				validityTimeInfo.tm_mon -= 1;  // 月份从0开始计数，需要减1

				// 获取当前系统时间信息
				std::time_t currentTime = std::time(nullptr);
				struct std::tm* currentTimeInfo = std::localtime(&currentTime);

				// 计算时间差，得到剩余时间的天、时、分、秒
				int remainingDays, remainingHours, remainingMinutes, remainingSeconds;
				std::time_t validityTimeStamp = std::mktime(&validityTimeInfo);
				std::time_t currentTimeStamp = std::mktime(currentTimeInfo);
				if (validityTimeStamp != (std::time_t)(-1) && currentTimeStamp != (std::time_t)(-1)) {
					double diffSeconds = std::difftime(validityTimeStamp, currentTimeStamp);
					remainingDays = static_cast<int>(diffSeconds / (60 * 60 * 24));
					diffSeconds -= remainingDays * (60 * 60 * 24);
					remainingHours = static_cast<int>(diffSeconds / (60 * 60));
					diffSeconds -= remainingHours * (60 * 60);
					remainingMinutes = static_cast<int>(diffSeconds / 60);
					diffSeconds -= remainingMinutes * 60;
					remainingSeconds = static_cast<int>(diffSeconds);

					char remainingTimeStr[200];
					std::sprintf(remainingTimeStr, "GM剩余时间：/C11%d天, /C11%d小时, /C11%d分钟,/C11%d秒", remainingDays, remainingHours,
						remainingMinutes, remainingSeconds);
					ResponseStartGame(Client, remainingTimeStr);
				}
				else {
					std::cerr << "时间转换失败，无法计算GM剩余时间" << std::endl;
					ResponseStartGame(Client, "无法获取GM剩余时间，请稍后再试");
				}
			}
			else {
				std::cerr << "从数据库获取的gm_validity_time值为空，无法计算GM剩余时间" << std::endl;
				ResponseStartGame(Client, "无法获取GM剩余时间，请检查数据库记录");
			}
		}
		else {
			std::cerr << "查询GM有效期时间失败，可能玩家不存在或其他数据库问题" << std::endl;
			ResponseStartGame(Client, "无法获取GM剩余时间，请检查数据库连接及相关记录");
		}
	}
	else {
		std::cerr << "准备查询语句失败，错误码: " << result << std::endl;
		ResponseStartGame(Client, "无法获取GM剩余时间，数据库查询语句准备出错");
	}

	sqlite3_finalize(stmt);
}
void RecordBetInfo(ClientNode* Client, const std::string& betType, int quantity) {
	RoomNode* Room = GetRoom(Client->RoomID);
	if (!Room) {
		std::cerr << "无法获取房间信息，无法记录下注信息，请检查房间是否存在" << std::endl;
		return;
	}
	if (Room->ws == 1) {
		// 检查该Uin是否已经存在下注记录
		for (const auto& betInfo : Room->betInfoVector) {
			if (betInfo.uin == Client->Uin) {
				return;
			}
		}

		BetInfo newBetInfo = {
			Client->Uin,
			betType,
			quantity,
		    Client->NickName  // 给新增的nickName字段赋值为客户端的昵称
		};
		Room->betInfoVector.push_back(newBetInfo);
		//std::cout << "已成功记录玩家 " << Client->NickName << "（Uin: " << Client->Uin << "）的下注信息，下注类型为: " << betType << ", 下注数量为: " << quantity << std::endl;
	}
}
void ClearUinRecords(ClientNode* client, RoomNode* room) {
	// 用于记录要删除的元素索引
	std::vector<int> indicesToRemove;
	for (size_t i = 0; i < room->betInfoVector.size(); ++i) {
		if (room->betInfoVector[i].uin == client->Uin) {
			indicesToRemove.push_back(i);
		}
	}

	// 按照记录的索引从后往前删除元素，避免删除元素后索引混乱的问题
	for (auto it = indicesToRemove.rbegin(); it != indicesToRemove.rend(); ++it) {
		room->betInfoVector.erase(room->betInfoVector.begin() + *it);
	}
}

void RequestTalk(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	//请求说话
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	BYTE Type = Read8(Body);
	BYTE ClientUseFlag = Read8(Body);
	UINT DestPlayerUin = Read32(Body);

	USHORT ContentLength = Read16(Body);
	char* Content = (char*)Body;
	Body += ContentLength;
	//printf("Content:%s\n", Content);
	BYTE BugletType = Read8(Body);
	BYTE ReserveFlag = Read8(Body);
	if (AdminUinList.count(Client->Uin))
	{
		if (strcmp(Content, "开启注册") == 0)
		{
			registerflag = 1;
			ResponseStartGame(Client, "已开启注册功能!!");
			return;
		}
		else if (strcmp(Content, "关闭注册") == 0)
		{
			registerflag = 0;
			ResponseStartGame(Client, "已关闭注册功能!!");
			return;
		}
		else if (strcmp(Content, "开启抽奖") == 0)
		{
			propflag = 1;
			ResponseStartGame(Client, "已开启抽奖功能!!");
			return;
		}
		else if (strcmp(Content, "关闭抽奖") == 0)
		{
			propflag = 0;
			ResponseStartGame(Client, "已关闭抽奖功能!!");
			return;
		}
		else if (strcmp(Content, "维护") == 0)
		{
			//获取所有在线的客户端
			std::map<long, ClientNode*>::iterator iter = Clients.begin();
			//遍历通知客户端
			while (iter != Clients.end())
			{
				ClientNode* DstClient = iter->second; 
				if (DstClient)
				{ 
					ResponseStartGame(DstClient, "踢完了");
					KickAllPlayerOutGame(DstClient);

				}
				iter++;
			}
			return;
		}
		else if (strcmp(Content, "开启广播") == 0)
		{    

			NotifyBroadcast18();
			NotifyBroadcast17();
			
			return;
		}
		
		else if (strcmp(Content, "获取所有皮肤") == 0)
		{
			PlayerDB_AddItemall(Client, Client->Uin, LoadedItemIDs1, 1, -1, false);
			ResponseStartGame(Client, "获取成功，请重新登录！！");
			return;

		}
		else if (strcmp(Content, "获取所有车") == 0)
		{
			PlayerDB_AddItemall(Client, Client->Uin, LoadedItemIDs2, 1, -1, false);
			ResponseStartGame(Client, "获取成功，请重新登录！！");
			return;

		}

		else if (strncmp(Content, "赠送所有皮肤", strlen("赠送所有皮肤")) == 0)
		{
			char* numberString = strtok(Content, " "); // 使用空格作为分隔符，将字符串分割成两部分
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第二部分的字符串"10001" 
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			int targetUin = atoi(numberString); // 将字符串转换为整型

			PlayerDB_AddItemall(Client, targetUin, LoadedItemIDs1, 1, -1, false);
			ResponseStartGame(Client, "赠送成功！！");
			return;
		}
		else if (strncmp(Content, "赠送所有车", strlen("赠送所有车")) == 0)
		{
			char* numberString = strtok(Content, " "); // 使用空格作为分隔符，将字符串分割成两部分
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第二部分的字符串"10001" 
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			int targetUin = atoi(numberString); // 将字符串转换为整型

			PlayerDB_AddItemall(Client, targetUin, LoadedItemIDs2, 1, -1, false);
			ResponseStartGame(Client, "赠送成功！！");
			return;
		}
		
		else if (strncmp(Content, "QQTT", strlen("QQTT")) == 0)  //以QQTT开头,将指定玩家踢出游戏
		{
			char* numberString = strtok(Content, " "); // 使用空格作为分隔符，将字符串分割成两部分
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第二部分的字符串"10001"
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}

			int BeKickUin = atoi(numberString); // 将字符串转换为整型

			KickPlayerOutGame(Client, BeKickUin);
			return;

		}
		else if (strncmp(Content, "查看GM时间", strlen("查看GM时间")) == 0)  //以QQTT开头,将指定玩家踢出游戏
		{
			char* numberString = strtok(Content, " "); // 使用空格作为分隔符，将字符串分割成两部分
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}
			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第二部分的字符串"10001"
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}

			int targetUin = atoi(numberString); // 将字符串转换为整型
		
			calculateGMRemainingTime(Client,targetUin); 
			return;
			

		}
		else if (std::strncmp(Content, "gm", 2) == 0) {
			
			char* numberString = std::strtok(const_cast<char*>(Content), " "); 
			if (!numberString) {
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			numberString = std::strtok(nullptr, " "); 
			if (!numberString) {
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			UINT gmuin = static_cast<UINT>(std::atoi(numberString));
			

			numberString = std::strtok(nullptr, " "); 
			if (!numberString) {
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			int gmValueToUpdate = std::atoi(numberString);
			
			// 判断是否只输入了gm <Uin> <gmValue>，即缺少时间增量和时间单位部分
			if (gmValueToUpdate==2) {
				// 直接将gm的值更新为1，时间增量和时间单位设为默认值（这里设为0和空字符串，具体根据数据库操作函数要求调整）
				
				bool updateResult = PlayerDB_Updategm(gmuin, gmValueToUpdate, 0, "");
				if (updateResult) {
					ResponseStartGame(Client, "GM权限更新成功");
				}
				else {
					ResponseStartGame(Client, "GM权限更新失败");
					return;
				}
				CheckAndUpdateGmStatus(gmuin);
				return;
			}
			
			if (gmValueToUpdate == 0) {
				bool updateResult = PlayerDB_Updategm(gmuin, gmValueToUpdate, 0, "");
				if (updateResult) {
					ResponseStartGame(Client, "GM权限更新成功");
				}
				else {
					ResponseStartGame(Client, "GM权限更新失败");
					return;
				}
				return;
			}

			numberString = std::strtok(nullptr, " "); // 获取要更新的时间增量对应的字符串部分
			if (!numberString) {
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			int timeIncrement = std::atoi(numberString);
			if (timeIncrement < 0)
			{
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			//std::cout << "解析出的时间增量值: " << timeIncrement << std::endl;

			numberString = std::strtok(nullptr, ""); // 获取时间单位对应的字符串部分
			if (!numberString) {
				ResponseStartGame(Client, "输入格式异常");
				return;
			}
			const char* timeUnit = numberString;
			
			//CheckAndUpdateGmStatus(gmuin); 
			
			bool updateResult = PlayerDB_Updategm(gmuin, gmValueToUpdate, timeIncrement, timeUnit);
			if (updateResult) {
				ResponseStartGame(Client, "GM权限更新成功");
				return;
			}
			else {
				ResponseStartGame(Client, "GM权限更新失败");
				return;
			}
		}
	
		else if (strncmp(Content, "QQF ", strlen("QQF ")) == 0)  //以"QQF "开头，将指定玩家踢出游戏并封号
		{

			char* numberString = strtok(Content, " "); // 使用空格作为分隔符，将字符串分割成两部分
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}

			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第二部分的字符串"123"
			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}

			int BeKickAndBanUin = atoi(numberString); // 将字符串转换为整型，得到被封号Uin
			numberString = strtok(NULL, " "); // 继续使用空格分割，得到第三部分的字符串"99"

			if (!numberString)
			{
				ResponseStartGame(Client, "输入格式异常，请检查后重新输入！");
				return;
			}

			int banTime = atoi(numberString); // 将第三部分字符串转换为整型，得到封号时长:banTime(单位：小时)

			KickPlayerOutGameAndBan(Client, BeKickAndBanUin, banTime);
			return;


		}

		else if (strcmp(Content, "人数") == 0)
		{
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
			ResponseStartGame(Client, message);
			return;
		}
		
		else if (strncmp(Content, "密码", strlen("密码")) == 0)  //以room开头，获取指定房间密码
		{
			char* spacePos = strchr(Content + strlen("密码"), ' ');
			if (spacePos == nullptr) {
				ResponseStartGame(Client, "输入格式错误！");
				return;
			}
			int RoomID;
			int result = sscanf(spacePos + 1, "%d", &RoomID);
			if (result != 1) {
				ResponseStartGame(Client, "输入格式错误！");
				return;
			}
			RoomNode* Room = GetRoom(RoomID);
			//std::cout << "密码为：" << Room->Password << std::endl;
			if (!Room)
			{
				ResponseStartGame(Client, "当前房间不存在！");
				return;
			}
			char message[100];
			std::sprintf(message, "房间密码为：%s", Room->Password);
			ResponseStartGame(Client, message);
			return;
		}

	}
	if (Type == 1 && is_all_digits_and_length_valid(Content) == 1)
	{
		RequestSendPwdRedEnvelope3(Client, Content);
		return;
	}
	 if (Type == 1 && strcmp(Content, "开启60帧") == 0)
	{
		//Client->fps = 1;
		PlayerDB_UpdateBaseInfofps(Client->Uin);
		//printf("fps:%d", Client->fps);
		ResponseStartGame(Client, "已开启60帧功能!!");
		return;
	}
     if (Type == 1 && strcmp(Content, "关闭60帧") == 0)
	{
		//Client->fps = 0;
		PlayerDB_UpdateBaseInfofps1(Client->Uin);
		ResponseStartGame(Client, "已关闭60帧功能!!");
		return;
	}
	 if (Type == 1 && strcmp(Content, "查看gm时间") == 0)
	 {
		 int gmValue = PlayerDB_SeleteGm(Client->Uin);
		 if (gmValue == 1)
		 {
			 calculateGMRemainingTime(Client,Client->Uin);
			 return;
		 }
		 else
		 {
			 ResponseStartGame(Client, "很抱歉你不是gm");
			 return;
		 }
		 
	 }
	 
	 
	 
	if (Type == 1 && strstr(Content, "绑定qq")) {   //绑定qq

		/*if (contains(LimitTalk, "绑定")  {
			return;
		}*/
	
		std::string qqNumber = extractQQ(Content);
		PlayerDB_UpdateBaseInfo(Client->Uin, qqNumber);
		qqNumber = "您绑定的QQ号码是/C01 " + qqNumber + " /C00刷新频道即可看到自己头像！";
		ResponseStartGame(Client, qqNumber.c_str());
		return;
	}
	if (Type == 1 && ClientUseFlag == 0 && stricmp(Content, "g") == 0)
	{

		//手动发送GameOver消息
		/*if (Client->TaskID == 0xFFFE)
		{ //极限挑战强制退出
			Client->IsFinish = TRUE;
			HANDLE over = CreateThread(NULL, 0, OnSingleOver, Client, 0, NULL);
			if (over)
			{
				CloseHandle(over);
			}
		}*/
		if (Client->TaskID == 0 || Client->TaskID == 0xFFFD || Client->TaskID == 0xFFFC || Client->TaskID == 0xFFFB)
		{//排位 边境 竞速快速退出
			QuickbugLeaveGame(Client);
		}
		return;
	}
	//ResponseTalk(Client, Type, ClientUseFlag, DestPlayerUin);
	else if (Type == 3)
	{
		UINT ItemID = 0;
		switch (BugletType)
		{
		case 0:
			ItemID = 10207;
			break;
		case 1:
			ItemID = 14727;
			break;
		case 2:
			ItemID = 14728;
			break;
		case 3:
			ItemID = 18817;
			break;
		}
		if (isDBtHasItem(Client, ItemID, 1))
		{
			NotifyUseItemResult2(Client, ItemID, 1);
			NotifyBugletTalk(Client, Content, ContentLength, BugletType);
		}
		else
		{
			ResponseStartGame(Client, "喇叭数量不足!");
		}
		return;
	}


	//printf("Type:%d, ClientUseFlag:%d. DestPlayerUin:%d BugletType:%d\n", Type, ClientUseFlag, DestPlayerUin, BugletType);
	//房间内说话Type:4, ClientUseFlag : 2
	//对局内说话Type:1, ClientUseFlag:0
	else if (Type == 1 || Type == 4)
	{
		RoomNode* Room = GetRoom(Client->RoomID);
		if (!Room)
		{
			return;
		}
		if (Type == 1 && strstr(Content, "开启猜尾数"))
		{

			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {

				Room->ws = 1;
				std::string NickName = Client->NickName;
				std::string newName = "参赛者";
				std::string reason = "玩家【" + NickName + "】开启猜尾数模式，玩家输入单/双  数量";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{

						RoomClient->Ws = 1;

						ResponseStartGame(RoomClient, reason.c_str());

					}
				}
				return;
			}

		}
		if (Type == 1 && strstr(Content, "关闭猜尾数"))
		{

			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {

				Room->ws = 0;
				std::string NickName = Client->NickName;
				std::string newName = "参赛者";
				std::string reason = "玩家【" + NickName + "】关闭猜尾数模式";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{

						RoomClient->Ws = 0;

						ResponseStartGame(RoomClient, reason.c_str());

					}
				}
				return;
			}

		}
		if (Type == 1 && strstr(Content, "开启随机赛车模式"))
		{
			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {

				Room->Israce = 2;

				std::string NickName = Client->NickName;
				std::string newName = "参赛者";
				std::string reason = "玩家【" + NickName + "】开启随机赛车模式，所有玩家赛车随机";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{

						RoomClient->isRace = 2;
						//printf("开启随机后的%d", RoomClient->GlobalStone);
						ResponseStartGame(RoomClient, reason.c_str());

					}
				}
				return;
			}

		}
		if (Type == 1 && strstr(Content, "关闭随机赛车模式"))
		{
			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {

				Room->Israce = 0;

				std::string NickName = Client->NickName;
				std::string newName = "参赛者";
				std::string reason = "玩家【" + NickName + "】关闭随机赛车模式";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{

						RoomClient->isRace = 0;
						//printf("开启随机后的%d", RoomClient->GlobalStone);
						ResponseStartGame(RoomClient, reason.c_str());

					}
				}
				return;
			}

		}
		if (Type == 1 && strstr(Content, "开启比赛模式"))
		{
			if (Room->CurrentPlayerNum <= 1)//房间内只有1人时，则不允许开启/关闭比赛模式
			{
				ResponseStartGame(Client, "房间只有你一个人,你开比赛模式是让鬼给你看嘛");
				
				return;
			}
			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {
				
				Room->Israce = 1;
				
				std::string NickName = Client->NickName;
				std::string newName = "参赛者";
				std::string reason = "玩家【" + NickName + "】开启比赛模式";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{    
						
						RoomClient->isRace = 1;
						ResponseStartGame(RoomClient, reason.c_str());
						
					}
				}
				return;
			}

		}

		if (Type == 1 && strstr(Content, "关闭比赛模式"))
		{
			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {
				//ResponseStartGame(Client, "已关闭比赛模式");
				Room->Israce = 0;
				//ResponseStartGame(Client, "已关闭比赛模式");
				std::string NickName = Client->NickName;
				//std::string State = Client->isRace ? "关闭" : "开启";
				std::string reason = "玩家【" + NickName + "】关闭比赛模式";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{
						RoomClient->isRace = 0;
						ResponseStartGame(RoomClient, reason.c_str());
					}
				}
				return;
			}

		}
	
		if (Type == 1 && strstr(Content, "开启四人竞赛"))
		{ 
			if (Room->CurrentPlayerNum != 4)//房间内人数小于1人时，不允许开启竞赛模式
			{
				ResponseStartGame(Client, "/C01当房间人数为4才能开启竞赛模式");

				return;
			}
		
			if ((Client->ConnID == Room->RoomOwnerID)) {
				// 用于存储没有足够道具的玩家名字
				std::vector<std::string> playersWithoutItems;
				//判断玩家道具数量
				bool allPlayersHaveEnoughItems = true;
				for (int i = 0; i < Room->CurrentPlayerNum; ++i)
				{
					ClientNode* currentPlayer = Room->Player[i];
					if (currentPlayer && !isDBtHasItem(currentPlayer, itemiddd, numberdd4))
					{
						allPlayersHaveEnoughItems = false;
						playersWithoutItems.push_back(currentPlayer->NickName); 
					}
				}
				if (allPlayersHaveEnoughItems)
				{
					Room->openjingsai = 1;
					std::string strnumber1 = std::to_string(numberdd1);
					std::string strnumber2 = std::to_string(numberdd2);
					std::string strnumber3 = std::to_string(numberdd3);
					std::string strnumber4 = std::to_string(numberdd4);
					std::string itemname = GetItemName(itemiddd);
					std::string NickName = Client->NickName;
					std::string State = Client->Openjingsai ? "关闭" : "开启";
					std::string reason = "该房间已四人开启竞赛模式，道具为/C04【" + itemname + "】/C00,第一名获得/C04【" + strnumber1 + "】/C00,第二名获得/C04【" + strnumber2 + "】/C00，第三名获得/C04【" + strnumber3 + "】/C00，未完成和最后一名扣/C04【" + strnumber4 + "】";

					for (char j = 0; j < 6; j++)
					{
						ClientNode* RoomClient = Room->Player[j];
						if (RoomClient)
						{
							RoomClient->Openjingsai = 1;
							ResponseStartGame(RoomClient, reason.c_str());
						}

					}
					
				}
				else
				{
					std::string strnumber = std::to_string(numberdd4);
					std::string itemname = GetItemName(itemiddd);
					std::string NickName = Client->NickName; 
					std::stringstream ss;
					ss << "房间内有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开启竞赛模式！！ 玩家名称为：";
					for (size_t i = 0; i < playersWithoutItems.size(); ++i)
					{
						if (i > 0)
						{
							ss << "、";
						}
						ss << "【" << playersWithoutItems[i] << "】";
					}
					std::string reason = ss.str();
					// 通知房间内所有玩家
					for (int i = 0; i < Room->CurrentPlayerNum; ++i)
					{
						ClientNode* currentPlayer = Room->Player[i];
						if (currentPlayer)
						{
							ResponseStartGame(currentPlayer, reason.c_str());
						}
					}

					return;
				}
			}
		}
		if (Type == 1 && strstr(Content, "开启六人竞赛"))
		{
			if (Room->CurrentPlayerNum != 6)//房间内人数小于1人时，不允许开启竞赛模式
			{
				ResponseStartGame(Client, "/C01当房间人数为6才能开启竞赛模式");

				return;
			}

			if ((Client->ConnID == Room->RoomOwnerID)) {
				// 用于存储没有足够道具的玩家名字
				std::vector<std::string> playersWithoutItems;
				//判断玩家道具数量
				bool allPlayersHaveEnoughItems = true;
				for (int i = 0; i < Room->CurrentPlayerNum; ++i)
				{
					ClientNode* currentPlayer = Room->Player[i];
					if (currentPlayer && !isDBtHasItem(currentPlayer, itemidddd, numberddd6))
					{
						allPlayersHaveEnoughItems = false;
						playersWithoutItems.push_back(currentPlayer->NickName);
					}
				}
				if (allPlayersHaveEnoughItems)
				{
					Room->openjingsai6 = 1;
					std::string strnumber1 = std::to_string(numberddd1);
					std::string strnumber2 = std::to_string(numberddd2);
					std::string strnumber3 = std::to_string(numberddd3);
					std::string strnumber4 = std::to_string(numberddd4);
					std::string strnumber5 = std::to_string(numberddd5);
					std::string strnumber6 = std::to_string(numberddd6);
					std::string itemname = GetItemName(itemidddd);
					std::string NickName = Client->NickName;
					std::string State = Client->Openjingsai6 ? "关闭" : "开启";
					std::string reason = "该房间已六人开启竞赛模式，道具为/C04【" + itemname + "】/C00,第一名得/C04【" + strnumber1 + "】/C00,第二名得/C04【" + strnumber2 + "】/C00，第三/C04【" + strnumber3 + "】/C00，第四名/C04【" + strnumber4 + "】/C00，第五名/C04【" + strnumber5 + "】/C00，其他扣/C04【" + strnumber6 + "】/C00";

					for (char j = 0; j < 6; j++)
					{
						ClientNode* RoomClient = Room->Player[j];
						if (RoomClient)
						{
							RoomClient->Openjingsai6 = 1;
							ResponseStartGame(RoomClient, reason.c_str());
						}

					}

				}
				else
				{
					std::string strnumber = std::to_string(numberddd6);
					std::string itemname = GetItemName(itemidddd);
					std::string NickName = Client->NickName;
					std::stringstream ss;
					ss << "房间内有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开启6人竞赛模式！！ 玩家名称为：";
					for (size_t i = 0; i < playersWithoutItems.size(); ++i)
					{
						if (i > 0)
						{
							ss << "、";
						}
						ss << "【" << playersWithoutItems[i] << "】";
					}
					std::string reason = ss.str();
					// 通知房间内所有玩家
					for (int i = 0; i < Room->CurrentPlayerNum; ++i)
					{
						ClientNode* currentPlayer = Room->Player[i];
						if (currentPlayer)
						{
							ResponseStartGame(currentPlayer, reason.c_str());
						}
					}

					return;
				}
			}
		}
		if (Type == 1 && strstr(Content, "开启单挑"))
		{
			if (Room->CurrentPlayerNum != 2)//房间内人数小于1人时，不允许开启竞赛模式
			{
				ResponseStartGame(Client, "/C01当房间人数为2才能开启单挑");

				return;
			}

			if ((Client->ConnID == Room->RoomOwnerID)) {
				// 用于存储没有足够道具的玩家名字
				std::vector<std::string> playersWithoutItems;
				//判断玩家道具数量
				bool allPlayersHaveEnoughItems = true;
				for (int i = 0; i < Room->CurrentPlayerNum; ++i)
				{
					ClientNode* currentPlayer = Room->Player[i];
					if (currentPlayer && !isDBtHasItem(currentPlayer, itemid1, num))
					{
						allPlayersHaveEnoughItems = false;
						playersWithoutItems.push_back(currentPlayer->NickName);
					}
				}
				if (allPlayersHaveEnoughItems)
				{
					Room->openjingsai1 = 1;
					std::string strnumber1 = std::to_string(num);
					std::string itemname = GetItemName(itemid1);
					std::string NickName = Client->NickName;
					std::string State = Client->Openjingsai1 ? "关闭" : "开启";
					std::string reason = "玩家【" + NickName + "】已开启单挑，道具为/C04【" + itemname + "】/C00,赢的获得/C04【" + strnumber1 + "】/C00，输的扣/C04【" + strnumber1 + "】";

					for (char j = 0; j < 6; j++)
					{
						ClientNode* RoomClient = Room->Player[j];
						if (RoomClient)
						{
							RoomClient->Openjingsai1 = 1;
							ResponseStartGame(RoomClient, reason.c_str());
						}

					}

				}
				else
				{
					std::string strnumber = std::to_string(num);
					std::string itemname = GetItemName(itemid1);
					std::string NickName = Client->NickName;
					std::stringstream ss;
					ss << "房间内有以下玩家的【" << itemname << "】不足【" << strnumber << "】个，无法开启竞赛模式！！ 玩家名称为："; 
					for (size_t i = 0; i < playersWithoutItems.size(); ++i)
					{
						if (i > 0)
						{
							ss << "、";
						}
						ss << "【" << playersWithoutItems[i] << "】";
					}
					std::string reason = ss.str();
					// 通知房间内所有玩家
					for (int i = 0; i < Room->CurrentPlayerNum; ++i)
					{
						ClientNode* currentPlayer = Room->Player[i];
						if (currentPlayer)
						{
							ResponseStartGame(currentPlayer, reason.c_str());
						}
					}

					return;
				}
			}
		}
		else if (Type == 1 && strstr(Content, "关闭竞赛模式"))
		{
			if (Room->openjingsai ==0 && Room->openjingsai6==0&& Room->openjingsai1==0)
			{
				ResponseStartGame(Client, "/C01竞赛模式都没开，你关闭个屁啊");
				return;
			}

			//if (Room->CurrentPlayerNum <= 1)//房间内人数小于1人时，不允许开启竞赛模式
			//{
			//	ResponseStartGame(Client, "/C01房间人数不足，不允许开启竞赛模式");

			//	return;
			//}
			if (Client->ConnID == Room->RoomOwnerID) {

				Room->openjingsai = 0;
				Room->openjingsai6 = 0;
				Room->openjingsai1 = 0;
				std::string NickName = Client->NickName;
				std::string State = Client->Openjingsai ? "关闭" : "开启";
				std::string reason = "玩家【" + NickName + "】已关闭竞赛模式";
				for (char j = 0; j < 6; j++)
				{
					ClientNode* RoomClient = Room->Player[j];
					if (RoomClient)
					{
						RoomClient->Openjingsai = 0; 
						RoomClient->Openjingsai6 = 0;  
						RoomClient->Openjingsai1 = 0;
						ResponseStartGame(RoomClient, reason.c_str());
					}
				}
				return;
			}

		}
		//判断单双	

		if (Type == 1 && (strncmp(Content, "单", strlen("单")) == 0) || (strncmp(Content, "双", strlen("双")) == 0)) {
			if (Room->ws == 1) {
				char* numberPart = (strncmp(Content, "单", strlen("单")) == 0) ? (Content + strlen("单")) : (Content + strlen("双"));
				while (isspace(*numberPart)) {
					numberPart++;
				}
				std::stringstream ss(numberPart);
				int quantity = 0;
				if (ss >> quantity && quantity > 0) {
					if (!isDBtHasItem(Client, xiazhu, quantity)) {  // itemid1 为对应道具 ID，根据实际情况调整
						std::string responseMsg = "你拥有的道具数量不足，无法下注，请确认后重新输入。";
						ResponseStartGame(Client, responseMsg.c_str());
						return;
					}

					// 确保能正确解析出数量且数量是正数
					std::string betType = (strncmp(Content, "单", strlen("单")) == 0) ? "单" : "双";

					// 先检查是否已经下过注
					//RoomNode* Room = GetRoom(Client->RoomID);
					if (Room) {
						for (const auto& betInfo : Room->betInfoVector) {
							if (betInfo.uin == Client->Uin) {
								std::string responseMsg = "你已经下注了";
								ResponseStartGame(Client, responseMsg.c_str());
								return;
							}
						}
					}
					RecordBetInfo(Client, betType, quantity);
					std::string responseMsg = "你已成功下注，压的是 " + betType + ", 道具数量是 " + std::to_string(quantity);
					ResponseStartGame(Client, responseMsg.c_str());
					return;
				}
			}
		}
		if (Type == 1 && strcmp(Content, "清除") == 0)
		{

			RoomNode* Room = GetRoom(Client->RoomID);
			if (Room->ws == 1)
			{
				ClearUinRecords(Client, Room);
				ResponseStartGame(Client, "已清除下注记录");
				return;
			}

		}

		if (strcmp(Content, "开启观战") == 0)
		{
			//开启OB
			ChangeOB(Client, 1);
			return;
		}
		if (strcmp(Content, "关闭观战") == 0)
		{
			//关闭OB
			ChangeOB(Client, 0);
			return;
		}
		if ((Type == 1 && strstr(Content, "map")))
		{

			//if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin)))

			//自定义切换地图
			if ((Client->ConnID == Room->RoomOwnerID) || (AdminUinList.count(Client->Uin))) {
				char* mapid = Content;
				mapid += 4;
				Room->MapID = atoi(mapid);
				for (char i = 0; i < 6; i++)
				{
					ClientNode* RoomClient = Room->Player[i];
					if (RoomClient)
					{
						NotifyChangeMap(RoomClient, RoomClient->Uin, Room);
					}
				}
				return;
			}
		}
		for (char i = 0; i < 6; i++)
		{
			ClientNode* RoomClient = Room->Player[i];
			if (RoomClient)
			{
#ifdef ZingSpeed
				if (RoomClient == Client)
				{
					continue;
				}
#endif
				NotifyTalk(RoomClient, Client, Type, ClientUseFlag, DestPlayerUin, ContentLength, Content);
			}
		}



	}
	else if (Type == 0)  //私聊
	{
		ClientNode* DstClient = GetClient(DestPlayerUin);
		if (DstClient)
		{
			//ResponseTalk(Client, Type, ClientUseFlag, DestPlayerUin);
			NotifyTalk5(DstClient, Client, Type, ClientUseFlag, DestPlayerUin, ContentLength, Content);
			NotifyTalk(Client, Client, Type, ClientUseFlag, DestPlayerUin, ContentLength, Content);
		}

	}
}
//房间极限挑战
void ResponseGetInviteList(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;
	int Identity = ID_IDENTIFY_QQLEVEL1 | ID_IDENTIFY_QQLEVEL2 | ID_IDENTIFY_QQLEVEL3 | ID_IDENTIFY_SPEEDMEMBER | ID_IDENTIFY_QQFLAG | ID_IDENTIFY_HAVEWORD | ID_IDENTIFY_FINISHQQFLAG;

	Write16(p, 0);			 // ResultID
	Write32(p, Uin);		 // Uin
	Write16(p, ChatRoomNum); // PlayerNum

	for (size_t i = 0; i < ChatRoomNum; i++)
	{ // InvitePlayerBaseInfo
		BYTE* pInvitePlayerBaseInfo = p;
		Write16(pInvitePlayerBaseInfo, 0); // len

		Write32(pInvitePlayerBaseInfo, i + 1); // Uin
		// WriteString(pInvitePlayerBaseInfo, 0); //NickName[]
		memcpy(pInvitePlayerBaseInfo, ChatRooms[i].Name, MaxRoomName); // RoomName
		pInvitePlayerBaseInfo += MaxRoomName;

		Write8(pInvitePlayerBaseInfo, 37);
		Write8(pInvitePlayerBaseInfo, 0);
		Write8(pInvitePlayerBaseInfo, 0);
		Write8(pInvitePlayerBaseInfo, 0);

		Write32(pInvitePlayerBaseInfo, 0);
		Write32(pInvitePlayerBaseInfo, 77777); // Experience 荣耀
		Write32(pInvitePlayerBaseInfo, 4);	   // License 驾驶等级
		Write32(pInvitePlayerBaseInfo, 888);   // TotalHonor 总荣誉
		Write32(pInvitePlayerBaseInfo, 777);   // Charm
		Write32(pInvitePlayerBaseInfo, 666);   // DanceExp	舞蹈经验
		Write32(pInvitePlayerBaseInfo, 107);   // Admiration		钦佩 着装度
		Write32(pInvitePlayerBaseInfo, 555);   // TeamWorkExp   团队工作经验

		len = pInvitePlayerBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); // ReasonLen
	Write8(p, 0); // Type

	len = p - buf;
	SendToClient(Client, 255, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseTalk(ClientNode* Client, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); //ResultID

	Write8(p, Type);
	Write8(p, ClientUseFlag);
	Write32(p, DestPlayerUin);

	Write8(p, 0); //ReasonLen
	Write8(p, 0); //BugletType
	Write8(p, 0); //ReserveFlag
	Write8(p, 0); //ReserveData
#ifndef ZingSpeed
	Write8(p, 0); //TalkSpecialType
	Write32(p, 0); //Seq
#endif

	len = p - buf;
	SendToClient(Client, 111, buf, len, Client->RoomID, FE_ROOM, Client->ConnID, Response);

}
void NotifyTalk(ClientNode* Client, ClientNode* RoomClient, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content)
{
	std::vector<BYTE> buf(819200); BYTE* p = buf.data();
	//BYTE* p = buf;
	size_t len;

	Write32(p, RoomClient->Uin);

	memset(p, 0, 17);

	memcpy(p, RoomClient->NickName, 17);

	p += 17;

	Write8(p, 0); //Gender

	Write8(p, Type);
	Write8(p, ClientUseFlag);
	Write32(p, DestPlayerUin);

	Write16(p, ContentLength);
	memcpy(p, Content, ContentLength);
	p += ContentLength;


	Write8(p, 0); //BugletType
	Write32(p, 0); //Identify
	Write16(p, 0x0107); //VipFlag
	Write8(p, 0); //CanReport
	{ //TalkerInfo
		BYTE* pTalkerInfo = p;
		Write16(pTalkerInfo, 0); //len

		Write32(pTalkerInfo, 0); //Exp

		{ //NobleInfo
			BYTE* pNobleInfo = pTalkerInfo;
			Write16(pNobleInfo, 0); //len

			Write32(pNobleInfo, RoomClient->NobleID); //NobleID
			Write8(pNobleInfo, RoomClient->NobleLevel); //NobleLevel
			Write32(pNobleInfo, RoomClient->NoblePoint); //NoblePoint
			Write32(pNobleInfo, -1); //NobleLeftDays

			len = pNobleInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
#ifndef ZingSpeed
		{ //GuildVipBaseInfo
			BYTE* pGuildVipBaseInfo = pTalkerInfo;
			Write16(pGuildVipBaseInfo, 0); //len

			Write8(pGuildVipBaseInfo, RoomClient->GuildVipLevel); //GuildVipLevel
			Write32(pGuildVipBaseInfo, RoomClient->GuildVipPoint); //GuildVipPoint

			len = pGuildVipBaseInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
		Write32(pTalkerInfo, 0); //GuildId

		Write8(pTalkerInfo, 1); //HasLoverVip

		for (size_t i = 0; i < 1; i++)
		{ //LoverVipInfo
			BYTE* pLoverVipInfo = pTalkerInfo;
			Write16(pLoverVipInfo, 0); //len

			Write8(pLoverVipInfo, RoomClient->LoverVipLevel); //LoverVipLevel
			Write32(pLoverVipInfo, RoomClient->LoverVipPoint); //LoverVipPoint
			Write8(pLoverVipInfo, 10); //GrowRate

			len = pLoverVipInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}

		Write8(pTalkerInfo, RoomClient->GardenLevel); //GardenLevel
		Write8(pTalkerInfo, 9); //ConsumeVipLevel
		{ //EmperorInfo
			BYTE* pEmperorInfo = pTalkerInfo;
			Write16(pEmperorInfo, 0); //len

			Write8(pEmperorInfo, RoomClient->EmperorLevel); //EmperorLevel
			Write32(pEmperorInfo, RoomClient->EmperorPoint); //EmperorPoint
			Write32(pEmperorInfo, -1); //EmperorLeftDays
			Write8(pEmperorInfo, 10); //EmperorGrowRate

			len = pEmperorInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
		Write32(pTalkerInfo, 0); //HelperLev
#endif

		len = pTalkerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}


	Write8(p, 0); //ReserveFlag
	Write32(p, 0); //ReserveData
#ifndef ZingSpeed
	memset(p, 0, 18); //Contentid[]
	p += 18;
#endif
	Write8(p, 0); //transBufType
	Write16(p, 0); //transBufLen
#ifndef ZingSpeed
	Write8(p, 0); //MsgSource
	Write16(p, 0); //DstNickNameLength
	Write32(p, 0); //Seq
#endif

	len = p - buf.data();
	SendToClient(Client, 505, buf.data(), len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}
void NotifyTalk5(ClientNode* Client, ClientNode* RoomClient, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content)
{
	std::vector<BYTE> buf(819200); BYTE* p = buf.data();
	//BYTE* p = buf;
	size_t len;

	Write32(p, RoomClient->Uin);

	memset(p, 0, 17);

	memcpy(p, RoomClient->NickName, 17);

	p += 17;

	Write8(p, 0); //Gender

	Write8(p, Type);
	Write8(p, ClientUseFlag);
	Write32(p, DestPlayerUin);

	Write16(p, ContentLength);
	memcpy(p, Content, ContentLength);
	p += ContentLength;


	Write8(p, 0); //BugletType
	Write16(p, 0); //Identify
	Write16(p, 0x107); //VipFlag
	Write8(p, 0); //CanReport


	{ //TalkerInfo
		BYTE* pTalkerInfo = p;
		Write16(pTalkerInfo, 0); //len

		Write32(pTalkerInfo, 0); //Exp

		{ //NobleInfo
			BYTE* pNobleInfo = pTalkerInfo;
			Write16(pNobleInfo, 0); //len

			Write32(pNobleInfo, RoomClient->NobleID); //NobleID
			Write8(pNobleInfo, RoomClient->NobleLevel); //NobleLevel
			Write32(pNobleInfo, RoomClient->NoblePoint); //NoblePoint
			Write32(pNobleInfo, -1); //NobleLeftDays

			len = pNobleInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
#ifndef ZingSpeed
		{ //GuildVipBaseInfo
			BYTE* pGuildVipBaseInfo = pTalkerInfo;
			Write16(pGuildVipBaseInfo, 0); //len

			Write8(pGuildVipBaseInfo, RoomClient->GuildVipLevel); //GuildVipLevel
			Write32(pGuildVipBaseInfo, RoomClient->GuildVipPoint); //GuildVipPoint

			len = pGuildVipBaseInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
		Write32(pTalkerInfo, 0); //GuildId

		Write8(pTalkerInfo, 1); //HasLoverVip

		for (size_t i = 0; i < 1; i++)
		{ //LoverVipInfo
			BYTE* pLoverVipInfo = pTalkerInfo;
			Write16(pLoverVipInfo, 0); //len

			Write8(pLoverVipInfo, RoomClient->LoverVipLevel); //LoverVipLevel
			Write32(pLoverVipInfo, RoomClient->LoverVipPoint); //LoverVipPoint
			Write8(pLoverVipInfo, 10); //GrowRate

			len = pLoverVipInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}

		Write8(pTalkerInfo, 1); //GardenLevel
		Write8(pTalkerInfo, 1); //ConsumeVipLevel
		{ //EmperorInfo
			BYTE* pEmperorInfo = pTalkerInfo;
			Write16(pEmperorInfo, 0); //len

			Write8(pEmperorInfo, RoomClient->EmperorLevel); //EmperorLevel
			Write32(pEmperorInfo, RoomClient->EmperorPoint); //EmperorPoint
			Write32(pEmperorInfo, -1); //EmperorLeftDays
			Write8(pEmperorInfo, 10); //EmperorGrowRate

			len = pEmperorInfo - pTalkerInfo;
			Set16(pTalkerInfo, (WORD)len);
			pTalkerInfo += len;
		}
		Write32(pTalkerInfo, 0); //HelperLev
#endif

		len = pTalkerInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}


	Write8(p, 0); //ReserveFlag
	Write32(p, 0); //ReserveData
#ifndef ZingSpeed
	memset(p, 0, 18); //Contentid[]
	p += 18;
#endif
	Write8(p, 0); //transBufType
	Write16(p, 0); //transBufLen
#ifndef ZingSpeed
	Write8(p, 0); //MsgSource
	Write16(p, 0); //DstNickNameLength
	Write32(p, 0); //Seq
#endif

	len = p - buf.data();
	SendToClient(Client, 505, buf.data(), len, Client->RoomID, FE_ROOM, Client->ConnID, Notify);
}
//将服务器所有在线的玩家踢出游戏(暂未启用)
void KickAllPlayerOutGame(ClientNode* DstClient)
{
	if (!DstClient || AdminUinList.count(DstClient->Uin))
	{
		return;
	}
	NotifyKickPlayer(DstClient, "服务器正在维修中！", 0);
}
void KickPlayerOutGame(ClientNode* Client, int BeKickUin)
{
	ClientNode* BeKickClient = GetClient(BeKickUin);
	if (!BeKickClient)
	{
		ResponseStartGame(Client, "被踢者不在线，无需踢出。");
		return;
	}
	
	if ((NotKickUinList.count(BeKickUin) || AdminUinList.count(BeKickUin)) && BeKickClient)
	{
		ResponseStartGame(Client, "被踢者有免提权限，不能踢出。");
		return;
	}
	NotifyKickPlayer(BeKickClient, "你被管理员踢下线了！", 0);
	ResponseStartGame(Client, "已将此人踢出游戏！！");

}


// 执行SQL语句，返回执行结果（主要用于非查询语句，如UPDATE、INSERT等）
int executeSql(sqlite3* db, const char* sql) {
	char* errMsg = nullptr;
	int result = sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);
	if (result != SQLITE_OK) {
		std::cerr << "执行SQL语句失败: " << errMsg << std::endl;
		sqlite3_free(errMsg);
	}
	return result;
}
//提示到期
void notifyGMAlmostExpired(ClientNode* Client) {
	const char* selectSql = "SELECT gm_validity_time FROM Gm WHERE Uin =?;";
	sqlite3_stmt* stmt = nullptr;
	int prepareResult = sqlite3_prepare_v2(PlayerDB, selectSql, -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, Client->Uin);
	int gmValue = PlayerDB_SeleteGm(Client->Uin);
	if (sqlite3_step(stmt) == SQLITE_ROW) {
		const char* validityTimeStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
		if (validityTimeStr) {
			struct std::tm validityTimeInfo = {};
			std::sscanf(validityTimeStr, "%4d-%2d-%2d %2d:%2d:%2d", &validityTimeInfo.tm_year, &validityTimeInfo.tm_mon,
				&validityTimeInfo.tm_mday, &validityTimeInfo.tm_hour, &validityTimeInfo.tm_min,
				&validityTimeInfo.tm_sec);
			validityTimeInfo.tm_year -= 1900;
			validityTimeInfo.tm_mon -= 1;

			std::time_t currentTime = std::time(nullptr);
			struct std::tm* currentTimeInfo = std::localtime(&currentTime);

			std::time_t validityTimeStamp = std::mktime(&validityTimeInfo);
			std::time_t currentTimeStamp = std::mktime(currentTimeInfo);
			if (validityTimeStamp != (std::time_t)(-1) && currentTimeStamp != (std::time_t)(-1)) {
				double diffSeconds = std::difftime(validityTimeStamp, currentTimeStamp);
				int remainingDays = static_cast<int>(diffSeconds / (60 * 60 * 24));
				diffSeconds -= remainingDays * (60 * 60 * 24);
				int remainingHours = static_cast<int>(diffSeconds / (60 * 60));
				diffSeconds -= remainingHours * (60 * 60);
				int remainingMinutes = static_cast<int>(diffSeconds / 60);
				diffSeconds -= remainingMinutes * 60;
				int remainingSeconds = static_cast<int>(diffSeconds);
				if (remainingDays <= 1 && remainingDays >= 0 && !AdminUinList.count(Client->Uin) && gmValue==1) {

					ResponseStartGame(Client, "gm快到期了，请在房间输入查看gm时间获取gm剩余时间");

				}


			}
		}
	}
	sqlite3_finalize(stmt); 
}
//到期封号
void checkAndUpdateGMIfExpired(ClientNode*Client) {

	const char* selectSql = "SELECT gm_validity_time FROM Gm WHERE Uin =?;";
	sqlite3_stmt* stmt = nullptr;
	int prepareResult = sqlite3_prepare_v2(PlayerDB, selectSql, -1, &stmt, nullptr);
	sqlite3_bind_int(stmt, 1, Client->Uin);
	int gmValue = PlayerDB_SeleteGm(Client->Uin);
	if (sqlite3_step(stmt) == SQLITE_ROW) {
		const char* validityTimeStr = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
		if (validityTimeStr) {
			struct std::tm validityTimeInfo = {};
			std::sscanf(validityTimeStr, "%4d-%2d-%2d %2d:%2d:%2d", &validityTimeInfo.tm_year, &validityTimeInfo.tm_mon,
				&validityTimeInfo.tm_mday, &validityTimeInfo.tm_hour, &validityTimeInfo.tm_min,
				&validityTimeInfo.tm_sec);
			validityTimeInfo.tm_year -= 1900;
			validityTimeInfo.tm_mon -= 1;

			std::time_t currentTime = std::time(nullptr);
			struct std::tm* currentTimeInfo = std::localtime(&currentTime);

			std::time_t validityTimeStamp = std::mktime(&validityTimeInfo);
			std::time_t currentTimeStamp = std::mktime(currentTimeInfo);
			if (validityTimeStamp != (std::time_t)(-1) && currentTimeStamp != (std::time_t)(-1)) {
				double diffSeconds = std::difftime(validityTimeStamp, currentTimeStamp);
				int remainingDays = static_cast<int>(diffSeconds / (60 * 60 * 24));
				diffSeconds -= remainingDays * (60 * 60 * 24);
				int remainingHours = static_cast<int>(diffSeconds / (60 * 60));
				diffSeconds -= remainingHours * (60 * 60);
				int remainingMinutes = static_cast<int>(diffSeconds / 60);
				diffSeconds -= remainingMinutes * 60;
				int remainingSeconds = static_cast<int>(diffSeconds);
				
			/*	if (remainingDays <= 1 && remainingDays >=0) {
					
					ResponseStartGame(Client, "gm快到期了，请在房间输入查看gm时间获取gm剩余时间");
					
				}*/
				if (remainingDays <= 0 && remainingHours <= 0 && remainingMinutes <= 0 && remainingSeconds <= 0 && gmValue == 1&& !AdminUinList.count(Client->Uin)) {
					// 调用UserDB_BanAccount函数封禁账号
					
					
						/*UserDB_BanAccount(Client->Uin, 1); 
						NotifyKickPlayer(Client, "gm时间到期并封禁账号！", 0); */
						
					
					

					
					char updateSql[200];
					std::snprintf(updateSql, sizeof(updateSql), "UPDATE Gm SET gm = 0 WHERE Uin = %d;", Client->Uin);
					int updateResult = executeSql(PlayerDB, updateSql);
					if (updateResult == SQLITE_OK) {
					
					}
					else {
					
					}
				}
			}
			else {
				std::cerr << "时间转换失败，无法准确判断GM剩余时间" << std::endl;
			}
		}
		else {
			std::cerr << "从数据库获取的gm_validity_time值为空，无法计算GM剩余时间" << std::endl;
		}
	}
	else {
		//std::cerr << "查询GM有效期时间失败，可能玩家不存在或其他数据库问题" << std::endl;
	}

	sqlite3_finalize(stmt);
}

void KickPlayerOutGameAndBan(ClientNode* Client, int BeKickUin, int banTime)
{

	

	ClientNode* BeKickClient = GetClient(BeKickUin);
	if (BeKickClient)
	{
		
		if (banTime == 1 && !AdminUinList.count(BeKickUin))//永久封禁
		{
			UserDB_BanAccount(BeKickUin, banTime); //封号(banTime:1永久封禁  >0 期限封禁)
			NotifyKickPlayer(BeKickClient, "你已被管理员踢出游戏并封禁账号！", 0);
			ResponseStartGame(Client, "已将此人踢出游戏并永久封禁账号！");
			return;
		}
		else if (AdminUinList.count(BeKickUin) && banTime == 1)
		{
			ResponseStartGame(Client, "管理员不能被封号！");
			return;
		}
		
	}
	
	else if (banTime == 0)//
	{
		if (AdminUinList.count(BeKickUin))
		{
			ResponseStartGame(Client, "管理员不会被封号，不用解封！");
			return;
		}
		UserDB_BanAccount(BeKickUin, banTime); //封号(banTime:1永久封禁  >0 期限封禁)
		ResponseStartGame(Client, "已将此人解封！");
		return;
	
     }
	else if (!BeKickClient)
	{
		
		if (banTime == 1 && !AdminUinList.count(BeKickUin))//永久封禁
		{
			UserDB_BanAccount(BeKickUin, banTime); //封号(banTime:1永久封禁  >0 期限封禁)
			ResponseStartGame(Client, "此人不在线，已将其账号永久封禁！");
			return;
		}
		if (AdminUinList.count(BeKickUin))
		{
			banTime = 0;
			ResponseStartGame(Client, "无权限封号！");
			return;
		}
	}
	

}

void NotifyChangeRoomOwner(ClientNode* Client, RoomNode* Room)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, Room->ID); //RoomID
	Write16(p, Room->RoomOwnerID); //NewRoomOwnerID
	Write8(p, 0); //HasFBInfo
	for (size_t i = 0; i < 0; i++)
	{ //FBInfo
		BYTE* pFBInfo = p;
		Write16(pFBInfo, 0); //len

		Write8(pFBInfo, 0); //AvailableLev
		Write8(pFBInfo, 0); //Lev
		Write8(pFBInfo, 0); //SubLev
		Write32(pFBInfo, 0); //BossID
		Write8(pFBInfo, 0); //FBSeason

		len = pFBInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 0); //OriRoomOwnerID
	Write8(p, 0); //ChangeType
	Write16(p, 0); //RoomType

	len = p - buf;
	SendToClient(Client, 524, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
void ResponseChangeRoomOwner(ClientNode* Client, UINT Uin, UINT NewOwnerUIN)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write32(p, NewOwnerUIN); //NewOwner
	Write16(p, 0); //ResultID
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 713, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void NotifyChangeRoomOwner2(ClientNode* Client, UINT RoomID, UINT NewRoomOwnerID, UINT ChangeType)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, RoomID); //RoomID
	Write16(p, NewRoomOwnerID); //NewRoomOwnerID
	Write8(p, 0); //HasFBInfo
	for (size_t i = 0; i < 1; i++)
	{ //FBInfo
		BYTE* pFBInfo = p;
		Write16(pFBInfo, 0); //len

		Write8(pFBInfo, 0); //AvailableLev
		Write8(pFBInfo, 0); //Lev
		Write8(pFBInfo, 0); //SubLev
		Write32(pFBInfo, 0); //BossID
		Write8(pFBInfo, 0); //FBSeason

		len = pFBInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, NewRoomOwnerID); //OriRoomOwnerID
	Write8(p, ChangeType); //ChangeType
	Write16(p, 0); //RoomType

	len = p - buf;	
	SendToClient(Client, 524, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
//响应房主转让
void RequestChangeRoomOwner(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);

	UINT NewOwnerUIN = Read32(p);



	//获取房间对象
	RoomNode* Room = GetRoom(Client->RoomID);

	//获取新房主客户端
	ClientNode* NewOwnerNode = GetClient(NewOwnerUIN);


	if (!NewOwnerNode) {
		ResponseStartGame(Client, "该玩家不在房间内！");
		return;
	}

	//房主转让
	Room->RoomOwnerID = NewOwnerNode->ConnID;

	Client->ReadyState = 1; //原房主改为未准备

	//NewOwnerNode->ReadyState = 0; //新房主改为已准备

	ResponseChangeRoomOwner(Client, Uin, NewOwnerUIN);
	NotifyChangeRoomOwner2(Client, Room->ID, NewOwnerNode->ConnID, 0);
	
	for (size_t i = 0; i < 6; i++) {
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient && RoomClient != Client) {
			//通知房主改变
			NotifyChangeRoomOwner2(RoomClient, Room->ID, NewOwnerNode->ConnID, 1); 
			//通知原房主的准备状态为未准备
			NotifyChangeReadyState(RoomClient, Client->Uin, Client->ReadyState);

		}
	}

}

//请求更改房间名
void RequestChangeRoomName(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body; WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	char* NewRoomName = ReadString(p);

	//获取当前房间对象
	RoomNode* Room = GetRoom(Client->RoomID);
	//更换房名
	strcpy(Room->Name, NewRoomName);

	//遍历通知更换房名，除原房主
	for (size_t i = 0; i < 6; i++) {
		ClientNode* RoomClient = Room->Player[i];
		if (RoomClient && RoomClient != Client) {
			//std::cout << RoomClient->NickName << std::endl;
			NotifyChangeRoomName(RoomClient, NewRoomName);
		}
	}

	//响应结果
	ResponseChangeRoomName(Client, NewRoomName);

}
//通知更改房间名
void NotifyChangeRoomName(ClientNode* Client, char* NewRoomName)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;


	memcpy(p, NewRoomName, MaxRoomName); // NewRoomName
	p += MaxRoomName;


	len = p - buf;
	SendToClient(Client, 598, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Notify);
}
//响应更改房间名
void ResponseChangeRoomName(ClientNode* Client, char* NewRoomName)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write16(p, 0); //ResultID
	memcpy(p, NewRoomName, MaxRoomName); // NewRoomName
	p += MaxRoomName;
	Write8(p, 0); //ReasonLen

	len = p - buf;
	SendToClient(Client, 222, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void RequestGetWizardHomeBaseInfo(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	BYTE* p = Body;
	WORD len;

	UINT Uin = Read32(p);
	UINT Time = Read32(p);
	ResponseGetWizardHomeBaseInfo(Client);
}
void ResponseGetWizardHomeBaseInfo(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0); // ResultID
	Write32(p, Client->Uin); // Uin
	{			   // PlayerDBWizardHomeInfo
		BYTE* pPlayerDBWizardHomeInfo = p;
		Write16(pPlayerDBWizardHomeInfo, 0); // len

		{ // WizardHomeInfo
			BYTE* pWizardHomeInfo = pPlayerDBWizardHomeInfo;
			Write16(pWizardHomeInfo, 0); // len

			Write32(pWizardHomeInfo, 99999); // ProsperityDegree
			Write8(pWizardHomeInfo, 10);	 // FarmLevel
			Write8(pWizardHomeInfo, 10);	 // CollegeLevel
			Write8(pWizardHomeInfo, 10);	 // WorkShopLevel
			Write32(pWizardHomeInfo, 0); // PrayerTreeExp
			Write8(pWizardHomeInfo, 10);	 // PrayerTreeLevel

			len = pWizardHomeInfo - pPlayerDBWizardHomeInfo;
			Set16(pPlayerDBWizardHomeInfo, (WORD)len);
			pPlayerDBWizardHomeInfo += len;
		}
		{ // FriendWateringInfoList
			BYTE* pFriendWateringInfoList = pPlayerDBWizardHomeInfo;
			Write16(pFriendWateringInfoList, 0); // len

			Write8(pFriendWateringInfoList, 0); // FriendNum
			for (size_t i = 0; i < 0; i++)
			{ // FriendWateringInfo
				BYTE* pFriendWateringInfo = pFriendWateringInfoList;
				Write16(pFriendWateringInfo, 0); // len

				Write32(pFriendWateringInfo, 0); // Uin
				Write32(pFriendWateringInfo, 0); // LastFriendWateringTime
				Write8(pFriendWateringInfo, 0);	 // FriendWateringCountOneDay

				len = pFriendWateringInfo - pFriendWateringInfoList;
				Set16(pFriendWateringInfoList, (WORD)len);
				pFriendWateringInfoList += len;
			}

			len = pFriendWateringInfoList - pPlayerDBWizardHomeInfo;
			Set16(pPlayerDBWizardHomeInfo, (WORD)len);
			pPlayerDBWizardHomeInfo += len;
		}
		Write8(pPlayerDBWizardHomeInfo, 0);	 // JobCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastJobTime
		Write16(pPlayerDBWizardHomeInfo, 0); // PrayerTreeWateringCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastPrayerTreeWateringTime
		Write8(pPlayerDBWizardHomeInfo, 0);	 // PrayerTreeFriendWateringCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastPrayerTreeFriendWateringTime
		Write16(pPlayerDBWizardHomeInfo, 0); // CliffordCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastCliffordTime
		Write16(pPlayerDBWizardHomeInfo, 0); // FeedCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastFeedTime
		Write16(pPlayerDBWizardHomeInfo, 0); // AdventureCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastAdventureTime
		Write16(pPlayerDBWizardHomeInfo, 0); // ChallengeCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastChallengeTime
		Write8(pPlayerDBWizardHomeInfo, 0);	 // FarmStatus
		Write32(pPlayerDBWizardHomeInfo, 0); // FarmUpgradeEndTime
		Write8(pPlayerDBWizardHomeInfo, 0);	 // CollegeStatus
		Write32(pPlayerDBWizardHomeInfo, 0); // CollegeUpgradeEndTime
		Write8(pPlayerDBWizardHomeInfo, 0);	 // WorkShopStatus
		Write32(pPlayerDBWizardHomeInfo, 0); // WorkShopUpgradeEndTime
		Write16(pPlayerDBWizardHomeInfo, 0); // PrayerTreeBeWateredByFriendCount
		Write32(pPlayerDBWizardHomeInfo, 0); // LastPrayerTreeBeWateredByFriendTime
		Write8(pPlayerDBWizardHomeInfo, 0);	 // LuckyFruitLevel
		Write32(pPlayerDBWizardHomeInfo, 0); // JobProsperityScore
		{									 // DressInfo
			BYTE* pDressInfo = pPlayerDBWizardHomeInfo;
			Write16(pDressInfo, 0); // len

			Write8(pDressInfo, 0); // ColorSetLen
			Write8(pDressInfo, 0); // DoorPlateLen

			len = pDressInfo - pPlayerDBWizardHomeInfo;
			Set16(pPlayerDBWizardHomeInfo, (WORD)len);
			pPlayerDBWizardHomeInfo += len;
		}

		len = pPlayerDBWizardHomeInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write16(p, 4); // WizardNum
	for (size_t i = 0; i < 4; i++)
	{ // PlayerDBWizardBaseInfo
		BYTE* pPlayerDBWizardBaseInfo = p;
		Write16(pPlayerDBWizardBaseInfo, 0); // len

		{ // WizardBaseInfo
			BYTE* pWizardBaseInfo = pPlayerDBWizardBaseInfo;
			Write16(pWizardBaseInfo, 0); // len

			Write16(pWizardBaseInfo, 54644);	 // WizardID
			Write16(pWizardBaseInfo, i);	 // WizardType
			WriteString(pWizardBaseInfo, "嘻嘻", 16); // NickName[]
			Write32(pWizardBaseInfo, 99999);	 // Experience
			Write8(pWizardBaseInfo, 100);		 // Level
			Write8(pWizardBaseInfo, 10);		 // Order
			Write32(pWizardBaseInfo, 0);	 // Health
			Write8(pWizardBaseInfo, 1);		 // IsRare
			Write8(pWizardBaseInfo, 10000);		 // Intimacy
			Write8(pWizardBaseInfo, 0);		 // IsHuanHua
			Write8(pWizardBaseInfo, 1);		 // IsShow
			Write8(pWizardBaseInfo, 1);		 // IsCarry
			Write8(pWizardBaseInfo, 1);		 // MaxSkillNum
			{								 // WizardSkillInfoList
				BYTE* pWizardSkillInfoList = pWizardBaseInfo;
				Write16(pWizardSkillInfoList, 0); // len

				Write8(pWizardSkillInfoList, 1); // SkillNum
				for (size_t i = 0; i < 1; i++)
				{ // SkillInfo
					BYTE* pSkillInfo = pWizardSkillInfoList;
					Write16(pSkillInfo, 0); // len

					Write8(pSkillInfo, 1); // SkillId
					Write8(pSkillInfo, 1); // SkillLevel

					len = pSkillInfo - pWizardSkillInfoList;
					Set16(pWizardSkillInfoList, (WORD)len);
					pWizardSkillInfoList += len;
				}

				len = pWizardSkillInfoList - pWizardBaseInfo;
				Set16(pWizardBaseInfo, (WORD)len);
				pWizardBaseInfo += len;
			}
			Write8(pWizardBaseInfo, 0);	 // Status
			Write32(pWizardBaseInfo, 0); // EndTime
			Write32(pWizardBaseInfo, 0); // LeftTime
			Write8(pWizardBaseInfo, 0);	 // EvolutionBranch
			Write16(pWizardBaseInfo, 0); // CurAdventureMapID
			Write8(pWizardBaseInfo, 0);	 // LastunLockMapWizardLev
			Write16(pWizardBaseInfo, 0); // Flag
			Write8(pWizardBaseInfo, 0);	 // JobType

			len = pWizardBaseInfo - pPlayerDBWizardBaseInfo;
			Set16(pPlayerDBWizardBaseInfo, (WORD)len);
			pPlayerDBWizardBaseInfo += len;
		}
		Write32(pPlayerDBWizardBaseInfo, 0); // LastActionTime
		Write32(pPlayerDBWizardBaseInfo, 0); // LastCareTime
		Write16(pPlayerDBWizardBaseInfo, 0); // CareCount
		Write32(pPlayerDBWizardBaseInfo, 0); // LastFeedTime
		Write8(pPlayerDBWizardBaseInfo, 0);	 // FeedCount
		Write32(pPlayerDBWizardBaseInfo, 0); // LastFeedFruitTime
		Write16(pPlayerDBWizardBaseInfo, 0); // FeedFruitCount
		Write8(pPlayerDBWizardBaseInfo, 0);	 // ComputeType

		len = pPlayerDBWizardBaseInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0);  // FarmStatus
	Write32(p, 0); // FarmUpgradeLeftTime
	Write8(p, 0);  // CollegeStatus
	Write32(p, 0); // CollegeUpgradeLeftTime
	Write8(p, 0);  // WorkShopStatus
	Write32(p, 0); // WorkShopUpgradeLeftTime
	Write8(p, 0);  // HasLuckyFruitToReceive
	Write32(p, 0); // CurServerTime

	len = p - buf;
	SendToClient(Client, 11474, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void NotifyTalk2(ClientNode* Client, BYTE Type, BYTE ClientUseFlag, UINT DestPlayerUin, short ContentLength, const char* Content) //全服广播函数
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 1); //0

	memset(p, 0, 17);

	memcpy(p, "全服广播", 17); //0会显示 玩家信息 // 1就是系统广播

	p += 17;

	Write8(p, 0); //Gender

	Write8(p, 7); //Type   15-5车队消息 15-8城邦消息 15-11密友消息 15-12系统频道  11-12也是系统频道 但是没有输出消息 7能输出对话 没有名称
	Write8(p, 12); //这个也是个关键值
	Write32(p, 0);

	Write16(p, 120); //LEN
	//memcpy(p, "/C11[系统广播]:/C00房间聊天框内输入map+地图ID，即可自选地图。", 84);
	memcpy(p, Content, 120);

	p += 120;


	Write8(p, 0); //BugletType
	Write16(p, 0); //Identify
	Write8(p, 0); //CanReport
	

	Write8(p, 0); //ReserveFlag
	Write32(p, 0); //ReserveData
#ifndef ZingSpeed
	memset(p, 0, 0); //Contentid[]
	p += 18;
#endif
	Write8(p, 0); //transBufType
	Write16(p, 0); //transBufLen
#ifndef ZingSpeed
	Write8(p, 0); //MsgSource
	Write16(p, 0); //DstNickNameLength
	Write32(p, 0); //Seq
#endif
	len = p - buf;
	SendToClient(Client, 505, buf, len, Client->ConnID, FE_ROOM, Client->ConnID, Notify);
}