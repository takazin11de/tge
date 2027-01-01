#pragma once
#include <_wcc_win.h>

#pragma wcc_lib version

DWORD GetFileVersionInfoSizeA(LPCSTR,LPDWORD);
DWORD GetFileVersionInfoSizeW(LPCWSTR,LPDWORD);
BOOL GetFileVersionInfoA(LPCSTR,DWORD,DWORD,LPVOID);
BOOL GetFileVersionInfoW(LPCWSTR,DWORD,DWORD,LPVOID);
BOOL VerQueryValueA(LPCVOID,LPCSTR,LPVOID*,PUINT);
BOOL VerQueryValueW(LPCVOID,LPCWSTR,LPVOID*,PUINT);
DWORD VerLanguageNameA(DWORD,LPSTR,DWORD);
DWORD VerLanguageNameW(DWORD,LPWSTR,DWORD);

typedef struct tagVS_FIXEDFILEINFO {DWORD dwSignature,dwStrucVersion,dwFileVersionMS,dwFileVersionLS,dwProductVersionMS,dwProductVersionLS,dwFileFlagsMask,dwFileFlags,dwFileOS,dwFileType,dwFileSubtype,dwFileDateMS,dwFileDateLS;} VS_FIXEDFILEINFO;

#define VS_FFI_SIGNATURE 0xfeef04bdUL
#define VS_FF_DEBUG 1
#define VS_FF_PRERELEASE 2
#define VFT_APP 1
#define VFT_DLL 2

#ifdef UNICODE
#define GetFileVersionInfoSize GetFileVersionInfoSizeW
#define GetFileVersionInfo GetFileVersionInfoW
#define VerQueryValue VerQueryValueW
#define VerLanguageName VerLanguageNameW
#else
#define GetFileVersionInfoSize GetFileVersionInfoSizeA
#define GetFileVersionInfo GetFileVersionInfoA
#define VerQueryValue VerQueryValueA
#define VerLanguageName VerLanguageNameA
#endif
