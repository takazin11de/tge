#include <windows.h>
static LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
 if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
 if(msg==WM_PAINT){
  PAINTSTRUCT ps;
  HDC dc=BeginPaint(hwnd,&ps);
  TextOut(dc,20,20,TEXT("こんにちは"),5);
  EndPaint(hwnd,&ps);return 0;
 }
 return DefWindowProc(hwnd,msg,wp,lp);
}
int main(void){
 WNDCLASS wc={};
 wc.lpfnWndProc=WindowProc;
 wc.hInstance=GetModuleHandle(NULL);
 wc.lpszClassName=TEXT("TgeWindowClass");
 wc.hCursor=LoadCursor(NULL,IDC_ARROW);
 if(!RegisterClass(&wc))return 1;
 HWND hwnd=CreateWindowEx(0,wc.lpszClassName,TEXT("日本語"),WS_OVERLAPPEDWINDOW,
 CW_USEDEFAULT,CW_USEDEFAULT,480,240,NULL,NULL,wc.hInstance,NULL);
 if(!hwnd)return 2;
 ShowWindow(hwnd,SW_SHOW);
 MSG msg;
 while(GetMessage(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessage(&msg);}
 return 0;
}
