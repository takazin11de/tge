#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <ole2.h>
#include <dwmapi.h>
#include <stddef.h>
static_assert(sizeof(DWM_BLURBEHIND)==20 && alignof(DWM_BLURBEHIND)==1);
static_assert(offsetof(DWM_BLURBEHIND,hRgnBlur)==8 && offsetof(DWM_BLURBEHIND,fTransitionOnMaximized)==16);
static_assert(sizeof(IMAGE_DOS_HEADER)==64 && alignof(IMAGE_DOS_HEADER)==2);
static_assert(offsetof(IMAGE_DOS_HEADER,e_lfanew)==60);
static_assert(INET_ADDRSTRLEN==22 && INET6_ADDRSTRLEN==65);
static_assert(CLSCTX_INPROC_SERVER==1 && CLSCTX_INPROC_HANDLER==2 && CLSCTX_LOCAL_SERVER==4 && CLSCTX_REMOTE_SERVER==16);
static_assert(COINIT_APARTMENTTHREADED==2 && COINIT_MULTITHREADED==0 && COINIT_DISABLE_OLE1DDE==4 && COINIT_SPEED_OVER_MEMORY==8);
static_assert(DWMWA_CLOAKED==14 && DWMWA_EXTENDED_FRAME_BOUNDS==9 && DWMWA_USE_IMMERSIVE_DARK_MODE==20);
static_assert(DWMWA_WINDOW_CORNER_PREFERENCE==33 && DWMWA_BORDER_COLOR==34 && DWMWA_CAPTION_COLOR==35);
static_assert(DWMWA_TEXT_COLOR==36 && DWMWA_SYSTEMBACKDROP_TYPE==38);
static_assert(DWMWCP_DEFAULT==0 && DWMWCP_DONOTROUND==1 && DWMWCP_ROUND==2 && DWMWCP_ROUNDSMALL==3);
static_assert(IPPROTO_TCP==6 && IPPROTO_UDP==17);
#pragma pack(push,2)
struct A {char a; int b;};
#pragma pack(push,1)
struct B {char a; int b;};
#pragma pack(pop)
struct C {char a; int b;};
#pragma pack(pop)
struct D {char a; int b;};
static_assert(sizeof(struct A)==6 && sizeof(struct B)==5 && sizeof(struct C)==6 && sizeof(struct D)==8);
struct Outer {char x; DWM_BLURBEHIND b[2];};
static_assert(sizeof(struct Outer)==41);
int main(void){
 struct Outer obj={0};
 obj.b[1].fEnable=42;
 return obj.b[1].fEnable;
}
