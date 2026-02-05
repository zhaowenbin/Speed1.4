#include "Database.h"
#include "Item.h"
#include "Message.h"
#define MAX_UIN_COUNT 1000

extern BYTE shumiaoyunshu[100];
//extern BYTE chewangkaoyan[100];
extern BYTE baofengtiaozhan[2048] ;
extern BYTE taskaward[128];
//extern BYTE StartTimerChallenge[1024];
//extern BYTE StartTimerChallenge2[1024];
extern BYTE BorderOver[187];
extern BYTE RankedOver[402];
//extern BYTE jump24238[91];
//extern BYTE jump24255[91];
extern BYTE msg900[52];
std::string qqNumber;
sqlite3* UserDB;
sqlite3* PlayerDB;
sqlite3* PlayerDB3;
sqlite3* CdkDB;

void InitTaskInfo()
{
	//模拟封包 对照数据结构
	//暴风车队NPC可用自动跑老地图104-138
	//\x01\x6e\x00\x00\x00\x01\xcc\xd8\xc0\xef\xcb\xb9\xcc\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x77\x00\x00\x28\x3f\x00\x00\x2c\x79\x00\x00\x2c\x75\x00\x00\x2c\x78\x00\x00\x2c\x76\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x7a\x00\x00\x00\x00\x00\x00\x2c\x70\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x04\x00\x00\x27\x10\x00\x22\x00\x00\x00\x41\x00\x00\x00\x0f\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x00\x00\x00
	memcpy(baofengtiaozhan, "\x00\x00\xea\x60\x00\x00\x00\x49\x00\x00\x00\x79\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x9b\x28\x9c\x8c\x6b\x00\x02\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x01\x6e\x00\x00\x00\x01\xcc\xd8\xc0\xef\xcb\xb9\xcc\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x77\x00\x00\x28\x3f\x00\x00\x2c\x79\x00\x00\x2c\x75\x00\x00\x2c\x78\x00\x00\x2c\x76\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x7a\x00\x00\x00\x00\x00\x00\x2c\x70\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x08\x00\x00\x00\x00\x00\x00\x00\x04\x00\x00\x27\x10\x00\x22\x00\x00\x00\x41\x00\x00\x00\x0f\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x37\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x46\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x1f\x40\x00\x00\x03\xe7\x00\x00\x00\x14\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\x14\xff\xff\xff\xec\x00\x12\x00\x00\x00\x02\x00\x00\x13\x88\xff\xff\xff\xec\xff\xff\xff\x9c\x00\x00\x00\x00\x01\x6e\x00\x00\x00\x02\xbf\xad\xc0\xf2\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x22\x00\x00\x2c\x07\x00\x00\x28\x42\x00\x00\x2c\x09\x00\x00\x2c\x05\x00\x00\x2c\x08\x00\x00\x2c\x06\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x0a\x00\x00\x00\x00\x00\x00\x2c\x6b\x00\x00\x28\x7c\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x2b\xed\x00\x00\x00\x00\x00\x00\x00\x04\x00\x00\x27\x10\x00\x22\x00\x00\x00\x1e\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x28\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x37\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x3c\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x9c\x00\x22\x00\x00\x00\x50\x00\x00\x00\x19\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x9c\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x1f\x40\x00\x00\x00\xc8\x00\x00\x00\x01\x00\x12\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x12\x00\x00\x00\x01\x00\x00\x03\xe8\x00\x00\x00\x00\xff\xff\xfe\x0c\x00\x12\x00\x00\x00\x02\x00\x00\x00\x00\xff\xff\xfc\x19\xff\xff\xd8\xf1\x00\x00\x00\x00\x01\x6e\x00\x00\x00\x03\xbc\xd3\xce\xc4\xcb\xb9\xc0\xfb\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x0d\x00\x00\x27\x8c\x00\x00\x2c\x0f\x00\x00\x2c\x0b\x00\x00\x2c\x0e\x00\x00\x2c\x0c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x10\x00\x00\x00\x00\x00\x00\x2b\x8b\x00\x00\x28\x7e\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x03\x00\x00\x29\x89\x00\x00\x00\x05\x00\x00\x27\x10\x00\x22\x00\x00\x00\x28\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x01\x2c\x00\x22\x00\x00\x00\x28\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x01\x2c\x00\x00\x00\x00\x00\x22\x00\x00\x00\x50\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x02\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x38\x00\x22\x00\x00\x00\x50\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x38\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x1f\x40\x00\x00\x03\x20\x00\x00\x00\x32\x00\x12\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x00\x00\x12\x00\x00\x00\x01\x00\x00\x13\x88\x00\x00\x00\xc8\xff\xff\xff\x38\x00\x12\x00\x00\x00\x02\x00\x00\x00\x00\xff\xff\xff\xce\xff\xfe\x79\x61\x00\x00\x00\x00\x01\x6e\x00\x00\x00\x04\xd2\xc1\xc1\xab\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x22\x00\x00\x2c\x13\x00\x00\x27\x77\x00\x00\x27\x36\x00\x00\x2c\x11\x00\x00\x2c\x14\x00\x00\x2c\x12\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x15\x00\x00\x00\x00\x00\x00\x2b\xe6\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x29\xb8\x00\x00\x28\xbc\x00\x00\x00\x05\x00\x00\x27\x10\x00\x22\x00\x00\x00\x28\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\xc8\x00\x22\x00\x00\x00\x0f\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x22\x00\x00\x00\x19\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x02\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x38\x00\x22\x00\x00\x00\x32\x00\x00\x00\x14\x00\x00\x00\x0a\x00\x00\x00\x03\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x38\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x27\x0f\x00\x00\x03\xe7\x00\x12\x00\x00\x00\x01\x00\x00\x0f\xa0\x00\x00\x00\x64\xff\xff\xfe\x0c\x00\x12\x00\x00\x00\x02\x00\x00\x00\x00\xff\xff\xfc\x19\xff\xfe\x79\x61\x00\x00\x00\x00\x01\x6e\x00\x00\x00\x05\xb6\xf7\xd7\xf4\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xb1\xa9\xb7\xe7\xcc\xec\xca\xb9\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x46\x00\x00\x27\x26\x00\x00\x2c\x9d\x00\x00\x28\x53\x00\x00\x00\x00\x00\x00\x2c\x9b\x00\x00\x2c\x9e\x00\x00\x2c\x9c\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2c\x9f\x00\x00\x00\x00\x00\x00\x2b\xe5\x00\x00\x27\x2d\x00\x00\x27\x75\x00\x00\x27\x73\x00\x00\x28\x75\x00\x00\x27\x97\x00\x00\x00\x0a\x00\x00\x27\x10\x00\x22\x00\x00\x00\x28\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x22\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x01\x86\x9f\x00\x00\x00\x32\x00\x22\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x32\x00\x00\x00\x00\x00\x22\x00\x00\x00\x0c\x00\x00\x00\x02\x00\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\x38\x00\x22\x00\x00\x00\x12\x00\x00\x00\x05\x00\x00\x00\x0a\x00\x00\x00\x05\x00\x00\x00\x05\x00\x00\x00\x01\xff\xff\xff\x38\xff\xfe\x79\x61\x04\x00\x12\x00\x00\x00\x08\x00\x00\x00\x00\x00\x0f\x42\x36\x00\x00\x27\x0f\x00\x12\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x27\x0f\x00\x00\x03\xe7\x00\x12\x00\x00\x00\x01\x00\x00\x03\xe8\x00\x00\x00\x64\xff\xff\xff\x9c\x00\x12\x00\x00\x00\x02\x00\x00\x01\xf4\xff\xff\xff\xb0\xff\xff\xd8\xf1\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0b\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 1928);
	memcpy(shumiaoyunshu, "\x00\x00\xea\x60\x00\x00\x00\x6e\x00\x00\x00\xc7\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\xdf\x20\xd2\xed\xf9\x00\x02\x00\x02\xbf\x20\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 98);
	//memcpy(chewangkaoyan, "\x00\x00\xea\x60\x00\x00\x00\x48\x00\x00\x00\x71\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x76\x7a\x7b\x38\xf9\x00\x03\x00\x00\xd6\xd8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00",98);
	memcpy(taskaward, "\x00\x00\x27\x11\x00\x13\x00\x00\x00\x46\x01\x00\x00\x00\x00\x00\x00\x00\x0d\x00\x00\x00\x00\x00\x00\x73\x33\x00\x5b\x00\x00\x01\x90\x00\x00\xcd\x69\x00\x00\x00\x00\x00\x0F\xFF\xFF\x00\x00\x64\x00\xFF\xFF\xFF\xFF\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\xfc\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 127);
//	memcpy(StartTimerChallenge, "\x00\x00\x1f\x40\x00\x00\x01\x58\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x06\xe0\x68\x45\xe0\x16\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\xff\xff\xff\xff\x00\x01\x00\x0b\x00\x00\x27\x11\x00\x00\x68\x2e\x00\x00\x00\x00\x00\x32\x00\x00\x00\x01\x64\x69\xa9\xa7\x04\x00\x89\x03\x25\x01\x01\x64\x69\xa9\xa7\x22\x22\x5a\xbe\x01\x01\x91\x8f\x12\xa1\x16\x72\x36\xcb\xae\x15\x41\x6b\x67\x98\x20\x42\xe4\x91\xe9\x21\xe8\xe8\x62\x58\x85\x00\x00\x00\x00\x04\xff\xff\x00\x00\x00\xc8\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x7c\xbf\xf1\x01\x00\x1d\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x05\xbe\xaa\xaa\xe3\xcb\x3a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x0b\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x37\x00\x00\x02\x00\x19\x00\x00\x05\x00\x00\x02\x58\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x0b\xb8\x00\x19\x00\x00\x05\x00\x00\x01\x2c\xff\xff\xff\xff\x00\x00\x00\x00\x00\x00\x03\xe8\x00\x00\x03\xe8\x00\x3b\x00\x01\x02\x00\x19\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x32\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x00\x00\x00\x1d\x00\x01\x06\x00\x00\x00\x00\x00\x00\x9c\x40\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x27\x10\x00\x00\x00\x00\x00\x0a\x00\x00\x01\x00\x05\x00\x02\x00\x00\x00\x00\x80\x00\x00\x00\x00\x00\x00", 589);
	
	//memcpy(jump24238, "\x00\x00\x27\x11\x00\x00\x00\x03\x00\x00\x00\x31\x00\x00\x00\x03\x00\x00\x27\x10\x00\x00\x79\x00\x00\x00\x00\x0a\x00\x00\x00\x0a\x00\x00\x00\x01\x00\x31\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x10\x02\x4a\x00\x00\x00\x01\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x61\x6c", 91);
	
//	memcpy(StartTimerChallenge2, "\x00\x00\x1f\x40\x00\x00\x01\xaf\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x39\x52\xf3\x7d\xac\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\xa1\x08\x00\x01\x00\x0b\x00\x00\x27\x11\x00\x00\x68\x2e\x00\x00\x00\x01\x0a\x32\x00\x00\x00\x00\x64\x72\x23\xfd\x65\x02\x30\x02\x2e\x01\x01\x64\x72\x23\xfd\x12\x8c\x17\x3e\x01\x01\x70\x4e\x24\xae\x45\xd2\xb2\xfa\x36\x7b\x4b\xe7\xe1\x03\x1e\xa8\x8e\xa1\xa6\x39\xfe\x08\xb3\x92\xe3\x00\x00\x00\x00\x04\xff\xff\x00\x00\x00\xc8\x00\x00\x00\xc8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x14\xaf\x5d\x01\x00\x35\x00\x00\x27\x11\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x01\x03\x00\x08\x00\xcc\x00\xcc\x00\x01\x00\x08\x00\xcf\x00\xcf\x00\x01\x00\x08\x00\xd2\x00\xd2\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x0a\xaa\x1d\xb2\x76\x6c\x86\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x2e\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\xcb\x00\x20\x00\x00\x00\x01\x00\x16\x00\x00\x27\x11\x00\x00\x00\x03\x00\x00\x00\x0d\x00\x00\x00\x00\x00\x00\x00\x10\x00\x00\x00\x03\x00\x00\x27\x11\x00\x01\x00\x00\x00\x01\x03\x00\x08\x00\xcc\x00\x00\x00\x00\x00\x08\x00\xcf\x00\x00\x00\x00\x00\x08\x00\xd2\x00\x00\x00\x00\x00\x02\x00\x84\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\xc1\xd2\xd1\xe6\xb7\xc9\xd0\xd0\x00\x42\xc1\xf7\xbb\xf0\xc1\xfa\xbe\xa7\xb8\xb3\xd3\xe8\xc8\xfc\xb3\xb5\xb7\xc9\xd0\xd0\xb5\xc4\xc4\xdc\xc1\xa6\xa3\xac\xb3\xd6\xd0\xf8\xca\xb1\xbc\xe4\x35\xc3\xeb\xa3\xac\xc0\xe4\xc8\xb4\xca\xb1\xbc\xe4\x31\x35\xc3\xeb\xa3\xac\xca\xb9\xd3\xc3\xb4\xce\xca\xfd\x31\xb4\xce\x01\x00\x00\x00\x00\x00\x00\x00\x09\x00\x00\x00\x00\x00\x00\x00\x00\x13\x88\x00\x00\x00\x01\x63\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x37\x00\x00\x02\x00\x19\x00\x00\x05\x00\x00\x02\x58\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x0b\xb8\x00\x19\x00\x00\x05\x00\x00\x01\x2c\xff\xff\xff\xff\x00\x00\x00\x00\x00\x00\x03\xe8\x00\x00\x03\xe8\x00\x3b\x00\x01\x02\x00\x19\x00\x00\x05\x00\x00\x00\x00\x00\x00\x00\x32\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x00\x00\x00\x1d\x00\x01\x06\x00\x00\x00\x00\x00\x00\x9c\x40\xff\xff\xff\xff\xff\xff\xff\xff\x00\x00\x27\x10\x00\x00\x00\x00\x00\x0a\x00\x00\x01\x00\x05\x00\x02\x00\x00\x00\x07\xe0\x00\x00\x00\x00\x00\x00", 816);
	//4级烈焰飞行 
	//技能时长00 00 1b 58 或者00 00 13 88 后面是冷却00 00 27 10 技能次数03

	//memcpy(jump24255, "\x00\x00\x00\x03\x00\x00\x00\x77\x00\xFF\xFF\xFF\x00\x01\x0f\xe3\x00\x01\x0f\xe3\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x08\x00\x00\x00\x00\x00\x00\x61\x6c", 91);

	memcpy(BorderOver, "\x00\xb1\x00\x00\x27\x11\x00\x02\xa2\x93\x00\x00\x00\x01\x00\x00\x00\x00\x00\x03\x02\x64\x00\x00\x01\xf4\x00\x00\x26\x56\x00\x00\x00\x64\x00\x00\x3d\x36\x00\x00\x00\x64\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x06\x00\x00\x00\x0f\x00\x00\x00\x06\x00\x00\x00\x00\x00\x00\x00\x0f\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x20\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x30\x17\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x01\x01\x0f\xa0\x00\x00\x06\x00\x00\x01\x01\x00\x00\x00\x00\x00\x00\x00\x42\x68\x00\x04\x00\x00\x00\x00", 187);
	memcpy(RankedOver, "\x01\x01\x79\x00\x00\x27\x11\x00\x01\xac\x54\x00\x00\x00\x00\x00\x00\x01\x90\x00\x01\x01\x70\x00\x00\x00\x9c\x00\x03\x14\x17\x02\x00\x00\x00\x05\x00\x00\x00\x07\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x90\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x26\x00\x00\x0b\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\xbb\x00\x16\x00\x00\x00\x16\x00\x00\x00\x04\x00\x00\x00\x13\x00\x00\x00\x28\x00\x00\x00\xa9\x00\x16\x00\x00\x00\x16\x00\x00\x00\x04\x00\x00\x00\x1d\x00\x00\x00\x28\x00\x00\x00\xb3\x00\x24\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x68\x00\x00\x00\x04\x00\x00\x00\x01\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x0a\x00\x00\x00\x17\x00\x00\x00\x04\x00\x00\x00\x06\x00\x00\x00\x26\x00\x00\x01\x2c\x00\x00\x00\x05\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\xff\xff\xff\xff\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x20\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x30\x17\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x04\x00\x01\x01\x00\x00\x00\x06\x00\x00\x01\x01\x00\x00\x00\x00\x00\x00\x00\x00\x00\x59\xd8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00", 402);
	memcpy(msg900, (BYTE*)"\x00\x00\x00\x00\x27\x11\x29\xc4\xe3\xb5\xc4\xd3\xc3\xbb\xa7\xd2\xd1\xbe\xad\xd4\xda\xc1\xed\xd2\xbb\xb8\xf6\xc9\xe8\xb1\xb8\xb5\xc7\xc2\xbc\x2c\xc4\xfa\xb1\xbb\xc6\xc8\xcf\xc2\xcf\xdf\xa3\xa1\x00\x00\x00\x00", 52);
	
}

void InitDB()  //12-15
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	char* zErrMsg;
	sqlite3_config(SQLITE_CONFIG_MULTITHREAD);
	sqlite3_initialize();

	//打开数据库
	sqlite3_open_v2("User.db", &UserDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX|SQLITE_OPEN_PRIVATECACHE, NULL);
	sqlite3_open_v2("Player.db", &PlayerDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE |  SQLITE_OPEN_FULLMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
	sqlite3_open_v2("CDK.db", &CdkDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);

	result = sqlite3_exec(PlayerDB, "PRAGMA journal_mode=WAL;", NULL, 0, &zErrMsg);
	
	if (result == SQLITE_OK)
	{
			result = sqlite3_exec(PlayerDB, "PRAGMA wal_autocheckpoint=1300;", NULL, 0, &zErrMsg);
			//printf("Sql WAL Success!\n");
	}
	result = sqlite3_exec(PlayerDB, "PRAGMA synchronous=0;", NULL, 0, &zErrMsg);
	result = sqlite3_exec(PlayerDB, "PRAGMA cache_size=10000;", NULL, 0, &zErrMsg);
	result = sqlite3_exec(PlayerDB, "PRAGMA temp_store=2;", NULL, 0, &zErrMsg);
	sqlite3_wal_checkpoint_v2(PlayerDB, NULL, SQLITE_CHECKPOINT_TRUNCATE,0,0);

	sqlite3_open_v2("Player.db", &PlayerDB3, SQLITE_OPEN_READWRITE | SQLITE_OPEN_NOMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
	sqlite3_exec(PlayerDB3, "PRAGMA synchronous=0;", NULL, 0, NULL);
	sqlite3_exec(PlayerDB3, "PRAGMA cache_size=10000;", NULL, 0, NULL);
	sqlite3_exec(PlayerDB3, "PRAGMA temp_store=2;", NULL, 0, NULL);
	

}
//void InitDB() {
//	sqlite3* UserDB;
//	sqlite3* PlayerDB;
//	sqlite3* CdkDB;
//	sqlite3* PlayerDB3;
//	char* zErrMsg;
//	int result;
//
//	sqlite3_config(SQLITE_CONFIG_MULTITHREAD);
//	sqlite3_initialize();
//
//	result = sqlite3_open_v2("User.db", &UserDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
//
//	result = sqlite3_open_v2("Player.db", &PlayerDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
//
//	result = sqlite3_exec(PlayerDB, "PRAGMA journal_mode=WAL;", NULL, 0, &zErrMsg);
//	if (result == SQLITE_OK) {
//		result = sqlite3_exec(PlayerDB, "PRAGMA wal_autocheckpoint=300;", NULL, 0, &zErrMsg);
//	}
//	result = sqlite3_exec(PlayerDB, "PRAGMA synchronous=NORMAL;", NULL, 0, &zErrMsg);
//	result = sqlite3_exec(PlayerDB, "PRAGMA cache_size=10000;", NULL, 0, &zErrMsg);
//	result = sqlite3_exec(PlayerDB, "PRAGMA temp_store=2;", NULL, 0, &zErrMsg);
//	sqlite3_wal_checkpoint_v2(PlayerDB, NULL, SQLITE_CHECKPOINT_TRUNCATE, 0, 0);
//
//	result = sqlite3_open_v2("Player.db", &PlayerDB3, SQLITE_OPEN_READWRITE | SQLITE_OPEN_NOMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
//	result = sqlite3_exec(PlayerDB3, "PRAGMA synchronous=NORMAL;", NULL, 0, NULL);
//	result = sqlite3_exec(PlayerDB3, "PRAGMA cache_size=10000;", NULL, 0, NULL);
//	result = sqlite3_exec(PlayerDB3, "PRAGMA temp_store=2;", NULL, 0, NULL);
//
//	result = sqlite3_open_v2("CDK.db", &CdkDB, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX | SQLITE_OPEN_PRIVATECACHE, NULL);
//}
void CloseDB()
{
	const char* sql = NULL;
	int result;

	sql = "VACUUM";
	result = sqlite3_exec(PlayerDB, sql, NULL, NULL, NULL);
	sqlite3_close(PlayerDB);

	sql = "VACUUM";
	result = sqlite3_exec(UserDB, sql, NULL, NULL, NULL);
	sqlite3_close(UserDB);
	sqlite3_close(CdkDB);
	sqlite3_close(PlayerDB3);
	sqlite3_shutdown();
}


BOOL UserDB_Register(const char* Username, const char* Password)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	sql = "INSERT INTO User (Name, Password) VALUES(?, ?);";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, Username, strlen(Username), SQLITE_TRANSIENT);
		sqlite3_bind_blob(stmt, 2, Password, strlen(Password), SQLITE_TRANSIENT);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	return result == SQLITE_DONE;
}

void UserDB_ban(UINT Uin)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE User SET ban = 1 WHERE Uin=?;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin - 10000);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}

