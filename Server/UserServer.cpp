#include "Message.h"
#include "Database.h"
#include <mutex>
#include <stdio.h>
#include <iostream>
std::mutex RegsiterMutex;
extern sqlite3* PlayerDB;
extern sqlite3* UserDB;
extern std::map<UINT, UINT> UinProcess;
void MyResponseGetUin(ClientNode* Client, UINT Uin)
{
	BYTE buf[255];
	BYTE* p = buf;
	size_t len;

	Write16(p, 0);
	Write32(p, Uin);
	if (Uin > 10000)
	{
		CheckDupUser(Uin, NULL);
	}
	len = p - buf;
	SendToClient(Client, 1, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Response);
}


void MyRequestGetUin(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	size_t len;
	char UserName[64] = { 0 };
	char Pwd[64] = { 0 };
	DWORD Uin = 0;
	DWORD dwProcessId = 0;
	len = Read8(Body);
	
	if (len > 64)
	{
		goto Reply;
	}
	memcpy(UserName, Body, len);
	Body += len;

	len = Read8(Body);
	if (len > 64)
	{
		goto Reply;
	}
	memcpy(Pwd, Body, len);
	Body += len;
	
	//printf("UserName:%s\n", UserName);

	Uin = UserDB_GetUin(Client->Ip, UserName, Pwd);
	dwProcessId = Read32(Body);
	UinProcess[Uin] = dwProcessId;
	//printf("dwProcessId	Parameter1:%d \n", dwProcessId);

Reply:
	MyResponseGetUin(Client, Uin);
}

void MyResponseRegister(ClientNode* Client, USHORT Result)
{
	BYTE buf[2];
	BYTE* p = buf;
	size_t len;

	Write16(p, Result);

	len = p - buf;
	SendToClient(Client, 2, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Response);
}


void MyRequestRegister(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char cdkactive = 0;
	USHORT Result = 1;
	size_t len;

	len = Read8(Body);
	char* UserName = new char[len + 1];
	memcpy(UserName, Body, len);
	Body += len;
	UserName[len] = 0;

	len = Read8(Body);
	char* Password = new char[len + 1];
	memcpy(Password, Body, len);
	Body += len;
	Password[len] = 0;

	len = Read8(Body);
	char* cdk = new char[len + 1];
	memcpy(cdk, Body, len);
	Body += len;
	cdk[len] = 0;

	auto ServerLogger = spdlog::get("SpeedServer_logger");
	//ServerLogger->info("[赛车文件异常][Uin:{:d}][ConnID:{:d}][MapID:{:d}]", Players[erri]->Uin, Players[erri]->KartID, Players[erri]->KartSkinID);
	ServerLogger->info("[用户注册][Uin:{:d}][账号:{:s}][密码:{:s}]", Client->Uin, UserName, Password);




	//printf("UserName:%s, Password:%s cdk:%s\n", UserName, Password, cdk);
	//fflush(stdout);
	//注册加锁
	std::lock_guard<std::mutex> lg(RegsiterMutex);
	int KeyIndex = 0;
	sql = "select KeyIndex from CdKey where Key=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, cdk, strlen(cdk), SQLITE_TRANSIENT);
		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			KeyIndex = sqlite3_column_int(stmt, 0);
			cdkactive = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (cdkactive)
	{
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM CdKey WHERE KeyIndex=?;", -1, &stmt, NULL) == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, KeyIndex);
			sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		Result = UserDB_Register(UserName, Password) ? 0 : 1;
	}
	delete[] UserName;
	delete[] Password;
	delete[] cdk;
	MyResponseRegister(Client, Result);
}
void MyResponseChangepassword(ClientNode* Client, USHORT Result)
{
	BYTE buf[2];
	BYTE* p = buf;
	size_t len;

	Write16(p, Result);
	//printf("回应修改密码\n");
	len = p - buf;
	SendToClient(Client, 3, buf, len, Client->GameID, FE_GAMELOGIC, Client->ConnID, Response);
}
void MyRequestChangepassword(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char cdkactive = 0;
	USHORT Result = 1;
	size_t len;

	len = Read8(Body);
	char* Name = new char[len + 1];
	memcpy(Name, Body, len);
	Body += len;
	Name[len] = 0;

	//printf("Name=%s\n", Name);



	len = Read8(Body);
	char* oldPassword = new char[len + 1];
	memcpy(oldPassword, Body, len);
	Body += len;
	oldPassword[len] = 0;

	//printf("oldPassword=%s\n", oldPassword);

	len = Read8(Body);
	char* newPassword = new char[len + 1];
	memcpy(newPassword, Body, len);
	Body += len;
	newPassword[len] = 0;

	//printf("newPassword=%s\n", newPassword);

	int isname = 0;
	int ischange = 0;

	// 先通过账号查询是否有UIN，判断是否已经注册
	sql = "SELECT Name FROM User WHERE Name=? ;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, Name, -1, SQLITE_TRANSIENT);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW) {
			isname = 1;
		}
	}
	else {
		fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(UserDB));
	}

	//printf("isname=%d\n", isname);

	sqlite3_finalize(stmt);
	stmt = NULL;

	if (isname == 1) {
		sql = "SELECT Uin FROM User WHERE Name=? AND Password=? ;";
		result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, Name, -1, SQLITE_TRANSIENT);
			sqlite3_bind_text(stmt, 2, oldPassword, -1, SQLITE_TRANSIENT);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW) {
				ischange = 1;
			}
		}
		else {
			fprintf(stderr, "Failed to prepare statement: %s\n", sqlite3_errmsg(UserDB));
		}
	}

	//printf("ischange=%d\n", ischange);

	sqlite3_finalize(stmt);
	stmt = NULL;
	if ((int)Name != 60033 && (int)Name != 27521 && (int)Name != 43554 && (int)Name != 35724 && (int)Name != 6090 && (int)Name != 66470 && (int)Name != 69567) {

		if (ischange == 1) {
			Result = UserDB_changepassword(Name, newPassword) ? 0 : 1;
		}
	}


	delete[] Name;
	delete[] oldPassword;
	delete[] newPassword;

	MyResponseChangepassword(Client, Result);
}



