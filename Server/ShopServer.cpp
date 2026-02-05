#include "Message.h"
#include "Database.h"
#include "sqlite/sqlite3.h"
#include <string>
#include<unordered_map>
#include "yaml-cpp/yaml.h"
extern sqlite3* PlayerDB;
extern ClientNode* GetClient(long Uin);
extern ClientNode* GetRelaxClient(long Uin);
typedef struct PriceInfo
{
	int PriceIdx;
	int PriceValue;
	int BuyNum;
}PRICEINFO;
typedef struct CommodityInfo {
	UINT CommodityID;
	PRICEINFO* PriceInfo;
}COMMODITYINFO;

std::unordered_map<long, COMMODITYINFO*> CommodityInfos;//hashmap

void LoadCommodityInfo()
{
	try
	{
		YAML::Node Config = YAML::LoadFile(".\\Config\\Commodity.yml");
		size_t Num = Config.size();
		YAML::Node PriceConfig;
		for (size_t i = 0; i < Num; i++)
		{
			//printf("\n\n");
			COMMODITYINFO* CommodityInfo = new COMMODITYINFO;
			CommodityInfo->CommodityID = Config[i]["CommodityID"].as<int>();
			CommodityInfos[CommodityInfo->CommodityID] = CommodityInfo;
			//printf("CommodityID:%d\n", CommodityInfo->CommodityID);
			PriceConfig = Config[i]["Price"];
			size_t PriceNum = PriceConfig.size();
			PRICEINFO* PriceInfo = new PRICEINFO[4];
			memset(PriceInfo, 0, sizeof(PriceInfo) * 4);
			CommodityInfo->PriceInfo = PriceInfo;
			for (size_t j = 0; j < PriceNum; j++)
			{
				PriceInfo[j].PriceIdx = PriceConfig[j]["PriceIdx"].as<int>();
				PriceInfo[j].PriceValue = PriceConfig[j]["Value"].as<int>();
				PriceInfo[j].BuyNum = PriceConfig[j]["BuyNum"].as<int>();
				//	printf("PriceIdx:%d\n", PriceInfo[j].PriceIdx);
				//	printf("PriceValue:%d\n", PriceInfo[j].PriceValue);
					//printf("BuyNum:%d\n", PriceInfo[j].BuyNum);
			}
		}
	}
	catch (const std::exception&)
	{
		printf("Load CommodityInfo Error!\n");
		return;
	}
	printf("Load CommodityInfo Success!\n");
}

COMMODITYINFO* GetCommodityInfo(long CommodityID)
{
	COMMODITYINFO* CommodityInfo = NULL;
	auto iter = CommodityInfos.find(CommodityID);
	if (iter != CommodityInfos.end())
	{
		CommodityInfo = iter->second;
	}
	else
	{
	}
	return CommodityInfo;
}

void ResponseBuyCommodity(ClientNode* Client, UINT Uin, UINT Time, const char* Reason, int BuyCount, ShoppingCar* aShoppingCar);