DWORD UserDB_GetUin(const char* ip, const char* Username, const char* Pwd)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int uin = 0;
	char isBan = 0;
	sql = "SELECT 1 FROM User  WHERE Name=? and ban = 1 ;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, Username, strlen(Username), SQLITE_TRANSIENT);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			isBan = 1;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (isBan)
	{
		return 0xFFFFFFFF;
	}
	else
	{
		sql = "SELECT Uin,Password  FROM User  WHERE Name=?;";
		result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, Username, strlen(Username), SQLITE_TRANSIENT);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW)
			{
				uin = sqlite3_column_int(stmt, 0);
				uin += 10000; //必须大于10000,否则会出问题
				char* pwd = (char*)sqlite3_column_blob(stmt, 1);
				if (strcmp(pwd, Pwd) != 0)
				{
					uin = 0;
				}
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}

	if (uin > 10000)
	{
		sql = "UPDATE User SET IP = ?  WHERE Uin = ?;";
		result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_text(stmt, 1, ip, strlen(ip), SQLITE_TRANSIENT);
			sqlite3_bind_int(stmt, 2, uin - 10000);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	return uin;
}

BOOL UserDB_CmpPassword(DWORD Uin, const char* Password)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	BOOL ret = FALSE;

	sql = "SELECT Password  FROM User  WHERE Uin=?;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin - 10000);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			char* pwd = (char*)sqlite3_column_blob(stmt, 0);
			if (strcmp(pwd, Password) == 0)
			{
				ret = TRUE;
			}
		}
		else
		{
			//未注册
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	return ret;
}