bool UserDB_BanIp(std::string IP) {

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	bool success = true; // 用于追踪操作成功与否

	// 去除 IP 前后的空白字符
	IP.erase(0, IP.find_first_not_of(" \t\n\v\f\r")); // 去掉前面的空白
	IP.erase(IP.find_last_not_of(" \t\n\v\f\r") + 1); // 去掉后面的空白

	const char* sqlCheck = "SELECT COUNT(*) FROM BanIP WHERE IP = ?;";
	const char* sqlInsert = "INSERT INTO BanIP(IP) VALUES(?);";
	sqlite3_stmt* stmtCheck = nullptr;
	sqlite3_stmt* stmtInsert = nullptr;

	if (!IP.empty()) {
		// 先检查IP是否存在
		if (sqlite3_prepare_v2(UserDB, sqlCheck, -1, &stmtCheck, NULL) == SQLITE_OK) {
			sqlite3_bind_text(stmtCheck, 1, IP.c_str(), -1, SQLITE_TRANSIENT);

			if (sqlite3_step(stmtCheck) == SQLITE_ROW) {
				int count = sqlite3_column_int(stmtCheck, 0);

				if (count == 0) {
					// IP不存在，可以进行插入
					if (sqlite3_prepare_v2(UserDB, sqlInsert, -1, &stmtInsert, NULL) == SQLITE_OK) {
						sqlite3_bind_text(stmtInsert, 1, IP.c_str(), -1, SQLITE_TRANSIENT);

						if (sqlite3_step(stmtInsert) != SQLITE_DONE) {
							std::cerr << "Insert failed: " << sqlite3_errmsg(UserDB) << std::endl;
							success = false; // 插入失败
						}
						sqlite3_finalize(stmtInsert);
					}
				}
				else {
					std::cerr << "该IP已经存在。" << std::endl;
					success = false; // IP已存在
				}
			}
			sqlite3_finalize(stmtCheck);
		}
	}
	else {
		std::cerr << "IP is empty, skipping insert." << std::endl;
		success = false; // IP为空
	}


	// 更新 User 表里的 Ban 字段
	const char* sqlUpdate = "UPDATE User SET ban = 1 WHERE IP = ?"; // 假设 User 表中有 IP 列

	if (!IP.empty()) {
		sqlite3_stmt* stmtUpdate = nullptr;
		if (sqlite3_prepare_v2(UserDB, sqlUpdate, -1, &stmtUpdate, NULL) == SQLITE_OK) {
			sqlite3_bind_text(stmtUpdate, 1, IP.c_str(), -1, SQLITE_TRANSIENT);
			if (sqlite3_step(stmtUpdate) != SQLITE_DONE) {
				std::cout << "Update failed: " << sqlite3_errmsg(UserDB) << std::endl;
				success = false; // 更新失败
			}
		}
		sqlite3_finalize(stmtUpdate);
	}
	else {
		std::cout << "IP is empty!" << std::endl;
		success = false; // IP为空
	}

	return success; // 返回操作是否成功
}


bool UserDB_SelectIp(std::string IP, ClientNode* Client) {

	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	bool result2 = false;
	//printf("IP1 =%s\n", IP.c_str());


	sql = "SELECT IP FROM BanIP WHERE IP = ? UNION SELECT Ban FROM User WHERE Uin = ? AND Ban = 1;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, IP.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW) {
			result2 = true;  // 查询有结果

			char ip[24] = { 0 };
			memcpy(ip, Client->Ip, 24);
			DisConnectUser(ip, Client->Uin); // 断开连接
			// printf("调试测试1\n");
		}
		else {
			result2 = false; // 查询没有结果
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	return result2;
}