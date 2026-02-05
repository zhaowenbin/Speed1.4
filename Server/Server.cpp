#define _WINSOCK_DEPRECATED_NO_WARNINGS

#include <unordered_map>
#include <stdio.h>
#include <malloc.h>
#include <process.h>
#include "Message.h"
#include "Map.h"
#include <thread>

#include "Item.h"
#include "Database.h"
#include <wincrypt.h>
#include <map>
#include <mutex>
#include <DbgHelp.h>
#include <time.h>
#include <iostream>
#include <filesystem> // C++17 文件系统支持
#include "Ranked.h"
#pragma comment(lib,"advapi32.lib")
#pragma comment (lib, "ws2_32.lib")

#pragma comment (lib,"HPSocket.lib")

#include "yaml-cpp/yaml.h"
#ifdef NDEBUG
#pragma comment (lib,"yaml-cpp.lib")
#else
#pragma comment (lib,"yaml-cppd.lib")
#endif
extern bool getall;
extern std::vector<DWORD> LoadedItemIDs1; //;
extern std::vector<DWORD> LoadedItemIDs2;
extern bool UserDB_SelectIp(std::string IP, ClientNode* Client);
extern bool UserDB_BanIp(std::string IP);
std::string IP;
USHORT TcpPort;
USHORT UdpPort;
std::string BindIP;
USHORT BindTcpPort;
USHORT BindUdpPort;
DWORD MyMainThreadId;
std::string QQServerIP;
USHORT QQServerTcpPort;
//extern std::vector<UINT> LoadedItemIDs;
extern std::string QQServerBindIP;
//extern std::string Alltalktext;
extern USHORT QQServerBindTcpPort;

//void StartQQServer(std::string IP, USHORT Port);

extern void StartQQServer();
//udp cs cmds
#define UDP_CMD_LOGIN_SERVER			0x01
#define UDP_CMD_P2P_GAME_DATA			0x02
#define UDP_CMD_SHOW_MY_IP_PORT			0x03
#define UDP_CMD_RECV_OTHER_IP_PORT	0x04
#define UDP_CMD_HEART_BEAT				0x05

//udp cc cmds
#define UDP_CMD_TEST_CONNECTION_NO_RECEIVE			0x20
#define UDP_CMD_TEST_CONNECTION_RECEIVED			0x21
#define UDP_CMD_UDP_BIDIRECTIONAL_OK				0x22
#define UDP_CMD_CLIENT_HELLO						0x25
#define UDP_CMD_CLIENT_P2P_DATA						0x26

#define UDP_CMD_TEST_NETSPEED						0x27
#define UDP_CMD_TEST_NETSPEED_REPLY					0x28


#include "sqlite/sqlite3.h"
extern sqlite3* PlayerDB;
//extern sqlite3* PlayerDB3;
//extern const char* UITitleDispInfo_ADText;
extern int begin_time;
extern int end_time;
extern void NotifyBroadcast19();
std::string UITitleDispInfo_ADText;
const char* mytext;
extern char registerflag;
extern char propflag;
extern std::map<long, ClientNode*> Clients;
extern void LoadAppellationConfig();
extern std::recursive_mutex Mutex;
extern void NotifyBroadcast17();
std::recursive_mutex ClientMutex;
std::string TransferModelStr;
char TransferModel = 0;//udp 0 tcp 1
extern int openhongbao;
extern int Prob;
extern int UpdateMoneyExp;
UINT SyncTime = 5000;
UINT DanceTime = 0;
UINT GameOverTime = 0;
UINT UnlockFPS = 0;
int StoneLvSeed[3] = { 80,60,30 };//默认概率
SUPERPROP SuperMoneyCard[3] = { {0,0} ,{0,0},{0,0} };
extern int LoadKartPhys();
//extern void PrintfKart127616();
extern void loadpz();
extern void LoadKartAltasList();
extern void LoadSkillStoneCfg();
extern void LoadNPCKartAIPhysParaInfo();
extern void OnlineTest();
extern void LoadTopList();
extern void UpdateTopList();
extern void LoadTopListDesc();
extern void LoadNPCListInfo();
extern void LoadKartSkill();
extern void LoadCommodityInfo();
extern void RankedMatchBeginTest();
extern void BorderMatchBeginTest();
extern void LoadSign3Cfg();
extern void LoadAuctionCfg();
extern void CheckAuctionTime();
extern void LoadRankedMatcMapCfg();
ClientNode* SystemClient;
ClientNode* SystemClient2;
ClientNode* SystemClient3;
ClientNode* SystemClient4;
ClientNode* SystemClient5;
std::recursive_mutex RelaxClientMutex;
extern std::map<long, ClientNode*> RelaxClients;

int Rankset[2] = { 1,0 };
int Borderset[2] = { 1,0 };
char rankstone = 1;
extern sqlite3* CdkDB;
SUPERPROP SuperProp[3] = { {18555,10} ,{19752,20},{19753,10} };
int rankset[5] = { 1,8,6,10000,10000 };//排位设置
int borderset[5] = { 1,10000,10000,10000 };//边境设置
int LuckyLimit = 3000;
extern void LoadMagicHouseExchangeShopCfg();
extern void LoadMagicHouseCfg();
extern void LoadMagicLampCfg();
int MagicLamp[2] = { 1,5000 };//小橘子点灯概率
int AllMapLimitTime = 0;
extern void LoadMiracleCfg();
ClientNode Sys = { 0 };
char CPT = 0;
char BorderTeam = 1;
ADVANCEDCFG* BorderAdvancedCfg = NULL;
ADVANCEDCFG* RankAdvancedCfg = NULL;
extern void AutoDeleteClient();
BYTE LoginKey[16] = { '\x11','\x11','\x22','\x33','\x44','\x55','\x66','\x77','\x88','\x99','\x00','\xaa','\xbb','\xcc','\xdd','\xee' };
std::mutex KeysMutex;
std::map<long, char*> Keys;//密钥集合
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif  // _WIND32


// 定义64位整形
#if defined(_WIN32) && !defined(CYGWIN)
typedef __int64 int64_t;
#else
typedef long long int64t;
#endif  // _WIN32


static void spdlog_init() {
	// 获取当前系统时间点
	auto now = std::chrono::system_clock::now();

	// 将时间点转换为tm结构
	auto in_time_t = std::chrono::system_clock::to_time_t(now);
	std::tm bt{};
#ifdef _WIN32
	localtime_s(&bt, &in_time_t); // 在Windows上使用
#else
	localtime_r(&in_time_t, &bt); // 在POSIX系统上使用
#endif
	// 使用ostringstream来格式化字符串
	std::ostringstream oss;

	// 使用put_time来格式化时间，生成文件名
	// 格式为 年年年年月月日日时时分分秒秒_log.txt
	oss << std::put_time(&bt, "Logs/%Y%m%d%H%M%S_log.txt");
	std::string sFileName = oss.str();

	// 创建目录（如果尚不存在）
	std::filesystem::create_directory("Logs");

	spdlog::drop_all();
	spdlog::init_thread_pool(8192, 4);//具有8k个项目和4个后台线程的队列。 这里你可以调整 线程列队

	auto myLogger = spdlog::basic_logger_mt<spdlog::async_factory>("SpeedServer_logger", sFileName);

	myLogger->set_pattern("[%Y-%m-%d %H:%M:%S.%e][%l]: %v"); // 非通过宏输出的日志%@输出为空
	myLogger->set_level(spdlog::level::info);

	spdlog::set_default_logger(myLogger);

	myLogger->info("[初始化日志库]");
	myLogger->flush();// 刷新，否则只有程序结束时才会把日志写入文件

}


// 获取系统的当前时间，单位微秒(us)
int64_t GetSysTimeMicros()
{
#ifdef _WIN32
	// 从1601年1月1日0:0:0:000到1970年1月1日0:0:0:000的时间(单位100ns)
#define EPOCHFILETIME   (116444736000000000UL)
	FILETIME ft;
	LARGE_INTEGER li;
	int64_t tt = 0;
	GetSystemTimeAsFileTime(&ft);
	li.LowPart = ft.dwLowDateTime;
	li.HighPart = ft.dwHighDateTime;
	// 从1970年1月1日0:0:0:000到现在的微秒数(UTC时间)
	tt = (li.QuadPart - EPOCHFILETIME) / 10;
	return tt;
#else
	timeval tv;
	gettimeofday(&tv, 0);
	return (int64_t)tv.tv_sec * 1000000 + (int64_t)tv.tv_usec;
#endif // _WIN32
	return 0;
}
void formatTimeStamp(long long microTimestamp, char* temp)
{
	std::time_t seconds_since_epoch = static_cast<time_t>(microTimestamp / 1000000);//将时长转换为秒
#if defined _MSC_VER && _MSC_VER >= 1400
	tm exact_time;
	localtime_s(&exact_time, &seconds_since_epoch);
	int tm_microsec = static_cast<int>(microTimestamp % 1000);
	int tm_millisec = static_cast<int>(microTimestamp / 1000 % 1000);
#elif defined __GNUC__
	tm exact_time;
	localtime_r(&seconds_since_epoch, &exact_time);
	int tm_microsec = static_cast<int>(microseconds_since_epoch % 1000);
	int tm_millisec = static_cast<int>(microseconds_since_epoch / 1000 % 1000);
#else
#error "Unknown compiler"
#endif


	snprintf(temp,
		27,
		"%04d%02d%02d",
		exact_time.tm_year + 1900,
		exact_time.tm_mon + 1,
		exact_time.tm_mday);

}