//封禁账号
void UserDB_BanAccount(DWORD Uin, int banTime)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE User SET Ban = ? WHERE Uin=?;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, banTime);
		sqlite3_bind_int(stmt, 2, Uin - 10000);
		sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}
//检查账号是否被封号
int UserDB_CheckBan(const char* Username)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int IsBan = 0;

	sql = "SELECT Ban  FROM User  WHERE Name=?;";
	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, Username, strlen(Username), SQLITE_TRANSIENT);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			IsBan = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	return IsBan;
}

//添加车辆到playerDB文件里
int PlayerDB_AddItem(ClientNode *Client,DWORD Uin, DWORD ItemID, DWORD ItemNum, int AvailPeriod, bool Status)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	int validity = 0;
	/*int count = 0;*/
	BOOL isExist = TRUE;
	char ItemType = 0;
	//先查询是否有这个物品
	
	sql = "SELECT ItemNum,AvailPeriod FROM Item  WHERE Uin=? AND ItemID=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, ItemID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			count= sqlite3_column_int(stmt, 0);
			validity = sqlite3_column_int(stmt, 1); //现有期限
			//printf("Itemcount:%d \n", count);
		}
		else
		{
			isExist = FALSE;
			//count = 0;//如果没有任何一条记录
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	//printf("ItemNum+count:%d \n", ItemNum + count);
	if (isExist)
	{
		//该玩家有这个装备，进行更新操作
	     if (validity > 0) //该物品目前还是期限类型（赛车、宠物、衣服等，但还不是永久）
			{
				if (AvailPeriod == -1) //玩家中到永久，则更新为永久
				{
					sql = "UPDATE Item SET AvailPeriod = -1  WHERE Uin=? AND ItemID=?;";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, Uin);
						sqlite3_bind_int(stmt, 2, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
				else if (AvailPeriod > 0) //还是中到天数，则延长期限
				{
					sql = "UPDATE Item SET AvailPeriod = AvailPeriod + ?  WHERE Uin=? AND ItemID=?;";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, AvailPeriod);
						sqlite3_bind_int(stmt, 2, Uin);
						sqlite3_bind_int(stmt, 3, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
			}
		 else if (validity == 0)//该物品是数量类型，则更新数量
			{
				sql = "UPDATE Item SET ItemNum = ItemNum + ?  WHERE Uin=? AND ItemID=?;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, ItemNum);
					sqlite3_bind_int(stmt, 2, Uin);
					sqlite3_bind_int(stmt, 3, ItemID);
					result = sqlite3_step(stmt);
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
			}
		//当validity为负数时(-1)，则表示已有永久，无需任何操作

		
	}
	else
	{
		if (GetItemType(ItemID) == EAIT_CAR)
		{
			ItemType = 1;
			//注意这里先查询一下有就不加不然重复加会出bug
			int ID = 0;
			sql = "SELECT 1 FROM KartStoneGroove  WHERE Uin=? AND KartID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, ItemID);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					ID = 1;
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			if (ID == 0)//不存在重复的宝石ID号 才加宝石和改装信息
			{
				sql = "INSERT INTO KartStoneGroove (Uin,KartID) VALUES (?,?);";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Uin);
					sqlite3_bind_int(stmt, 2, ItemID);
					result = sqlite3_step(stmt);
				}
				sqlite3_finalize(stmt);
				stmt = NULL;

				//获取最新ID号 同步获取 
				sql = "SELECT ID FROM KartStoneGroove ORDER BY ID DESC LIMIT 1;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Uin);
					sqlite3_bind_int(stmt, 2, ItemID);
					result = sqlite3_step(stmt);
					if (result == SQLITE_ROW)
					{
						ID = sqlite3_column_int(stmt, 0);
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
				//分配5个宝石槽  3园 2三角
				for (int StoneGrooveID = 1; StoneGrooveID <= 3; StoneGrooveID++)
				{
					sql = "INSERT INTO KartStone (ID,StoneGrooveID,StoneUseOccaType) VALUES (?,?,?);";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, ID);
						sqlite3_bind_int(stmt, 2, StoneGrooveID);
						sqlite3_bind_int(stmt, 3, 0); //圆形
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
				for (int StoneGrooveID = 4; StoneGrooveID <= 5; StoneGrooveID++)
				{
					sql = "INSERT INTO KartStone (ID,StoneGrooveID,StoneUseOccaType) VALUES (?,?,?);";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, ID);
						sqlite3_bind_int(stmt, 2, StoneGrooveID);
						sqlite3_bind_int(stmt, 3, 1); //三角形
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
				NotifyUpdateKartSkillStoneInfo(Client, ItemID);
			}
			//先查询是否改装信息
			sql = "SELECT 1 FROM KartRefit WHERE Uin=? AND KartID=?;";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, ItemID);
				result = sqlite3_step(stmt);
				if (result == SQLITE_ROW)
				{
					ID = 1;
				}
				else
				{
					ID = 0;//如果没有任何一条记录
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			//改装信息
			//printf("ID：%d\n", ID);
			if (ID == 0)
			{
			//	printf("ID：%d\n", ID);
				sql = "INSERT INTO KartRefit(Uin,KartID) VALUES (?,?);";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Uin);
					sqlite3_bind_int(stmt, 2, ItemID);
					result = sqlite3_step(stmt);
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
			}
		}
		//没有执行插入操作
		sql = "INSERT INTO Item (Uin,ItemID,ItemNum,AvailPeriod,Status,ItemType) VALUES (?,?,?,?,?,?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);
			sqlite3_bind_int(stmt, 3, ItemNum);
			sqlite3_bind_int(stmt, 4, AvailPeriod);
			sqlite3_bind_int(stmt, 5, Status);
			sqlite3_bind_int(stmt, 6, ItemType);
			result = sqlite3_step(stmt);
			if (result == SQLITE_DONE) {
				// 在此处添加事务提交
				sqlite3_exec(PlayerDB, "COMMIT", 0, 0, 0);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	
	return ItemNum + count;
}

DWORD PlayerDB_GetMapRecord(DWORD Uin, int MapID, ClientNode* Client)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	
	
	int ret = -1;
	sql = "SELECT Record  FROM MapRecord  WHERE Uin=? AND MapID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, MapID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			ret = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
	return ret;
}

bool PlayerDB_SetMapRecord(DWORD Uin, int MapID, DWORD Record,ClientNode *Client)
{
	bool NewRecord = true;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	
	

	sql = "SELECT Record  FROM MapRecord  WHERE Uin=? AND MapID=?;";
	result = sqlite3_prepare_v2(Client->PlayerDB2, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, MapID);
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			if ((DWORD)sqlite3_column_int(stmt, 0) < Record)
			{
				NewRecord = false;
			}
			else
			{
				sqlite3_finalize(stmt);
				stmt = NULL;
				sql = "UPDATE MapRecord SET Record=?  WHERE Uin=? AND MapID=?;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Record);
					sqlite3_bind_int(stmt, 2, Uin);
					sqlite3_bind_int(stmt, 3, MapID);
					result = sqlite3_step(stmt);
				}
			}
		}
		else
		{
			sqlite3_finalize(stmt);
			stmt = NULL;
			sql = "INSERT INTO MapRecord (Uin, MapID, Record) VALUES(?, ?, ?);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, MapID);
				sqlite3_bind_int(stmt, 3, Record);
				result = sqlite3_step(stmt);
			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	
	return NewRecord;
}

