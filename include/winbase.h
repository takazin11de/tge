#pragma wcc_lib kernel32
#pragma once
#include <_wcc_win.h>

#include <winnt.h>
#include <handleapi.h>
#include <errhandlingapi.h>
#include <sysinfoapi.h>
#include <processenv.h>
#include <profileapi.h>
#include <wincon.h>
#include <fileapi.h>

#include <memoryapi.h>

#include <processthreadsapi.h>

#include <synchapi.h>

#include <libloaderapi.h>

void OutputDebugStringW(LPCWSTR);

#define STD_ERROR_HANDLE ((DWORD)-12)
#define STD_INPUT_HANDLE ((DWORD)-10)
#define STD_OUTPUT_HANDLE ((DWORD)-11)

BOOL FileTimeToSystemTime(LPCFILETIME,LPSYSTEMTIME);
BOOL SystemTimeToFileTime(const SYSTEMTIME*,LPFILETIME);
BOOL FileTimeToLocalFileTime(LPCFILETIME,LPFILETIME);
BOOL LocalFileTimeToFileTime(LPCFILETIME,LPFILETIME);
LONG CompareFileTime(LPCFILETIME,LPCFILETIME);
HGLOBAL GlobalAlloc(UINT,SIZE_T);
HGLOBAL GlobalFree(HGLOBAL);
LPVOID GlobalLock(HGLOBAL);
BOOL GlobalUnlock(HGLOBAL);
SIZE_T GlobalSize(HGLOBAL);
HLOCAL LocalAlloc(UINT,SIZE_T);
HLOCAL LocalFree(HLOCAL);
BOOL Beep(DWORD,DWORD);

#define GMEM_FIXED 0
#define GMEM_MOVEABLE 2
#define GMEM_ZEROINIT 64
#define GHND 66
#define GPTR 64
#define LMEM_FIXED 0
#define LMEM_MOVEABLE 2
#define LMEM_ZEROINIT 64

void OutputDebugStringA(LPCSTR);

#ifdef UNICODE
#define OutputDebugString OutputDebugStringW
#else
#define OutputDebugString OutputDebugStringA
#endif

#include <timezoneapi.h>