int GenerateMiniDump(PEXCEPTION_POINTERS pExceptionPointers)
{
	// 定义函数指针
	typedef BOOL(WINAPI* MiniDumpWriteDumpT)(
		HANDLE,
		DWORD,
		HANDLE,
		MINIDUMP_TYPE,
		PMINIDUMP_EXCEPTION_INFORMATION,
		PMINIDUMP_USER_STREAM_INFORMATION,
		PMINIDUMP_CALLBACK_INFORMATION
		);
	// 从 "DbgHelp.dll" 库中获取 "MiniDumpWriteDump" 函数
	MiniDumpWriteDumpT pfnMiniDumpWriteDump = NULL;
	HMODULE hDbgHelp = LoadLibrary(TEXT("DbgHelp.dll"));
	if (NULL == hDbgHelp)
	{
		return EXCEPTION_CONTINUE_EXECUTION;
	}
	pfnMiniDumpWriteDump = (MiniDumpWriteDumpT)GetProcAddress(hDbgHelp, "MiniDumpWriteDump");

	if (NULL == pfnMiniDumpWriteDump)
	{
		FreeLibrary(hDbgHelp);
		return EXCEPTION_CONTINUE_EXECUTION;
	}
	// 创建 dmp 文件件
	WCHAR szFileName[MAX_PATH] = { 0 };
	SYSTEMTIME stLocalTime;
	GetLocalTime(&stLocalTime);
	wsprintfW(szFileName, L"%s-%04d%02d%02d-%02d%02d%02d.dmp",
		L"DumpDemo_v1.0", stLocalTime.wYear, stLocalTime.wMonth, stLocalTime.wDay,
		stLocalTime.wHour, stLocalTime.wMinute, stLocalTime.wSecond);
	HANDLE hDumpFile = CreateFileW(szFileName, GENERIC_READ | GENERIC_WRITE,
		FILE_SHARE_WRITE | FILE_SHARE_READ, 0, CREATE_ALWAYS, 0, 0);
	if (INVALID_HANDLE_VALUE == hDumpFile)
	{
		FreeLibrary(hDbgHelp);
		return EXCEPTION_CONTINUE_EXECUTION;
	}
	// 写入 dmp 文件
	MINIDUMP_EXCEPTION_INFORMATION expParam;
	expParam.ThreadId = GetCurrentThreadId();
	expParam.ExceptionPointers = pExceptionPointers;
	expParam.ClientPointers = FALSE;
	pfnMiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(),
		hDumpFile, MiniDumpWithDataSegs, (pExceptionPointers ? &expParam : NULL), NULL, NULL);
	// 释放文件
	CloseHandle(hDumpFile);
	FreeLibrary(hDbgHelp);
	return EXCEPTION_EXECUTE_HANDLER;
}



LONG WINAPI ExceptionFilter(LPEXCEPTION_POINTERS lpExceptionInfo)
{
	// 这里做一些异常的过滤或提示
	if (IsDebuggerPresent())
	{
		return EXCEPTION_CONTINUE_SEARCH;
	}
	return GenerateMiniDump(lpExceptionInfo);
}

char* GetKey(long Uin)
{
	char* Key = NULL;
	std::lock_guard<std::mutex> lg(KeysMutex);
	auto iter = Keys.find(Uin);
	if (iter != Keys.end())
	{
		Key = iter->second;
	}
	return Key;
}
void gen_randomcdk(char* s, const int len) {
	static const char alphanum[] =
		"0123456789"
		"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"abcdefghijklmnopqrstuvwxyz";

	for (int i = 0; i < len; ++i) {
		s[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
	}

	s[len] = 0;
}

void Gen_CDK3()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	srand((unsigned)time(0) + GetSysTimeMicros());  // 产生随机种子
	char cdk2[41] = { 0 };
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
	for (int i = 0; i < 32; i++)
	{
		memset(cdk2, 0, 40);
		gen_randomcdk(cdk2, 40);
		sql = "INSERT INTO CdkInfo (KeyValue,KeyType) VALUES (?,0);";
		result = sqlite3_prepare_v2(CdkDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, cdk2, 40, SQLITE_TRANSIENT);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
}
void Gen_CDK2()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	srand((unsigned)time(0) + GetSysTimeMicros());  // 产生随机种子
	char cdk2[40] = { 0 };
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
	for (int i = 0; i < 300; i++)
	{
		memset(cdk2, 0, 39);
		gen_randomcdk(cdk2, 39);
		sql = "INSERT INTO CdkInfo (KeyValue,KeyType) VALUES (?,1);";
		result = sqlite3_prepare_v2(CdkDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, cdk2, 39, SQLITE_TRANSIENT);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(CdkDB, sql, NULL, NULL, NULL);
}
void Gen_CDK()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	srand((unsigned)time(0) + GetSysTimeMicros());  // 产生随机种子
	char cdk[36] = { 0 };
	sql = "BEGIN"; //开始事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	for (int i = 0; i < 100; i++) //更改注册CDK生成数量
	{
		memset(cdk, 0, 35);
		gen_randomcdk(cdk, 35);
		sql = "INSERT INTO Cdkey (Key) VALUES (?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, cdk, 35, SQLITE_TRANSIENT);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	sql = "COMMIT"; //提交事务
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
}

ClientNode* GetClient(long Uin)
{
	ClientNode* Client = NULL;
	std::lock_guard<std::recursive_mutex> lg(ClientMutex);
	auto iter = Clients.find(Uin);
	if (iter != Clients.end())
	{
		Client = iter->second;
	}
	return Client;


}


void LoadAdvcancedProp()
{
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Advanced\\BorderAdvanced.yml");
		YAML::Node AdvcancedCfg;
		size_t Num = Config.size();
		BorderAdvancedCfg = new ADVANCEDCFG;
		BorderAdvancedCfg->Size = Num;
		BorderAdvancedCfg->AdvancedProp = new ADVCANCEDPROP[Num];
		for (size_t i = 0; i < Num; i++)
		{
			AdvcancedCfg = Config[i];
			BorderAdvancedCfg->AdvancedProp[i].PropID = AdvcancedCfg["ItemId"].as<int>();
			BorderAdvancedCfg->AdvancedProp[i].Add = AdvcancedCfg["Add"].as<int>();
			AdvcancedCfg.reset();
		}
	}
	catch (const std::exception&)
	{
		printf("Load BorderAdvancedCfg Error!\n");
		return;
	}
	printf("Load BorderAdvancedCfg Success!\n");

	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Advanced\\RankedAdvanced.yml");
		YAML::Node AdvcancedCfg;
		size_t Num = Config.size();
		RankAdvancedCfg = new ADVANCEDCFG;
		RankAdvancedCfg->Size = Num;
		RankAdvancedCfg->AdvancedProp = new ADVCANCEDPROP[Num];
		for (size_t i = 0; i < Num; i++)
		{
			AdvcancedCfg = Config[i];
			RankAdvancedCfg->AdvancedProp[i].PropID = AdvcancedCfg["ItemId"].as<int>();
			RankAdvancedCfg->AdvancedProp[i].Add = AdvcancedCfg["Add"].as<int>();
			AdvcancedCfg.reset();
		}
	}
	catch (const std::exception&)
	{
		printf("Load RankAdvancedCfg Error!\n");
		return;
	}
	printf("Load RankAdvancedCfg Success!\n");
}