void InsertBattleRecord(PlayerRaceInfo* ArrPlayerRaceInfo, UINT Mapid, UINT GameMode)
{
	UINT recordid = 0;
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "INSERT INTO BattleRecord(mapid,datetime,gamemode) VALUES (?,?,?);";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Mapid);
		sqlite3_bind_int(stmt, 2, (DWORD)time(nullptr));
		sqlite3_bind_int(stmt, 3, GameMode);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//获取最新ID号 同步获取 
	sql = "SELECT recordid FROM BattleRecord ORDER BY recordid DESC LIMIT 1;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		result = sqlite3_step(stmt);
		if (result == SQLITE_ROW)
		{
			recordid = sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	for (int i = 0; i < 6; i++)
	{
		if (ArrPlayerRaceInfo[i].Uin > 10000 && ArrPlayerRaceInfo[i].Uin != -1) {
			sql = "INSERT INTO BattleDetails(recordid,uin,mapid,ranking,gamemode,kartid,time,speed,collision,nitrogen,drift,Smallspray,twinjet,Airspray,Groundspraying,RankGradeLevel) VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, recordid);
				sqlite3_bind_int(stmt, 2, ArrPlayerRaceInfo[i].Uin);
				sqlite3_bind_int(stmt, 3, Mapid);
				sqlite3_bind_int(stmt, 4, ArrPlayerRaceInfo[i].FinishTime == -1 ? -1 : i + 1);
				sqlite3_bind_int(stmt, 5, GameMode);
				sqlite3_bind_int(stmt, 6, ArrPlayerRaceInfo[i].kartid);
				sqlite3_bind_int(stmt, 7, ArrPlayerRaceInfo[i].FinishTime);
				sqlite3_bind_int(stmt, 8, ArrPlayerRaceInfo[i].HighestSpeed);
				sqlite3_bind_int(stmt, 9, ArrPlayerRaceInfo[i].CollisionCount);
				sqlite3_bind_int(stmt, 10, ArrPlayerRaceInfo[i].N2OGatherCount);
				sqlite3_bind_int(stmt, 11, ArrPlayerRaceInfo[i].DriftCount);
				sqlite3_bind_int(stmt, 12, ArrPlayerRaceInfo[i].SmallJetCount);
				sqlite3_bind_int(stmt, 13, ArrPlayerRaceInfo[i].DoubleJetCount);
				sqlite3_bind_int(stmt, 14, ArrPlayerRaceInfo[i].FlyJetCount);
				sqlite3_bind_int(stmt, 15, ArrPlayerRaceInfo[i].FallJetCount);
				sqlite3_bind_int(stmt, 16, ArrPlayerRaceInfo[i].RankGradeLevel);
				
				result = sqlite3_step(stmt);
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
		}
	}
}

void PlayerDB_AddMagicCupTempBox(ClientNode* Client, DWORD Uin, DWORD ItemID, DWORD ItemNum, int AvailPeriod, int ItemType)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	BOOL isExist = FALSE;
	//先查询是否有这个物品

	sql = "SELECT ItemNum FROM MagicCupTempBox  WHERE Uin=? AND ItemID=?;";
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
		//有进行更新操作
		sql = "UPDATE MagicCupTempBox SET ItemNum=?  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, ItemNum + count);
			sqlite3_bind_int(stmt, 2, Uin);
			sqlite3_bind_int(stmt, 3, ItemID);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	else
	{
		//没有执行插入操作
		sql = "INSERT INTO MagicCupTempBox (Uin,ItemID,ItemNum,AvailPeriod,ItemType) VALUES (?,?,?,?,?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);
			sqlite3_bind_int(stmt, 3, ItemNum);
			sqlite3_bind_int(stmt, 4, AvailPeriod);
			sqlite3_bind_int(stmt, 5, ItemType);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
}

