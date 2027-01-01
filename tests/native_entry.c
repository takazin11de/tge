#include <windows.h>
#include <commctrl.h>
#include <ws2tcpip.h>
#include <ole2.h>
#include <winmm.h>
#include <dwmapi.h>
#include <stdio.h>
int main(void){
 if(!GetCurrentProcessId()||!GetModuleHandle(NULL))return 1;
 HBRUSH brush=CreateSolidBrush(RGB(1,2,3));
 if(!brush||!DeleteObject(brush))return 2;
 HKEY key;
 if(RegOpenKeyEx(HKEY_CURRENT_USER,TEXT("Software"),0,KEY_READ,&key))return 3;
 RegCloseKey(key);
 int n=0;LPWSTR*av=CommandLineToArgvW(GetCommandLine(),&n);
 if(!av)return 4;LocalFree(av);
 if(CommDlgExtendedError()!=0)return 5;
 INITCOMMONCONTROLSEX ctl={sizeof(INITCOMMONCONTROLSEX),ICC_STANDARD_CLASSES};
 if(!InitCommonControlsEx(&ctl))return 6;
 WSADATA data;
 if(WSAStartup(MAKEWORD(2,2),&data))return 7;
 WSACleanup();
 GUID g;if(FAILED(CoCreateGuid(&g)))return 8;
 BSTR b=SysAllocString(TEXT("日本語"));if(!b||SysStringLen(b)!=3)return 9;
 SysFreeString(b);
 BOOL enabled;
 if(FAILED(DwmIsCompositionEnabled(&enabled)))return 10;
 printf("tick %lu\n",timeGetTime());
 HDC dc=GetDC(NULL);if(!dc)return 11;ReleaseDC(NULL,dc);
 return 42;
}
