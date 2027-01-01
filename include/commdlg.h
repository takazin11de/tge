#pragma wcc_lib comdlg32
#pragma once
#include <_wcc_win.h>
typedef UINT_PTR(*LPOFNHOOKPROC)(HWND,UINT,WPARAM,LPARAM);typedef struct {DWORD lStructSize;HWND hwndOwner;HINSTANCE hInstance;LPCWSTR lpstrFilter;LPWSTR lpstrCustomFilter;DWORD nMaxCustFilter,nFilterIndex;LPWSTR lpstrFile;DWORD nMaxFile;LPWSTR lpstrFileTitle;DWORD nMaxFileTitle;LPCWSTR lpstrInitialDir,lpstrTitle;DWORD Flags;WORD nFileOffset,nFileExtension;LPCWSTR lpstrDefExt;LPARAM lCustData;LPOFNHOOKPROC lpfnHook;LPCWSTR lpTemplateName;LPVOID pvReserved;DWORD dwReserved,FlagsEx;}OPENFILENAMEW;
typedef struct {DWORD lStructSize;HWND hwndOwner;HINSTANCE hInstance;LPCSTR lpstrFilter;LPSTR lpstrCustomFilter;DWORD nMaxCustFilter,nFilterIndex;LPSTR lpstrFile;DWORD nMaxFile;LPSTR lpstrFileTitle;DWORD nMaxFileTitle;LPCSTR lpstrInitialDir,lpstrTitle;DWORD Flags;WORD nFileOffset,nFileExtension;LPCSTR lpstrDefExt;LPARAM lCustData;LPOFNHOOKPROC lpfnHook;LPCSTR lpTemplateName;LPVOID pvReserved;DWORD dwReserved,FlagsEx;}OPENFILENAMEA;
BOOL GetOpenFileNameW(OPENFILENAMEW*);
BOOL GetSaveFileNameW(OPENFILENAMEW*);
DWORD CommDlgExtendedError(void);

#define OFN_EXPLORER 0x80000
#define OFN_PATHMUSTEXIST 2048
#define OFN_FILEMUSTEXIST 4096

#ifdef UNICODE
typedef OPENFILENAMEW OPENFILENAME;
#else
typedef OPENFILENAMEA OPENFILENAME;
#endif

typedef OPENFILENAMEA *LPOPENFILENAMEA;typedef OPENFILENAMEW *LPOPENFILENAMEW;

#ifdef UNICODE
typedef LPOPENFILENAMEW LPOPENFILENAME;
#else
typedef LPOPENFILENAMEA LPOPENFILENAME;
#endif

#define OFN_READONLY 1
#define OFN_OVERWRITEPROMPT 2
#define OFN_HIDEREADONLY 4
#define OFN_NOCHANGEDIR 8
#define OFN_SHOWHELP 16
#define OFN_ENABLEHOOK 32
#define OFN_ALLOWMULTISELECT 512
#define OFN_CREATEPROMPT 8192
#define OFN_DONTADDTORECENT 0x02000000
#define OFN_ENABLESIZING 0x00800000

BOOL GetOpenFileNameA(OPENFILENAMEA*);

BOOL GetSaveFileNameA(OPENFILENAMEA*);

#ifdef UNICODE
#define GetOpenFileName GetOpenFileNameW
#define GetSaveFileName GetSaveFileNameW
#else
#define GetOpenFileName GetOpenFileNameA
#define GetSaveFileName GetSaveFileNameA
#endif
