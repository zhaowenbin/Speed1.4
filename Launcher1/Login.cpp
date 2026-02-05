#include "framework.h"
#include "Resource.h"
//#include "MetaString.h"
#define _CRT_SECURE_NO_WARNINGS
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

#include <shlwapi.h>
#include <iostream>
#include <windows.h>
#include <TlHelp32.h>
#include <string>
#include <iphlpapi.h>
#include <vector>
#pragma comment (lib,"Shlwapi.lib")
#include <filesystem>
#include <unordered_set>
#include <fstream>
#include "..\Server\Utils.h"
#include "..\Server\oicq\tea.h"
#include <map>
#include <windows.h>
#include <shellapi.h>

extern std::string  FindString(std::string url);
const std::string& url = "https://speed.qq.com/web202204/download.shtml"; // 替换为目标URL
extern std::string getWebPage(const std::string& url);
std::string Ver2;

extern HINSTANCE hInst;
extern TCHAR GamePath[MAX_PATH];
extern TCHAR GameAppFile[MAX_PATH];
extern UINT LoginUin;
extern char LoginPwd[128];
extern bool ExportRes(const std::wstring& exportPath, DWORD resourceId, LPCTSTR resourceType);//资源释放
LPCTSTR resourceTypedb1 = _T("db"); // 资源类型
UINT IP = 0;
USHORT Port = 0;
BYTE Key[16] = { '\x11','\x11','\x22','\x33','\x44','\x55','\x66','\x77','\x88','\x99','\x00','\xaa','\xbb','\xcc','\xdd','\xee' };

HDC hMemDC2;
HANDLE hLoaderBG2;


constexpr int WM_MY_ASYNCSOCKET = (WM_APP + 1);
SOCKET hSocket = NULL;
LONG_PTR BufferPtr = NULL;
LONG_PTR BufferSize = 0;
LONG_PTR BufferOffset = 0;


char* domainip = NULL;
//char *downip[32] = { NULL };


void lookdns(char* domain)
{
	char** pptr = NULL;
	HOSTENT* pHostEntry = gethostbyname(domain);
	if (pHostEntry != NULL)
	{
		int i = 0;
		//将主机地址列表输出，可含多个 
		char* szIpBuff = NULL;
		for (i = 0, pptr = pHostEntry->h_addr_list; *pptr != NULL; ++pptr, i++)
		{
			szIpBuff = new char[32];
			memset(szIpBuff, 0, 32);
			//inet_ntop的返回值为NULL，则表示失败，否则返回相应的IP地址（此时szIpRet指向的是szIpBuff） 
			const char* szIpRet = inet_ntop(pHostEntry->h_addrtype, *pptr, szIpBuff, 32);
			domainip = szIpBuff;
			//MessageBoxA(NULL, domainip, NULL, NULL);
		}
	}
	return;
}

void CloseConnect()
{
	if (hSocket)
	{
		closesocket(hSocket);
		hSocket = 0;
	}
}

//#define _本地127 //这样就是本地  

//客户端登录器 连接服务器 这里修改
void ConnectServer(HWND hWnd)
{

	CloseConnect();
	sockaddr_in addr;
	hSocket = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
	addr.sin_family = PF_INET;

#ifdef _本地127
	addr.sin_addr.S_un.S_addr = inet_addr("103.71.69.74");;
	addr.sin_port = htons(26888);
#else
	addr.sin_addr.S_un.S_addr = inet_addr("26.86.121.145");; //在这里改你IP 
	addr.sin_port = htons(27015);
#endif



	connect(hSocket, (sockaddr*)&addr, sizeof(addr));

	WSAAsyncSelect(hSocket, hWnd, WM_MY_ASYNCSOCKET, FD_READ | FD_WRITE | FD_CLOSE);
}


void MyResponseGetUin(HWND hDlg, BYTE* Body, DWORD BodyLen)
{
	//获取Uin 等信息
	USHORT Result = Read16(Body);
	DWORD Uin = Read32(Body);

	if (Uin == 0)
	{
		MessageBoxW(hDlg, L"密码错误", L"登录", MB_OK);
	}
	else if (Uin == 0xFFFFFFFF)
	{
		MessageBoxW(hDlg, L"账号已被封禁", L"登录", MB_OK);
	}
	else
	{
		LoginUin = Uin;
		EndDialog(hDlg, 0);
	}
}
void MyResponseRegister(HWND hDlg, BYTE* Body, DWORD BodyLen)
{
	USHORT Result = Read16(Body);

	if (Result == 0)
	{
		MessageBoxW(hDlg, L"注册成功", L"注册", MB_OK);
		EndDialog(hDlg, 0);
	}
	else
	{
		MessageBoxW(hDlg, L"CDK已使用或不存在", L"注册", MB_OK);
	}
}

