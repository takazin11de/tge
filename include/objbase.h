#pragma wcc_lib ole32
#pragma once
#include <_wcc_win.h>
#include <unknwn.h>
HRESULT CoInitialize(LPVOID);
HRESULT CoInitializeEx(LPVOID,DWORD);
void CoUninitialize(void);
HRESULT CoCreateInstance(REFCLSID,IUnknown*,DWORD,REFIID,LPVOID*);
HRESULT CoCreateGuid(GUID*);
LPVOID CoTaskMemAlloc(SIZE_T);
void CoTaskMemFree(LPVOID);


typedef struct IMalloc IMalloc;
LPVOID CoTaskMemRealloc(LPVOID,SIZE_T);
HRESULT CLSIDFromString(LPCWSTR,CLSID*);
HRESULT IIDFromString(LPCWSTR,IID*);
int StringFromGUID2(REFGUID,LPWSTR,int);
HRESULT StringFromCLSID(REFCLSID,LPWSTR*);
HRESULT StringFromIID(REFIID,LPWSTR*);
HRESULT CoGetMalloc(DWORD,IMalloc**);
BOOL CoIsHandlerConnected(IUnknown*);

#define CLSCTX_ALL 23
#define CLSCTX_SERVER 21

typedef enum tagCOINIT {
 COINIT_MULTITHREADED = 0,
 COINIT_APARTMENTTHREADED = 2,
 COINIT_DISABLE_OLE1DDE = 4,
 COINIT_SPEED_OVER_MEMORY = 8
} COINIT;

typedef enum tagCLSCTX {
 CLSCTX_INPROC_SERVER = 1,
 CLSCTX_INPROC_HANDLER = 2,
 CLSCTX_LOCAL_SERVER = 4,
 CLSCTX_REMOTE_SERVER = 16
} CLSCTX;