int PlayerDB_GetItemNum(DWORD Uin, DWORD ItemID)
{

	sqlite3_stmt* stmt = NULL;
	int ItemNum = 0;

	if (sqlite3_prepare_v2(PlayerDB, "SELECT ItemNum FROM Item WHERE Uin=? AND ItemID=? And AvailPeriod=0 ;", -1, &stmt, NULL) == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, ItemID);

		if (sqlite3_step(stmt) == SQLITE_ROW)
		{
			ItemNum = sqlite3_column_int(stmt, 0);
			// Row && ItemNum = 0
			if (ItemNum == 0)
				PlayerDB_DeleteItem(Uin, ItemID);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	return ItemNum;
}
BOOL PlayerDB_DeleteItem(DWORD Uin, int ItemID)
{
	if (ItemID == 10020)
	{
		return FALSE;
	}

	sqlite3_stmt* stmt = NULL;
	BOOL result = FALSE;
	sqlite3_exec(PlayerDB, "BEGIN", NULL, NULL, NULL);


	if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM Item  WHERE  Uin=? AND ItemID = ?;", -1, &stmt, NULL) == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Uin);
		sqlite3_bind_int(stmt, 2, ItemID);

		if (sqlite3_step(stmt) == SQLITE_DONE)
		{
			result = TRUE;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	if (result == TRUE && GetItemType(ItemID) == EAIT_CAR) {
		//删除改装信息
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM KartRefit  WHERE  Uin=? AND KartID = ?;", -1, &stmt, NULL) == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);

			if (sqlite3_step(stmt) == SQLITE_DONE)
			{
				result = TRUE;
			}
		}
		//删除宝石信息
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM KartStoneGroove  WHERE  Uin=? AND KartID = ?;", -1, &stmt, NULL) == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);

			if (sqlite3_step(stmt) == SQLITE_DONE)
			{
				result = TRUE;
			}
		}
		if (sqlite3_prepare_v2(PlayerDB, "DELETE FROM KartStone  WHERE ID in(select id from  KartStoneGroove where uin = ? and kartid =?);", -1, &stmt, NULL) == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);

			if (sqlite3_step(stmt) == SQLITE_DONE)
			{
				result = TRUE;
			}
		}
	}
	sqlite3_exec(PlayerDB, "COMMIT", NULL, NULL, NULL);
	return result;
}

void PlayerDB_Reduce(UINT Uin, UINT ItemID, int Num)
{
	UINT ItemNum = PlayerDB_GetItemNum(Uin, ItemID);
	if (ItemNum == Num) {
		PlayerDB_DeleteItem(Uin, ItemID);
		return;
	}
	sqlite3_stmt* stmt = NULL;
	sqlite3_exec(PlayerDB, "BEGIN", NULL, NULL, NULL);


	if (sqlite3_prepare_v2(PlayerDB, "UPDATE Item SET ItemNum=ItemNum-? WHERE Uin = ? AND ItemID = ?;", -1, &stmt, NULL) == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Num);
		sqlite3_bind_int(stmt, 2, Uin);
		sqlite3_bind_int(stmt, 3, ItemID);
		sqlite3_step(stmt);
	}
	sqlite3_exec(PlayerDB, "COMMIT", NULL, NULL, NULL);
	sqlite3_finalize(stmt);
	stmt = NULL;
}

int PlayerDB_SelectComItemTableNum(ClientNode* Client) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "SELECT count(*) FROM RetComItemTable WHERE UIN=? And OpNum >0;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			return sqlite3_column_int(stmt, 0);
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}
void PlayerDB_SelectComItemTable(ClientNode* Client, BYTE*& pData, double& intValue) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int count = 0;
	sql = "SELECT ItemId,OpNum,Aviable FROM RetComItemTable WHERE UIN=? And OpNum >0;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	bool first = false;
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);

		while (sqlite3_step(stmt) == SQLITE_ROW) {
			count++;
			if (first == false) {
				first = true;


				Write8(pData, 246);//F6
				intValue = 1;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 253); //FD
				Write32(pData, 0x00000051);
				Write8(pData, 250);//FA
				Write8(pData, 6);//len
				memcpy(pData, "itemID", 6);
				pData += 6;
				Write8(pData, 246);//F6
				intValue = sqlite3_column_int(stmt, 0);
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 7);//len
				memcpy(pData, "bOpType", 7);
				pData += 7;
				Write8(pData, 246);//F6
				intValue = 0;
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 8);//len
				memcpy(pData, "iAviable", 8);
				pData += 8;
				Write8(pData, 246);//F6
				intValue = sqlite3_column_int(stmt, 2);
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 250);//FA
				Write8(pData, 5);//len
				memcpy(pData, "OpNum", 5);
				pData += 5;
				Write8(pData, 246);//F6
				intValue = sqlite3_column_int(stmt, 1);
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);  // 移动到下一个数据的位置

				Write8(pData, 251);  // FB
				Write8(pData, 4);  // Param_fb=4
				Write8(pData, 246); // F6
				intValue = 1; // Param_f6=0.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

			}
			else {
				Write8(pData, 246);  // F6
				intValue = count;  // Param_f6=2.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

				Write8(pData, 253); // FD
				Write32(pData, 0x00000037);  // Param_fd=00000037

				Write8(pData, 251);  // FB
				Write8(pData, 17);  // Param_fb=17
				Write8(pData, 246); // F6
				intValue = sqlite3_column_int(stmt, 0); // Param_f6=115165.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

				Write8(pData, 251);  // FB
				Write8(pData, 18);  // Param_fb=18
				Write8(pData, 246); // F6
				intValue = 0.0; // Param_f6=0.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

				Write8(pData, 251);  // FB
				Write8(pData, 19);  // Param_fb=19
				Write8(pData, 246); // F6
				intValue = sqlite3_column_int(stmt, 2); // Param_f6=720.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

				Write8(pData, 251);  // FB
				Write8(pData, 20);  // Param_fb=20
				Write8(pData, 246); // F6
				intValue = sqlite3_column_int(stmt, 1); // Param_f6=1.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

				Write8(pData, 251);  // FB
				Write8(pData, 4);  // Param_fb=4
				Write8(pData, 246); // F6
				intValue = 1; // Param_f6=0.0
				std::memcpy(pData, &intValue, sizeof(double));
				pData += sizeof(double);

			}
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
}
//void PlayerDB_AddComItemTable(ClientNode* Client, UINT ItemId, int Aviable, int num)
//{
//	if (num == 0) {
//		PlayerDB_AddItem(Client,Client->Uin, ItemId, 1, 0, false);
//		return;
//	}
//	const char* sql = NULL;
//	sqlite3_stmt* stmt = NULL;
//	int result;
//	bool has = false;
//	sql = "SELECT UIN FROM RetComItemTable WHERE UIN=? And ItemId = ? And Aviable = ?;";
//	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//	if (result == SQLITE_OK)
//	{
//		sqlite3_bind_int(stmt, 1, Client->Uin);
//		sqlite3_bind_int(stmt, 2, ItemId);
//		sqlite3_bind_int(stmt, 3, Aviable);
//		if (sqlite3_step(stmt) == SQLITE_ROW) {
//			has = true;
//		}
//	}
//	sqlite3_finalize(stmt);
//	stmt = NULL;
//
//	if (has == false) {
//		sql = "INSERT INTO RetComItemTable(Uin,ItemId,Aviable) VALUES(?,?,?);";
//		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//		if (result == SQLITE_OK) {
//			sqlite3_bind_int(stmt, 1, Client->Uin);
//			sqlite3_bind_int(stmt, 2, ItemId);
//			sqlite3_bind_int(stmt, 3, Aviable);
//			result = sqlite3_step(stmt);
//		}
//		sqlite3_finalize(stmt);
//		stmt = NULL;
//	}
//	else {
//		sql = "UPDATE RetComItemTable Set OpNum = OpNum+1 WHERE UIN=? And ItemId = ? And Aviable = ?  ";
//		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
//		if (result == SQLITE_OK) {
//			sqlite3_bind_int(stmt, 1, Client->Uin);
//			sqlite3_bind_int(stmt, 2, ItemId);
//			sqlite3_bind_int(stmt, 3, Aviable);
//			result = sqlite3_step(stmt);
//		}
//		sqlite3_finalize(stmt);
//		stmt = NULL;
//	}
//
//
//}
void PlayerDB_SetHeadInfo(ClientNode* Client)//获取头像
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE BaseInfo SET SetUseQQHead=?,SetUseQQKuang=?,EquipBackPlateId=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Client->SetUseQQHead);
		sqlite3_bind_int(stmt, 2, Client->SetUseQQKuang);
		sqlite3_bind_int(stmt, 3, Client->EquipBackPlateId);
		sqlite3_bind_int(stmt, 4, Client->Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

}
int itemidnumber;

