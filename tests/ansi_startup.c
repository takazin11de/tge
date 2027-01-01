#include <windows.h>
int WINAPI WinMain(HINSTANCE h,HINSTANCE prev,LPSTR args,int show){
 return h&&!prev&&args[0]==65&&args[1]==66&&args[2]==0&&show>=0?42:1;
}