void Run2(void* param)
{
	char ch[4096];
	const char* str1;
	const char* str2;
	char* power = NULL;
	do
	{
		memset(ch, 0, 4096);
		fputs(">", stdout);
		fflush(stdout);
		fgets(ch, 4096, stdin);
		fflush(stdin);
		try
		{
			if (_stricmp(ch, "Room\n") == 0)
			{
				PrintRoom();
			}
			//else if (_stricmp(ch, "borderroom\n") == 0)
			//{
			//	PrintRoom(1);
			//}
			else if (_stricmp(ch, "sign on\n") == 0)
			{
				registerflag = 1;
				printf("已开启注册\n");
			}
			else if (_stricmp(ch, "sign off\n") == 0)
			{
				registerflag = 0;
				printf("已关闭注册\n");
			}
			else if (_stricmp(ch, "prop on\n") == 0)
			{
				propflag = 1;
				printf("已开启抽奖\n");
			}
			else if (_stricmp(ch, "prop off\n") == 0)
			{
				propflag = 0;
				printf("已关闭抽奖\n");
			}
			else if ((power = strstr(ch, "ssms:")) != NULL)
			{
				/*	power += 4;*/  //原数据
				power += 5;
				CPT = atoi(power);
				if (CPT >= 1)
				{
					printf("开启赛事模式\n");
				}
				else
				{
					printf("关闭赛事模式\n");
				}
			}
			else if ((power = strstr(ch, "allmaplimit:")) != NULL)
			{
				power += 12;
				AllMapLimitTime = atoi(power);
				printf("限制最短过线时间:%d秒\n", AllMapLimitTime / 1000);
			}
			else if ((power = strstr(ch, "rankstone:")) != NULL)
			{
				power += 10;
				rankstone = atoi(power);
				if (rankstone == 1)
				{
					str1 = "排位宝石开启";
				}
				else
				{
					str1 = "排位宝石关闭";
				}
				printf("%s\n", str1);
			}
			else if ((power = strstr(ch, "stone:")) != NULL)
			{
				power += 6;
				Prob = atoi(power);
				printf("重生宝石概率基数:%d\n", Prob);
			}
			else if ((power = strstr(ch, "stonelv:")) != NULL)
			{

				power += 8;
				StoneLvSeed[0] = atoi(power);
				power += 3;
				StoneLvSeed[1] = atoi(power);
				power += 3;
				StoneLvSeed[2] = atoi(power);
				printf("合成宝石概率:2级%d%% 3级:%d%% 4级:%d%%\n", StoneLvSeed[0], StoneLvSeed[1], StoneLvSeed[2]);
			}
			else if ((power = strstr(ch, "luckylimit:")) != NULL)
			{
				power += 11;
				LuckyLimit = atoi(power);
				printf("幸运抽奖保底值:%d\n", LuckyLimit);
			}
			else if ((power = strstr(ch, "rank:")) != NULL)
			{
				power += 5;
				Rankset[0] = atoi(power);
				power += 2;
				Rankset[1] = atoi(power);
				if (Rankset[0] == 1)
				{
					str1 = "排位开启";
				}
				else
				{
					str1 = "排位禁用 无法";
				}
				if (Rankset[1] == 0)
				{
					str2 = "匹配真人";
				}
				else
				{
					str2 = "匹配人机";
				}
				//printf("排位标志:%d %d\n", Rankset[0], Rankset[1]);
				printf("%s%s\n", str1, str2);
			}
			else if ((power = strstr(ch, "border:")) != NULL)
			{
				power += 7;
				Borderset[0] = atoi(power);
				power += 2;
				Borderset[1] = atoi(power);
				if (Borderset[0] == 1)
				{
					str1 = "边境开启";
				}
				else
				{
					str1 = "边境禁用 无法";
				}
				if (Borderset[1] == 0)
				{
					str2 = "匹配真人";
				}
				else
				{
					str2 = "匹配人机";
				}
				//printf("边境标志:%d %d\n", Borderset[0], Borderset[1]);
				printf("%s%s\n", str1, str2);
			}
			else if ((power = strstr(ch, "zspf:")) != NULL)
			{
				power += 5; // 跳过"zs:"
				char* numberString = strtok(power, " "); // 使用空格作为分隔符，将字符串分割成两部分
				if (!numberString)
				{
					printf("输入格式异常，请检查后重新输入！");
					return;
				}
				int targetUin = atoi(numberString); // 将字符串转换为整型

				// 初始化 Client 变量
				ClientNode* Client = (ClientNode*)malloc(sizeof(ClientNode));
				if (!Client)
				{
					printf("请检查后重新输入！");
					return;
				}


				Client->Uin = targetUin;

				PlayerDB_AddItemall(Client, targetUin, LoadedItemIDs1, 1, -1, false);
				printf("赠送成功!\n");
				free(Client);
				}


			else if ((power = strstr(ch, "zsc:")) != NULL)
			{
				power += 4; // 跳过"zsc:"
				char* numberString = strtok(power, " "); // 使用空格作为分隔符，将字符串分割成两部分
				if (!numberString)
				{
					printf("输入格式异常，请检查后重新输入！");
					return;
				}

				int targetUin = atoi(numberString); // 将字符串转换为整型

				// 初始化 Client 变量
				ClientNode* Client = (ClientNode*)malloc(sizeof(ClientNode));
				if (!Client)
				{
					printf("请检查后重新输入！");
					return;
				}


				Client->Uin = targetUin;

				PlayerDB_AddItemall(Client, targetUin, LoadedItemIDs2, 1, -1, false);
				printf("赠送成功!\n");
				free(Client);
				}
			
			else if ((power = strstr(ch, "rankset:")) != NULL)
			{
				power += 8;
				rankset[0] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				rankset[1] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				rankset[2] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				rankset[3] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				rankset[4] = atoi(power);
				printf("排位设置成功: 开关:%d 排名加分:%d,%d 经验:%d 点券:%d\n", rankset[0], rankset[1], rankset[2], rankset[3], rankset[4]);
			}
			else if ((power = strstr(ch, "timeset:")) != NULL) {
				char buffer[100];  // 用于临时存储重新输入的内容

				while (true) {
					power += 8;

					// 提取开始时间并转换为整数赋值给begin_time
					char* start_time_str = power;
					power = strstr(power, ",");

					if (power == NULL) {
						std::cout << "输入格式错误，请按照'timeset:开始时间,结束时间'的格式输入，且时间范围应为0 - 23（可将24视为0）。\n";
						// 重新获取输入
						std::cin.getline(buffer, sizeof(buffer));
						char* new_ch = buffer;
						power = strstr(new_ch, "timeset:");
						if (power == NULL) {
							continue;
						}
						continue;
					}

					*power = '\0';  // 截断字符串，以便将开始时间部分单独提取出来
					begin_time = atoi(start_time_str);
					power += 1;

					// 提取结束时间并转换为整数赋值给end_time
					char* end_time_str = power;
					power = strstr(power, ",");
					if (power != NULL) {
						*power = '\0';  // 截断字符串，以便将结束时间部分单独提取出来
					}
					end_time = atoi(end_time_str);

					// 这里可以添加对begin_time和end_time的范围验证，比如是否在0 - 23之间等，示例如下：
					if (begin_time < 0 || begin_time > 23 || end_time < 0 || end_time > 23) {
						if (begin_time == 24) begin_time = 0;
						if (end_time == 24) end_time = 0;

						if (begin_time < 0 || begin_time > 23 || end_time < 0 || end_time > 23) {
							std::cout << "输入的时间无效，请确保时间在0 - 23之间（可将24视为0）。\n";
							// 重新获取输入
							std::cin.getline(buffer, sizeof(buffer));
							char* new_ch = buffer;
							power = strstr(new_ch, "timeset:");
							if (power == NULL) {
								continue;
							}
							continue;
						}
					}

					if (begin_time == end_time) {
						std::cout << "开始时间不能等于结束时间，请重新输入。\n";
						// 重新获取输入
						std::cin.getline(buffer, sizeof(buffer));
						char* new_ch = buffer;
						power = strstr(new_ch, "timeset:");
						if (power == NULL) {
							continue;
						}
						continue;
					}

					if (begin_time > end_time) {
						if (begin_time == 24) begin_time = 0;
						if (end_time == 24) end_time = 0;

						if (begin_time > end_time) {
							std::cout << "开始时间不能大于结束时间，请重新输入。\n";
							// 重新获取输入
							std::cin.getline(buffer, sizeof(buffer));
							char* new_ch = buffer;
							power = strstr(new_ch, "timeset:");
							if (power == NULL) {
								continue;
							}
							continue;
						}
					}

					printf("时间设置成功: 开始时间:%d 结束时间:%d\n", begin_time, end_time);
					NotifyBroadcast19();
					break;
				}
			}
			else if ((power = strstr(ch, "borderset:")) != NULL)
			{
				power += 10;
				borderset[0] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				borderset[1] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				borderset[2] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				borderset[3] = atoi(power);
				printf("边境设置成功: 开关:%d 荣誉:%d 经验:%d 点券:%d\n", borderset[0], borderset[1], borderset[2], borderset[3]);
			}
			else if (_stricmp(ch, "gencdk2\n") == 0)
			{
				Gen_CDK2();
				printf("CDK一次性生成成功!\n");
			}
			else if (_stricmp(ch, "gencdk3\n") == 0)
			{
				Gen_CDK3();
				printf("CDK重复性生成成功!\n");
			}
			else if (_stricmp(ch, "gencdk\n") == 0)
			{
				Gen_CDK();
				printf("CDK口令注册生成成功!\n");
			}
			else if (_stricmp(ch, "openhb\n") == 0)
			{
				openhongbao = 0;

				printf("全员红包开启成功!\n");
			}
			else if (_stricmp(ch, "opengmhb\n") == 0)
			{
				openhongbao = 1;

				printf("GM红包开启成功!\n");
			}
			else if (_stricmp(ch, "fastup\n") == 0)
			{
				UpdateMoneyExp = 1;

				printf("快速升级开启成功!\n");
			}
			else if (_stricmp(ch, "fastdown\n") == 0)
			{
				UpdateMoneyExp = 0;

				printf("快速升级关闭成功!\n");
			}
			else if ((power = strstr(ch, "clear:")) != NULL)
			{
				power += 6;
				int Uin = atoi(power);
				int result;
				//printf("Uin = % d\n", Uin);
				result = ClearPlayerErrorData2(Uin);
				//printf("result = % d\n", result);
				if (result != 0)
				{
					printf("清理指定用户Item表成功!\n");
				}
				else
				{
					printf("清理指定用户Item表错误，请检查Uin是否正确!\n");
				}

			}
			else if ((power = strstr(ch, "ban:")) != NULL)
			{
				power += 4;
				std::string BanIp = power;

				//printf("BanIp=%s\n", BanIp.c_str());

				if (UserDB_BanIp(BanIp))
				{
					printf("已成功封禁该IP!\n");
				}
				else
				{
					printf("请检查该IP是否正确!\n");
				}



			}
			else if ((power = strstr(ch, "superprop:")) != NULL)
			{
				power += 10;
				SuperProp[0].ItemID = atoi(power);
				power = strstr(power, ",");
				power += 1;
				SuperProp[0].GetNum = atoi(power);
				power = strstr(power, ",");
				power += 1;
				SuperProp[1].ItemID = atoi(power);
				power = strstr(power, ",");
				power += 1;
				SuperProp[1].GetNum = atoi(power);
				power = strstr(power, ",");
				power += 1;
				SuperProp[2].ItemID = atoi(power);
				power = strstr(power, ",");
				power += 1;
				SuperProp[2].GetNum = atoi(power);
				printf("超级道具设置成功: Item:%d GetNum:%d Item:%d GetNum:%d Item:%d GetNum:%d\n", SuperProp[0].ItemID, SuperProp[0].GetNum, SuperProp[1].ItemID, SuperProp[1].GetNum, SuperProp[2].ItemID, SuperProp[2].GetNum);
			}
			else if ((power = std::strstr(ch, "song:")) != NULL) {
				
				if (power[5] == '1') {
					getall = 1;
					printf("开启注册送全车全皮肤\n");
					
					
				}
				else if (power[5] == '0') {
					getall = 0;
					printf("关闭注册送全车全皮肤\n");
				}
			}
			else if ((power = strstr(ch, "magiclamp:")) != NULL)
			{
				power += 10;
				MagicLamp[0] = atoi(power);
				power = strstr(power, ",");
				power += 1;
				MagicLamp[1] = atoi(power);
				printf("小橘子点灯概率:%d 最大幸运值:%d\n", MagicLamp[0], MagicLamp[1]);
			}
			else if (_stricmp(ch, "usr\n") == 0)
			{
				int num = Clients.size();
				printf("当前在线人数:%d\n", num);
				if (num > 0) {
					printf("在线玩家名称: ");
					auto it = Clients.begin();
					size_t count = 0;
					while (it != Clients.end()) {
						ClientNode* clientNode = it->second;
						if (count > 0) {
							printf(", ");
						}
						printf("%s", clientNode->NickName);
						++it;
						++count;
					}
					printf("\n");
				}
			}
			else if (_stricmp(ch, "test\n") == 0) {
				NotifyBroadcast17();
			}
			else if (power = strstr(ch, "cls"))
			{
				system("cls");
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN);
				printf("===============================================================================\n");
				printf("==                            公益服专用！                               ==\n");
				printf("===============================================================================\n");
				printf("==             同步超时时间:%d 跳舞时间:%d 结算时间:%d                ==\n", SyncTime, DanceTime, GameOverTime);
				printf("==                              当前模式:udp                                 ==\n");
				printf("===============================================================================\n");
				printf("==                            输入1获得帮助命令                              ==\n");
				printf("===============================================================================\n");
				printf("==                            输入2获得游戏玩法                              ==\n");
				printf("===============================================================================\n");
				printf("==                            输入3获得赛事玩法                              ==\n");
				printf("===============================================================================\n");
			}
			else if (power = strstr(ch, "1\n"))
			{
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
				printf("================================服务帮助================================================\n");
				printf("=     输入 usr 可查看在线人数，和在线玩家的名称                                        =\n");
				printf("=     sign on/off开启或关闭注册                                                        =\n");
				printf("=     prop on/off开启或关闭抽奖                                                        =\n");
				printf("=     stone:300 设置重生宝石发动基数                                                   =\n");
				printf("=     gencdk  生成注册专用CDK                                                          =\n");
				printf("=     gencdk2 生成一次性抽奖CDK（使用一次自动销毁）                                    =\n");
				printf("=     gencdk3 生成可重复抽奖CDK（每账号只能使用一次）                                  =\n");
				printf("=     allmaplimit:6000 设置全图限制最短过线时间s/秒                                    =\n");
				printf("=     rank:1,0 设置排位开启-排位是否人机（全局）                                       =\n");
				printf("=     border:1,0 设置边境开启-边境是否人机 （全局）                                    =\n");
				printf("=     rankstone:1 开启关闭排位宝石                                                     =\n");
				printf("=     stonelv:60,40,30 设置合成宝石概率                                                =\n");
				printf("=     luckylimit:  幸运抽奖保底值                                                      =\n");
				printf("=     magiclamp:  小橘子点灯概率 1,4999                                                =\n");
				printf("=     reload命令重新加载配置文件(无需关闭服务端)                                       =\n");
				printf("=     cls命令清除命令行                                                                =\n");
				printf("=     openhb（所有人均可使用口令红包）                                                 =\n");
				printf("=     opengmhb（只有GM才可以使用口令红包）                                             =\n");
				printf("=     fastup（点一下天天爱升级即可+2500000经验）                                       =\n");
				printf("=     fastdown 关闭快速升级                                                            =\n");
				printf("=     timeset:1,3  在1点到3点开启双倍边境荣誉    只支持整数                            =\n");
				printf("=     borderset:1,1000,1000,1000 设置边境开启-经验-荣誉-点券                           =\n");
				printf("=     song:1     开启注册送全车全皮                                                    =\n");
				printf("=     song:0     关闭注册送全车全皮                                                    =\n");
				printf("=     zspf:10001 即赠送用户10001全部的皮肤                                             =\n");
				printf("=     zsc:10001 即赠送用户10001全部的车                                                =\n");
				printf("=     ban:ip 封禁ip                                                                    =\n");
				printf("=     clear:Uin 清理指定Uin的背包                                                      =\n");
				printf("============================服务帮助====================================================\n");
			}
			else if (power = strstr(ch, "2\n"))
			{
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
				printf("============================游戏玩法帮助====================================\n");
				printf("=     房间内聊天窗口输入 map 地图ID 可以切换指定地图                     =\n");
				printf("=     佩戴菠萝糖三颗六级宝石(刷新频道)                                   =\n");
				printf("=     佩戴QQ糖开启单人边境和排位(刷新频道)  （单人）                     =\n");
				printf("=     佩戴奶糖两颗四级宝石(刷新频道)                                     =\n");
				printf("=     佩戴薄荷糖三颗四级宝石(刷新频道)                                   =\n");
				printf("=     佩戴太妃糖五颗六级级宝石(刷新频道)                                 =\n");
				printf("=     佩戴改装加装卡自动全车29进阶40(刷新频道)                           =\n");
				printf("=     GM权限需要在 UserAuthority文件 GetItemUins: 输入游戏Q即可          =\n");
				printf("=     免踢权限需要在 UserAuthority文件    NotKickUins:    输入游戏Q即可  =\n");
				printf("=     GM权限需要在   UserAuthority文件    GetItemUins:    输入游戏Q即可  =\n");
				printf("=     全服弹窗需要在 UserAuthority文件    PopMessageUins: 输入游戏Q即可  =\n");
				printf("=     排位荣耀背景   UserAuthority文件    YXBJ:           输入游戏Q即可  =\n");
				printf("============================游戏玩法帮助====================================\n");
			}
			else if (power = strstr(ch, "3\n"))
			{
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
				printf("======================================房间输入==========================================\n");
				printf("=     房间内聊天窗口输入‘开启比赛模式’ 开启比赛模式                                  =\n");
				printf("=     房间内聊天窗口输入‘关闭比赛模式’ 关闭比赛模式                                  =\n");
				printf("=     房间内聊天窗口输入‘开启观战’           开启ob模式                              =\n");
				printf("=     房间内聊天窗口输入‘关闭观战’           关闭ob模式                              =\n");
				printf("=     房间内聊天窗口输入【人数】即可查看服务器在线人数，和在线玩家名称                 =\n");
				printf("=     房间内聊天窗口输入【绑定qq加qq号】即可绑定qq获取头像                             =\n");
				printf("=     房间内聊天窗口输入【QQF ID  1   】踢出玩家并封号【管理员权限】                   =\n");
				printf("=     房间内聊天窗口输入【QQF ID  0   】解封账号【管理员权限】                         =\n");
				printf("=     房间内聊天窗口输入【密码 房间号 】即可查看指定房间密码                           =\n");
				printf("=     房间内聊天窗口输入【QQTT 玩家ID 】即可将玩家踢出服务器                           =\n");
				printf("=     房间内聊天窗口输入【维护 】(管理员) 踢出所有在线玩家                             =\n");
				printf("=     房间内聊天窗口输入【开启注册 】 即可开启注册                                     =\n");
				printf("=     房间内聊天窗口输入【关闭注册 】即可关闭注册                                      =\n");
				printf("=     房间内聊天窗口输入【开启抽奖 】即可开启抽奖                                      =\n");
				printf("=     房间内聊天窗口输入【关闭抽奖 】即可关闭抽奖                                      =\n");
				printf("=     房间内聊天窗口输入【开启单挑 】即可开启单挑                                      =\n");
				printf("=     房间内聊天窗口输入【开启四人竞赛模式 】即开启四人竞赛模式                        =\n");
				printf("=     房间内聊天窗口输入【开启六人竞赛模式 】即开启六人竞赛模式                        =\n");
				printf("=     房间内聊天窗口输入【关闭竞赛模式 】即关闭竞赛模式                                =\n");
				printf("=     房间内聊天窗口输入【获取所有车 】(管理员)即获取所有车                            =\n");
				printf("=     房间内聊天窗口输入【获取所有皮肤 】(管理员)即获取所有皮肤                        =\n");
				printf("=     房间内聊天窗口输入【赠送所有车和皮肤 10001 】(管理员)即赠送所有车                =\n");
				printf("=     房间内聊天窗口输入【赠送所有皮肤 10001 】(管理员)即赠送所有皮肤                  =\n");
				printf("=     房间内聊天窗口输入【开启随机赛车模式 】即开启随机赛车模式                        =\n");
				printf("=     房间内聊天窗口输入【关闭随机赛车模式 】即关闭随机赛车模式                        =\n");
				printf("=     房间内聊天窗口输入【gm 10001 2 】即为玩家Uin 10001开启gm权限 时间默认为1天       =\n");
				printf("=     房间内聊天窗口输入【gm 10001 1 1  years 】增加Uin10001的权限时间一年             =\n");
				printf("=     房间内聊天窗口输入【gm 10001 1 1  months/days/ 】增加Uin10001的权限时间一月/一天 =\n");
				printf("=     房间内聊天窗口输入【gm 10001 -1 1  months/days/ 】减少Uin10001权限时间一月/一天  =\n");
				printf("=     房间内聊天窗口输入【gm 10001 0】  取消Uin10001GM权限                             =\n");
				printf("=     房间内聊天窗口输入【查看gm时间】  gm玩家查看当前剩余时间                         =\n");
				printf("=     房间内聊天窗口输入【查看GM时间 10001】(管理员) 即可查看10001的gm剩余时间         =\n");
				printf("=     房间内聊天窗口输入【开启猜尾数】(房主) 即可开启猜尾数                            =\n");
				printf("=     房间内聊天窗口输入【单/双 数量】即可下注                                         =\n");
				printf("=     房间内聊天窗口输入【清除】         即可清除下注记录                              =\n");
				printf("======================================房间输入==========================================\n");
			}
			else if (power = strstr(ch, "reload\n"))
			{
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
				//加载配置到内存缓冲区 加速读 
				LoadMagicHouseExchangeShopCfg();
				LoadRegisterBoxCfg();  //注册 
				LoadAchieveInfo();   //成就
				loadpz();
				LoadAppellationConfig(); //称号
				LoadMapConfig();
				LoadItemConfig();
				
				InitDB();
				InitChatRoom();
				InitTaskInfo();
				////LoadKartPhys();//加载所有赛车性能到内存
				LoadKartAltasList();//加载车库配置到内存
				LoadMapPool();//加载地图池到内存
				LoadPetItem();//加载宠物到内存
				LoadTopList();//加载红人
				LoadTreasureBox();//加载宝箱
				LoadSkillStoneCfg();
				LoadNPCKartAIPhysParaInfo();
				LoadTopListDesc();
				LoadNPCListInfo();
				LoadKartSkill();
				LoadCommodityInfo();
				LoadMagicLampCfg();
				LoadMagicHouseCfg();
				LoadSign3Cfg(); //签到配置
				//LoadAdvcancedProp();
				LoadMiracleCfg();
				LoadAuctionCfg();
				LoadRankedMatcMapCfg();
				LoadRankedAdvancedConfig();
				LoadCarTreasure();
				LoadCommonBoxAwards();
				LoadKartConfig(NULL);
				LoadUserAuthorityConfig();//加载权限列表

				printf("重新加载宝箱配置---GM权限配置成功！\n");

			}
		}
		catch (...)
		{
			printf("请重新输入命令!\n");
		}
	} while (_stricmp(ch, "Exit\n") != 0);
	//fputs("Bye\n", stdout);
	return;
}

