#pragma once
#include <_wcc_win.h>

#pragma wcc_lib kernel32

UINT GetErrorMode(void);
UINT SetErrorMode(UINT);
DWORD GetThreadErrorMode(void);
BOOL SetThreadErrorMode(DWORD,LPDWORD);

DWORD GetLastError(void);

void SetLastError(DWORD);
