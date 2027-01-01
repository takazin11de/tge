#pragma once
#pragma wcc_lib iphlpapi
#include <_wcc_win.h>
#include <iptypes.h>
#define ERROR_NO_DATA 232L
typedef ULONG IPAddr;
ULONG WINAPI GetAdaptersAddresses(ULONG,ULONG,PVOID,PIP_ADAPTER_ADDRESSES,PULONG);
DWORD WINAPI GetNumberOfInterfaces(PDWORD);
DWORD WINAPI GetBestInterface(IPAddr,PDWORD);
DWORD WINAPI GetBestInterfaceEx(struct sockaddr*,PDWORD);
DWORD WINAPI GetAdapterIndex(LPWSTR,PULONG);
DWORD WINAPI GetFriendlyIfIndex(DWORD);