void Run3(void* param)
{
	while (1)
	{
		Sleep(5000);
		try {
			RankedMatchBeginTest();//每隔秒检查排位队列
		}
		catch (...)
		{
			printf("RankedMatchBeginTest Exception!\n");
		}
	}
	return;

}

void Run4(void* param)
{
	while (1)
	{
		Sleep(5000);
		try
		{
			BorderMatchBeginTest();//每隔秒检查边境队列
		}
		catch (...)
		{
			printf("BorderMatchBeginTest Exception!\n");
		}
	}
	return;
}

void Run5(void* param)
{
	char checktime = 0;
	while (1)
	{
		Sleep(60000);

		checktime += 1;
		try {
			if (checktime >= 6)
			{
				//每隔6分钟检查点
				checktime = 0;
				sqlite3_wal_checkpoint_v2(PlayerDB, NULL, SQLITE_CHECKPOINT_TRUNCATE, 0, 0);
			}
		}
		catch (...)
		{
			printf("sqlite3_wal_checkpoint_v2 Exception!\n");
		}
	}
	return;
}

void Run6(void* param)
{
	while (1)
	{//线程计算所有客户端在线时常 60秒检测一次
		Sleep(60000);
		try
		{
			OnlineTest();
		}
		catch (...)
		{
			printf("OnlineTest Exception!\n");
		}

	}
	return;
}
void Run7(void* param)
{
	while (1)
	{
		Sleep(60000);
		try
		{
			UpdateTopList();
		}
		catch (const std::exception &e)
		{
			std::cout << "UpdateTopList Exception!" << e.what() << std::endl;
		}
	}
	return;
}