int PlayerDB_UpdateBaseInfo(UINT Uin, const std::string& qqNumber) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE BaseInfo SET qq=? WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, qqNumber.c_str(), -1, SQLITE_TRANSIENT);
		sqlite3_bind_int(stmt, 2,Uin);
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	return 1;
}
int PlayerDB_SeleteBaseInfoHead(UINT Uin, std::vector<PlayerInfo>& playerInfo)  //查找qq
{
	try
	{
		const char* sql = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;
		sql = "Select SetUseQQHead,SetUseQQKuang,EquipBackPlateId,QQ,Uin From BaseInfo Where Uin =?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK)
		{
			sqlite3_bind_int(stmt, 1, Uin);
			if (sqlite3_step(stmt) == SQLITE_ROW) {
				PlayerInfo PI;
				PI.UserHeads = sqlite3_column_int(stmt, 0);
				PI.UserHeadsBox = sqlite3_column_int(stmt, 1);
				PI.UserFloor = sqlite3_column_int(stmt, 2);
				PI.qqNumber = (char*)sqlite3_column_text(stmt, 3);
				PI.Uin = sqlite3_column_int(stmt, 4);
				playerInfo.push_back(PI);
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
		return 1;
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
	

}

void PlayerDB_AddComItemTable(ClientNode* Client, UINT ItemId, int Aviable, int num)
{
	if (num == 0) {
		PlayerDB_AddItem(Client,Client->Uin, ItemId, 1, 0, false);
		return;
	}
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	bool has = false;
	sql = "SELECT UIN FROM RetComItemTable WHERE UIN=? And ItemId = ? And Aviable = ?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemId);
		sqlite3_bind_int(stmt, 3, Aviable);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			has = true;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	if (has == false) {
		sql = "INSERT INTO RetComItemTable(Uin,ItemId,Aviable,ExchangePieceNum) VALUES(?,?,?,?);";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, ItemId);
			sqlite3_bind_int(stmt, 3, Aviable);
			sqlite3_bind_int(stmt, 4, num);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}
	else {
		sql = "UPDATE RetComItemTable Set OpNum = OpNum+1 WHERE UIN=? And ItemId = ? And Aviable = ?  ";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Client->Uin);
			sqlite3_bind_int(stmt, 2, ItemId);
			sqlite3_bind_int(stmt, 3, Aviable);
			result = sqlite3_step(stmt);
		}
		sqlite3_finalize(stmt);
		stmt = NULL;
	}


}
void PlayerDB_UpdateComItemTable(ClientNode* Client, UINT ItemId, int Aviable, int num)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "UPDATE RetComItemTable Set OpNum = OpNum-? WHERE UIN=? And ItemId = ? And Aviable = ?  ";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, num);
		sqlite3_bind_int(stmt, 2, Client->Uin);
		sqlite3_bind_int(stmt, 3, ItemId);
		sqlite3_bind_int(stmt, 4, Aviable);

		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;


}
int PlayerDB_GetExchangePieceNum(ClientNode* Client, UINT ItemId, int Aviable, UINT ItemNum)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	sql = "SELECT ExchangePieceNum FROM RetComItemTable WHERE UIN=? And ItemId = ? And Aviable = ?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Client->Uin);
		sqlite3_bind_int(stmt, 2, ItemId);
		sqlite3_bind_int(stmt, 3, Aviable);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			return sqlite3_column_int(stmt, 0) * ItemNum;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	return 0;
}

int PlayerDB_GetAllUin(int* uinArray, int* count)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;
	int uinCount = 0;
	sql = "SELECT Uin FROM BaseInfo;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		while (sqlite3_step(stmt) == SQLITE_ROW && uinCount < MAX_UIN_COUNT) {
			int uin = sqlite3_column_int(stmt, 0);
			uinArray[uinCount] = uin;
			uinCount++;
		}
	}
	sqlite3_finalize(stmt);
	stmt = NULL;
	*count = uinCount;
	return SQLITE_OK;
}
BOOL UserDB_changepassword(const char* Username, const char* newPassword)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	// 修正 SQL 语句
	sql = "UPDATE User SET Password = ? WHERE  Name=?;";

	result = sqlite3_prepare_v2(UserDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_text(stmt, 1, newPassword, strlen(newPassword), SQLITE_TRANSIENT);
		sqlite3_bind_text(stmt, 2, Username, strlen(Username), SQLITE_TRANSIENT);
		result = sqlite3_step(stmt);

		//printf("result=%d\n", result);
	}
	//printf("result=%d\n", result);
	//printf("Username=%s\n", Username);
	//printf("newPassword=%s\n", newPassword);

	sqlite3_finalize(stmt);
	stmt = NULL;
	return result == SQLITE_DONE;
}



int PlayerDB_UpdateBaseInfofps(UINT Uin) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	// 构建更新BaseInfo表中fps字段的SQL语句，根据玩家Uin来定位记录
	sql = "UPDATE BaseInfo SET fps = 1 WHERE Uin =?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);

	if (result == SQLITE_OK) {
		// 绑定玩家Uin到SQL语句的参数位置
		sqlite3_bind_int(stmt, 1, Uin);

		// 执行SQL语句，尝试更新数据库记录
		result = sqlite3_step(stmt);

		// 根据sqlite3_step的执行结果返回不同的值
		if (result == SQLITE_DONE) {
			return true;
		}
		else {
			
			return false;
		}
	}
	else {

		return false;
	}

	sqlite3_finalize(stmt);
	stmt = NULL;

	// 这里实际上不会执行到，因为前面已经根据操作结果返回了相应的值
	return false;
} 
//更新fps
int PlayerDB_UpdateBaseInfofps1(UINT Uin) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	// 构建更新BaseInfo表中fps字段的SQL语句，根据玩家Uin来定位记录
	sql = "UPDATE BaseInfo SET fps = 0 WHERE Uin =?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);

	if (result == SQLITE_OK) {
		// 绑定玩家Uin到SQL语句的参数位置
		sqlite3_bind_int(stmt, 1, Uin);

		// 执行SQL语句，尝试更新数据库记录
		result = sqlite3_step(stmt);

		// 根据sqlite3_step的执行结果返回不同的值
		if (result == SQLITE_DONE) {
			return true;
		}
		else {

			return false;
		}
	}
	else {

		return false;
	}

	sqlite3_finalize(stmt);
	stmt = NULL;

	// 这里实际上不会执行到，因为前面已经根据操作结果返回了相应的值
	return false;
}