#include <ioapiset.h>
#include <namedpipeapi.h>
typedef struct _FILE_BASIC_INFO {
 LARGE_INTEGER CreationTime,LastAccessTime,LastWriteTime,ChangeTime; DWORD FileAttributes;
} FILE_BASIC_INFO,*PFILE_BASIC_INFO;
typedef struct _FILE_STANDARD_INFO {
 LARGE_INTEGER AllocationSize,EndOfFile; DWORD NumberOfLinks; BOOLEAN DeletePending,Directory;
} FILE_STANDARD_INFO,*PFILE_STANDARD_INFO;
typedef struct _FILE_NAME_INFO { DWORD FileNameLength; WCHAR FileName[1]; } FILE_NAME_INFO,*PFILE_NAME_INFO;
typedef struct _FILE_DISPOSITION_INFO { BOOLEAN DeleteFile; } FILE_DISPOSITION_INFO,*PFILE_DISPOSITION_INFO;
typedef struct _FILE_END_OF_FILE_INFO { LARGE_INTEGER EndOfFile; } FILE_END_OF_FILE_INFO,*PFILE_END_OF_FILE_INFO;
typedef struct _FILE_ALLOCATION_INFO { LARGE_INTEGER AllocationSize; } FILE_ALLOCATION_INFO,*PFILE_ALLOCATION_INFO;
typedef struct _FILE_ATTRIBUTE_TAG_INFO { DWORD FileAttributes,ReparseTag; } FILE_ATTRIBUTE_TAG_INFO,*PFILE_ATTRIBUTE_TAG_INFO;
typedef struct _FILE_ALIGNMENT_INFO { ULONG AlignmentRequirement; } FILE_ALIGNMENT_INFO,*PFILE_ALIGNMENT_INFO;
typedef struct _FILE_ID_128 { BYTE Identifier[16]; } FILE_ID_128,*PFILE_ID_128;
typedef struct _FILE_ID_INFO { ULONGLONG VolumeSerialNumber; FILE_ID_128 FileId; } FILE_ID_INFO,*PFILE_ID_INFO;
typedef struct _FILE_STREAM_INFO {
 DWORD NextEntryOffset,StreamNameLength; LARGE_INTEGER StreamSize,StreamAllocationSize; WCHAR StreamName[1];
} FILE_STREAM_INFO,*PFILE_STREAM_INFO;
typedef struct _FILE_NOTIFY_INFORMATION {
 DWORD NextEntryOffset,Action,FileNameLength; WCHAR FileName[1];
} FILE_NOTIFY_INFORMATION,*PFILE_NOTIFY_INFORMATION;
typedef DWORD (*LPPROGRESS_ROUTINE)(LARGE_INTEGER,LARGE_INTEGER,LARGE_INTEGER,LARGE_INTEGER,DWORD,DWORD,HANDLE,HANDLE,LPVOID);
BOOL GetFileInformationByHandleEx(HANDLE,FILE_INFO_BY_HANDLE_CLASS,LPVOID,DWORD);
BOOL ReadDirectoryChangesW(HANDLE,LPVOID,DWORD,BOOL,DWORD,LPDWORD,LPOVERLAPPED,LPOVERLAPPED_COMPLETION_ROUTINE);
BOOL CreateDirectoryExA(LPCSTR,LPCSTR,LPSECURITY_ATTRIBUTES);
BOOL CreateDirectoryExW(LPCWSTR,LPCWSTR,LPSECURITY_ATTRIBUTES);
BOOL CopyFileExA(LPCSTR,LPCSTR,LPPROGRESS_ROUTINE,LPVOID,LPBOOL,DWORD);
BOOL CopyFileExW(LPCWSTR,LPCWSTR,LPPROGRESS_ROUTINE,LPVOID,LPBOOL,DWORD);
BOOL MoveFileWithProgressA(LPCSTR,LPCSTR,LPPROGRESS_ROUTINE,LPVOID,DWORD);
BOOL MoveFileWithProgressW(LPCWSTR,LPCWSTR,LPPROGRESS_ROUTINE,LPVOID,DWORD);
BOOL ReplaceFileA(LPCSTR,LPCSTR,LPCSTR,DWORD,LPVOID,LPVOID);
BOOL ReplaceFileW(LPCWSTR,LPCWSTR,LPCWSTR,DWORD,LPVOID,LPVOID);
BOOL CreateHardLinkA(LPCSTR,LPCSTR,LPSECURITY_ATTRIBUTES);
BOOL CreateHardLinkW(LPCWSTR,LPCWSTR,LPSECURITY_ATTRIBUTES);
BOOLEAN CreateSymbolicLinkA(LPCSTR,LPCSTR,DWORD);
BOOLEAN CreateSymbolicLinkW(LPCWSTR,LPCWSTR,DWORD);
BOOL SetFileCompletionNotificationModes(HANDLE,BYTE);
BOOL SetFileIoOverlappedRange(HANDLE,PUCHAR,ULONG);
HGLOBAL GlobalReAlloc(HGLOBAL,SIZE_T,UINT);
UINT GlobalFlags(HGLOBAL);
HGLOBAL GlobalHandle(LPCVOID);
HLOCAL LocalReAlloc(HLOCAL,SIZE_T,UINT);
LPVOID LocalLock(HLOCAL);
BOOL LocalUnlock(HLOCAL);
SIZE_T LocalSize(HLOCAL);
UINT LocalFlags(HLOCAL);
HLOCAL LocalHandle(LPCVOID);
DWORD GetPrivateProfileStringA(LPCSTR,LPCSTR,LPCSTR,LPSTR,DWORD,LPCSTR);
DWORD GetPrivateProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR,LPWSTR,DWORD,LPCWSTR);
UINT GetPrivateProfileIntA(LPCSTR,LPCSTR,INT,LPCSTR);
UINT GetPrivateProfileIntW(LPCWSTR,LPCWSTR,INT,LPCWSTR);
DWORD GetPrivateProfileSectionA(LPCSTR,LPSTR,DWORD,LPCSTR);
DWORD GetPrivateProfileSectionW(LPCWSTR,LPWSTR,DWORD,LPCWSTR);
DWORD GetPrivateProfileSectionNamesA(LPSTR,DWORD,LPCSTR);
DWORD GetPrivateProfileSectionNamesW(LPWSTR,DWORD,LPCWSTR);
BOOL WritePrivateProfileStringA(LPCSTR,LPCSTR,LPCSTR,LPCSTR);
BOOL WritePrivateProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR);
BOOL WritePrivateProfileSectionA(LPCSTR,LPCSTR,LPCSTR);
BOOL WritePrivateProfileSectionW(LPCWSTR,LPCWSTR,LPCWSTR);
#ifdef UNICODE
#define CreateDirectoryEx CreateDirectoryExW
#define CopyFileEx CopyFileExW
#define MoveFileWithProgress MoveFileWithProgressW
#define ReplaceFile ReplaceFileW
#define CreateHardLink CreateHardLinkW
#define CreateSymbolicLink CreateSymbolicLinkW
#define GetPrivateProfileString GetPrivateProfileStringW
#define GetPrivateProfileInt GetPrivateProfileIntW
#define GetPrivateProfileSection GetPrivateProfileSectionW
#define GetPrivateProfileSectionNames GetPrivateProfileSectionNamesW
#define WritePrivateProfileString WritePrivateProfileStringW
#define WritePrivateProfileSection WritePrivateProfileSectionW
#else
#define CreateDirectoryEx CreateDirectoryExA
#define CopyFileEx CopyFileExA
#define MoveFileWithProgress MoveFileWithProgressA
#define ReplaceFile ReplaceFileA
#define CreateHardLink CreateHardLinkA
#define CreateSymbolicLink CreateSymbolicLinkA
#define GetPrivateProfileString GetPrivateProfileStringA
#define GetPrivateProfileInt GetPrivateProfileIntA
#define GetPrivateProfileSection GetPrivateProfileSectionA
#define GetPrivateProfileSectionNames GetPrivateProfileSectionNamesA
#define WritePrivateProfileString WritePrivateProfileStringA
#define WritePrivateProfileSection WritePrivateProfileSectionA
#endif
#define COPY_FILE_FAIL_IF_EXISTS 1
#define COPY_FILE_RESTARTABLE 2
#define COPY_FILE_OPEN_SOURCE_FOR_WRITE 4
#define COPY_FILE_ALLOW_DECRYPTED_DESTINATION 8
#define COPY_FILE_COPY_SYMLINK 2048
#define COPY_FILE_NO_BUFFERING 4096
#define PROGRESS_CONTINUE 0
#define PROGRESS_CANCEL 1
#define PROGRESS_STOP 2
#define PROGRESS_QUIET 3
#define CALLBACK_CHUNK_FINISHED 0
#define CALLBACK_STREAM_SWITCH 1
#define REPLACEFILE_WRITE_THROUGH 1
#define REPLACEFILE_IGNORE_MERGE_ERRORS 2
#define REPLACEFILE_IGNORE_ACL_ERRORS 4
#define SYMBOLIC_LINK_FLAG_DIRECTORY 1
#define SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE 2
#define FILE_SKIP_COMPLETION_PORT_ON_SUCCESS 1
#define FILE_SKIP_SET_EVENT_ON_HANDLE 2
#define LMEM_MODIFY 128
#define GMEM_MODIFY 128


