#pragma wcc_lib kernel32
#pragma once
#include <_wcc_win.h>
typedef INT_PTR(*FARPROC)(void);
HMODULE LoadLibraryW(LPCWSTR);
BOOL FreeLibrary(HMODULE);
FARPROC GetProcAddress(HMODULE,LPCSTR);
HMODULE GetModuleHandleW(LPCWSTR);
DWORD GetModuleFileNameW(HMODULE,LPWSTR,DWORD);

HRSRC FindResourceA(HMODULE,LPCSTR,LPCSTR);
HRSRC FindResourceW(HMODULE,LPCWSTR,LPCWSTR);
HGLOBAL LoadResource(HMODULE,HRSRC);
LPVOID LockResource(HGLOBAL);
DWORD SizeofResource(HMODULE,HRSRC);
BOOL GetModuleHandleExA(DWORD,LPCSTR,HMODULE*);
BOOL GetModuleHandleExW(DWORD,LPCWSTR,HMODULE*);

#define GET_MODULE_HANDLE_EX_FLAG_PIN 1
#define GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT 2
#define GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS 4

HMODULE LoadLibraryA(LPCSTR);

HMODULE GetModuleHandleA(LPCSTR);

DWORD GetModuleFileNameA(HMODULE,LPSTR,DWORD);

#ifdef UNICODE
#define LoadLibrary LoadLibraryW
#define GetModuleHandle GetModuleHandleW
#define GetModuleFileName GetModuleFileNameW
#define FindResource FindResourceW
#define GetModuleHandleEx GetModuleHandleExW
#else
#define LoadLibrary LoadLibraryA
#define GetModuleHandle GetModuleHandleA
#define GetModuleFileName GetModuleFileNameA
#define FindResource FindResourceA
#define GetModuleHandleEx GetModuleHandleExA
#endif

