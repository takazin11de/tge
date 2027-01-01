#pragma once
#include <_wcc_win.h>
#include <unknwn.h>
typedef enum D3D_DRIVER_TYPE {
 D3D_DRIVER_TYPE_UNKNOWN,
 D3D_DRIVER_TYPE_HARDWARE,
 D3D_DRIVER_TYPE_REFERENCE,
 D3D_DRIVER_TYPE_NULL,
 D3D_DRIVER_TYPE_SOFTWARE,
 D3D_DRIVER_TYPE_WARP
} D3D_DRIVER_TYPE;
typedef enum D3D_FEATURE_LEVEL {
 D3D_FEATURE_LEVEL_1_0_CORE=0x1000,
 D3D_FEATURE_LEVEL_9_1=0x9100,
 D3D_FEATURE_LEVEL_9_2=0x9200,
 D3D_FEATURE_LEVEL_9_3=0x9300,
 D3D_FEATURE_LEVEL_10_0=0xa000,
 D3D_FEATURE_LEVEL_10_1=0xa100,
 D3D_FEATURE_LEVEL_11_0=0xb000,
 D3D_FEATURE_LEVEL_11_1=0xb100,
 D3D_FEATURE_LEVEL_12_0=0xc000,
 D3D_FEATURE_LEVEL_12_1=0xc100,
 D3D_FEATURE_LEVEL_12_2=0xc200
} D3D_FEATURE_LEVEL;
typedef struct ID3D10Blob ID3D10Blob;
typedef struct ID3D10BlobVtbl {
 HRESULT (*QueryInterface)(ID3D10Blob*, REFIID, void**);
 ULONG (*AddRef)(ID3D10Blob*);
 ULONG (*Release)(ID3D10Blob*);
 LPVOID (*GetBufferPointer)(ID3D10Blob*);
 SIZE_T (*GetBufferSize)(ID3D10Blob*);
} ID3D10BlobVtbl;
struct ID3D10Blob { const ID3D10BlobVtbl *lpVtbl; };
static const GUID IID_ID3D10Blob = {0x8ba5fb08,0x5195,0x40e2,{0xac,0x58,0x0d,0x98,0x9c,0x3a,0x01,0x02}};
#ifdef COBJMACROS
#define ID3D10Blob_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D10Blob_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D10Blob_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D10Blob_GetBufferPointer(This) ((This)->lpVtbl->GetBufferPointer((This)))
#define ID3D10Blob_GetBufferSize(This) ((This)->lpVtbl->GetBufferSize((This)))
#endif
typedef ID3D10Blob ID3DBlob;
#define ID3DBlob_Release ID3D10Blob_Release
#define ID3DBlob_GetBufferPointer ID3D10Blob_GetBufferPointer
#define ID3DBlob_GetBufferSize ID3D10Blob_GetBufferSize
