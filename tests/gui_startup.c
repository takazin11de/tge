#include <windows.h>
int WINAPI wWinMain(HINSTANCE h,HINSTANCE prev,LPWSTR args,int show){
 return h&&!prev&&args[0]==0x65e5&&args[1]==0x672c&&args[2]==0&&show>=0?42:1;
}
