#include "windows_api_headers.h"
#include "windows_api_signatures.h"
#include "windows_api_layout.h"
#ifdef UNICODE
static_assert(_Generic(&OpenSCManager,check_OpenSCManagerW:1,default:0),"Win64 alias or alignment");
static_assert(_Generic(&SetupDiGetClassDevs,check_SetupDiGetClassDevsW:1,default:0),"Win64 alias or alignment");
#else
static_assert(_Generic(&OpenSCManager,check_OpenSCManagerA:1,default:0),"Win64 alias or alignment");
static_assert(_Generic(&SetupDiGetClassDevs,check_SetupDiGetClassDevsA:1,default:0),"Win64 alias or alignment");
#endif
static_assert(sizeof(void*)==8,"Win64 alias or alignment");
struct PackRestored {char c;void *p;};
static_assert(offsetof(struct PackRestored,p)==8,"Win64 alias or alignment");
// Record the last call even if the child hangs, without a buffered CRT stream.
#define STEP(name) do { DWORD written=0; WriteFile(GetStdHandle(STD_ERROR_HANDLE),name "\n",sizeof(name "\n")-1,&written,0); } while(0)
static int probe(void){
 // Parse a local string. Do not send a request or resolve a name.
 URL_COMPONENTS url={0};
 url.dwStructSize=sizeof(url);
 url.dwHostNameLength=(DWORD)-1;
 url.dwUrlPathLength=(DWORD)-1;
 STEP("WinHttpCrackUrl");
 if(!WinHttpCrackUrl(L"https://example.invalid:8443/tge",0,0,&url))return 1;
 if(url.nPort!=8443 || url.dwHostNameLength!=15 || url.dwUrlPathLength!=4 ||
    !url.lpszUrlPath || url.lpszUrlPath[1]!='t')return 2;
 STEP("WinHttpOpen");
 HINTERNET h=WinHttpOpen(L"TGE ABI",WINHTTP_ACCESS_TYPE_NO_PROXY,0,0,0);
 if(!h)return 3;
 STEP("WinHttpCloseHandle");
 if(!WinHttpCloseHandle(h))return 3;
 DWORD count=0;
 STEP("GetNumberOfInterfaces");
 if(GetNumberOfInterfaces(&count)!=NO_ERROR)return 4;
 ULONG size=0;
 STEP("GetAdaptersAddresses");
 ULONG rc=GetAdaptersAddresses(AF_UNSPEC,0,0,0,&size);
 if(rc!=ERROR_NO_DATA && (rc!=ERROR_BUFFER_OVERFLOW || !size))return 5;
 STEP("SetupDiCreateDeviceInfoList");
 HDEVINFO list=SetupDiCreateDeviceInfoList(0,0);
 if(list==INVALID_HANDLE_VALUE)return 6;
 STEP("SetupDiDestroyDeviceInfoList");
 if(!SetupDiDestroyDeviceInfoList(list))return 6;
 STEP("OpenSCManager");
 SC_HANDLE scm=OpenSCManager(0,0,SC_MANAGER_CONNECT);
 if(scm){STEP("CloseServiceHandle");if(!CloseServiceHandle(scm))return 7;}
 else if(GetLastError()!=ERROR_ACCESS_DENIED)return 8;
 return 42;
}
int main(void){
 int result=probe();
 STEP("ExitProcess");
 ExitProcess((UINT)result);
 return result;
}
