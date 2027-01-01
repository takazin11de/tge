#pragma once
#include <_wcc_win.h>

#pragma wcc_lib kernel32

BOOL DuplicateHandle(HANDLE,HANDLE,HANDLE,LPHANDLE,DWORD,BOOL,DWORD);
BOOL GetHandleInformation(HANDLE,LPDWORD);
BOOL SetHandleInformation(HANDLE,DWORD,DWORD);

#define DUPLICATE_CLOSE_SOURCE 1
#define DUPLICATE_SAME_ACCESS 2
#define HANDLE_FLAG_INHERIT 1
#define HANDLE_FLAG_PROTECT_FROM_CLOSE 2

BOOL CloseHandle(HANDLE);