typedef PVOID DLL_DIRECTORY_COOKIE;
typedef BOOL (*ENUMRESNAMEPROCA)(HMODULE,LPCSTR,LPSTR,LONG_PTR);
typedef BOOL (*ENUMRESNAMEPROCW)(HMODULE,LPCWSTR,LPWSTR,LONG_PTR);
typedef BOOL (*ENUMRESTYPEPROCA)(HMODULE,LPSTR,LONG_PTR);
typedef BOOL (*ENUMRESTYPEPROCW)(HMODULE,LPWSTR,LONG_PTR);
typedef BOOL (*ENUMRESLANGPROCA)(HMODULE,LPCSTR,LPCSTR,WORD,LONG_PTR);
typedef BOOL (*ENUMRESLANGPROCW)(HMODULE,LPCWSTR,LPCWSTR,WORD,LONG_PTR);
#ifdef UNICODE
typedef ENUMRESNAMEPROCW ENUMRESNAMEPROC;
typedef ENUMRESTYPEPROCW ENUMRESTYPEPROC;
typedef ENUMRESLANGPROCW ENUMRESLANGPROC;
#else
typedef ENUMRESNAMEPROCA ENUMRESNAMEPROC;
typedef ENUMRESTYPEPROCA ENUMRESTYPEPROC;
typedef ENUMRESLANGPROCA ENUMRESLANGPROC;
#endif
HMODULE LoadLibraryExA(LPCSTR,HANDLE,DWORD);
HMODULE LoadLibraryExW(LPCWSTR,HANDLE,DWORD);
BOOL DisableThreadLibraryCalls(HMODULE);
DLL_DIRECTORY_COOKIE AddDllDirectory(PCWSTR);
BOOL RemoveDllDirectory(DLL_DIRECTORY_COOKIE);
BOOL SetDefaultDllDirectories(DWORD);
BOOL SetDllDirectoryA(LPCSTR);
BOOL SetDllDirectoryW(LPCWSTR);
DWORD GetDllDirectoryA(DWORD,LPSTR);
DWORD GetDllDirectoryW(DWORD,LPWSTR);
void FreeLibraryAndExitThread(HMODULE,DWORD);
BOOL FreeResource(HGLOBAL);
HRSRC FindResourceExA(HMODULE,LPCSTR,LPCSTR,WORD);
HRSRC FindResourceExW(HMODULE,LPCWSTR,LPCWSTR,WORD);
BOOL EnumResourceNamesA(HMODULE,LPCSTR,ENUMRESNAMEPROCA,LONG_PTR);
BOOL EnumResourceNamesW(HMODULE,LPCWSTR,ENUMRESNAMEPROCW,LONG_PTR);
BOOL EnumResourceNamesExA(HMODULE,LPCSTR,ENUMRESNAMEPROCA,LONG_PTR,DWORD,LANGID);
BOOL EnumResourceNamesExW(HMODULE,LPCWSTR,ENUMRESNAMEPROCW,LONG_PTR,DWORD,LANGID);
BOOL EnumResourceLanguagesA(HMODULE,LPCSTR,LPCSTR,ENUMRESLANGPROCA,LONG_PTR);
BOOL EnumResourceLanguagesW(HMODULE,LPCWSTR,LPCWSTR,ENUMRESLANGPROCW,LONG_PTR);
BOOL EnumResourceLanguagesExA(HMODULE,LPCSTR,LPCSTR,ENUMRESLANGPROCA,LONG_PTR,DWORD,LANGID);
BOOL EnumResourceLanguagesExW(HMODULE,LPCWSTR,LPCWSTR,ENUMRESLANGPROCW,LONG_PTR,DWORD,LANGID);
BOOL EnumResourceTypesA(HMODULE,ENUMRESTYPEPROCA,LONG_PTR);
BOOL EnumResourceTypesW(HMODULE,ENUMRESTYPEPROCW,LONG_PTR);
BOOL EnumResourceTypesExA(HMODULE,ENUMRESTYPEPROCA,LONG_PTR,DWORD,LANGID);
BOOL EnumResourceTypesExW(HMODULE,ENUMRESTYPEPROCW,LONG_PTR,DWORD,LANGID);
HANDLE BeginUpdateResourceA(LPCSTR,BOOL);
HANDLE BeginUpdateResourceW(LPCWSTR,BOOL);
BOOL EndUpdateResourceA(HANDLE,BOOL);
BOOL EndUpdateResourceW(HANDLE,BOOL);
BOOL UpdateResourceA(HANDLE,LPCSTR,LPCSTR,WORD,LPVOID,DWORD);
BOOL UpdateResourceW(HANDLE,LPCWSTR,LPCWSTR,WORD,LPVOID,DWORD);
#ifdef UNICODE
#define LoadLibraryEx LoadLibraryExW
#define SetDllDirectory SetDllDirectoryW
#define GetDllDirectory GetDllDirectoryW
#define FindResourceEx FindResourceExW
#define EnumResourceNames EnumResourceNamesW
#define EnumResourceNamesEx EnumResourceNamesExW
#define EnumResourceLanguages EnumResourceLanguagesW
#define EnumResourceLanguagesEx EnumResourceLanguagesExW
#define EnumResourceTypes EnumResourceTypesW
#define EnumResourceTypesEx EnumResourceTypesExW
#define BeginUpdateResource BeginUpdateResourceW
#define EndUpdateResource EndUpdateResourceW
#define UpdateResource UpdateResourceW
#else
#define LoadLibraryEx LoadLibraryExA
#define SetDllDirectory SetDllDirectoryA
#define GetDllDirectory GetDllDirectoryA
#define FindResourceEx FindResourceExA
#define EnumResourceNames EnumResourceNamesA
#define EnumResourceNamesEx EnumResourceNamesExA
#define EnumResourceLanguages EnumResourceLanguagesA
#define EnumResourceLanguagesEx EnumResourceLanguagesExA
#define EnumResourceTypes EnumResourceTypesA
#define EnumResourceTypesEx EnumResourceTypesExA
#define BeginUpdateResource BeginUpdateResourceA
#define EndUpdateResource EndUpdateResourceA
#define UpdateResource UpdateResourceA
#endif
#define LOAD_LIBRARY_AS_DATAFILE 2
#define LOAD_WITH_ALTERED_SEARCH_PATH 8
#define LOAD_LIBRARY_AS_IMAGE_RESOURCE 32
#define LOAD_LIBRARY_AS_DATAFILE_EXCLUSIVE 64
#define LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR 256
#define LOAD_LIBRARY_SEARCH_APPLICATION_DIR 512
#define LOAD_LIBRARY_SEARCH_USER_DIRS 1024
#define LOAD_LIBRARY_SEARCH_SYSTEM32 2048
#define LOAD_LIBRARY_SEARCH_DEFAULT_DIRS 4096
#define RESOURCE_ENUM_LN 1
#define RESOURCE_ENUM_MUI 2
#define RESOURCE_ENUM_MUI_SYSTEM 4
#define RESOURCE_ENUM_VALIDATE 8