void MyResponseChangepassword(HWND hDlg, BYTE* Body, DWORD BodyLen)
{
	USHORT Result = Read16(Body);

	if (Result == 0)
	{
		MessageBoxW(hDlg, L"修改密码成功", L"修改密码", MB_OK);
		EndDialog(hDlg, 0);
	}
	else
	{
		MessageBoxW(hDlg, L"账号/密码输入错误，请检查后重新输入", L"修改密码", MB_OK);
	}
}

void OnRecvFromServer(HWND hDlg, USHORT MsgID, BYTE* Body, DWORD BodyLen)
{
	switch (MsgID)
	{
	case 1:
		MyResponseGetUin(hDlg, Body, BodyLen);
		break;
	case 2:
		MyResponseRegister(hDlg, Body, BodyLen);
		break;
	case 3:
		MyResponseChangepassword(hDlg, Body, BodyLen);
		break;
	default:
		break;
	}
}

void SendToServer(short MsgID, const BYTE* Data, DWORD Length, short SrcID, char DstFE, short DstID, short MsgType, char Encrypt)
{
	CSHEAD* ProtocolHead;
	MSGHEAD* MsgHead;
	void* MsgBody;
	int TotalLength;

	int MsgLen = sizeof(MSGHEAD) + USHORT(Length);
	MsgHead = (MSGHEAD*)malloc(MsgLen);
	if (!MsgHead)
	{
		return;
	}
	MsgHead->MsgID = htons(MsgID);
	MsgHead->MsgType = htons(MsgType);
	MsgHead->MsgSeq = ntohl(-1);
	MsgHead->SrcFE = 1;
	MsgHead->DstFE = DstFE;
	MsgHead->SrcID = htons(SrcID);
	MsgHead->DstID = htons(DstID);
	MsgHead->BodyLen = ntohs(sizeof(USHORT) + USHORT(Length));
	MsgBody = (void*)(MsgHead + 1);
	memcpy(MsgBody, Data, Length);
	if (Encrypt)
	{
		int EncryptLen = oi_symmetry_encrypt2_len(MsgLen);
		TotalLength = sizeof(CSHEAD) + EncryptLen;
		if (!(ProtocolHead = (CSHEAD*)malloc(TotalLength)))
		{
			return;
		}
		oi_symmetry_encrypt2((BYTE*)MsgHead, MsgLen, Key, (BYTE*)(ProtocolHead + 1), &EncryptLen);
		TotalLength = sizeof(CSHEAD) + EncryptLen;
	}
	else
	{
		TotalLength = sizeof(CSHEAD) + MsgLen;
		if (!(ProtocolHead = (CSHEAD*)malloc(TotalLength)))
		{
			return;
		}
		memcpy((MSGHEAD*)(ProtocolHead + 1), MsgHead, MsgLen);
	}
	free(MsgHead);

	ProtocolHead->TotalLength = htonl(TotalLength);
	ProtocolHead->Ver = ntohs(116);
	ProtocolHead->DialogID = htons(SrcID);
	ProtocolHead->Seq = ntohl(0);
	ProtocolHead->Uin = ntohl(0);
	ProtocolHead->BodyFlag = Encrypt;
	ProtocolHead->OptLength = 0;

	int LeftoverLength = TotalLength;
	int SendLength;
	char* p = (char*)ProtocolHead;
	while (LeftoverLength > 0)
	{
		SendLength = send(hSocket, p, LeftoverLength, 0);
		if (SendLength <= 0)
		{
			break;
		}
		p += SendLength;
		LeftoverLength -= SendLength;
	}
	free(ProtocolHead);
}

