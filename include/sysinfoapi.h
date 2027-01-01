#pragma once
#include <_wcc_win.h>

typedef struct _SYSTEM_INFO {
 union {DWORD dwOemId; struct {WORD wProcessorArchitecture,wReserved;};};
 DWORD dwPageSize; LPVOID lpMinimumApplicationAddress,lpMaximumApplicationAddress;
 DWORD_PTR dwActiveProcessorMask; DWORD dwNumberOfProcessors,dwProcessorType,dwAllocationGranularity;
 WORD wProcessorLevel,wProcessorRevision;
} SYSTEM_INFO,*LPSYSTEM_INFO;
typedef struct _MEMORYSTATUSEX {DWORD dwLength,dwMemoryLoad;ULONGLONG ullTotalPhys,ullAvailPhys,ullTotalPageFile,ullAvailPageFile,ullTotalVirtual,ullAvailVirtual,ullAvailExtendedVirtual;} MEMORYSTATUSEX,*LPMEMORYSTATUSEX;

#pragma wcc_lib kernel32

void GetSystemInfo(LPSYSTEM_INFO);
void GetNativeSystemInfo(LPSYSTEM_INFO);
BOOL GlobalMemoryStatusEx(LPMEMORYSTATUSEX);
void GetSystemTimeAsFileTime(LPFILETIME);
void GetSystemTimePreciseAsFileTime(LPFILETIME);
UINT GetSystemDirectoryA(LPSTR,UINT);
UINT GetSystemDirectoryW(LPWSTR,UINT);
UINT GetWindowsDirectoryA(LPSTR,UINT);
UINT GetWindowsDirectoryW(LPWSTR,UINT);
BOOL GetComputerNameA(LPSTR,LPDWORD);
BOOL GetComputerNameW(LPWSTR,LPDWORD);
BOOL GetPhysicallyInstalledSystemMemory(ULONGLONG*);
BOOL GetProductInfo(DWORD,DWORD,DWORD,DWORD,PDWORD);
DWORD GetVersion(void);

#define PROCESSOR_ARCHITECTURE_INTEL 0
#define PROCESSOR_ARCHITECTURE_ARM 5
#define PROCESSOR_ARCHITECTURE_AMD64 9
#define PROCESSOR_ARCHITECTURE_ARM64 12
#define PROCESSOR_ARCHITECTURE_UNKNOWN 65535
#define MAX_COMPUTERNAME_LENGTH 15

DWORD GetTickCount(void);

ULONGLONG GetTickCount64(void);

void GetLocalTime(SYSTEMTIME*);

void GetSystemTime(SYSTEMTIME*);

#ifdef UNICODE
#define GetSystemDirectory GetSystemDirectoryW
#define GetWindowsDirectory GetWindowsDirectoryW
#define GetComputerName GetComputerNameW
#else
#define GetSystemDirectory GetSystemDirectoryA
#define GetWindowsDirectory GetWindowsDirectoryA
#define GetComputerName GetComputerNameA
#endif

#pragma wcc_lib kernel32
typedef enum _COMPUTER_NAME_FORMAT {
 ComputerNameNetBIOS, ComputerNameDnsHostname, ComputerNameDnsDomain, ComputerNameDnsFullyQualified,
 ComputerNamePhysicalNetBIOS, ComputerNamePhysicalDnsHostname, ComputerNamePhysicalDnsDomain,
 ComputerNamePhysicalDnsFullyQualified, ComputerNameMax
} COMPUTER_NAME_FORMAT;
BOOL GetComputerNameExA(COMPUTER_NAME_FORMAT,LPSTR,LPDWORD);
BOOL GetComputerNameExW(COMPUTER_NAME_FORMAT,LPWSTR,LPDWORD);
UINT GetSystemWindowsDirectoryA(LPSTR,UINT);
UINT GetSystemWindowsDirectoryW(LPWSTR,UINT);
UINT EnumSystemFirmwareTables(DWORD,PVOID,DWORD);
UINT GetSystemFirmwareTable(DWORD,DWORD,PVOID,DWORD);
BOOL GetSystemTimeAdjustment(PDWORD,PDWORD,PBOOL);
BOOL SetLocalTime(const SYSTEMTIME*);
BOOL SetSystemTime(const SYSTEMTIME*);
BOOL SetSystemTimeAdjustment(DWORD,BOOL);
#ifdef UNICODE
#define GetComputerNameEx GetComputerNameExW
#define GetSystemWindowsDirectory GetSystemWindowsDirectoryW
#else
#define GetComputerNameEx GetComputerNameExA
#define GetSystemWindowsDirectory GetSystemWindowsDirectoryA
#endif
