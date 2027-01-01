#pragma once
#include <_wcc_win.h>
typedef struct IUnknown IUnknown;
typedef struct IUnknownVtbl {
 HRESULT (*QueryInterface)(IUnknown*, REFIID, void**);
 ULONG (*AddRef)(IUnknown*);
 ULONG (*Release)(IUnknown*);
} IUnknownVtbl;
struct IUnknown { const IUnknownVtbl *lpVtbl; };
static const GUID IID_IUnknown = {0x00000000,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
#ifdef COBJMACROS
#define IUnknown_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IUnknown_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IUnknown_Release(This) ((This)->lpVtbl->Release((This)))
#endif
typedef IUnknown *LPUNKNOWN;