void OnFullReceive(HWND hDlg, void* Data, ULONG_PTR Length)
{
	CSHEAD* ProtocolHead = (CSHEAD*)Data;
	MSGHEAD* MsgHead;
	BYTE* Body;

	DWORD HeadLen = sizeof(CSHEAD) + ProtocolHead->OptLength;
	DWORD BodyLen = Length - HeadLen;
	if (BodyLen)
	{
		MsgHead = (MSGHEAD*)((DWORD)Data + HeadLen);
		if (ProtocolHead->BodyFlag)
		{
			Body = (BYTE*)malloc(BodyLen);
			if (!Body)
			{
				return;
			}
			if (oi_symmetry_decrypt2((BYTE*)MsgHead, BodyLen, Key, Body, (int*)&BodyLen) == false)
			{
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

		OnRecvFromServer(hDlg, ntohs(MsgHead->MsgID), Body, ntohs(MsgHead->BodyLen));

		free(MsgHead);
	}
}

void OnAsyncSocket(HWND hDlg, SOCKET hSocket, WORD Event, WORD Error)
{
	switch (Event)
	{
	case FD_READ:
	{
		char buf[4096];
		char* pData = buf;
		int iLength = recv(hSocket, buf, sizeof(buf), 0);
		if (iLength <= 0)
		{
			break;
		}
		long left;
		long need;
		void* p;
		do
		{
			if (BufferPtr)
			{
				if (BufferOffset < sizeof(int))
				{
					left = min(iLength, int(sizeof(int) - BufferOffset));
					memcpy((void*)(BufferPtr + BufferOffset), pData, left);
					BufferOffset += left;
					if (BufferOffset < sizeof(int))
					{
						break;
					}
					pData += left;
					iLength -= left;
				}
				need = ntohl(*(u_long*)BufferPtr);
				left = need - BufferOffset;
				if (need > BufferSize)
				{
					BufferSize = need;
					p = realloc((void*)BufferPtr, BufferSize);
					if (!p)
					{
						//printf("内存不足\n");
						break;
					}
					BufferPtr = (ULONG_PTR)p;
				}
				if (left >= 0)
				{
					left = min(iLength, left);
					memcpy((void*)(BufferPtr + BufferOffset), pData, left);
					BufferOffset += left;
					if (BufferOffset < need)
					{
						break;
					}
					OnFullReceive(hDlg, (BYTE*)BufferPtr, need);
					pData += left;
					iLength -= left;
				}
				free((void*)BufferPtr);
				BufferPtr = 0;
				BufferOffset = 0;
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
					BufferSize = need;
					p = malloc(BufferSize);
					if (!p)
					{
						//printf("内存不足\n");
						break;
					}
					BufferPtr = (ULONG_PTR)p;
					memcpy((void*)BufferPtr, pData, iLength);
					BufferOffset = iLength;
					break;
				}
				else
				{
					OnFullReceive(hDlg, (BYTE*)pData, need);
					pData += need;
					iLength -= need;
				}
			}
		} while (false);
		break;
	}
	case FD_WRITE:
		//已连接服务器
		break;
	case FD_CLOSE:
		//连接关闭
		break;
	}
}

DWORD GetProcessId(LPCTSTR szProcessName)
{
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (INVALID_HANDLE_VALUE == hSnapshot) {
		return 0;
	}

	PROCESSENTRY32 pe;
	pe.dwSize = sizeof(pe);
	DWORD ProcessID = 0;
	BOOL bResult = Process32First(hSnapshot, &pe);
	while (bResult) {
		if (_tcsicmp(szProcessName, pe.szExeFile) == 0) {
			//CloseHandle(hSnapshot);
			ProcessID = pe.th32ProcessID;
		}
		bResult = Process32Next(hSnapshot, &pe);
	}

	CloseHandle(hSnapshot);
	return ProcessID;
}
void MyRequestGetUin(char* u, char* pwd)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	len = strlen(u);
	Write8(p, (BYTE)len);
	memcpy(p, u, len);
	p += len;

	len = strlen(pwd);
	Write8(p, (BYTE)len);
	memcpy(p, pwd, len);
	p += len;

	DWORD dwProcessId = GetProcessId(TEXT("GameApp.exe"));
	Write32(p, dwProcessId);

	len = p - buf;
	SendToServer(1, buf, len, 0, 0, 0, 0, true);
}

void MyRequestRegister(char* u, char* pwd, char* cdk)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	len = strlen(u);
	Write8(p, (BYTE)len);
	memcpy(p, u, len);
	p += len;

	len = strlen(pwd);
	Write8(p, (BYTE)len);
	memcpy(p, pwd, len);
	p += len;

	len = strlen(cdk);
	Write8(p, (BYTE)len);
	memcpy(p, cdk, len);
	p += len;

	len = p - buf;
	SendToServer(2, buf, len, 0, 0, 0, 0, true);
}