//查询fps
int PlayerDB_SeleteBaseInfoFps(UINT Uin) {
	int fpsValue = -1;  // 初始化fps值为-1，表示未查询到有效数据

	try {
		const char* sql = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;

		// SQL语句只查询fps字段
		sql = "SELECT fps FROM BaseInfo WHERE Uin =?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);

		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);

			if (sqlite3_step(stmt) == SQLITE_ROW) {
				fpsValue = sqlite3_column_int(stmt, 0);
			}

			sqlite3_finalize(stmt);
		}
		else {
			
		}
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}

	return fpsValue;
}
int PlayerDB_AddItemall(ClientNode* Client, DWORD Uin, const std::vector<DWORD>& ItemIDs, DWORD ItemNum, int AvailPeriod, bool Status) {
	int totalAddedCount = 0;  // 用于记录总共成功添加的物品数量

	for (DWORD ItemID : ItemIDs) {
		const char* sql = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;
		int count = 0;
		int validity = 0;
		BOOL isExist = TRUE;
		char ItemType = 0;

		// 先查询是否有这个物品
		sql = "SELECT ItemNum,AvailPeriod FROM Item  WHERE Uin=? AND ItemID=?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);
			sqlite3_bind_int(stmt, 2, ItemID);
			result = sqlite3_step(stmt);
			if (result == SQLITE_ROW) {
				count = sqlite3_column_int(stmt, 0);
				validity = sqlite3_column_int(stmt, 1); // 现有期限
			}
			else {
				isExist = FALSE;
			}
		}
		sqlite3_finalize(stmt);
		stmt = NULL;

		if (isExist) {
			// 该玩家有这个装备，进行更新操作
			if (validity > 0) { // 该物品目前还是期限类型（赛车、宠物、衣服等，但还不是永久）
				if (AvailPeriod == -1) { // 玩家中到永久，则更新为永久
					sql = "UPDATE Item SET AvailPeriod = -1  WHERE Uin=? AND ItemID=?;";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, Uin);
						sqlite3_bind_int(stmt, 2, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
				else if (AvailPeriod > 0) { // 还是中到天数，则延长期限
					sql = "UPDATE Item SET AvailPeriod = AvailPeriod +?  WHERE Uin=? AND ItemID=?;";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, AvailPeriod);
						sqlite3_bind_int(stmt, 2, Uin);
						sqlite3_bind_int(stmt, 3, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
			}
			else if (validity == 0) { // 该物品是数量类型，则更新数量
				sql = "UPDATE Item SET ItemNum = ItemNum +?  WHERE Uin=? AND ItemID=?;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, ItemNum);
					sqlite3_bind_int(stmt, 2, Uin);
					sqlite3_bind_int(stmt, 3, ItemID);
					result = sqlite3_step(stmt);
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
			}
			// 当validity为负数时(-1)，则表示已有永久，无需任何操作
		}
		else {
			if (GetItemType(ItemID) == EAIT_CAR) {
				ItemType = 1;
				// 注意这里先查询一下有就不加不然重复加会出bug
				int ID = 0;
				sql = "SELECT 1 FROM KartStoneGroove  WHERE Uin=? AND KartID=?;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Uin);
					sqlite3_bind_int(stmt, 2, ItemID);
					result = sqlite3_step(stmt);
					if (result == SQLITE_ROW) {
						ID = 1;
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
				if (ID == 0) { // 不存在重复的宝石ID号 才加宝石和改装信息
					sql = "INSERT INTO KartStoneGroove (Uin,KartID) VALUES (?,?);";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, Uin);
						sqlite3_bind_int(stmt, 2, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;

					// 获取最新ID号 同步获取 
					sql = "SELECT ID FROM KartStoneGroove ORDER BY ID DESC LIMIT 1;";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, Uin);
						sqlite3_bind_int(stmt, 2, ItemID);
						result = sqlite3_step(stmt);
						if (result == SQLITE_ROW) {
							ID = sqlite3_column_int(stmt, 0);
						}
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
					// 分配5个宝石槽  3园 2三角
					for (int StoneGrooveID = 1; StoneGrooveID <= 3; StoneGrooveID++) {
						sql = "INSERT INTO KartStone (ID,StoneGrooveID,StoneUseOccaType) VALUES (?,?,?);";
						result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
						if (result == SQLITE_OK) {
							sqlite3_bind_int(stmt, 1, ID);
							sqlite3_bind_int(stmt, 2, StoneGrooveID);
							sqlite3_bind_int(stmt, 3, 0); // 圆形
							result = sqlite3_step(stmt);
						}
						sqlite3_finalize(stmt);
						stmt = NULL;
					}
					for (int StoneGrooveID = 4; StoneGrooveID <= 5; StoneGrooveID++) {
						sql = "INSERT INTO KartStone (ID,StoneGrooveID,StoneUseOccaType) VALUES (?,?,?);";
						result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
						if (result == SQLITE_OK) {
							sqlite3_bind_int(stmt, 1, ID);
							sqlite3_bind_int(stmt, 2, StoneGrooveID);
							sqlite3_bind_int(stmt, 3, 1); // 三角形
							result = sqlite3_step(stmt);
						}
						sqlite3_finalize(stmt);
						stmt = NULL;
					}
					NotifyUpdateKartSkillStoneInfo(Client, ItemID);
				}
				// 先查询是否改装信息
				sql = "SELECT 1 FROM KartRefit WHERE Uin=? AND KartID=?;";
				result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
				if (result == SQLITE_OK) {
					sqlite3_bind_int(stmt, 1, Uin);
					sqlite3_bind_int(stmt, 2, ItemID);
					result = sqlite3_step(stmt);
					if (result == SQLITE_ROW) {
						ID = 1;
					}
					else {
						ID = 0; // 如果没有任何一条记录
					}
				}
				sqlite3_finalize(stmt);
				stmt = NULL;
				// 改装信息
				if (ID == 0) {
					sql = "INSERT INTO KartRefit(Uin,KartID) VALUES (?,?);";
					result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
					if (result == SQLITE_OK) {
						sqlite3_bind_int(stmt, 1, Uin);
						sqlite3_bind_int(stmt, 2, ItemID);
						result = sqlite3_step(stmt);
					}
					sqlite3_finalize(stmt);
					stmt = NULL;
				}
			}
			// 没有执行插入操作
			sql = "INSERT INTO Item (Uin,ItemID,ItemNum,AvailPeriod,Status,ItemType) VALUES (?,?,?,?,?,?);";
			result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
			if (result == SQLITE_OK) {
				sqlite3_bind_int(stmt, 1, Uin);
				sqlite3_bind_int(stmt, 2, ItemID);
				sqlite3_bind_int(stmt, 3, ItemNum);
				sqlite3_bind_int(stmt, 4, AvailPeriod);
				sqlite3_bind_int(stmt, 5, Status);
				sqlite3_bind_int(stmt, 6, ItemType);
				result = sqlite3_step(stmt);
				if (result == SQLITE_DONE) {
					// 在此处添加事务提交，确保每次插入成功后提交事务（也可以考虑批量操作整体作为一个事务，根据实际需求调整）
					sqlite3_exec(PlayerDB, "COMMIT", 0, 0, 0);
				}
			}
			sqlite3_finalize(stmt);
			stmt = NULL;
			totalAddedCount++;  // 每成功添加一个物品，计数加1
		}
	}
	return totalAddedCount;  // 返回总共成功添加的物品数量
}


//查询gm
int PlayerDB_SeleteGm(UINT Uin) {
	int gmValue = 0;  // 初始化gm值为0

	try {
		const char* sql = NULL;
		sqlite3_stmt* stmt = NULL;
		int result;

		// SQL语句只查询gm字段
		sql = "SELECT gm FROM  gm where Uin =?;";
		result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);

		if (result == SQLITE_OK) {
			sqlite3_bind_int(stmt, 1, Uin);

			if (sqlite3_step(stmt) == SQLITE_ROW) {
				gmValue = sqlite3_column_int(stmt, 0);
			}
		}
	}
	catch (const std::exception& e) {
		std::cerr << e.what() << std::endl;
	}

	return gmValue;
}


std::mutex dbMutex;
bool PlayerDB_Updategm(UINT Uin, int gmValue, int timeIncrement, const char* timeUnit) {

	const char* selectSql = "SELECT Uin FROM gm WHERE Uin =?;";
	sqlite3_stmt* selectStmt = NULL;
	int result;

	
	if (gmValue == 1) 
{
	 if (std::strcmp(timeUnit, "years") == 0) 
	 {
		selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '+%d year'), gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
		char sqlBuffer[256];  // 假设足够长的缓冲区来存储格式化后的SQL语句，可根据实际情况调整大小
		sprintf(sqlBuffer, selectSql, timeIncrement);
		selectSql = sqlBuffer;

	}
	else if(std::strcmp(timeUnit, "months") == 0) 
	 {
			selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '+%d month'), gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
			char sqlBuffer[256];  // 假设足够长的缓冲区来存储格式化后的SQL语句，可根据实际情况调整大小
			sprintf(sqlBuffer, selectSql, timeIncrement);
			selectSql = sqlBuffer;
			
	}
	else if (std::strcmp(timeUnit, "hours") == 0) 
	 {
		selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '+%d hour'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
		char sqlBuffer[256];
		sprintf(sqlBuffer, selectSql, timeIncrement);
		selectSql = sqlBuffer;
	}
	else if (std::strcmp(timeUnit, "minutes") == 0)
	 {
		selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '+%d minute'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
		char sqlBuffer[256];
		sprintf(sqlBuffer, selectSql, timeIncrement);
		selectSql = sqlBuffer;
	}
	else if (std::strcmp(timeUnit, "seconds") == 0) 
	 {
		selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '+%d second'),  gm_last_modified = datetime('now', '+8 hours')  WHERE Uin =? and gm_validity_time is not null;";
		char sqlBuffer[256];
		sprintf(sqlBuffer, selectSql, timeIncrement);
		selectSql = sqlBuffer;
	}
	else
	 {
			std::cerr << "不支持的时间单位: " << timeUnit << std::endl;
			return false;
	}
}
	else if (gmValue == -1) {

	 if (std::strcmp(timeUnit, "years") == 0) {
		selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d year'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
		char sqlBuffer[256];
		sprintf(sqlBuffer, selectSql, timeIncrement);
		selectSql = sqlBuffer;
	}
	 else if (std::strcmp(timeUnit, "months") == 0) {
		 selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d month'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
		 char sqlBuffer[256];
		 sprintf(sqlBuffer, selectSql, timeIncrement);
		 selectSql = sqlBuffer;
	 }
	else if (std::strcmp(timeUnit, "days") == 0) 
	 {
			selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d day'), gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
			char sqlBuffer[256];  // 假设足够长的缓冲区来存储格式化后的SQL语句，可根据实际情况调整大小
			sprintf(sqlBuffer, selectSql, timeIncrement);
			selectSql = sqlBuffer;	
	}
		
		else if (std::strcmp(timeUnit, "hours") == 0) 
	 {
			selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d hour'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
			char sqlBuffer[256];
			sprintf(sqlBuffer, selectSql, timeIncrement);
			selectSql = sqlBuffer;
	}
		else if (std::strcmp(timeUnit, "minutes") == 0)
	  {
			selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d minute'),  gm_last_modified = datetime('now', '+8 hours') WHERE Uin =? and gm_validity_time is not null;";
			char sqlBuffer[256];
			sprintf(sqlBuffer, selectSql, timeIncrement);
			selectSql = sqlBuffer;
		}
		else if (std::strcmp(timeUnit, "seconds") == 0) {
			selectSql = "UPDATE Gm SET gm = 1, gm_validity_time = datetime(gm_validity_time, '-%d second'),  gm_last_modified = datetime('now', '+8 hours')  WHERE Uin =? and gm_validity_time is not null;";
			char sqlBuffer[256];
			sprintf(sqlBuffer, selectSql, timeIncrement);
			selectSql = sqlBuffer;
		}
		else {
			return false;
		}
	}
	else if (gmValue == 0) {
		selectSql = "UPDATE Gm SET gm = 0 WHERE Uin =?;";
	}
	else if (gmValue == 2) {
		selectSql = "UPDATE Gm SET gm = 1 WHERE Uin =?;";
	}
	else {
		return false;
	}

	result = sqlite3_prepare_v2(PlayerDB, selectSql, -1, &selectStmt, NULL);
	if (result == SQLITE_OK) {
		if (gmValue == 1) {
			// 绑定玩家Uin
			sqlite3_bind_int(selectStmt, 1, Uin);
			//std::cout << "绑定的Uin值: " << Uin << std::endl;
			sqlite3_bind_int(selectStmt, 2, timeIncrement);
			//std::cout << "绑定的时间增量值: " << timeIncrement << std::endl;
		}
		else if(gmValue == 0) {
			// 绑定玩家Uin（取消GM权限时）
			sqlite3_bind_int(selectStmt, 1, Uin);
			//std::cout << "绑定的Uin值（取消GM权限时）: " << Uin << std::endl;
		}
	

		// 执行SQL语句，尝试更新数据库记录
		result = sqlite3_step(selectStmt);
		if (result == SQLITE_DONE) {

			sqlite3_finalize(selectStmt);
			return true;
		}
		else {
			std::cerr << "更新操作失败，sqlite3_step返回结果: " << result << std::endl;
			std::cerr << "错误详情: " << sqlite3_errmsg(PlayerDB) << std::endl;
		}
	}
	else {
		std::cerr << "准备更新语句失败，错误码: " << result << std::endl;
		std::cerr << "错误详情: " << sqlite3_errmsg(PlayerDB) << std::endl;
	}
	sqlite3_finalize(selectStmt);
	return false;
}






