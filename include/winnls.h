#pragma once
#include <_wcc_win.h>

#pragma wcc_lib kernel32

int MultiByteToWideChar(UINT,DWORD,LPCSTR,int,LPWSTR,int);
int WideCharToMultiByte(UINT,DWORD,LPCWSTR,int,LPSTR,int,LPCSTR,LPBOOL);
UINT GetACP(void);
UINT GetOEMCP(void);
BOOL IsValidCodePage(UINT);
int CompareStringA(LCID,DWORD,LPCSTR,int,LPCSTR,int);
int CompareStringW(LCID,DWORD,LPCWSTR,int,LPCWSTR,int);
int CompareStringOrdinal(LPCWSTR,int,LPCWSTR,int,BOOL);
LCID GetUserDefaultLCID(void);
LCID GetSystemDefaultLCID(void);
LANGID GetUserDefaultLangID(void);
LANGID GetSystemDefaultLangID(void);
int GetLocaleInfoA(LCID,LCTYPE,LPSTR,int);
int GetLocaleInfoW(LCID,LCTYPE,LPWSTR,int);
int GetUserDefaultLocaleName(LPWSTR,int);

#define CP_ACP 0
#define CP_OEMCP 1
#define CP_MACCP 2
#define CP_THREAD_ACP 3
#define CP_UTF7 65000
#define CP_UTF8 65001
#define MB_ERR_INVALID_CHARS 8
#define WC_ERR_INVALID_CHARS 128
#define WC_NO_BEST_FIT_CHARS 1024
#define LOCALE_NAME_MAX_LENGTH 85
#define LOCALE_USER_DEFAULT 1024
#define LOCALE_SYSTEM_DEFAULT 2048
#define CSTR_LESS_THAN 1
#define CSTR_EQUAL 2
#define CSTR_GREATER_THAN 3
#define NORM_IGNORECASE 1

#ifdef UNICODE
#define CompareString CompareStringW
#define GetLocaleInfo GetLocaleInfoW
#else
#define CompareString CompareStringA
#define GetLocaleInfo GetLocaleInfoA
#endif