void MyRequestChangepasssword(char* u, char* oldpwd, char* newpwd)
{
	BYTE buf[8192];
	BYTE* p = buf;
	size_t len;

	len = strlen(u);
	Write8(p, (BYTE)len);
	memcpy(p, u, len);
	p += len;

	len = strlen(oldpwd);
	Write8(p, (BYTE)len);
	memcpy(p, oldpwd, len);
	p += len;

	len = strlen(newpwd);
	Write8(p, (BYTE)len);
	memcpy(p, newpwd, len);
	p += len;

	len = p - buf;
	SendToServer(3, buf, len, 0, 0, 0, 0, true);
}

INT_PTR CALLBACK Register(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_MY_ASYNCSOCKET:
	{
		OnAsyncSocket(hDlg, (SOCKET)wParam, WSAGETSELECTEVENT(lParam), WSAGETSELECTERROR(lParam));
		return (INT_PTR)TRUE;
	}
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK:
		{
			HWND hWnd;
			int Length;

			hWnd = GetDlgItem(hDlg, IDC_EDITUN);
			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入用户名", L"注册", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"用户名过长", L"注册", MB_OK);
				break;
			}
			Length++;
			char* u = new char[Length];
			GetWindowTextA(hWnd, u, Length);

			hWnd = GetDlgItem(hDlg, IDC_EDITPWD);
			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入密码", L"注册", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"密码过长", L"注册", MB_OK);
				break;
			}
			Length++;
			char* p = new char[Length];
			GetWindowTextA(hWnd, p, Length);

			hWnd = GetDlgItem(hDlg, IDC_EDIT1);

			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入CDK", L"注册", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"CDK过长", L"注册", MB_OK);
				break;
			}
			Length++;
			char* c = new char[Length];
			GetWindowTextA(hWnd, c, Length);

			ConnectServer(hDlg);
			MyRequestRegister(u, p, c);

			delete[] u;
			delete[] p;
			delete[] c;
			return (INT_PTR)TRUE;
		}
		
		case IDCANCEL:
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		default:
			break;
		}
		break;
	}
	return (INT_PTR)FALSE;
}

INT_PTR CALLBACK DIALOG1(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_MY_ASYNCSOCKET:
	{
		OnAsyncSocket(hDlg, (SOCKET)wParam, WSAGETSELECTEVENT(lParam), WSAGETSELECTERROR(lParam));
		return (INT_PTR)TRUE;
	}
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK2:
		{
			HWND hWnd;
			int Length;

			hWnd = GetDlgItem(hDlg, IDC_EDITUN5);
			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入账号", L"修改密码", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"账号过长", L"修改密码", MB_OK);
				break;
			}
			Length++;
			char* u = new char[Length];
			GetWindowTextA(hWnd, u, Length);

			hWnd = GetDlgItem(hDlg, IDC_EDIT3);
			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入旧密码", L"修改密码", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"旧密码过长", L"修改密码", MB_OK);
				break;
			}
			Length++;
			char* p = new char[Length];
			GetWindowTextA(hWnd, p, Length);

			hWnd = GetDlgItem(hDlg, IDC_EDIT4);

			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入新密码", L"修改密码", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"新密码过长", L"修改密码", MB_OK);
				break;
			}
			Length++;
			char* c = new char[Length];
			GetWindowTextA(hWnd, c, Length);

			ConnectServer(hDlg);
			MyRequestChangepasssword(u, p, c);

			delete[] u;
			delete[] p;
			delete[] c;
			return (INT_PTR)TRUE;
		}


		case IDCANCEL:
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		default:
			break;
		}
		break;
	}
	return (INT_PTR)FALSE;
}

