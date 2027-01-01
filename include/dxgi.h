#pragma once
#include <_wcc_win.h>
#include <winnt.h>
#include <unknwn.h>
#include <dxgitype.h>
typedef struct IDXGIObject IDXGIObject;
typedef struct IDXGIDeviceSubObject IDXGIDeviceSubObject;
typedef struct IDXGIResource IDXGIResource;
typedef struct IDXGISurface IDXGISurface;
typedef struct IDXGIAdapter IDXGIAdapter;
typedef struct IDXGIAdapter1 IDXGIAdapter1;
typedef struct IDXGIFactory IDXGIFactory;
typedef struct IDXGIFactory1 IDXGIFactory1;
typedef struct IDXGIOutput IDXGIOutput;
typedef struct IDXGIDevice IDXGIDevice;
typedef struct IDXGISwapChain IDXGISwapChain;
typedef enum DXGI_SWAP_EFFECT {
 DXGI_SWAP_EFFECT_DISCARD,
 DXGI_SWAP_EFFECT_SEQUENTIAL,
 DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL=3,
 DXGI_SWAP_EFFECT_FLIP_DISCARD=4
} DXGI_SWAP_EFFECT;
typedef enum DXGI_RESIDENCY {
 DXGI_RESIDENCY_FULLY_RESIDENT=1,
 DXGI_RESIDENCY_RESIDENT_IN_SHARED_MEMORY,
 DXGI_RESIDENCY_EVICTED_TO_DISK
} DXGI_RESIDENCY;
typedef enum DXGI_ADAPTER_FLAG {
 DXGI_ADAPTER_FLAG_NONE=0,
 DXGI_ADAPTER_FLAG_REMOTE=1,
 DXGI_ADAPTER_FLAG_SOFTWARE=2,
 DXGI_ADAPTER_FLAG_FORCE_DWORD=0xffffffffU
} DXGI_ADAPTER_FLAG;

