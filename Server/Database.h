#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include"Message.h"
bool InsertOrUpdateGmRecord(UINT Uin, const char* timeStr);
bool CheckAndUpdateGmStatus(UINT Uin);
void InitDB();
void CloseDB();
void InitTaskInfo();
BOOL UserDB_Register(const char* Username, const char* Password);
DWORD UserDB_GetUin(const char* ip, const char* Username, const char* Pwd);
BOOL UserDB_CmpPassword(DWORD Uin, const char* Password);
int PlayerDB_AddItemall(ClientNode* Client, DWORD Uin, const std::vector<DWORD>& ItemIDs, DWORD ItemNum, int AvailPeriod, bool Status);
bool PlayerDB_Updategm(UINT Uin, int gmValue, int timeIncrement, const char* timeUnit);
int PlayerDB_SeleteGm(UINT Uin);
int PlayerDB_AddItem(ClientNode* Client,DWORD Uin, DWORD ItemID, DWORD ItemNum, int AvailPeriod, bool Status);
DWORD PlayerDB_GetMapRecord(DWORD Uin, int MapID,ClientNode* Client);
bool PlayerDB_SetMapRecord(DWORD Uin, int MapID, DWORD Record, ClientNode* Client);
void UserDB_ban(UINT Uin);
void PlayerDB_AddMagicCupTempBox(ClientNode* Client, DWORD Uin, DWORD ItemID, DWORD ItemNum, int AvailPeriod, int ItemType);

int PlayerDB_GetItemNum(DWORD Uin, DWORD ItemID);
BOOL PlayerDB_DeleteItem(DWORD Uin, int ItemID);
void PlayerDB_Reduce(UINT Uin, UINT ItemID, int Num);
void PlayerDB_AddComItemTable(ClientNode* Client, UINT ItemId, int Aviable, int num);
void PlayerDB_UpdateComItemTable(ClientNode* Client, UINT ItemId, int Aviable, int num);
void PlayerDB_SelectComItemTable(ClientNode* Client, BYTE*& pData, double& intValue);
int PlayerDB_SelectComItemTableNum(ClientNode* Client);
int PlayerDB_GetExchangePieceNum(ClientNode* Client, UINT ItemId, int Aviable, UINT ItemNum);
int PlayerDB_GetAllUin(int* uinArray, int* count);
void UserDB_BanAccount(DWORD Uin, int banTime);
BOOL UserDB_changepassword(const char* Username, const char* newPassword);
void InsertBattleRecord(PlayerRaceInfo* ArrPlayerRaceInfo, UINT Mapid, UINT GameMode);
void PlayerDB_SetHeadInfo(ClientNode* Client);
int PlayerDB_SeleteBaseInfoHead(UINT Uin, std::vector<PlayerInfo>& playerInfo);
int PlayerDB_UpdateBaseInfo(UINT Uin, const std::string& qqNumber);
int ClearPlayerErrorData2(int Uin);
void ClearPlayerErrorData();