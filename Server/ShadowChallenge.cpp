#include "Message.h"

#include <stdio.h>


void RequestStartShadowChallenge(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);
	UINT MapID = Read32(Body);

	Client->RoomID = 0;
	Client->GameID = 0;
	
	ResponseStartShadowChallenge(Client);
	
	
	//NotifyKartPhysParam(Client, NULL);
	NotifyEncryptedMsg(Client);
	
	
}
void ResponseStartShadowChallenge(ClientNode* Client)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, 0); //ResultID

	len = p - buf;
	SendToClient(Client, 1500, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

void RequestEndShadowChallenge(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	{
		UINT Uin = Read32(Body);
		UINT Time = Read32(Body);
	}

	int Time = Read32(Body);

	ResponseEndShadowChallenge(Client, Time != 0 ? 0 : 3);
}
void ResponseEndShadowChallenge(ClientNode* Client, int ResultID)
{
	
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	Write32(p, ResultID); //ResultID
	Write32(p, 0); //MoneyInc
	Write32(p, 0); //ExpInc
	Write32(p, 30); //MoneyTotal
	Write32(p, 1); //ExpTotal

	Write16(p, 0); //ItemNum

	//MAXAWORDSIZE:64
	for (size_t i = 0; i < 64; i++)
	{
		Write32(p, 0); //ItemID
	}


	len = p - buf;
	SendToClient(Client, 1501, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}


void RequestReplayOperate(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	UINT Uin = Read32(Body);
	UCHAR Cmd = Read8(Body);
	UINT Para0 = Read32(Body);
	{ //ReqReplayInfo
		BYTE* pReqReplayInfo = Body;
		USHORT ReqReplayInfolen = Read16(pReqReplayInfo);
		/*
		USHORT UuidLen = Read16(pReqReplayInfo);
		USHORT GIdxLen = Read16(pReqReplayInfo);
		UCHAR FileMd5Len = Read8(pReqReplayInfo);
		char NickName[] = ReadString(pReqReplayInfo);
		int BaseMode = Read32(pReqReplayInfo);
		int SubMode = Read32(pReqReplayInfo);
		int Channel = Read32(pReqReplayInfo);
		int MapID = Read32(pReqReplayInfo);
		UINT FinTime = Read32(pReqReplayInfo);
		UINT CTime = Read32(pReqReplayInfo);
		UCHAR Other = Read8(pReqReplayInfo);
		UCHAR KeyBufferLen = Read8(pReqReplayInfo);
		UCHAR KeyHashLen = Read8(pReqReplayInfo);
		USHORT ReplayVersion = Read16(pReqReplayInfo);
		*/
		Body += ReqReplayInfolen;
	}
	int Para1 = Read32(Body);

	//printf("Cmd:%d, Para0:%d, Para1:%d\n", Cmd, Para0, Para1);

	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Uin); //Uin
	Write16(p, 0); //ResultID
	Write8(p, Cmd); //Cmd
	Write32(p, Para0); //Para0
	Write32(p, 1); //ReplayNum
	for (size_t i = 0; i < 1; i++)
	{ //ReplayInfo
		BYTE* pReplayInfo = p;
		Write16(pReplayInfo, 0); //len

		Write16(pReplayInfo, 0); //UuidLen
		Write16(pReplayInfo, 0); //GIdxLen
		Write8(pReplayInfo, 0); //FileMd5Len
		//WriteString(pReplayInfo, 0); //NickName[]
		memset(p, 0, MaxNickName);
		p += MaxNickName;


		Write32(pReplayInfo, 0); //BaseMode
		Write32(pReplayInfo, 0); //SubMode
		Write32(pReplayInfo, 0); //Channel
		Write32(pReplayInfo, 0); //MapID
		Write32(pReplayInfo, 0); //FinTime
		Write32(pReplayInfo, 0); //CTime
		Write8(pReplayInfo, 0); //Other
		Write8(pReplayInfo, 0); //KeyBufferLen

		Write8(pReplayInfo, 0); //KeyHashLen


		//{0,1,42,20,136,173,255,152,36,248}

		Write16(pReplayInfo, 0); //ReplayVersion

		len = pReplayInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	Write8(p, 0); //UrlTmplLen

	len = p - buf;
	SendToClient(Client, 28421, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}
void ResponseReplayOperate(ClientNode* Client, UCHAR Cmd)
{
	BYTE buf[8192]; BYTE* p = buf; size_t len;

	Write32(p, Client->Uin); //Uin
	Write16(p, 0); //ResultID
	Write8(p, Cmd); //Cmd
	Write32(p, 99); //Para0
	Write32(p, 0); //ReplayNum
	/*
	for (size_t i = 0; i < n; i++)
	{ //ReplayInfo
		BYTE* pReplayInfo = p;
		Write16(pReplayInfo, 0); //len

		Write16(pReplayInfo, 0); //UuidLen
		Write16(pReplayInfo, 0); //GIdxLen
		Write8(pReplayInfo, 0); //FileMd5Len
		WriteString(pReplayInfo, 0); //NickName[]
		Write32(pReplayInfo, 0); //BaseMode
		Write32(pReplayInfo, 0); //SubMode
		Write32(pReplayInfo, 0); //Channel
		Write32(pReplayInfo, 0); //MapID
		Write32(pReplayInfo, 0); //FinTime
		Write32(pReplayInfo, 0); //CTime
		Write8(pReplayInfo, 0); //Other
		Write8(pReplayInfo, 0); //KeyBufferLen
		Write8(pReplayInfo, 0); //KeyHashLen
		Write16(pReplayInfo, 0); //ReplayVersion

		len = pReplayInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}
	*/
	Write8(p, 0); //UrlTmplLen

	len = p - buf;
	SendToClient(Client, 28421, buf, len, Client->ConnID, FE_PLAYER, Client->ConnID, Response);
}