typedef UINT DXGI_USAGE;
typedef struct DXGI_SWAP_CHAIN_DESC { DXGI_MODE_DESC BufferDesc; DXGI_SAMPLE_DESC SampleDesc; DXGI_USAGE BufferUsage; UINT BufferCount; HWND OutputWindow; BOOL Windowed; DXGI_SWAP_EFFECT SwapEffect; UINT Flags; } DXGI_SWAP_CHAIN_DESC;
typedef struct DXGI_ADAPTER_DESC { WCHAR Description[128]; UINT VendorId,DeviceId,SubSysId,Revision; SIZE_T DedicatedVideoMemory,DedicatedSystemMemory,SharedSystemMemory; LUID AdapterLuid; } DXGI_ADAPTER_DESC;
typedef struct DXGI_ADAPTER_DESC1 { WCHAR Description[128]; UINT VendorId,DeviceId,SubSysId,Revision; SIZE_T DedicatedVideoMemory,DedicatedSystemMemory,SharedSystemMemory; LUID AdapterLuid; UINT Flags; } DXGI_ADAPTER_DESC1;
typedef struct DXGI_OUTPUT_DESC { WCHAR DeviceName[32]; RECT DesktopCoordinates; BOOL AttachedToDesktop; DXGI_MODE_ROTATION Rotation; HMONITOR Monitor; } DXGI_OUTPUT_DESC;
typedef struct DXGI_SURFACE_DESC { UINT Width,Height; DXGI_FORMAT Format; DXGI_SAMPLE_DESC SampleDesc; } DXGI_SURFACE_DESC;
typedef struct DXGI_MAPPED_RECT { INT Pitch; BYTE *pBits; } DXGI_MAPPED_RECT;
typedef struct DXGI_SHARED_RESOURCE { HANDLE Handle; } DXGI_SHARED_RESOURCE;
typedef struct DXGI_FRAME_STATISTICS { UINT PresentCount,PresentRefreshCount,SyncRefreshCount; LARGE_INTEGER SyncQPCTime,SyncGPUTime; } DXGI_FRAME_STATISTICS;
#define DXGI_ERROR_NOT_FOUND ((HRESULT)0x887a0002U)
#define DXGI_ERROR_DEVICE_REMOVED ((HRESULT)0x887a0005U)
#define DXGI_ERROR_DEVICE_RESET ((HRESULT)0x887a0007U)
#define DXGI_USAGE_SHADER_INPUT 16
#define DXGI_USAGE_RENDER_TARGET_OUTPUT 32
#define DXGI_USAGE_BACK_BUFFER 64
#define DXGI_USAGE_SHARED 128
#define DXGI_USAGE_READ_ONLY 256
#define DXGI_USAGE_DISCARD_ON_PRESENT 512
#define DXGI_USAGE_UNORDERED_ACCESS 1024
#define DXGI_MWA_NO_WINDOW_CHANGES 1
#define DXGI_MWA_NO_ALT_ENTER 2
#define DXGI_MWA_NO_PRINT_SCREEN 4
#define DXGI_MAP_READ 1
#define DXGI_MAP_WRITE 2
#define DXGI_MAP_DISCARD 4
#define DXGI_PRESENT_TEST 1
#define DXGI_PRESENT_DO_NOT_WAIT 8
#define DXGI_PRESENT_ALLOW_TEARING 512
typedef struct IDXGIObjectVtbl {
 HRESULT (*QueryInterface)(IDXGIObject*, REFIID, void**);
 ULONG (*AddRef)(IDXGIObject*);
 ULONG (*Release)(IDXGIObject*);
 HRESULT (*SetPrivateData)(IDXGIObject*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIObject*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIObject*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIObject*, REFIID, void**);
} IDXGIObjectVtbl;
struct IDXGIObject { const IDXGIObjectVtbl *lpVtbl; };
static const GUID IID_IDXGIObject = {0xaec22fb8,0x76f3,0x4639,{0x9b,0xe0,0x28,0xeb,0x43,0xa6,0x7a,0x2e}};
#ifdef COBJMACROS
#define IDXGIObject_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIObject_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIObject_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIObject_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIObject_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIObject_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIObject_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#endif
typedef struct IDXGIDeviceSubObjectVtbl {
 HRESULT (*QueryInterface)(IDXGIDeviceSubObject*, REFIID, void**);
 ULONG (*AddRef)(IDXGIDeviceSubObject*);
 ULONG (*Release)(IDXGIDeviceSubObject*);
 HRESULT (*SetPrivateData)(IDXGIDeviceSubObject*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIDeviceSubObject*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIDeviceSubObject*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIDeviceSubObject*, REFIID, void**);
 HRESULT (*GetDevice)(IDXGIDeviceSubObject*, REFIID, void**);
} IDXGIDeviceSubObjectVtbl;
struct IDXGIDeviceSubObject { const IDXGIDeviceSubObjectVtbl *lpVtbl; };
static const GUID IID_IDXGIDeviceSubObject = {0x3d3e0379,0xf9de,0x4d58,{0xbb,0x6c,0x18,0xd6,0x29,0x92,0xf1,0xa6}};
#ifdef COBJMACROS
#define IDXGIDeviceSubObject_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIDeviceSubObject_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIDeviceSubObject_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIDeviceSubObject_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIDeviceSubObject_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIDeviceSubObject_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIDeviceSubObject_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIDeviceSubObject_GetDevice(This,a0,a1) ((This)->lpVtbl->GetDevice((This),(a0),(a1)))
#endif
typedef struct IDXGISurfaceVtbl {
 HRESULT (*QueryInterface)(IDXGISurface*, REFIID, void**);
 ULONG (*AddRef)(IDXGISurface*);
 ULONG (*Release)(IDXGISurface*);
 HRESULT (*SetPrivateData)(IDXGISurface*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGISurface*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGISurface*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGISurface*, REFIID, void**);
 HRESULT (*GetDevice)(IDXGISurface*, REFIID, void**);
 HRESULT (*GetDesc)(IDXGISurface*, DXGI_SURFACE_DESC*);
 HRESULT (*Map)(IDXGISurface*, DXGI_MAPPED_RECT*, UINT);
 HRESULT (*Unmap)(IDXGISurface*);
} IDXGISurfaceVtbl;
struct IDXGISurface { const IDXGISurfaceVtbl *lpVtbl; };
static const GUID IID_IDXGISurface = {0xcafcb56c,0x6ac3,0x4889,{0xbf,0x47,0x9e,0x23,0xbb,0xd2,0x60,0xec}};
#ifdef COBJMACROS
#define IDXGISurface_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGISurface_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGISurface_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGISurface_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGISurface_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGISurface_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGISurface_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGISurface_GetDevice(This,a0,a1) ((This)->lpVtbl->GetDevice((This),(a0),(a1)))
#define IDXGISurface_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#define IDXGISurface_Map(This,a0,a1) ((This)->lpVtbl->Map((This),(a0),(a1)))
#define IDXGISurface_Unmap(This) ((This)->lpVtbl->Unmap((This)))
#endif
typedef struct IDXGIResourceVtbl {
 HRESULT (*QueryInterface)(IDXGIResource*, REFIID, void**);
 ULONG (*AddRef)(IDXGIResource*);
 ULONG (*Release)(IDXGIResource*);
 HRESULT (*SetPrivateData)(IDXGIResource*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIResource*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIResource*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIResource*, REFIID, void**);
 HRESULT (*GetDevice)(IDXGIResource*, REFIID, void**);
 HRESULT (*GetSharedHandle)(IDXGIResource*, HANDLE*);
 HRESULT (*GetUsage)(IDXGIResource*, DXGI_USAGE*);
 HRESULT (*SetEvictionPriority)(IDXGIResource*, UINT);
 HRESULT (*GetEvictionPriority)(IDXGIResource*, UINT*);
} IDXGIResourceVtbl;
struct IDXGIResource { const IDXGIResourceVtbl *lpVtbl; };
static const GUID IID_IDXGIResource = {0x035f3ab4,0x482e,0x4e50,{0xb4,0x1f,0x8a,0x7f,0x8b,0xd8,0x96,0x0b}};
#ifdef COBJMACROS
#define IDXGIResource_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIResource_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIResource_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIResource_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIResource_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIResource_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIResource_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIResource_GetDevice(This,a0,a1) ((This)->lpVtbl->GetDevice((This),(a0),(a1)))
#define IDXGIResource_GetSharedHandle(This,a0) ((This)->lpVtbl->GetSharedHandle((This),(a0)))
#define IDXGIResource_GetUsage(This,a0) ((This)->lpVtbl->GetUsage((This),(a0)))
#define IDXGIResource_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define IDXGIResource_GetEvictionPriority(This,a0) ((This)->lpVtbl->GetEvictionPriority((This),(a0)))
#endif
typedef struct IDXGIDeviceVtbl {
 HRESULT (*QueryInterface)(IDXGIDevice*, REFIID, void**);
 ULONG (*AddRef)(IDXGIDevice*);
 ULONG (*Release)(IDXGIDevice*);
 HRESULT (*SetPrivateData)(IDXGIDevice*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIDevice*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIDevice*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIDevice*, REFIID, void**);
 HRESULT (*GetAdapter)(IDXGIDevice*, IDXGIAdapter**);
 HRESULT (*CreateSurface)(IDXGIDevice*, const DXGI_SURFACE_DESC*, UINT, DXGI_USAGE, const DXGI_SHARED_RESOURCE*, IDXGISurface**);
 HRESULT (*QueryResourceResidency)(IDXGIDevice*, IUnknown*const*, DXGI_RESIDENCY*, UINT);
 HRESULT (*SetGPUThreadPriority)(IDXGIDevice*, INT);
 HRESULT (*GetGPUThreadPriority)(IDXGIDevice*, INT*);
} IDXGIDeviceVtbl;
struct IDXGIDevice { const IDXGIDeviceVtbl *lpVtbl; };
static const GUID IID_IDXGIDevice = {0x54ec77fa,0x1377,0x44e6,{0x8c,0x32,0x88,0xfd,0x5f,0x44,0xc8,0x4c}};
#ifdef COBJMACROS
#define IDXGIDevice_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIDevice_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIDevice_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIDevice_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIDevice_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIDevice_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIDevice_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIDevice_GetAdapter(This,a0) ((This)->lpVtbl->GetAdapter((This),(a0)))
#define IDXGIDevice_CreateSurface(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateSurface((This),(a0),(a1),(a2),(a3),(a4)))
#define IDXGIDevice_QueryResourceResidency(This,a0,a1,a2) ((This)->lpVtbl->QueryResourceResidency((This),(a0),(a1),(a2)))
#define IDXGIDevice_SetGPUThreadPriority(This,a0) ((This)->lpVtbl->SetGPUThreadPriority((This),(a0)))
#define IDXGIDevice_GetGPUThreadPriority(This,a0) ((This)->lpVtbl->GetGPUThreadPriority((This),(a0)))
#endif
typedef struct IDXGIFactoryVtbl {
 HRESULT (*QueryInterface)(IDXGIFactory*, REFIID, void**);
 ULONG (*AddRef)(IDXGIFactory*);
 ULONG (*Release)(IDXGIFactory*);
 HRESULT (*SetPrivateData)(IDXGIFactory*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIFactory*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIFactory*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIFactory*, REFIID, void**);
 HRESULT (*EnumAdapters)(IDXGIFactory*, UINT, IDXGIAdapter**);
 HRESULT (*MakeWindowAssociation)(IDXGIFactory*, HWND, UINT);
 HRESULT (*GetWindowAssociation)(IDXGIFactory*, HWND*);
 HRESULT (*CreateSwapChain)(IDXGIFactory*, IUnknown*, DXGI_SWAP_CHAIN_DESC*, IDXGISwapChain**);
 HRESULT (*CreateSoftwareAdapter)(IDXGIFactory*, HMODULE, IDXGIAdapter**);
} IDXGIFactoryVtbl;
struct IDXGIFactory { const IDXGIFactoryVtbl *lpVtbl; };
static const GUID IID_IDXGIFactory = {0x7b7166ec,0x21c7,0x44ae,{0xb2,0x1a,0xc9,0xae,0x32,0x1a,0xe3,0x69}};
#ifdef COBJMACROS
#define IDXGIFactory_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIFactory_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIFactory_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIFactory_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIFactory_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIFactory_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIFactory_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIFactory_EnumAdapters(This,a0,a1) ((This)->lpVtbl->EnumAdapters((This),(a0),(a1)))
#define IDXGIFactory_MakeWindowAssociation(This,a0,a1) ((This)->lpVtbl->MakeWindowAssociation((This),(a0),(a1)))
#define IDXGIFactory_GetWindowAssociation(This,a0) ((This)->lpVtbl->GetWindowAssociation((This),(a0)))
#define IDXGIFactory_CreateSwapChain(This,a0,a1,a2) ((This)->lpVtbl->CreateSwapChain((This),(a0),(a1),(a2)))
#define IDXGIFactory_CreateSoftwareAdapter(This,a0,a1) ((This)->lpVtbl->CreateSoftwareAdapter((This),(a0),(a1)))
#endif
typedef struct IDXGIFactory1Vtbl {
 HRESULT (*QueryInterface)(IDXGIFactory1*, REFIID, void**);
 ULONG (*AddRef)(IDXGIFactory1*);
 ULONG (*Release)(IDXGIFactory1*);
 HRESULT (*SetPrivateData)(IDXGIFactory1*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIFactory1*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIFactory1*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIFactory1*, REFIID, void**);
 HRESULT (*EnumAdapters)(IDXGIFactory1*, UINT, IDXGIAdapter**);
 HRESULT (*MakeWindowAssociation)(IDXGIFactory1*, HWND, UINT);
 HRESULT (*GetWindowAssociation)(IDXGIFactory1*, HWND*);
 HRESULT (*CreateSwapChain)(IDXGIFactory1*, IUnknown*, DXGI_SWAP_CHAIN_DESC*, IDXGISwapChain**);
 HRESULT (*CreateSoftwareAdapter)(IDXGIFactory1*, HMODULE, IDXGIAdapter**);
 HRESULT (*EnumAdapters1)(IDXGIFactory1*, UINT, IDXGIAdapter1**);
 BOOL (*IsCurrent)(IDXGIFactory1*);
} IDXGIFactory1Vtbl;
struct IDXGIFactory1 { const IDXGIFactory1Vtbl *lpVtbl; };
static const GUID IID_IDXGIFactory1 = {0x770aae78,0xf26f,0x4dba,{0xa8,0x29,0x25,0x3c,0x83,0xd1,0xb3,0x87}};
#ifdef COBJMACROS
#define IDXGIFactory1_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIFactory1_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIFactory1_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIFactory1_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIFactory1_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIFactory1_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIFactory1_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIFactory1_EnumAdapters(This,a0,a1) ((This)->lpVtbl->EnumAdapters((This),(a0),(a1)))
#define IDXGIFactory1_MakeWindowAssociation(This,a0,a1) ((This)->lpVtbl->MakeWindowAssociation((This),(a0),(a1)))
#define IDXGIFactory1_GetWindowAssociation(This,a0) ((This)->lpVtbl->GetWindowAssociation((This),(a0)))
#define IDXGIFactory1_CreateSwapChain(This,a0,a1,a2) ((This)->lpVtbl->CreateSwapChain((This),(a0),(a1),(a2)))
#define IDXGIFactory1_CreateSoftwareAdapter(This,a0,a1) ((This)->lpVtbl->CreateSoftwareAdapter((This),(a0),(a1)))
#define IDXGIFactory1_EnumAdapters1(This,a0,a1) ((This)->lpVtbl->EnumAdapters1((This),(a0),(a1)))
#define IDXGIFactory1_IsCurrent(This) ((This)->lpVtbl->IsCurrent((This)))
#endif
typedef struct IDXGIAdapterVtbl {
 HRESULT (*QueryInterface)(IDXGIAdapter*, REFIID, void**);
 ULONG (*AddRef)(IDXGIAdapter*);
 ULONG (*Release)(IDXGIAdapter*);
 HRESULT (*SetPrivateData)(IDXGIAdapter*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIAdapter*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIAdapter*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIAdapter*, REFIID, void**);
 HRESULT (*EnumOutputs)(IDXGIAdapter*, UINT, IDXGIOutput**);
 HRESULT (*GetDesc)(IDXGIAdapter*, DXGI_ADAPTER_DESC*);
 HRESULT (*CheckInterfaceSupport)(IDXGIAdapter*, REFGUID, LARGE_INTEGER*);
} IDXGIAdapterVtbl;
struct IDXGIAdapter { const IDXGIAdapterVtbl *lpVtbl; };
static const GUID IID_IDXGIAdapter = {0x2411e7e1,0x12ac,0x4ccf,{0xbd,0x14,0x97,0x98,0xe8,0x53,0x4d,0xc0}};
#ifdef COBJMACROS
#define IDXGIAdapter_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIAdapter_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIAdapter_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIAdapter_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIAdapter_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIAdapter_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIAdapter_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIAdapter_EnumOutputs(This,a0,a1) ((This)->lpVtbl->EnumOutputs((This),(a0),(a1)))
#define IDXGIAdapter_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#define IDXGIAdapter_CheckInterfaceSupport(This,a0,a1) ((This)->lpVtbl->CheckInterfaceSupport((This),(a0),(a1)))
#endif
typedef struct IDXGIAdapter1Vtbl {
 HRESULT (*QueryInterface)(IDXGIAdapter1*, REFIID, void**);
 ULONG (*AddRef)(IDXGIAdapter1*);
 ULONG (*Release)(IDXGIAdapter1*);
 HRESULT (*SetPrivateData)(IDXGIAdapter1*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIAdapter1*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIAdapter1*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIAdapter1*, REFIID, void**);
 HRESULT (*EnumOutputs)(IDXGIAdapter1*, UINT, IDXGIOutput**);
 HRESULT (*GetDesc)(IDXGIAdapter1*, DXGI_ADAPTER_DESC*);
 HRESULT (*CheckInterfaceSupport)(IDXGIAdapter1*, REFGUID, LARGE_INTEGER*);
 HRESULT (*GetDesc1)(IDXGIAdapter1*, DXGI_ADAPTER_DESC1*);
} IDXGIAdapter1Vtbl;
struct IDXGIAdapter1 { const IDXGIAdapter1Vtbl *lpVtbl; };
static const GUID IID_IDXGIAdapter1 = {0x29038f61,0x3839,0x4626,{0x91,0xfd,0x08,0x68,0x79,0x01,0x1a,0x05}};
#ifdef COBJMACROS
#define IDXGIAdapter1_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIAdapter1_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIAdapter1_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIAdapter1_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIAdapter1_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIAdapter1_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIAdapter1_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIAdapter1_EnumOutputs(This,a0,a1) ((This)->lpVtbl->EnumOutputs((This),(a0),(a1)))
#define IDXGIAdapter1_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#define IDXGIAdapter1_CheckInterfaceSupport(This,a0,a1) ((This)->lpVtbl->CheckInterfaceSupport((This),(a0),(a1)))
#define IDXGIAdapter1_GetDesc1(This,a0) ((This)->lpVtbl->GetDesc1((This),(a0)))
#endif
typedef struct IDXGIOutputVtbl {
 HRESULT (*QueryInterface)(IDXGIOutput*, REFIID, void**);
 ULONG (*AddRef)(IDXGIOutput*);
 ULONG (*Release)(IDXGIOutput*);
 HRESULT (*SetPrivateData)(IDXGIOutput*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGIOutput*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGIOutput*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGIOutput*, REFIID, void**);
 HRESULT (*GetDesc)(IDXGIOutput*, DXGI_OUTPUT_DESC*);
 HRESULT (*GetDisplayModeList)(IDXGIOutput*, DXGI_FORMAT, UINT, UINT*, DXGI_MODE_DESC*);
 HRESULT (*FindClosestMatchingMode)(IDXGIOutput*, const DXGI_MODE_DESC*, DXGI_MODE_DESC*, IUnknown*);
 HRESULT (*WaitForVBlank)(IDXGIOutput*);
 HRESULT (*TakeOwnership)(IDXGIOutput*, IUnknown*, BOOL);
 void (*ReleaseOwnership)(IDXGIOutput*);
 HRESULT (*GetGammaControlCapabilities)(IDXGIOutput*, DXGI_GAMMA_CONTROL_CAPABILITIES*);
 HRESULT (*SetGammaControl)(IDXGIOutput*, const DXGI_GAMMA_CONTROL*);
 HRESULT (*GetGammaControl)(IDXGIOutput*, DXGI_GAMMA_CONTROL*);
 HRESULT (*SetDisplaySurface)(IDXGIOutput*, IDXGISurface*);
 HRESULT (*GetDisplaySurfaceData)(IDXGIOutput*, IDXGISurface*);
 HRESULT (*GetFrameStatistics)(IDXGIOutput*, DXGI_FRAME_STATISTICS*);
} IDXGIOutputVtbl;
struct IDXGIOutput { const IDXGIOutputVtbl *lpVtbl; };
static const GUID IID_IDXGIOutput = {0xae02eedb,0xc735,0x4690,{0x8d,0x52,0x5a,0x8d,0xc2,0x02,0x13,0xaa}};
#ifdef COBJMACROS
#define IDXGIOutput_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGIOutput_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGIOutput_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGIOutput_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIOutput_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGIOutput_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGIOutput_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGIOutput_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#define IDXGIOutput_GetDisplayModeList(This,a0,a1,a2,a3) ((This)->lpVtbl->GetDisplayModeList((This),(a0),(a1),(a2),(a3)))
#define IDXGIOutput_FindClosestMatchingMode(This,a0,a1,a2) ((This)->lpVtbl->FindClosestMatchingMode((This),(a0),(a1),(a2)))
#define IDXGIOutput_WaitForVBlank(This) ((This)->lpVtbl->WaitForVBlank((This)))
#define IDXGIOutput_TakeOwnership(This,a0,a1) ((This)->lpVtbl->TakeOwnership((This),(a0),(a1)))
#define IDXGIOutput_ReleaseOwnership(This) ((This)->lpVtbl->ReleaseOwnership((This)))
#define IDXGIOutput_GetGammaControlCapabilities(This,a0) ((This)->lpVtbl->GetGammaControlCapabilities((This),(a0)))
#define IDXGIOutput_SetGammaControl(This,a0) ((This)->lpVtbl->SetGammaControl((This),(a0)))
#define IDXGIOutput_GetGammaControl(This,a0) ((This)->lpVtbl->GetGammaControl((This),(a0)))
#define IDXGIOutput_SetDisplaySurface(This,a0) ((This)->lpVtbl->SetDisplaySurface((This),(a0)))
#define IDXGIOutput_GetDisplaySurfaceData(This,a0) ((This)->lpVtbl->GetDisplaySurfaceData((This),(a0)))
#define IDXGIOutput_GetFrameStatistics(This,a0) ((This)->lpVtbl->GetFrameStatistics((This),(a0)))
#endif
typedef struct IDXGISwapChainVtbl {
 HRESULT (*QueryInterface)(IDXGISwapChain*, REFIID, void**);
 ULONG (*AddRef)(IDXGISwapChain*);
 ULONG (*Release)(IDXGISwapChain*);
 HRESULT (*SetPrivateData)(IDXGISwapChain*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(IDXGISwapChain*, REFGUID, const IUnknown*);
 HRESULT (*GetPrivateData)(IDXGISwapChain*, REFGUID, UINT*, void*);
 HRESULT (*GetParent)(IDXGISwapChain*, REFIID, void**);
 HRESULT (*GetDevice)(IDXGISwapChain*, REFIID, void**);
 HRESULT (*Present)(IDXGISwapChain*, UINT, UINT);
 HRESULT (*GetBuffer)(IDXGISwapChain*, UINT, REFIID, void**);
 HRESULT (*SetFullscreenState)(IDXGISwapChain*, BOOL, IDXGIOutput*);
 HRESULT (*GetFullscreenState)(IDXGISwapChain*, BOOL*, IDXGIOutput**);
 HRESULT (*GetDesc)(IDXGISwapChain*, DXGI_SWAP_CHAIN_DESC*);
 HRESULT (*ResizeBuffers)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
 HRESULT (*ResizeTarget)(IDXGISwapChain*, const DXGI_MODE_DESC*);
 HRESULT (*GetContainingOutput)(IDXGISwapChain*, IDXGIOutput**);
 HRESULT (*GetFrameStatistics)(IDXGISwapChain*, DXGI_FRAME_STATISTICS*);
 HRESULT (*GetLastPresentCount)(IDXGISwapChain*, UINT*);
} IDXGISwapChainVtbl;
struct IDXGISwapChain { const IDXGISwapChainVtbl *lpVtbl; };
static const GUID IID_IDXGISwapChain = {0x310d36a0,0xd2e7,0x4c0a,{0xaa,0x04,0x6a,0x9d,0x23,0xb8,0x88,0x6a}};
#ifdef COBJMACROS
#define IDXGISwapChain_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDXGISwapChain_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDXGISwapChain_Release(This) ((This)->lpVtbl->Release((This)))
#define IDXGISwapChain_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define IDXGISwapChain_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define IDXGISwapChain_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define IDXGISwapChain_GetParent(This,a0,a1) ((This)->lpVtbl->GetParent((This),(a0),(a1)))
#define IDXGISwapChain_GetDevice(This,a0,a1) ((This)->lpVtbl->GetDevice((This),(a0),(a1)))
#define IDXGISwapChain_Present(This,a0,a1) ((This)->lpVtbl->Present((This),(a0),(a1)))
#define IDXGISwapChain_GetBuffer(This,a0,a1,a2) ((This)->lpVtbl->GetBuffer((This),(a0),(a1),(a2)))
#define IDXGISwapChain_SetFullscreenState(This,a0,a1) ((This)->lpVtbl->SetFullscreenState((This),(a0),(a1)))
#define IDXGISwapChain_GetFullscreenState(This,a0,a1) ((This)->lpVtbl->GetFullscreenState((This),(a0),(a1)))
#define IDXGISwapChain_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#define IDXGISwapChain_ResizeBuffers(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->ResizeBuffers((This),(a0),(a1),(a2),(a3),(a4)))
#define IDXGISwapChain_ResizeTarget(This,a0) ((This)->lpVtbl->ResizeTarget((This),(a0)))
#define IDXGISwapChain_GetContainingOutput(This,a0) ((This)->lpVtbl->GetContainingOutput((This),(a0)))
#define IDXGISwapChain_GetFrameStatistics(This,a0) ((This)->lpVtbl->GetFrameStatistics((This),(a0)))
#define IDXGISwapChain_GetLastPresentCount(This,a0) ((This)->lpVtbl->GetLastPresentCount((This),(a0)))
#endif
#pragma wcc_lib dxgi
HRESULT CreateDXGIFactory(REFIID,void**);
HRESULT CreateDXGIFactory1(REFIID,void**);
HRESULT CreateDXGIFactory2(UINT,REFIID,void**);
HRESULT DXGIDeclareAdapterRemovalSupport(void);
HRESULT DXGIGetDebugInterface1(UINT,REFIID,void**);