void Run8(void* param)
{
	while (1)
	{
		Sleep(6000);
		try
		{
			AutoDeleteClient();
		}
		catch (...)
		{
			printf("AutoDeleteClient Exception!\n");
		}
	}
	return;
}
void Run10(void* param)
{
	while (1)
	{
		Sleep(10000);
		try
		{
			CheckAuctionTime();
		}
		catch (...)
		{
			printf("CheckAuctionTime Exception!\n");
		}
	}
	return;
}

//void Run11(void* param)
//{
//	//ClientNode* Client;
//	while (1)
//	{
//		Sleep(6000);
//		try
//		{
//			//ClientNode* Client;
//			checkAndUpdateGMIfExpired(Client);
//			printf("checkAndUpdateGMIfExpired success!\n");
//		}
//		catch (...)
//		{
//			printf("checkAndUpdateGMIfExpired Exception!\n");
//		}
//	}
//	return;
//}
void DeleteClientBySystem(ClientNode* Client)
{
	RequestCancelMatch(Client);
	LeaveOutdoor(Client);
	LeaveRoom(Client, 0);
	LeaveBorderRoom(Client, 0);
	if (Client->BufferPtr)
	{
		free((PVOID)Client->BufferPtr);
	}
	Client->IsLogin = FALSE;
	Client->BufferPtr = NULL;
	Client->deleteflag = 1;
	//printf("sqlite3:%d\n", Client->PlayerDB2);
	//sqlite3_close(Client->PlayerDB2);
}