INT_PTR CALLBACK Login(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
	case WM_MY_ASYNCSOCKET:
	{
		OnAsyncSocket(hDlg, (SOCKET)wParam, WSAGETSELECTEVENT(lParam), WSAGETSELECTERROR(lParam));
		return (INT_PTR)TRUE;
	}
	case WM_PAINT:
	{
		char user[127] = { 0 };
		char pass[127] = { 0 };
		char Ver[127] = { 0 };
		HWND hWnd;
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hDlg, &ps);
		BitBlt(hdc, 0, 0, 999, 999, hMemDC2, 0, 0, SRCCOPY | CAPTUREBLT);
		EndPaint(hDlg, &ps);
		hWnd = GetDlgItem(hDlg, IDC_EDITUN);

		GetPrivateProfileStringA("ServerInfo1", "user", "1", user, 127, ".\\DirSvrInfo1.ini");
		SetWindowTextA(hWnd, user);
		hWnd = GetDlgItem(hDlg, IDC_EDITPWD);
		GetPrivateProfileStringA("ServerInfo1", "pwd", "1", pass, 127, ".\\DirSvrInfo1.ini");
		SetWindowTextA(hWnd, pass);
		


		hWnd = GetDlgItem(hDlg, IDC_STATIC2);
		GetPrivateProfileStringA("info", "version", "1", Ver, 127, ".\\ver.ini");
		Ver2=Ver;
		SetWindowTextA(hWnd, Ver);

	

		
		std::string result = FindString(getWebPage(url));// 假设该函数返回一个 std::string
		
		hWnd = GetDlgItem(hDlg, IDC_STATIC7);
		SetWindowTextA(hWnd, result.c_str()); // 使用 c_str() 转换为 const char*
		
		if (result > Ver2)
		{
			MessageBoxA(NULL, "检测到本地版本低于最新国服版本，请更新后在进行登录", "版本检测", MB_OK);
			
		  //	EndDialog(hDlg, LOWORD(wParam)); // 关闭窗口以实现强制更新
		   //	return (INT_PTR)TRUE;            // 关闭窗口以实现强制更新
		}
		
		




		return (INT_PTR)TRUE;
	}
	case WM_CTLCOLORSTATIC:
	{
		HDC hdc = (HDC)wParam;
		SetBkMode(hdc, TRANSPARENT);
		RECT rc;
		GetClientRect((HWND)lParam, &rc);
		MapWindowPoints((HWND)lParam, hDlg, (POINT*)&rc, CWP_SKIPDISABLED);

		return (INT_PTR)GetStockObject(HOLLOW_BRUSH);
	}
	case WM_INITDIALOG: {
		HWND hComboBox = GetDlgItem(hDlg, IDC_EDITUN6);
		if (hComboBox == NULL) {
			MessageBoxW(hDlg, L"未能找到下拉框控件！", L"错误", MB_OK);
			return TRUE;
		}

		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"自定义分辨率(32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"640x480(32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"800x600(32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"1024x768(32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"960x600(宽屏32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"1280x800(宽屏32位色)");
		SendMessage(hComboBox, CB_ADDSTRING, 0, (LPARAM)L"桌面分辨率(32位色)");

		SendMessage(hComboBox, CB_SETCURSEL, 0, 0); // 选择第一个选项

		HWND hComboBox2 = GetDlgItem(hDlg, IDC_EDITUN2);
		if (hComboBox2 == NULL) {
			MessageBoxW(hDlg, L"未能找到下拉框控件！", L"错误", MB_OK);
			return TRUE;
		}
		SendMessage(hComboBox2, CB_ADDSTRING, 0, (LPARAM)L"当前设置");
		SendMessage(hComboBox2, CB_ADDSTRING, 0, (LPARAM)L"效率优先");
		SendMessage(hComboBox2, CB_ADDSTRING, 0, (LPARAM)L"画面优先");
		SendMessage(hComboBox2, CB_ADDSTRING, 0, (LPARAM)L"最低配置");

		SendMessage(hComboBox2, CB_SETCURSEL, 0, 0); // 选择第一个选项

		return TRUE; // 处理了消息
	}


		//return (INT_PTR)TRUE;
	case WM_COMMAND:
		switch (LOWORD(wParam))
		{
		case IDOK:
		{
			HWND hWnd;
			int Length;

			hWnd = GetDlgItem(hDlg, IDC_EDITUN);
			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入用户名", L"登录", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"用户名过长", L"登录", MB_OK);
				break;
			}
			Length++;
			char* u = new char[Length];
			GetWindowTextA(hWnd, u, Length);
			//SetWindowTextA(hWnd,)
			WritePrivateProfileStringA("ServerInfo1", "user", u, ".\\DirSvrInfo1.ini");
			hWnd = GetDlgItem(hDlg, IDC_EDITPWD);

			Length = GetWindowTextLengthA(hWnd);
			if (Length == 0)
			{
				MessageBoxW(hDlg, L"请输入密码", L"登录", MB_OK);
				break;
			}
			if (Length > 128)
			{
				MessageBoxW(hDlg, L"密码过长", L"登录", MB_OK);
				break;
			}
			Length++;
			char* p = new char[Length];
			GetWindowTextA(hWnd, p, Length);
			WritePrivateProfileStringA("ServerInfo1", "pwd", p, ".\\DirSvrInfo1.ini");
			StrCpyA(LoginPwd, p);

			ConnectServer(hDlg);
			MyRequestGetUin(u, p);

			delete[] u;
			delete[] p;

			return (INT_PTR)TRUE;
		}
		case IDC_HYGF:
		{

			remove(".//User.db");
			ExportRes(L".//User.db", IDR_DB2, resourceTypedb1);
			MessageBoxW(hDlg, L"国服还原成功。", L"还原国服", MB_OK);
			Sleep(1);
			break;
		}

		case IDCANCEL:
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		case IDC_BUTTONREGISTER:
			DialogBoxParam(hInst, MAKEINTRESOURCE(IDD_REGISTER), hDlg, Register, NULL);
			break;
		case IDC_BUTTONREGISTER2:
			DialogBoxParam(hInst, MAKEINTRESOURCE(IDD_DIALOG1), hDlg, DIALOG1, NULL);
			break;
		case IDC_BUTTON2:  // 添加按钮2的处理
			{
				ShowWindow(hDlg, SW_MINIMIZE); // 将登录窗口最小化
				return (INT_PTR)TRUE;
			}
		case IDC_BUTTON1:  // 添加按钮1的处理
		{
			EndDialog(hDlg, LOWORD(wParam)); // 关闭窗口
			return (INT_PTR)TRUE;
		}
		case IDC_BUTTON4:  // 添加按钮4的处理
		{
			ShowWindow(hDlg, SW_RESTORE); // 还原窗口大小
			return (INT_PTR)TRUE;
		}
		case IDC_BUTTON3:  // 打开指定网页
		{

			LPCWSTR url = L"http://www.baidu.com/"; // 替换为你想要打开的网址
			ShellExecute(hDlg, L"open", url, NULL, NULL, SW_SHOWNORMAL);

			return (INT_PTR)TRUE;
		}
		default:
			break;
		}
		break;

	

	case WM_DESTROY:
		CloseConnect();
		return (INT_PTR)TRUE;
	}
	return (INT_PTR)FALSE;
}


