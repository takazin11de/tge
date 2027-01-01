#pragma once
#include <stddef.h>
typedef int BOOL;typedef unsigned char BYTE,BOOLEAN;typedef unsigned short WORD,USHORT;typedef short SHORT;typedef int INT;typedef unsigned int UINT;typedef long LONG,HRESULT,LSTATUS;typedef unsigned long DWORD,ULONG,COLORREF;typedef float FLOAT;typedef char CHAR;typedef unsigned short WCHAR;typedef void VOID;
typedef long long LONG_PTR,INT_PTR,LONGLONG,LPARAM,LRESULT,SSIZE_T;typedef unsigned long long DWORD_PTR,ULONG_PTR,UINT_PTR,ULONGLONG,DWORD64,SIZE_T,WPARAM;
typedef void *PVOID,*LPVOID,*HANDLE;typedef const void*LPCVOID;typedef HANDLE HWND,HINSTANCE,HMODULE,HICON,HBRUSH,HDC,HGDIOBJ,HMENU,HCURSOR,HBITMAP,HFONT,HKEY,HGLOBAL,HLOCAL,HMONITOR;
typedef BYTE*LPBYTE;typedef DWORD*LPDWORD;typedef BOOL*LPBOOL;typedef HANDLE*PHANDLE;typedef WCHAR*LPWSTR;typedef const WCHAR*LPCWSTR;typedef CHAR*LPSTR;typedef const CHAR*LPCSTR;
#ifdef UNICODE
typedef WCHAR TCHAR;typedef LPWSTR LPTSTR;typedef LPCWSTR LPCTSTR;
#else
typedef CHAR TCHAR;typedef LPSTR LPTSTR;typedef LPCSTR LPCTSTR;
#endif
typedef struct tagPOINT{LONG x,y;}POINT;typedef POINT*LPPOINT;typedef struct tagSIZE{LONG cx,cy;}SIZE;typedef struct tagRECT{LONG left,top,right,bottom;}RECT;typedef RECT*LPRECT;typedef const RECT*LPCRECT;
typedef struct {DWORD dwLowDateTime,dwHighDateTime;}FILETIME;typedef struct {DWORD nLength;LPVOID lpSecurityDescriptor;BOOL bInheritHandle;}SECURITY_ATTRIBUTES;typedef SECURITY_ATTRIBUTES*LPSECURITY_ATTRIBUTES;
typedef struct {ULONG Data1;WORD Data2,Data3;BYTE Data4[8];}GUID;typedef GUID IID,CLSID;typedef const GUID*REFIID;typedef const GUID*REFCLSID;
typedef struct {WORD Machine,NumberOfSections;DWORD TimeDateStamp,PointerToSymbolTable,NumberOfSymbols;WORD SizeOfOptionalHeader,Characteristics;}IMAGE_FILE_HEADER;typedef struct {DWORD VirtualAddress,Size;}IMAGE_DATA_DIRECTORY;

#pragma pack(push,2)
typedef struct {WORD e_magic,e_cblp,e_cp,e_crlc,e_cparhdr,e_minalloc,e_maxalloc,e_ss,e_sp,e_csum,e_ip,e_cs,e_lfarlc,e_ovno,e_res[4],e_oemid,e_oeminfo,e_res2[10];LONG e_lfanew;}IMAGE_DOS_HEADER;
#pragma pack(pop)
typedef struct {WORD wYear,wMonth,wDayOfWeek,wDay,wHour,wMinute,wSecond,wMilliseconds;}SYSTEMTIME;typedef union _LARGE_INTEGER {struct {DWORD LowPart; LONG HighPart;};struct {DWORD LowPart; LONG HighPart;} u; LONGLONG QuadPart;} LARGE_INTEGER;