void convertTimeStamp2TimeStr(time_t timeStamp, char* temp) {
	struct tm* timeinfo = nullptr;
	timeinfo = localtime(&timeStamp);
	snprintf(temp,
		27,
		"%04d%02d%02d",
		timeinfo->tm_year + 1900,
		timeinfo->tm_mon + 1,
		timeinfo->tm_mday);
}


class GameServer : public CTcpServerListener, public CUdpNodeListener
{
public:
	CTcpServerPtr TCP;
	CUdpNodePtr UDP;
	unsigned short CheckSum(const BYTE* pBuffer, int nBufLen)
	{
		if (NULL == pBuffer || nBufLen < 1)
		{
			return 0;
		}

		unsigned long nSum = 0;
		unsigned short* pData = (unsigned short*)pBuffer;

		int nLen = nBufLen / 2;
		int nMod = nBufLen % 2;

		for (int i = 0; i < nLen; i++)
		{
			nSum += pData[i];
		}

		unsigned short nShort = 0;

		if (1 == nMod)
		{
			nShort = (unsigned short)pBuffer[nBufLen - 1];
			nSum += nShort;
		}
		nSum = (nSum >> 16) + (nSum & 0xffff);
		nSum += (nSum >> 16);
		nShort = ~((unsigned short)nSum);
		return nShort;
	}

	void SendUdpData(LPCTSTR lpszRemoteAddress, USHORT usRemotePort, short Cmd, const BYTE* Data, int Len, ULONG Seq, SHORT DialogID, ULONG Uin)
	{
		int BufferLength = sizeof(TransferHead) + Len;
		BYTE* Buffer = (BYTE*)malloc(BufferLength);
		if (!Buffer)
		{
			return;
		}
		TransferHead* ProtocolHead = (TransferHead*)Buffer;
		ProtocolHead->TotalLength = htons(BufferLength);
		ProtocolHead->Ver = 0;
		ProtocolHead->Seq = htonl(Seq);
		ProtocolHead->DialogID = htons(DialogID);
		ProtocolHead->Uin = htonl(Uin);
		ProtocolHead->TransferCmd = htons(Cmd);
		ProtocolHead->CheckSum = 0;
		ProtocolHead->OptLength = (UCHAR)Len;
		memcpy(ProtocolHead + 1, Data, Len);
		ProtocolHead->CheckSum = htons(CheckSum(Buffer, BufferLength));

		UDP->Send(lpszRemoteAddress, usRemotePort, Buffer, BufferLength);
		free(Buffer);
		//printf("[UDP:Send]Cmd:%d\n", Cmd);
		fflush(stdout);
	}




	GameServer() :TCP(this), UDP(this)
	{
		try
		{

			YAML::Node config = YAML::LoadFile(".\\Config\\config.yml");

			YAML::Node Server = config["Server"];
			//SyncTime= config["SyncTime"].as<UINT>();
			DanceTime = config["DanceTime"].as<UINT>();
			GameOverTime = config["GameOverTime"].as<UINT>();
			UnlockFPS = config["UnLockFPS"].as<UINT>();
			IP = Server["IP"].as<std::string>();
			//IP = "26.186.41.246";
			TcpPort = Server["TcpPort"].as<USHORT>();
			UdpPort = Server["UdpPort"].as<USHORT>();
			//TcpPort = UdpPort = 27000;
			std::string Name = Server["Name"].as<std::string>();
			UITitleDispInfo_ADText = Server["Title"].as<std::string>();
			TransferModelStr = Server["Model"].as<std::string>();


			if (_stricmp(TransferModelStr.c_str(), "tcp") == 0)
			{
				TransferModel = 1;
			}

			InitDirServer(Name.c_str(), inet_addr(IP.c_str()), TcpPort, UdpPort); 

			YAML::Node Bind = Server["Bind"];
			BindIP = Bind["IP"].as<std::string>();
			BindTcpPort = Bind["TcpPort"].as<USHORT>();
			BindUdpPort = Bind["UdpPort"].as<USHORT>();


			Server = config["QQServer"];
			QQServerIP = Server["IP"].as<std::string>();
			QQServerTcpPort = Server["TcpPort"].as<USHORT>();

			Bind = Server["Bind"];
			QQServerBindIP = Bind["IP"].as<std::string>();
			QQServerBindTcpPort = Bind["TcpPort"].as<USHORT>();



		}
		catch (const std::exception&)
		{
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
			printf("加载配置文件出错\n");
			//exit(0);
		}

	}

	void Run()
	{
		//TCP传输优化
		//TCP->SetMaxConnectionCount(999);
		//TCP->SetAcceptSocketCount(999);
		TCP->SetWorkerThreadCount(200);//工作线程数量
		//Start开始之前设置参数才生效
		if (!TCP->Start(BindIP.c_str(), BindTcpPort))
		{
			//hpsocket.lib 接口
			SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
			printf("[TCP][GameServer]Start Failed\n");
			return;
		}

	}

private:
	virtual EnHandleResult OnPrepareListen(ITcpServer* pSender, SOCKET soListen)
	{
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN);
		printf("===============================================================================\n");
		printf("==                             公益服专用！                               ==\n");
		printf("===============================================================================\n");
		printf("==             同步超时时间:%d 跳舞时间:%d 结算时间:%d                ==\n", SyncTime, DanceTime, GameOverTime);
		printf("==                              当前模式:udp                                 ==\n");
		printf("===============================================================================\n");
		printf("==                            输入1获得帮助命令                              ==\n");
		printf("===============================================================================\n");
		printf("==                            输入2获得游戏玩法                              ==\n");
		printf("===============================================================================\n");
		printf("==                            输入3获得赛事玩法                              ==\n");
		printf("===============================================================================\n");
		if (TransferModel == 0)
		{
			printf("当前模式:udp\n");
		}
		else
		{
			//printf("当前模式:tcp\n");
		}
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_RED);
		fflush(stdout);
#ifdef ZingSpeed
		printf("---- Usage steps ----\n");
		printf("  1.Go to the game directory\n");
		printf("  2.Edit the DirSvrInfo1.ini file to look like this:\n");
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);
		printf("[ServerInfo1]\nIP=%s\nPorts=%d,%d,%d\nServerID=1\n\n", IP.c_str(), TcpPort, TcpPort, TcpPort);
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_RED);

		printf("  3.Edit the QQSvrInfo.ini file to look like this:\n");
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);
		printf("[ServerInfo1]\nIP=%s\nPorts=%d,%d,%d\n\n", QQServerIP.c_str(), QQServerTcpPort, QQServerTcpPort, QQServerTcpPort);
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN | FOREGROUND_RED);

		printf("  4.Replace ZingSpeedLauncher.exe file\n");
		printf("  5.Run ZingSpeedLauncher.exe to launch the game\n");
#else




