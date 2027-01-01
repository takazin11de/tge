#pragma once
#include <_wcc_win.h>
#include <unknwn.h>
#include <winnt.h>
typedef struct IDispatch IDispatch;
typedef struct ITypeInfo ITypeInfo;
typedef struct IRecordInfo IRecordInfo;

typedef WCHAR OLECHAR,*LPOLESTR,*BSTR;
typedef const WCHAR *LPCOLESTR;
typedef LONG SCODE,DISPID,MEMBERID;
typedef double DATE;
typedef SHORT VARIANT_BOOL;
typedef USHORT VARTYPE;
typedef union tagCY { struct { ULONG Lo; LONG Hi; }; LONGLONG int64; } CY,*LPCY;
typedef struct tagDEC {
 USHORT wReserved;
 union { struct { BYTE scale,sign; }; USHORT signscale; };
 ULONG Hi32;
 union { struct { ULONG Lo32,Mid32; }; ULONGLONG Lo64; };
} DECIMAL,*LPDECIMAL;
typedef struct tagSAFEARRAYBOUND { ULONG cElements; LONG lLbound; } SAFEARRAYBOUND,*LPSAFEARRAYBOUND;
typedef struct tagSAFEARRAY {
 USHORT cDims,fFeatures; ULONG cbElements,cLocks; PVOID pvData; SAFEARRAYBOUND rgsabound[1];
} SAFEARRAY,*LPSAFEARRAY;
typedef struct tagVARIANT VARIANT,*LPVARIANT,VARIANTARG,*LPVARIANTARG;
struct tagVARIANT {
 union {
  struct {
   VARTYPE vt; WORD wReserved1,wReserved2,wReserved3;
   union {
    LONGLONG llVal; LONG lVal; BYTE bVal; SHORT iVal; FLOAT fltVal; DOUBLE dblVal;
    VARIANT_BOOL boolVal; SCODE scode; CY cyVal; DATE date; BSTR bstrVal;
    IUnknown *punkVal; IDispatch *pdispVal; SAFEARRAY *parray;
    BYTE *pbVal; SHORT *piVal; LONG *plVal; LONGLONG *pllVal; FLOAT *pfltVal;
    DOUBLE *pdblVal; VARIANT_BOOL *pboolVal; SCODE *pscode; CY *pcyVal; DATE *pdate;
    BSTR *pbstrVal; IUnknown **ppunkVal; IDispatch **ppdispVal; SAFEARRAY **pparray;
    VARIANT *pvarVal; PVOID byref; CHAR cVal; USHORT uiVal; ULONG ulVal;
    ULONGLONG ullVal; INT intVal; UINT uintVal; DECIMAL *pdecVal; CHAR *pcVal;
    USHORT *puiVal; ULONG *pulVal; ULONGLONG *pullVal; INT *pintVal; UINT *puintVal;
    struct { PVOID pvRecord; IRecordInfo *pRecInfo; };
   };
  };
  DECIMAL decVal;
 };
};
typedef struct tagDISPPARAMS { VARIANTARG *rgvarg; DISPID *rgdispidNamedArgs; UINT cArgs,cNamedArgs; } DISPPARAMS;
typedef struct tagEXCEPINFO {
 WORD wCode,wReserved; BSTR bstrSource,bstrDescription,bstrHelpFile; DWORD dwHelpContext;
 PVOID pvReserved; HRESULT (*pfnDeferredFillIn)(struct tagEXCEPINFO*); SCODE scode;
} EXCEPINFO,*LPEXCEPINFO;
enum VARENUM {
 VT_EMPTY=0,VT_NULL=1,VT_I2=2,VT_I4=3,VT_R4=4,VT_R8=5,VT_CY=6,VT_DATE=7,VT_BSTR=8,
 VT_DISPATCH=9,VT_ERROR=10,VT_BOOL=11,VT_VARIANT=12,VT_UNKNOWN=13,VT_DECIMAL=14,
 VT_I1=16,VT_UI1=17,VT_UI2=18,VT_UI4=19,VT_I8=20,VT_UI8=21,VT_INT=22,VT_UINT=23,
 VT_VOID=24,VT_HRESULT=25,VT_PTR=26,VT_SAFEARRAY=27,VT_CARRAY=28,VT_USERDEFINED=29,
 VT_LPSTR=30,VT_LPWSTR=31,VT_RECORD=36,VT_INT_PTR=37,VT_UINT_PTR=38,VT_FILETIME=64,
 VT_BLOB=65,VT_STREAM=66,VT_STORAGE=67,VT_CLSID=72,VT_VECTOR=4096,VT_ARRAY=8192,
 VT_BYREF=16384,VT_RESERVED=32768,VT_ILLEGAL=65535,VT_TYPEMASK=4095
};
#define VARIANT_TRUE ((VARIANT_BOOL)-1)
#define VARIANT_FALSE ((VARIANT_BOOL)0)
#define V_VT(v) ((v)->vt)
#define V_ISARRAY(v) (V_VT(v)&VT_ARRAY)
#define V_ISBYREF(v) (V_VT(v)&VT_BYREF)
#define V_ISVECTOR(v) (V_VT(v)&VT_VECTOR)
#define DISPID_UNKNOWN (-1)
#define DISPID_VALUE 0
#define DISPID_PROPERTYPUT (-3)
#define DISPID_NEWENUM (-4)
#define DISPATCH_METHOD 1
#define DISPATCH_PROPERTYGET 2
#define DISPATCH_PROPERTYPUT 4
#define DISPATCH_PROPERTYPUTREF 8
#define V_I1(v) ((v)->cVal)
#define V_I2(v) ((v)->iVal)
#define V_I4(v) ((v)->lVal)
#define V_I8(v) ((v)->llVal)
#define V_UI1(v) ((v)->bVal)
#define V_UI2(v) ((v)->uiVal)
#define V_UI4(v) ((v)->ulVal)
#define V_UI8(v) ((v)->ullVal)
#define V_R4(v) ((v)->fltVal)
#define V_R8(v) ((v)->dblVal)
#define V_DATE(v) ((v)->date)
#define V_BSTR(v) ((v)->bstrVal)
#define V_BOOL(v) ((v)->boolVal)
#define V_CY(v) ((v)->cyVal)
#define V_UNKNOWN(v) ((v)->punkVal)
#define V_DISPATCH(v) ((v)->pdispVal)
#define V_ERROR(v) ((v)->scode)
#define V_ARRAY(v) ((v)->parray)
#define V_BYREF(v) ((v)->byref)
#define V_DECIMAL(v) ((v)->decVal)
#define V_INT(v) ((v)->intVal)
#define V_UINT(v) ((v)->uintVal)
#define V_VARIANTREF(v) ((v)->pvarVal)
typedef struct IDispatchVtbl {
 HRESULT (*QueryInterface)(IDispatch*, REFIID, void**);
 ULONG (*AddRef)(IDispatch*);
 ULONG (*Release)(IDispatch*);
 HRESULT (*GetTypeInfoCount)(IDispatch*, UINT*);
 HRESULT (*GetTypeInfo)(IDispatch*, UINT, LCID, ITypeInfo**);
 HRESULT (*GetIDsOfNames)(IDispatch*, REFIID, LPOLESTR*, UINT, LCID, DISPID*);
 HRESULT (*Invoke)(IDispatch*, DISPID, REFIID, LCID, WORD, DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*);
} IDispatchVtbl;
struct IDispatch { const IDispatchVtbl *lpVtbl; };
static const GUID IID_IDispatch = {0x00020400,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
#ifdef COBJMACROS
#define IDispatch_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDispatch_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDispatch_Release(This) ((This)->lpVtbl->Release((This)))
#define IDispatch_GetTypeInfoCount(This,a0) ((This)->lpVtbl->GetTypeInfoCount((This),(a0)))
#define IDispatch_GetTypeInfo(This,a0,a1,a2) ((This)->lpVtbl->GetTypeInfo((This),(a0),(a1),(a2)))
#define IDispatch_GetIDsOfNames(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->GetIDsOfNames((This),(a0),(a1),(a2),(a3),(a4)))
#define IDispatch_Invoke(This,a0,a1,a2,a3,a4,a5,a6,a7) ((This)->lpVtbl->Invoke((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7)))
#endif
