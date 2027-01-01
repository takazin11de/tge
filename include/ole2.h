#pragma wcc_lib ole32
#pragma wcc_lib oleaut32
#pragma once
#include <_wcc_win.h>

#include <objbase.h>
typedef WCHAR*BSTR;
HRESULT OleInitialize(LPVOID);
void OleUninitialize(void);
BSTR SysAllocString(LPCWSTR);
void SysFreeString(BSTR);
UINT SysStringLen(BSTR);

BSTR SysAllocStringLen(LPCWSTR,UINT);
BSTR SysAllocStringByteLen(LPCSTR,UINT);
UINT SysStringByteLen(BSTR);
int SysReAllocString(BSTR*,LPCWSTR);
int SysReAllocStringLen(BSTR*,LPCWSTR,UINT);
