#include <windows.h>
#include <windowsx.h>
#include <dwmapi.h>
#include <commctrl.h>
#include <ole2.h>
#include <stddef.h>
static_assert(sizeof(SYSTEM_INFO)==48 && offsetof(SYSTEM_INFO,dwActiveProcessorMask)==24);
static_assert(sizeof(MEMORYSTATUSEX)==64 && sizeof(MEMORY_BASIC_INFORMATION)==48);
static_assert(sizeof(WIN32_FIND_DATAW)==592 && sizeof(WIN32_FIND_DATAA)==320);
static_assert(sizeof(WNDCLASSEXW)==80 && offsetof(WNDCLASSEXW,hIconSm)==72);
static_assert(sizeof(STARTUPINFOW)==104 && sizeof(PROCESS_INFORMATION)==24);
static_assert(sizeof(WINDOWPLACEMENT)==44 && sizeof(CREATESTRUCTW)==80);
static_assert(sizeof(MENUITEMINFOW)==80 && sizeof(MINMAXINFO)==40);
static_assert(sizeof(BITMAP)==32 && sizeof(BITMAPINFOHEADER)==40);
static_assert(sizeof(LOGFONTA)==60 && sizeof(LOGFONTW)==92);
static_assert(sizeof(CRITICAL_SECTION)==40 && sizeof(SRWLOCK)==8);
static_assert(sizeof(CONSOLE_SCREEN_BUFFER_INFO)==22 && sizeof(TIME_ZONE_INFORMATION)==172);
static_assert(sizeof(VS_FIXEDFILEINFO)==52 && sizeof(DWM_BLURBEHIND)==20);
static_assert(sizeof(OVERLAPPED)==32 && offsetof(OVERLAPPED,Pointer)==16);
static_assert(sizeof(TCHAR)==2 && sizeof(WIN32_FIND_DATA)==592);
int main(void){
 LARGE_INTEGER n={0}; n.HighPart=1;n.LowPart=2;
 if(n.QuadPart!=4294967298LL)return 1;
 if(GET_X_LPARAM(MAKELPARAM(-10,3))!=-10 || GET_Y_LPARAM(MAKELPARAM(2,-4))!=-4)return 2;
 if(GetGValue(RGB(1,2,3))!=2 || LOWORD(MAKEWPARAM(42,1))!=42)return 3;
 if(WM_ENDSESSION!=22 || WM_DPICHANGED!=0x02e0 || VK_F12!=123)return 4;
 return 42;
}