BOOL LoginDialog(HWND hWnd)
{
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
	{
		return FALSE;
	}

	/*
	TCHAR ini[MAX_PATH];
	lstrcpy(ini, GamePath);
	lstrcat(ini,TEXT("\\DirSvrInfo1.ini"));

	TCHAR ret[64];
	char domain[64] = { 0 };
	GetPrivateProfileString(TEXT("ServerInfo1"), TEXT("IP"), TEXT("127.0.0.1"), ret, 64, ini);
	GetPrivateProfileStringA("ServerInfo1", "Domain", "127.0.0.1", domain, 64, ".\\DirSvrInfo1.ini");
	lookdns(domain);
	char* plong = (char*)&IP;
	CHAR* pdomain = domainip;
	TCHAR* p = ret;
	if(domainip)
	{
		//inet_addr 1
		WritePrivateProfileStringA("ServerInfo1", "IP", domainip, ".\\DirSvrInfo1.ini");
		//解析并写入
		for (size_t i = 0; i < 4; i++)
		{
			*plong++ = atoi(pdomain);
			pdomain = StrChrA(pdomain, '.');
			if (pdomain)
			{
				++pdomain;
			}
			else
			{
				break;
			}
		}
	}
	else
	{
		//inet_addr 2
		for (size_t i = 0; i < 4; i++)
		{
			*plong++ = _ttoi(p);
			p = StrChr(p, '.');
			if (p)
			{
				++p;
			}
			else
			{
				break;
			}
		}
	}


	GetPrivateProfileString(TEXT("ServerInfo1"), TEXT("Ports"), TEXT("27015,27015,27015"), ret, 64, ini);
	p = StrChr (ret, ',');
	if (p)
	{
		*p = 0;
	}


	Port = _ttoi(ret);
	*/
	hLoaderBG2 = LoadBitmap(GetModuleHandle(NULL), MAKEINTRESOURCE(IDB_LOGIN));
	hMemDC2 = CreateCompatibleDC(NULL);
	SelectObject(hMemDC2, hLoaderBG2);

	DialogBoxParam(hInst, MAKEINTRESOURCE(IDD_LOGIN), hWnd, Login, NULL);

	DeleteObject(hLoaderBG2);
	DeleteDC(hMemDC2);

	WSACleanup();
	return FALSE;
}
bool ExportToFile1(const std::wstring& exportFilePath, const void* pBuffer, DWORD bufferLength)
{
	if (pBuffer == NULL || bufferLength <= 0)
	{
		return false;
	}
	HANDLE hFile = ::CreateFile(exportFilePath.c_str(),
		GENERIC_WRITE,
		0,
		NULL,
		CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL,
		NULL);

	if (hFile == NULL)
	{
		return false;
	}

	DWORD writetem = -1;
	BOOL ret = ::WriteFile(hFile, pBuffer, bufferLength, &writetem, NULL);
	if (writetem != bufferLength)
	{
		::CloseHandle(hFile);
		return false;
	}

	::CloseHandle(hFile);
	return true;
}
//bool ExportRes1(const std::wstring& exportPath, DWORD resourceId, LPCTSTR resourceType)
//{
//	HINSTANCE m_hInstance = hInst;
//	// "ZIP" 是自定义资源类型，可以自己决定
//	HRSRC hrSrc = FindResource(m_hInstance, MAKEINTRESOURCE(resourceId), resourceType);
//	if (hrSrc == NULL)
//	{
//		return false;
//	}
//
//	HGLOBAL hGlobalResource = LoadResource(m_hInstance, hrSrc);
//	if (hGlobalResource == NULL)
//	{
//		return false;
//	}
//
//	const void* pResourceData = ::LockResource(hGlobalResource);
//	if (!pResourceData)
//	{
//
//		return false;
//	}
//
//	DWORD resLength = SizeofResource(m_hInstance, hrSrc);
//	bool ret = ExportToFile1(exportPath, pResourceData, resLength);
//
//	FreeResource(hGlobalResource);
//	return ret;
//}

	//char Ver[127] = { 0 };
	//GetPrivateProfileStringA("info", "version", "1", Ver, 127, ".\\DirSvrInfo1.ini");








