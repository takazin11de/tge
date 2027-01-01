#pragma once
#include <_wcc_win.h>

#pragma wcc_lib kernel32

BOOL SetCurrentDirectoryA(LPCSTR);
BOOL SetCurrentDirectoryW(LPCWSTR);
DWORD GetCurrentDirectoryA(DWORD,LPSTR);
DWORD GetCurrentDirectoryW(DWORD,LPWSTR);
DWORD GetEnvironmentVariableA(LPCSTR,LPSTR,DWORD);
DWORD GetEnvironmentVariableW(LPCWSTR,LPWSTR,DWORD);
BOOL SetEnvironmentVariableA(LPCSTR,LPCSTR);
BOOL SetEnvironmentVariableW(LPCWSTR,LPCWSTR);
DWORD ExpandEnvironmentStringsA(LPCSTR,LPSTR,DWORD);
DWORD ExpandEnvironmentStringsW(LPCWSTR,LPWSTR,DWORD);
DWORD SearchPathA(LPCSTR,LPCSTR,LPCSTR,DWORD,LPSTR,LPSTR*);
DWORD SearchPathW(LPCWSTR,LPCWSTR,LPCWSTR,DWORD,LPWSTR,LPWSTR*);
BOOL SetStdHandle(DWORD,HANDLE);

LPWSTR GetCommandLineW(void);

HANDLE GetStdHandle(DWORD);

LPSTR GetCommandLineA(void);

#ifdef UNICODE
#define SetCurrentDirectory SetCurrentDirectoryW
#define GetCurrentDirectory GetCurrentDirectoryW
#define GetEnvironmentVariable GetEnvironmentVariableW
#define SetEnvironmentVariable SetEnvironmentVariableW
#define ExpandEnvironmentStrings ExpandEnvironmentStringsW
#define SearchPath SearchPathW
#define GetCommandLine GetCommandLineW
#else
#define SetCurrentDirectory SetCurrentDirectoryA
#define GetCurrentDirectory GetCurrentDirectoryA
#define GetEnvironmentVariable GetEnvironmentVariableA
#define SetEnvironmentVariable SetEnvironmentVariableA
#define ExpandEnvironmentStrings ExpandEnvironmentStringsA
#define SearchPath SearchPathA
#define GetCommandLine GetCommandLineA
#endif

LPWSTR GetEnvironmentStringsW(void);
LPSTR GetEnvironmentStrings(void);
#ifdef UNICODE
#define GetEnvironmentStrings GetEnvironmentStringsW
#else
#define GetEnvironmentStringsA GetEnvironmentStrings
#endif
BOOL FreeEnvironmentStringsA(LPSTR);
BOOL FreeEnvironmentStringsW(LPWSTR);
BOOL SetEnvironmentStringsW(LPWSTR);
BOOL NeedCurrentDirectoryForExePathA(LPCSTR);
BOOL NeedCurrentDirectoryForExePathW(LPCWSTR);
BOOL SetStdHandleEx(DWORD,HANDLE,PHANDLE);
#ifdef UNICODE
#define FreeEnvironmentStrings FreeEnvironmentStringsW
#define NeedCurrentDirectoryForExePath NeedCurrentDirectoryForExePathW
#else
#define FreeEnvironmentStrings FreeEnvironmentStringsA
#define NeedCurrentDirectoryForExePath NeedCurrentDirectoryForExePathA
#endif
