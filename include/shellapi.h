#pragma wcc_lib kernel32
#pragma wcc_lib shell32
#pragma once
#include <_wcc_win.h>
HINSTANCE ShellExecuteW(HWND,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,int);
LPWSTR*CommandLineToArgvW(LPCWSTR,int*);
HLOCAL LocalFree(HLOCAL);

HINSTANCE ShellExecuteA(HWND,LPCSTR,LPCSTR,LPCSTR,LPCSTR,int);

#ifdef UNICODE
#define ShellExecute ShellExecuteW
#else
#define ShellExecute ShellExecuteA
#endif