#endif

		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
		//加载配置到内存缓冲区 加速读写
		LoadMagicHouseExchangeShopCfg();
		LoadAppellationConfig();//加载称号配置
		LoadRegisterBoxCfg();
		LoadAchieveInfo();
		loadpz();
		LoadMapConfig();
		LoadItemConfig();
		InitDB();
		InitChatRoom();
		InitTaskInfo();
		//LoadKartPhys();//加载所有赛车性能到内存
		LoadKartAltasList();//加载车库配置到内存
		LoadMapPool();//加载地图池到内存
		LoadPetItem();//加载宠物到内存
		LoadTopList();//加载红人
		LoadTreasureBox();//加载宝箱
		LoadSkillStoneCfg();
		LoadNPCKartAIPhysParaInfo();
		LoadTopListDesc();
		LoadNPCListInfo();
		LoadKartSkill();
		LoadCommodityInfo();
		LoadMagicLampCfg();
		LoadMagicHouseCfg();
		LoadSign3Cfg();
		LoadAdvcancedProp();
		LoadMiracleCfg();
		LoadAuctionCfg();
		LoadRankedMatcMapCfg();
		LoadRankedAdvancedConfig();
		LoadCarTreasure();
		LoadCommonBoxAwards();
		LoadKartConfig(NULL);
		LoadUserAuthorityConfig();

		return HR_OK;
	}

	virtual EnHandleResult OnAccept(ITcpServer* pSender, CONNID dwConnID, UINT_PTR soClient)
	{

		char ip[24] = { 0 };
		int iplen = 24;
		USHORT ipport = 0;
		pSender->GetRemoteAddress(dwConnID, ip, iplen, ipport);
		try {
			ClientNode* Client;
			Client = new ClientNode;
			memset(Client, 0, sizeof(ClientNode));
			Client->Server = pSender;
			Client->ConnID = dwConnID;
			Client->ChatRoomID = -1;
			memcpy(Client->Key, LoginKey, 16);
			//memcpy(Client->Key, "hi!!Fish!!gogogo", 16);
			memcpy(Client->Ip, ip, 24);

			pSender->SetConnectionExtra(dwConnID, Client);
		}
		catch (const std::exception &e)
		{ 
			std::cout<<"OnAccept Exceptoin!!!"<<e.what()<<std::endl;
			return HR_ERROR;
		}

		return HR_OK;//返回成功才执行 下面流程
	}

	virtual EnHandleResult OnHandShake(ITcpServer* pSender, CONNID dwConnID)
	{
		return HR_IGNORE;
	}
	//接收客户端信息
	virtual EnHandleResult OnReceive(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
	{
		if (iLength <= 0)
		{
			return HR_ERROR;
		}
		if (ntohl(*(u_long*)pData) <= 0)
		{
			return HR_ERROR;
		}
		BOOL result;
		//printf("[GameServer][ConnID:%d]OnReceive\n", dwConnID);
		ClientNode* Client = NULL;
		result = pSender->GetConnectionExtra(dwConnID, (PVOID*)&Client);

		long left;
		long need;
		const int MaxBuf = 8192;
		void* p;
		if (Client)
		{
			try {
				do
				{
					if (Client->BufferPtr)
					{
						if (Client->BufferOffset < sizeof(int))
						{
							//printf("Client->BufferOffset:%d\n", Client->BufferOffset);
							left = min(iLength, int(sizeof(int) - Client->BufferOffset));
							//printf("left:%d\n", left);
							memcpy((void*)(Client->BufferPtr + Client->BufferOffset), pData, left);
							Client->BufferOffset += left;
							if (Client->BufferOffset < sizeof(int))
							{
								break;
							}
							pData += left;
							iLength -= left;
						}
						need = ntohl(*(u_long*)Client->BufferPtr);
						left = need - Client->BufferOffset;
						if (need > Client->BufferSize)
						{
							if (need > 65535) //If the data packet sent by the client is too large, it will not be processed.
							{
								//客户端每次最多只能处理65535字节数据 超过需要分包
								//客户端包过大丢弃
								return HR_ERROR;
							}
							if (left > MaxBuf)
							{
								left = max(iLength, MaxBuf);
								Client->BufferSize = Client->BufferOffset + left;
							}
							else
							{
								Client->BufferSize = need;
							}
							p = realloc((void*)Client->BufferPtr, Client->BufferSize);
							if (!p)
							{
								//printf("内存不足\n");
								//TCP->Stop();
								return HR_ERROR;
							}
							Client->BufferPtr = (ULONG_PTR)p;
						}
						else if (need <= 0)
						{
							return HR_ERROR;
						}
						if (left >= 0)
						{
							left = min(iLength, left);
							memcpy((void*)(Client->BufferPtr + Client->BufferOffset), pData, left);
							Client->BufferOffset += left;
							if (Client->BufferOffset < need)
							{
								break;
							}
							OnFullReceive(Client, (BYTE*)Client->BufferPtr, need);
							pData += left;
							iLength -= left;
						}
						free((void*)Client->BufferPtr);
						Client->BufferPtr = 0;
						Client->BufferOffset = 0;
					}
					while (iLength > 0)
					{
						if (iLength < sizeof(int))
						{
							need = sizeof(int);
						}
						else
						{
							need = ntohl(*(u_long*)pData);
						}
						if (need > iLength)
						{
							if (need > MaxBuf)
							{
								Client->BufferSize = max(iLength, MaxBuf);
							}
							else
							{
								Client->BufferSize = need;
							}
							p = malloc(Client->BufferSize);
							if (!p)
							{
								//printf("内存不足\n");
								//TCP->Stop();
								return HR_ERROR;
							}
							Client->BufferPtr = (ULONG_PTR)p;
							memcpy((void*)Client->BufferPtr, pData, iLength);
							Client->BufferOffset = iLength;
							break;
						}
						else if (need <= 0)
						{
							return HR_ERROR;
						}
						else
						{
							OnFullReceive(Client, (BYTE*)pData, need);
							pData += need;
							iLength -= need;
						}
					}
				} while (false);
			}
			catch (const std::exception &e)
			{
				std::cerr << "OnReceive Exceptoin!!!" << e.what()<< std::endl;
				return HR_ERROR;
			}
		}
		return HR_OK;
	}
	virtual EnHandleResult OnSend(ITcpServer* pSender, CONNID dwConnID, const BYTE* pData, int iLength)
	{
		return HR_OK;
	}

	virtual EnHandleResult OnClose(ITcpServer* pSender, CONNID dwConnID, EnSocketOperation enOperation, int iErrorCode)
	{
		BOOL result;
		ClientNode* Client = NULL;
		result = pSender->GetConnectionExtra(dwConnID, (PVOID*)&Client);
		if (Client)
		{
			try {
				DeleteClientBySystem(Client);
				if (Client->Uin < 10000)
				{
					delete Client;
				}
			}
			catch (...)
			{
				printf("OnClose Exceptoin!!!\n");
				return HR_ERROR;
			}
		}
		return HR_OK;
	}

	virtual EnHandleResult OnShutdown(ITcpServer* pSender)
	{
		printf("[GameServer]Close\n");

		CloseDB();
		return HR_OK;
	}
private:
	virtual EnHandleResult OnPrepareListen(IUdpNode* pSender, SOCKET soListen)
	{
		//SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_GREEN);
		//printf("[UDP]Start Success\n");
		//fflush(stdout);
		//SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_RED);
		return HR_OK;
	}
	virtual EnHandleResult OnSend(IUdpNode* pSender, LPCTSTR lpszRemoteAddress, USHORT usRemotePort, const BYTE* pData, int iLength)
	{
		return HR_OK;
	}
	virtual EnHandleResult OnReceive(IUdpNode* pSender, LPCTSTR lpszRemoteAddress, USHORT usRemotePort, const BYTE* pData, int iLength)
	{

		if (TransferModel == 1)
		{
			return HR_OK;
		}

		TransferHead* ProtocolHead = (TransferHead*)pData;
		if (iLength < sizeof(TransferHead) && ntohs(ProtocolHead->TotalLength) > iLength)
		{
			return HR_OK;
		}
		ClientNode* Client = NULL;
		UINT Seq = ntohl(ProtocolHead->Seq);
		short DialogID = ntohs(ProtocolHead->DialogID);
		UINT Uin = ntohl(ProtocolHead->Uin);

		short TransferCmd = ntohs(ProtocolHead->TransferCmd);
		UCHAR OptLength = ProtocolHead->OptLength;

		//printf("[UDP:OnReceive]Uin:%d, TransferCmd:%d, OptLength:%d\n", Uin, TransferCmd, OptLength);

		size_t len = 0;
		BYTE* p = PBYTE(ProtocolHead + 1);
		UCHAR option[1024];

		int num = 0;
		switch (TransferCmd)
		{
		case UDP_CMD_LOGIN_SERVER:
		{

			//udp服务器登录命令
			in_addr LocalIP;
			LocalIP.S_un.S_addr = Read32(p);
			USHORT LocalPort = Read16(p);
#
			printf("lpszRemoteAddress:%s LocalIP:%s, LocalPort:%d\n", lpszRemoteAddress, inet_ntoa(LocalIP), LocalPort);
			p = option;

			Write32(p, inet_addr(lpszRemoteAddress));

			len = p - option;
			SendUdpData(lpszRemoteAddress, usRemotePort, UDP_CMD_LOGIN_SERVER, option, len, Seq, DialogID, Uin);



			break;
		}

		case UDP_CMD_P2P_GAME_DATA:
		{
			//UDP游戏数据 tcp传输
			Client = GetClient(Uin);
			if (!Client)
			{
				return HR_OK;
			}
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
				return HR_OK;
			}
			len = iLength - sizeof(TransferHead) - OptLength;
			/*printf("TransferCmd:%d iLength:%d\n ", TransferCmd, iLength);
			for (int i = 0; i < iLength; i++)
			{
				printf("%02x ", *(pData + i));
			}
			printf("\n");*/

			//BYTE* pDstInfo = p;
			//SHORT PlayerID = 0;
			//UINT DstUin = 0;
			BYTE* DataBuf = p + OptLength;
			/*while (OptLength >= 14)
			{

			// 一个人占6个字节
				PlayerID = Read16(pDstInfo);
				DstUin = Read32(pDstInfo);
				//printf("PlayerID:%d, PlayerUin:%d  ",  PlayerID, PlayerUin);
				//DWORD dwStart = GetTickCount(); //取windows启动到现在的流逝时间(毫秒)
				for (char i2 = 0; i2 < 6; i2++)
				{
					ClientNode* RoomClient = Clients[DstUin];
					if (RoomClient)
					{
						NotifyTranferByTCP(RoomClient, Uin, 0, Seq, DataBuf, len);
					}
				}

				//DWORD dwUsed = GetTickCount() - dwStart; //计算该函数所消耗的时间
				//printf("Clients Search lost:%d ms\n", dwUsed);
				OptLength -= 6;
			}*/
			//UINT Time = Read32(pDstInfo);
			//UINT Temp = Read32(pDstInfo);
			//printf("\n");
			for (char i2 = 0; i2 < 6; i2++)
			{
				ClientNode* RoomClient = Room->Player[i2];
				if (RoomClient && RoomClient != Client)
				{
					NotifyTranferByTCP(RoomClient, Uin, 0, Seq, DataBuf, len);
				}
			}
			break;
		}
		case UDP_CMD_SHOW_MY_IP_PORT:
		{
			short SrcPlayerID = Read16(p); //src player id
			UINT SrcUin = Read32(p); //src player uin
			in_addr LocalIP;
			LocalIP.S_un.S_addr = Read32(p);
			USHORT LocalPort = Read16(p);

			//printf("SrcPlayerID:%d, SrcUin:%d\n", SrcPlayerID, SrcUin);

			p = option;
			Write16(p, SrcPlayerID); //SrcPlayerID
			Write32(p, SrcUin); //SrcUin
			Write32(p, LocalIP.S_un.S_addr); //SrcOuterIP
			Write16(p, LocalPort); //SrcOuterPort
			Write32(p, inet_addr(lpszRemoteAddress)); //SrcInerIP
			Write16(p, usRemotePort); //SrcInnerPort


			len = p - option;
			SendUdpData(lpszRemoteAddress, usRemotePort, UDP_CMD_RECV_OTHER_IP_PORT, option, len, Seq, DialogID, Uin);
			break;
		}
		case UDP_CMD_HEART_BEAT:
		{
			//UDP心跳
			//p = option;
			//printf("TransferCmd:%d iLength:%d\n ", TransferCmd, iLength);
			len = iLength - sizeof(TransferHead);
			SendUdpData(lpszRemoteAddress, usRemotePort, UDP_CMD_HEART_BEAT, p, len, Seq, DialogID, Uin);
			break;
		}
		default:
			//printf("TransferCmd:%d iLength:%d\n ", TransferCmd , iLength);
			//len = iLength - sizeof(TransferHead);
			//SendUdpData(lpszRemoteAddress, usRemotePort, TransferCmd, p, len, Seq, DialogID, Uin);

			break;
		}




		return HR_OK;
	}
	virtual EnHandleResult OnError(IUdpNode* pSender, EnSocketOperation enOperation, int iErrorCode, LPCTSTR lpszRemoteAddress, USHORT usRemotePort, const BYTE* pBuffer, int iLength)
	{
		return HR_OK;
	}
	virtual EnHandleResult OnShutdown(IUdpNode* pSender)
	{
		return HR_OK;
	}

};
GameServer Server;
void DisConnectUser(char* dstip, UINT ConnIDUin)
{
	char ip[24] = { 0 };
	int iplen = 24;
	USHORT ipport = 0;
	ClientNode* Client = NULL;
	DWORD ConnIDCount = Server.TCP->GetConnectionCount();
	if (ConnIDCount != 0)
	{
		CONNID* ConnIDs = new CONNID[ConnIDCount];
		memset(ConnIDs, 0, sizeof(CONNID) * ConnIDCount);
		Server.TCP->GetAllConnectionIDs(ConnIDs, ConnIDCount);
		for (DWORD i = 0; i < ConnIDCount; i++)
		{
			Server.TCP->GetRemoteAddress(ConnIDs[i], ip, iplen, ipport);//比较ip
			if (strcmp(dstip, ip) == 0)
			{
				Server.TCP->GetConnectionExtra(ConnIDs[i], (PVOID*)&Client);
				if (Client)
				{
					if (Client->ConnIDUin == ConnIDUin)
					{
						Server.TCP->Disconnect(ConnIDs[i]);//删除对应ip对应Uin的连接
						//printf("Disconnect ConnID:%d ConnIDUin:%d\n", ConnIDs[i], ConnIDUin);
					}
					Client = NULL;
				}
			}
		}
		delete[] ConnIDs;
	}

}