#define ERROR_INVALID_PARAMETER 87L
#define ERROR_INVALID_HANDLE 6L
#define ERROR_ACCESS_DENIED 5L
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_SUCCESS 0L
#define S_FALSE 1L
#define S_OK 0L
#define FAILED(x) ((HRESULT)(x)<0)
#define SUCCEEDED(x) ((HRESULT)(x)>=0)
#define HIWORD(x) ((WORD)(((DWORD_PTR)(x))>>16))
#define LOWORD(x) ((WORD)(x))
#define MAKEINTRESOURCEA(x) ((LPSTR)(ULONG_PTR)(WORD)(x))
#define MAKEINTRESOURCEW(x) ((LPWSTR)(ULONG_PTR)(WORD)(x))
#ifdef UNICODE
#define TEXT(x) L##x
#define MAKEINTRESOURCE MAKEINTRESOURCEW
#else
#define TEXT(x) x
#define MAKEINTRESOURCE MAKEINTRESOURCEA
#endif
#define INFINITE 0xffffffffUL
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#define MAX_PATH 260
#define FALSE 0
#define TRUE 1
#define WINBASEAPI 
#define CALLBACK 
#define APIENTRY 
#define WINAPI 
#define IMAGE_FILE_MACHINE_AMD64 0x8664
#define IMAGE_NT_SIGNATURE 0x4550
#define IMAGE_DOS_SIGNATURE 0x5a4d