extern void NotifyClientUpdateMoneyExp(ClientNode* Client);
void RequestBuyCommodity(ClientNode* Client, BYTE* Body, size_t BodyLen)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	std::string Reason = "";
	char buffer[16] = "";
	ItemInfo Items = { 0 };

	UINT Uin = Read32(Body);
	UINT Time = Read32(Body);

	//NickName[]
	Body += MaxNickName;


	int ReqBuySeq = Read32(Body);
	UINT DstUin = Read32(Body);
	UINT PlayerExp = Read32(Body);
	USHORT CommodityType = Read16(Body);
	int PayType = Read32(Body);
	//printf("PayType:%d\n", PayType);
	int BuyCount = Read32(Body);
	if (BuyCount == 0)
	{
		return;
	}
	Client = GetClient(Uin);
	if (!Client)
	{
		return;
	}

	sql = "SELECT SuperMoney,Money FROM BaseInfo  WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			Client->SuperMoney = sqlite3_column_int(stmt, 0);
			Client->Money = sqlite3_column_int(stmt, 1);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//printf("SuperMoney:%d\n", Client->SuperMoney);

	ShoppingCar* aShoppingCar = new ShoppingCar[1];
	if (!aShoppingCar)
	{
		return;
	}
	int PriceValue = 0;
	int BuyNum = 1;
	int RemainSuperMoney = -1;
	for (int i = 0; i < 1; i++)
	{ //ShoppingCar
		BYTE* pShoppingCar = Body;
		size_t len = Read16(pShoppingCar);

		aShoppingCar[i].CommodityID = Read32(pShoppingCar);
		aShoppingCar[i].PriceIdx = Read32(pShoppingCar);
		aShoppingCar[i].DiscountCardID = Read32(pShoppingCar);

		_itoa_s(aShoppingCar[i].CommodityID, buffer, 10);
		Reason = Reason + "CommodityID:" + buffer;
		_itoa_s(aShoppingCar[i].PriceIdx, buffer, 10);
		Reason = Reason + ", PriceIdx:" + buffer;
		_itoa_s(aShoppingCar[i].PriceIdx, buffer, 10);
		Reason = Reason + ", DiscountCardID:" + buffer;
		Reason += "\n";
		COMMODITYINFO* CommnodityInfo = GetCommodityInfo(aShoppingCar[i].CommodityID);
		if (CommnodityInfo)
		{
			PriceValue = CommnodityInfo->PriceInfo[aShoppingCar[i].PriceIdx].PriceValue;
			BuyNum = CommnodityInfo->PriceInfo[aShoppingCar[i].PriceIdx].BuyNum;
		}
		if (PriceValue < 0)
		{
			RemainSuperMoney = ((Client->SuperMoney) + PriceValue);
		}
		else
		{
			RemainSuperMoney = ((Client->SuperMoney) - PriceValue);
		}
		//printf("RemainSuperMoney:%d\n", RemainSuperMoney);
		if (RemainSuperMoney >= 0)
		{
			Reason += "/C03购买成功";
			Client->SuperMoney = RemainSuperMoney;
			NotifyClientUpdateMoneyExp(Client);
			sql = "UPDATE BaseInfo SET SuperMoney=? WHERE Uin=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Client->SuperMoney);
				sqlite3_bind_int(stmt, 2, Uin);
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			sql = "BEGIN"; //开始事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			Items.ItemNum = PlayerDB_AddItem(Client, Uin, aShoppingCar[i].CommodityID, BuyNum, 0, false);
			sql = "COMMIT"; //提交事务
			result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
			Items.ItemID = aShoppingCar[i].CommodityID;
			Items.ObtainTime = 0xFFFF;
			NotifyClientAddItem(Client, 1, &Items);
		}
		else
		{
			Reason += "/C03购买失败,点券不足!";
		}
		//Body += len;
	}

	//short AttachInfoLen = Read16(Body);
	//UINT OtherInfo = Read32(Body);
	//UINT FirstLoginTime = Read32(Body);
	//UINT BuyNum = Read32(Body);
	//UINT GuildID = Read32(Body);
	//int ReduceCouponsID = Read32(Body);


	ResponseBuyCommodity(Client, Uin, Time, Reason.c_str(), BuyCount, aShoppingCar);
	delete[] aShoppingCar;
	//NotifyClientUpdateMoney(Client);
}


void ResponseBuyCommodity(ClientNode* Client, UINT Uin, UINT Time, const char* Reason, int BuyCount, ShoppingCar* aShoppingCar)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;


	Write16(p, 0); //ResultID
	Write32(p, Uin); //Uin
	Write32(p, Time); //Time

	memset(p, 0, MaxNickName); //NickName[]
	p += MaxNickName;

	Write32(p, 0); //ReqBuySeq
	Write32(p, 0); //DstUin
	Write32(p, 0); //PlayerExp

	Write16(p, 0); //CommodityType
	Write32(p, 0); //PayType
	Write32(p, BuyCount); //BuyCount
	for (int i = 0; i < BuyCount; i++)
	{
		BYTE* pShoppingCar = p;
		Write16(pShoppingCar, 0); //len

		Write32(pShoppingCar, aShoppingCar[i].CommodityID); //CommodityID
		Write32(pShoppingCar, aShoppingCar[i].PriceIdx); //PriceIdx
		Write32(pShoppingCar, aShoppingCar[i].DiscountCardID); //DiscountCardID

		len = pShoppingCar - p;
		Set16(p, (WORD)len);
		p += len;
	}

	Write16(p, 0); //AttachInfoLen
	Write32(p, 0); //OtherInfo
	Write32(p, 0); //FirstLoginTime

	len = strlen(Reason);
	Write16(p, (WORD)len); //ReasonLen
	memcpy(p, Reason, len);
	p += len;

	Write16(p, 0); //QuerySigLen
	Write8(p, 0); //CommMbItem
	Write8(p, 0); //MbItemNum
	/*
m_stItem[].m_cMbItemId
m_stItem[].m_cUse
m_stItem[].m_wContentLen
	*/


	Write32(p, 0); //ReduceCouponsID

	{ //MoneyInfo
		BYTE* pMoneyInfo = p;
		Write16(pMoneyInfo, 0); //len

		Write32(pMoneyInfo, 0); //money
		Write32(pMoneyInfo, 0); //superMoney
		Write32(pMoneyInfo, 0); //coupons
		Write32(pMoneyInfo, 0); //luckMoney
		Write32(pMoneyInfo, 0); //qbqd

		len = pMoneyInfo - p;
		Set16(p, (WORD)len);
		p += len;
	}

	len = p - buf;
	SendToClient(Client, 20000, buf, len, -1, FE_SHOPSVRD, Client->ConnID, Response);

}