BOOL WINAPI ConsoleHandler(DWORD signal) {
	if (signal == CTRL_CLOSE_EVENT) {//关闭控制台
		std::cout << "Console window is closing, perform cleanup here." << std::endl;
		// 在这里执行清理操作...
		// MessageBox(0, TEXT("onExitFunction 被调用"), TEXT("调试信息"), MB_ICONINFORMATION);
		// 等待清理操作完成...
		// Sleep(5000); // 假设我们需要5秒钟来清理

		auto& myLogger = spdlog::get("SpeedServer_logger");
		myLogger->flush();// 刷新，否则只有程序结束时才会把日志写入文件
		spdlog::drop_all();//销毁日志系统

		return TRUE;
	}
	return FALSE;
}

// 崩溃时的回调函数
LONG WINAPI UnhandledExceptionHandler(EXCEPTION_POINTERS* pExceptionInfo) {
	// 在这里执行崩溃前的清理工作
	// 例如：记录崩溃日志

	auto& myLogger = spdlog::get("SpeedServer_logger");
	myLogger->flush();// 刷新，否则只有程序结束时才会把日志写入文件
	spdlog::drop_all();//销毁日志系统

	std::cerr << "Fatal Error: Unhandled Exception!" << std::endl;

	// 这里可以添加更多的错误处理逻辑，比如保存崩溃信息到文件

	// 返回 EXCEPTION_EXECUTE_HANDLER 让程序终止
	//return EXCEPTION_EXECUTE_HANDLER;


	// 这里做一些异常的过滤或提示
	if (IsDebuggerPresent()) {
		return EXCEPTION_CONTINUE_SEARCH;
	}
	return GenerateMiniDump(pExceptionInfo);


}
DWORD WINAPI myThreadFunction(LPVOID lpParam) {
	DWORD currentThreadId = GetCurrentThreadId();
	if (currentThreadId == MyMainThreadId) {
		std::cout << "该函数在主线程中被调用" << std::endl;
	}
	else {
		std::cout << "该函数在多线程中被调用" << std::endl;
	}
	return 0;
}


int main()
{
	setvbuf(stdout, NULL, _IONBF, 0);
	setvbuf(stdin, NULL, _IONBF, 0);
	srand((unsigned)time(0) + GetSysTimeMicros());  // 产生随机种子  把0换成NULL也行

#ifdef ZingSpeed
	SetConsoleTitle(TEXT("ZingSpeedServer"));
#else
	SetConsoleTitle(TEXT("QQSpeedServer"));
#endif
	//设置控制台 用户关闭事件
	if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE)) {
		std::cerr << "ERROR: Could not set control handler." << std::endl;
		return 1;
	}
	// 设置未处理异常的处理函数
	SetUnhandledExceptionFilter(UnhandledExceptionHandler);



	//初始化日志系统
	spdlog_init();

	MyMainThreadId = GetCurrentThreadId();

	//添加日志输出
	auto ServerLogger = spdlog::get("SpeedServer_logger");//获取日志库实例
	ServerLogger->info("[启动飞车服务端]");//输出日志


	GameServer Server;

	Server.Run();
	SystemClient = new ClientNode;
	memset(SystemClient, 0, sizeof(ClientNode));
	memcpy(SystemClient->NickName, "系统消息", 8);

	SystemClient2 = new ClientNode;
	memset(SystemClient2, 0, sizeof(ClientNode));
	memcpy(SystemClient2->NickName, "系统消息", 8);

	//PrintfKart127616();
	_beginthread(Run2, NULL, NULL);
	_beginthread(Run3, NULL, NULL);
	_beginthread(Run4, NULL, NULL);
	_beginthread(Run5, NULL, NULL);
	_beginthread(Run6, NULL, NULL);
	_beginthread(Run7, NULL, NULL);
	_beginthread(Run8, NULL, NULL);
	_beginthread(Run10, NULL, NULL);
	//_beginthread(Run11, NULL, NULL);
	Sleep(INFINITE);

	/*realtimeThread.join();*/
	return 0;
}