bool InsertOrUpdateGmRecord(UINT Uin, const char* timeStr) {
	const char* selectSql = "SELECT Uin FROM gm WHERE Uin =?;";
	sqlite3_stmt* selectStmt = NULL;
	int result;

	// 准备查询语句，检查指定Uin的记录是否已存在
	result = sqlite3_prepare_v2(PlayerDB, selectSql, -1, &selectStmt, NULL); 
	if (result == SQLITE_OK) {
		//std::cout << "成功准备查询记录是否存在的语句" << std::endl;
		sqlite3_bind_int(selectStmt, 1, Uin);
		if (sqlite3_step(selectStmt) == SQLITE_ROW) {
			//std::cout << "查询到记录已存在，准备执行更新操作" << std::endl;
			// 如果查询到记录存在，执行更新操作
			const char* updateSql = "UPDATE gm SET gm_validity_time =? WHERE Uin =?;";
			sqlite3_stmt* updateStmt = NULL;
			result = sqlite3_prepare_v2(PlayerDB, updateSql, -1, &updateStmt, NULL);
			if (result == SQLITE_OK) {
				//std::cout << "成功准备更新语句" << std::endl;
				sqlite3_bind_text(updateStmt, 1, timeStr, -1, SQLITE_TRANSIENT);
				sqlite3_bind_int(updateStmt, 2, Uin);
				result = sqlite3_step(updateStmt);
				if (result == SQLITE_DONE) {
					//std::cout << "更新操作成功完成" << std::endl;
					sqlite3_finalize(updateStmt);
					sqlite3_finalize(selectStmt);
					return true;
				}
				else {
					std::cerr << "更新操作失败，错误码: " << result << std::endl;
				}
			}
			else {
				std::cerr << "准备更新语句失败，错误码: " << result << std::endl;
			}
			sqlite3_finalize(updateStmt);
		}
		else {
			//std::cout << "查询到记录不存在，准备执行插入操作" << std::endl;
			// 如果查询到记录不存在，执行插入操作
			std::stringstream ss;
			ss << "INSERT INTO gm (Uin, gm_validity_time) VALUES (?,?);";
			const char* insertSql = ss.str().c_str();
			sqlite3_stmt* insertStmt = NULL;
			result = sqlite3_prepare_v2(PlayerDB, insertSql, -1, &insertStmt, NULL);
			if (result == SQLITE_OK) {
				//std::cout << "成功准备插入语句" << std::endl;
				sqlite3_bind_int(insertStmt, 1, Uin);
				sqlite3_bind_text(insertStmt, 2, timeStr, -1, SQLITE_TRANSIENT);
				result = sqlite3_step(insertStmt);
				if (result == SQLITE_DONE) {
					//std::cout << "插入操作成功完成" << std::endl;
					sqlite3_finalize(insertStmt);
					sqlite3_finalize(selectStmt);
					return true;
				}
				else {
					std::cerr << "插入操作失败，错误码: " << result << std::endl;
				}
			}
			else {
				std::cerr << "准备插入语句失败，错误码: " << result << std::endl;
			}
			sqlite3_finalize(insertStmt);
		}
		sqlite3_finalize(selectStmt);
	}
	return false;
}

bool CheckAndUpdateGmStatus(UINT Uin) {
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	sql = "SELECT Uin FROM gm WHERE Uin =?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK) {
		sqlite3_bind_int(stmt, 1, Uin);
		if (sqlite3_step(stmt) == SQLITE_ROW) {
			sqlite3_finalize(stmt);
			return true;
		}
		else {
			
			std::time_t currentTime = std::time(nullptr);
			struct tm* currentTimeInfo = std::localtime(&currentTime);
			if (currentTimeInfo) {
				int days = currentTimeInfo->tm_yday + 1;
				int hours = currentTimeInfo->tm_hour;
				int minutes = currentTimeInfo->tm_min;
				int seconds = currentTimeInfo->tm_sec;

				
				char timeStr[80];
				std::sprintf(timeStr, "%04d-%02d-%02d %02d:%02d:%02d",
					
					2024, currentTimeInfo->tm_mon + 1, currentTimeInfo->tm_mday+1,
					hours, minutes, seconds);
			
				if (InsertOrUpdateGmRecord(Uin, timeStr)) {
				
					sqlite3_finalize(stmt);
					return true;
				}
				else {
					std::cerr << "插入或更新当前系统时间作为有效期记录失败" << std::endl;
				}
			}
			else {
				std::cerr << "获取当前系统时间信息失败" << std::endl;
			}
		}
		sqlite3_finalize(stmt);
	}
	else {
		std::cerr << "准备查询记录是否存在的语句失败，错误码: " << result << std::endl;
	}
	return false;
}
int ClearPlayerErrorData2(int Uin)
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result = 0;

	// 查询Uin是否存在
	sql = "SELECT Uin FROM Item WHERE Uin=?;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		sqlite3_bind_int(stmt, 1, Uin);
		result = sqlite3_step(stmt);

		if (result == SQLITE_ROW)  // 如果UIn存在
		{
			//printf("Uin存在，准备删除操作\n");

			// 删除操作
			const char* deleteSql = "DELETE FROM Item WHERE Uin=? AND ItemID!=10032 AND ItemID!=10043 AND ItemID!=10044 AND ItemID!=10045 AND ItemID!=10050 AND ItemID!=10051;";
			sqlite3_finalize(stmt);  // 释放之前的stmt
			result = sqlite3_prepare_v2(PlayerDB, deleteSql, -1, &stmt, NULL);
			if (result == SQLITE_OK)
			{
				sqlite3_bind_int(stmt, 1, Uin);
				result = sqlite3_step(stmt);
				if (result == SQLITE_DONE)  // 成功删除
				{
					//printf("删除成功\n");
					sqlite3_finalize(stmt);
					return 1;  // 返回1表示成功删除
				}
				else
				{
					return 0;
					//printf("删除失败\n");
				}
			}
		}
		else  // 如果UIn不存在
		{
			printf("Uin不存在\n");
		}
	}
	else
	{
		printf("准备SQL时出错\n");
	}

	sqlite3_finalize(stmt);  // 释放stmt
	return 0;  // 返回0表示未成功删除或Uin不存在
}


void ClearPlayerErrorData()
{
	const char* sql = NULL;
	sqlite3_stmt* stmt = NULL;
	int result;

	//清理Item表
	sql = "DELETE FROM Item WHERE Uin > 1300000 or Uin < 10001 or ItemID < 10000 or ItemID > 200000 or ItemNum <= 0 or ItemNum >= 1000000 or AvailPeriod < -1 or AvailPeriod > 120000;";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;

	//清理Item表中玩家重复的物品数据
	sql = "DELETE FROM Item WHERE rowid NOT IN(SELECT MIN(rowid) FROM Item GROUP BY Uin, ItemID);";
	result = sqlite3_prepare_v2(PlayerDB, sql, -1, &stmt, NULL);
	if (result == SQLITE_OK)
	{
		result = sqlite3_step(stmt);
	}
	sqlite3_finalize(stmt);
	stmt = NULL;



	//TODO 其余表暂时无需清理


}