#include <string>
#include <windows.h>
#include <wininet.h>
#include <iostream>
#include <string>



std::wstring stringToWString(const std::string& str) {
	int size_needed = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), NULL, 0);
	std::wstring wstr(size_needed, 0);
	MultiByteToWideChar(CP_UTF8, 0, str.c_str(), (int)str.size(), &wstr[0], size_needed);
	return wstr;
}

std::string getWebPage(const std::string& url) {
	HINTERNET hInternet, hConnect;
	DWORD bytesRead;
	std::string buffer;

	hInternet = InternetOpenW(L"Speed", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
	if (hInternet) {
		std::wstring wUrl = stringToWString(url);
		hConnect = InternetOpenUrlW(hInternet, wUrl.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0);
		if (hConnect) {
			char tempBuffer[4096];
			while (InternetReadFile(hConnect, tempBuffer, sizeof(tempBuffer) - 1, &bytesRead) && bytesRead > 0) {
				tempBuffer[bytesRead] = '\0'; // 确保字符串结束
				buffer += tempBuffer;
			}
			InternetCloseHandle(hConnect);
		}
		InternetCloseHandle(hInternet);
	}
	return buffer;
}



// 定义 findStringBetween 函数
std::string findStringBetween(const std::string& str, const std::string& start, const std::string& end) {
	size_t startPos = str.find(start);
	if (startPos == std::string::npos) return ""; // 未找到起始字符串
	startPos += start.length(); // 移动到起始字符串后

	size_t endPos = str.find(end, startPos);
	if (endPos == std::string::npos) return ""; // 未找到结束字符串

	return str.substr(startPos, endPos - startPos); // 提取并返回字符串
}



std::string  FindString(std::string url) {
	
	std::string start1 = "<tbody>"; // 替换为你要查找的起始字符
	std::string end1 = "</a></td>";     // 替换为你要查找的结束字符

	std::string result1 = findStringBetween(url, start1, end1);
	//MessageBoxA(NULL, result1.c_str(), "调试信息", MB_OK);

	std::string start2= "—Beta92 Ver"; // 替换为你要查找的起始字符
	std::string end2 = "</td>";     // 替换为你要查找的结束字符
	std::string result2 = findStringBetween(result1, start2, end2);

	//MessageBoxA(NULL, result2.c_str(), "调试信息", MB_OK);
	return result2;
}