typedef signed char INT8; typedef BYTE UINT8,UCHAR; typedef SHORT INT16; typedef WORD UINT16;
typedef INT INT32; typedef UINT UINT32; typedef LONGLONG INT64,LONG64; typedef ULONGLONG UINT64,ULONG64;
typedef LONG_PTR SHANDLE_PTR; typedef ULONG_PTR HANDLE_PTR,KAFFINITY; typedef WORD LANGID; typedef DWORD LCID,LCTYPE;
typedef DWORD *PDWORD; typedef WORD *PWORD,*LPWORD; typedef ULONG *PULONG; typedef BYTE *PBYTE, *PUCHAR;
typedef BOOL *PBOOL; typedef LONG *PLONG,*LPLONG; typedef INT *PINT,*LPINT; typedef UINT *PUINT,*LPUINT;
typedef SIZE_T *PSIZE_T; typedef HANDLE *LPHANDLE; typedef ULONG_PTR *PULONG_PTR; typedef DWORD_PTR *PDWORD_PTR;
typedef WCHAR *PWCHAR,*PWSTR; typedef CHAR *PCHAR,*PSTR; typedef LPCWSTR PCWSTR; typedef LPCSTR PCSTR;
typedef HANDLE HPEN,HPALETTE,HRGN,HACCEL,HHOOK,HWINSTA,HDESK,HRSRC,HENHMETAFILE,HGLRC,HDROP;
typedef POINT *PPOINT,POINTL; typedef SIZE *PSIZE,*LPSIZE; typedef RECT *PRECT,RECTL;
typedef struct tagPOINTS {SHORT x,y;} POINTS;
typedef FILETIME *PFILETIME,*LPFILETIME; typedef SYSTEMTIME *PSYSTEMTIME,*LPSYSTEMTIME;
typedef LARGE_INTEGER *PLARGE_INTEGER; typedef union _ULARGE_INTEGER {struct {DWORD LowPart,HighPart;};struct {DWORD LowPart,HighPart;} u; ULONGLONG QuadPart;} ULARGE_INTEGER;
typedef ULARGE_INTEGER *PULARGE_INTEGER; typedef GUID *LPGUID; typedef const GUID *REFGUID;
typedef SECURITY_ATTRIBUTES *PSECURITY_ATTRIBUTES;
#define LOBYTE(x) ((BYTE)(x))
#define HIBYTE(x) ((BYTE)((DWORD_PTR)(x)>>8))
#define MAKEWORD(a,b) ((WORD)((BYTE)(a)|((WORD)(BYTE)(b)<<8)))
#define MAKELONG(a,b) ((LONG)((WORD)(a)|((DWORD)(WORD)(b)<<16)))
#define MAKEWPARAM(a,b) ((WPARAM)(DWORD)MAKELONG(a,b))
#define MAKELPARAM(a,b) ((LPARAM)(DWORD)MAKELONG(a,b))
#define MAKELRESULT(a,b) ((LRESULT)(DWORD)MAKELONG(a,b))
#define IS_INTRESOURCE(x) (((ULONG_PTR)(x)>>16)==0)
#define ARRAYSIZE(a) (sizeof(a)/sizeof((a)[0]))
#define FIELD_OFFSET(t,m) ((LONG)offsetof(t,m))
#define HRESULT_CODE(x) ((x)&0xffff)
#define HRESULT_FACILITY(x) (((x)>>16)&0x1fff)
#define HRESULT_SEVERITY(x) (((x)>>31)&1)
#define MAKE_HRESULT(s,f,c) ((HRESULT)(((ULONG)(s)<<31)|((ULONG)(f)<<16)|((ULONG)(c))))
#define MAKELANGID(p,s) ((LANGID)(((WORD)(s)<<10)|(WORD)(p)))
#define PRIMARYLANGID(x) ((WORD)(x)&0x3ff)
#define SUBLANGID(x) ((WORD)(x)>>10)
#define UNREFERENCED_PARAMETER(x) ((void)(x))
#define CONST const
#define IN
#define OUT
#define OPTIONAL
#define NTAPI
#define STDMETHODCALLTYPE
#define WINAPI_FAMILY_DESKTOP_APP 100
#define MAXBYTE 0xff
#define MAXWORD 0xffff
#define MAXDWORD 0xffffffffUL
#define MAXLONG 2147483647L
#define NO_ERROR 0L
#define E_FAIL ((HRESULT)0x80004005L)
#define E_INVALIDARG ((HRESULT)0x80070057L)
#define E_NOTIMPL ((HRESULT)0x80004001L)
#define E_NOINTERFACE ((HRESULT)0x80004002L)
#define E_POINTER ((HRESULT)0x80004003L)
#define E_ABORT ((HRESULT)0x80004004L)
#define E_ACCESSDENIED ((HRESULT)0x80070005L)
#define E_OUTOFMEMORY ((HRESULT)0x8007000EL)
#define LANG_NEUTRAL 0
#define LANG_JAPANESE 17
#define LANG_ENGLISH 9
#define SUBLANG_DEFAULT 1
#define SUBLANG_NEUTRAL 0
#define FACILITY_WIN32 7
#define ERROR_INVALID_FUNCTION 1L
#define ERROR_PATH_NOT_FOUND 3L
#define ERROR_TOO_MANY_OPEN_FILES 4L
#define ERROR_NOT_ENOUGH_MEMORY 8L
#define ERROR_INVALID_DATA 13L
#define ERROR_OUTOFMEMORY 14L
#define ERROR_INVALID_DRIVE 15L
#define ERROR_NO_MORE_FILES 18L
#define ERROR_WRITE_PROTECT 19L
#define ERROR_NOT_READY 21L
#define ERROR_CRC 23L
#define ERROR_READ_FAULT 30L
#define ERROR_GEN_FAILURE 31L
#define ERROR_SHARING_VIOLATION 32L
#define ERROR_LOCK_VIOLATION 33L
#define ERROR_HANDLE_EOF 38L
#define ERROR_HANDLE_DISK_FULL 39L
#define ERROR_NOT_SUPPORTED 50L
#define ERROR_BAD_NETPATH 53L
#define ERROR_FILE_EXISTS 80L
#define ERROR_BROKEN_PIPE 109L
#define ERROR_BUFFER_OVERFLOW 111L
#define ERROR_DISK_FULL 112L
#define ERROR_CALL_NOT_IMPLEMENTED 120L
#define ERROR_INSUFFICIENT_BUFFER 122L
#define ERROR_INVALID_NAME 123L
#define ERROR_MOD_NOT_FOUND 126L
#define ERROR_PROC_NOT_FOUND 127L
#define ERROR_DIR_NOT_EMPTY 145L
#define ERROR_ALREADY_EXISTS 183L
#define ERROR_ENVVAR_NOT_FOUND 203L
#define ERROR_FILENAME_EXCED_RANGE 206L
#define ERROR_MORE_DATA 234L
#define ERROR_NO_MORE_ITEMS 259L
#define ERROR_OPERATION_ABORTED 995L
#define ERROR_IO_INCOMPLETE 996L
#define ERROR_IO_PENDING 997L
#define ERROR_NOT_FOUND 1168L
#define ERROR_CANCELLED 1223L
#define ERROR_TIMEOUT 1460L

typedef ULONGLONG DWORDLONG;typedef DWORDLONG *PDWORDLONG;
typedef struct _COORD {SHORT X,Y;} COORD,*PCOORD;
typedef struct _SMALL_RECT {SHORT Left,Top,Right,Bottom;} SMALL_RECT,*PSMALL_RECT;