typedef WORD ATOM;
typedef struct _COMMTIMEOUTS { DWORD ReadIntervalTimeout,ReadTotalTimeoutMultiplier,ReadTotalTimeoutConstant,WriteTotalTimeoutMultiplier,WriteTotalTimeoutConstant; } COMMTIMEOUTS,*LPCOMMTIMEOUTS;
typedef struct _COMSTAT {
 DWORD fCtsHold:1,fDsrHold:1,fRlsdHold:1,fXoffHold:1,fXoffSent:1,fEof:1,fTxim:1,fReserved:25;
 DWORD cbInQue,cbOutQue;
} COMSTAT,*LPCOMSTAT;
typedef struct _DCB {
 DWORD DCBlength,BaudRate;
 DWORD fBinary:1,fParity:1,fOutxCtsFlow:1,fOutxDsrFlow:1,fDtrControl:2,fDsrSensitivity:1,fTXContinueOnXoff:1,fOutX:1,fInX:1,fErrorChar:1,fNull:1,fRtsControl:2,fAbortOnError:1,fDummy2:17;
 WORD wReserved,XonLim,XoffLim; BYTE ByteSize,Parity,StopBits; char XonChar,XoffChar,ErrorChar,EofChar,EvtChar; WORD wReserved1;
} DCB,*LPDCB;
typedef struct _COMMPROP { WORD wPacketLength,wPacketVersion; DWORD dwServiceMask,dwReserved1,dwMaxTxQueue,dwMaxRxQueue,dwMaxBaud,dwProvSubType,dwProvCapabilities,dwSettableParams,dwSettableBaud; WORD wSettableData,wSettableStopParity; DWORD dwCurrentTxQueue,dwCurrentRxQueue,dwProvSpec1,dwProvSpec2; WCHAR wcProvChar[1]; } COMMPROP,*LPCOMMPROP;
typedef struct _COMMCONFIG { DWORD dwSize; WORD wVersion,wReserved; DCB dcb; DWORD dwProviderSubType,dwProviderOffset,dwProviderSize; WCHAR wcProviderData[1]; } COMMCONFIG,*LPCOMMCONFIG;
#pragma wcc_lib kernel32
BOOL BuildCommDCBA(LPCSTR,LPDCB);
BOOL BuildCommDCBW(LPCWSTR,LPDCB);
BOOL BuildCommDCBAndTimeoutsA(LPCSTR,LPDCB,LPCOMMTIMEOUTS);
BOOL BuildCommDCBAndTimeoutsW(LPCWSTR,LPDCB,LPCOMMTIMEOUTS);
BOOL SetCommState(HANDLE,LPDCB);
BOOL GetCommState(HANDLE,LPDCB);
BOOL ClearCommError(HANDLE,LPDWORD,LPCOMSTAT);
BOOL SetupComm(HANDLE,DWORD,DWORD);
BOOL GetCommProperties(HANDLE,LPCOMMPROP);
BOOL GetCommTimeouts(HANDLE,LPCOMMTIMEOUTS);
BOOL SetCommTimeouts(HANDLE,LPCOMMTIMEOUTS);
BOOL GetCommModemStatus(HANDLE,LPDWORD);
BOOL GetCommMask(HANDLE,LPDWORD);
BOOL SetCommMask(HANDLE,DWORD);
BOOL WaitCommEvent(HANDLE,LPDWORD,LPOVERLAPPED);
BOOL SetCommBreak(HANDLE);
BOOL ClearCommBreak(HANDLE);
BOOL EscapeCommFunction(HANDLE,DWORD);
BOOL PurgeComm(HANDLE,DWORD);
BOOL TransmitCommChar(HANDLE,char);
BOOL GetCommConfig(HANDLE,LPCOMMCONFIG,LPDWORD);
BOOL SetCommConfig(HANDLE,LPCOMMCONFIG,DWORD);
BOOL GetDefaultCommConfigA(LPCSTR,LPCOMMCONFIG,LPDWORD);
BOOL GetDefaultCommConfigW(LPCWSTR,LPCOMMCONFIG,LPDWORD);
BOOL SetDefaultCommConfigA(LPCSTR,LPCOMMCONFIG,DWORD);
BOOL SetDefaultCommConfigW(LPCWSTR,LPCOMMCONFIG,DWORD);
BOOL InitAtomTable(DWORD);
ATOM AddAtomA(LPCSTR);
ATOM AddAtomW(LPCWSTR);
ATOM FindAtomA(LPCSTR);
ATOM FindAtomW(LPCWSTR);
ATOM DeleteAtom(ATOM);
UINT GetAtomNameA(ATOM,LPSTR,int);
UINT GetAtomNameW(ATOM,LPWSTR,int);
ATOM GlobalAddAtomA(LPCSTR);
ATOM GlobalAddAtomW(LPCWSTR);
ATOM GlobalFindAtomA(LPCSTR);
ATOM GlobalFindAtomW(LPCWSTR);
ATOM GlobalDeleteAtom(ATOM);
UINT GlobalGetAtomNameA(ATOM,LPSTR,int);
UINT GlobalGetAtomNameW(ATOM,LPWSTR,int);
UINT GetProfileIntA(LPCSTR,LPCSTR,INT);
UINT GetProfileIntW(LPCWSTR,LPCWSTR,INT);
DWORD GetProfileStringA(LPCSTR,LPCSTR,LPCSTR,LPSTR,DWORD);
DWORD GetProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR,LPWSTR,DWORD);
BOOL WriteProfileStringA(LPCSTR,LPCSTR,LPCSTR);
BOOL WriteProfileStringW(LPCWSTR,LPCWSTR,LPCWSTR);
DWORD GetProfileSectionA(LPCSTR,LPSTR,DWORD);
DWORD GetProfileSectionW(LPCWSTR,LPWSTR,DWORD);
BOOL WriteProfileSectionA(LPCSTR,LPCSTR);
BOOL WriteProfileSectionW(LPCWSTR,LPCWSTR);
BOOL GetPrivateProfileStructA(LPCSTR,LPCSTR,LPVOID,UINT,LPCSTR);
BOOL GetPrivateProfileStructW(LPCWSTR,LPCWSTR,LPVOID,UINT,LPCWSTR);
BOOL WritePrivateProfileStructA(LPCSTR,LPCSTR,LPVOID,UINT,LPCSTR);
BOOL WritePrivateProfileStructW(LPCWSTR,LPCWSTR,LPVOID,UINT,LPCWSTR);
BOOL GetBinaryTypeA(LPCSTR,LPDWORD);
BOOL GetBinaryTypeW(LPCWSTR,LPDWORD);
DWORD GetLongPathNameTransactedA(LPCSTR,LPSTR,DWORD,HANDLE);
DWORD GetLongPathNameTransactedW(LPCWSTR,LPWSTR,DWORD,HANDLE);
#ifdef UNICODE
#define BuildCommDCB BuildCommDCBW
#define BuildCommDCBAndTimeouts BuildCommDCBAndTimeoutsW
#define GetDefaultCommConfig GetDefaultCommConfigW
#define SetDefaultCommConfig SetDefaultCommConfigW
#define AddAtom AddAtomW
#define FindAtom FindAtomW
#define GetAtomName GetAtomNameW
#define GlobalAddAtom GlobalAddAtomW
#define GlobalFindAtom GlobalFindAtomW
#define GlobalGetAtomName GlobalGetAtomNameW
#define GetProfileInt GetProfileIntW
#define GetProfileString GetProfileStringW
#define WriteProfileString WriteProfileStringW
#define GetProfileSection GetProfileSectionW
#define WriteProfileSection WriteProfileSectionW
#define GetPrivateProfileStruct GetPrivateProfileStructW
#define WritePrivateProfileStruct WritePrivateProfileStructW
#define GetBinaryType GetBinaryTypeW
#define GetLongPathNameTransacted GetLongPathNameTransactedW
#else
#define BuildCommDCB BuildCommDCBA
#define BuildCommDCBAndTimeouts BuildCommDCBAndTimeoutsA
#define GetDefaultCommConfig GetDefaultCommConfigA
#define SetDefaultCommConfig SetDefaultCommConfigA
#define AddAtom AddAtomA
#define FindAtom FindAtomA
#define GetAtomName GetAtomNameA
#define GlobalAddAtom GlobalAddAtomA
#define GlobalFindAtom GlobalFindAtomA
#define GlobalGetAtomName GlobalGetAtomNameA
#define GetProfileInt GetProfileIntA
#define GetProfileString GetProfileStringA
#define WriteProfileString WriteProfileStringA
#define GetProfileSection GetProfileSectionA
#define WriteProfileSection WriteProfileSectionA
#define GetPrivateProfileStruct GetPrivateProfileStructA
#define WritePrivateProfileStruct WritePrivateProfileStructA
#define GetBinaryType GetBinaryTypeA
#define GetLongPathNameTransacted GetLongPathNameTransactedA
#endif
#define CBR_9600 9600
#define CBR_19200 19200
#define CBR_38400 38400
#define CBR_57600 57600
#define CBR_115200 115200
#define NOPARITY 0
#define ODDPARITY 1
#define EVENPARITY 2
#define MARKPARITY 3
#define SPACEPARITY 4
#define ONESTOPBIT 0
#define ONE5STOPBITS 1
#define TWOSTOPBITS 2
#define EV_RXCHAR 1
#define EV_RXFLAG 2
#define EV_TXEMPTY 4
#define EV_CTS 8
#define EV_DSR 16
#define EV_RLSD 32
#define EV_BREAK 64
#define EV_ERR 128
#define PURGE_TXABORT 1
#define PURGE_RXABORT 2
#define PURGE_TXCLEAR 4
#define PURGE_RXCLEAR 8
#define DTR_CONTROL_DISABLE 0
#define DTR_CONTROL_ENABLE 1
#define DTR_CONTROL_HANDSHAKE 2
#define RTS_CONTROL_DISABLE 0
#define RTS_CONTROL_ENABLE 1
#define RTS_CONTROL_HANDSHAKE 2
#define RTS_CONTROL_TOGGLE 3
