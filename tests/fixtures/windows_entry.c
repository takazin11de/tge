#include <windows.h>
#include <commctrl.h>
#include <ws2tcpip.h>
#include <ole2.h>
#include <winmm.h>
#include <dwmapi.h>
#if !defined(UNICODE) || !defined(_UNICODE) || !_WIN64
#error missing Unicode
#endif
static_assert(sizeof(IMAGE_DOS_HEADER)==64 && sizeof(IMAGE_FILE_HEADER)==20);
static_assert(sizeof(HWND)==8 && sizeof(LONG)==4 && sizeof(WCHAR)==2);
static_assert(sizeof(MSG)==48 && sizeof(WNDCLASS)==72 && sizeof(PAINTSTRUCT)==72);
static_assert(sizeof(OPENFILENAME)==152 && sizeof(WSADATA)==408 && sizeof(SOCKADDR_IN)==16);
static_assert(sizeof(GUID)==16 && sizeof(OVERLAPPED)==32 && sizeof(ADDRINFO)==48);
int main(void){
 TCHAR s[]=TEXT("日本語");
 if(s[0]!=0x65e5||RGB(1,2,3)!=0x030201||MAKEWORD(2,2)!=514)return 1;
 return 42;
}
