#pragma once
#include <_wcc_win.h>
#include <dxgi.h>
#include <d3dcommon.h>
typedef struct ID3D11Device ID3D11Device;
typedef struct ID3D11DeviceChild ID3D11DeviceChild;
typedef struct ID3D11DeviceContext ID3D11DeviceContext;
typedef struct ID3D11Resource ID3D11Resource;
typedef struct ID3D11Texture1D ID3D11Texture1D;
typedef struct ID3D11Texture2D ID3D11Texture2D;
typedef struct ID3D11Texture3D ID3D11Texture3D;
typedef struct ID3D11Buffer ID3D11Buffer;
typedef struct ID3D11View ID3D11View;
typedef struct ID3D11ShaderResourceView ID3D11ShaderResourceView;
typedef struct ID3D11UnorderedAccessView ID3D11UnorderedAccessView;
typedef struct ID3D11RenderTargetView ID3D11RenderTargetView;
typedef struct ID3D11DepthStencilView ID3D11DepthStencilView;
typedef struct ID3D11InputLayout ID3D11InputLayout;
typedef struct ID3D11VertexShader ID3D11VertexShader;
typedef struct ID3D11GeometryShader ID3D11GeometryShader;
typedef struct ID3D11PixelShader ID3D11PixelShader;
typedef struct ID3D11HullShader ID3D11HullShader;
typedef struct ID3D11DomainShader ID3D11DomainShader;
typedef struct ID3D11ComputeShader ID3D11ComputeShader;
typedef struct ID3D11ClassLinkage ID3D11ClassLinkage;
typedef struct ID3D11BlendState ID3D11BlendState;
typedef struct ID3D11DepthStencilState ID3D11DepthStencilState;
typedef struct ID3D11RasterizerState ID3D11RasterizerState;
typedef struct ID3D11SamplerState ID3D11SamplerState;
typedef struct ID3D11Query ID3D11Query;
typedef struct ID3D11Predicate ID3D11Predicate;
typedef struct ID3D11Counter ID3D11Counter;
typedef enum D3D11_USAGE {
 D3D11_USAGE_DEFAULT,
 D3D11_USAGE_IMMUTABLE,
 D3D11_USAGE_DYNAMIC,
 D3D11_USAGE_STAGING
} D3D11_USAGE;
typedef enum D3D11_RESOURCE_DIMENSION {
 D3D11_RESOURCE_DIMENSION_UNKNOWN,
 D3D11_RESOURCE_DIMENSION_BUFFER,
 D3D11_RESOURCE_DIMENSION_TEXTURE1D,
 D3D11_RESOURCE_DIMENSION_TEXTURE2D,
 D3D11_RESOURCE_DIMENSION_TEXTURE3D
} D3D11_RESOURCE_DIMENSION;
typedef enum D3D11_BIND_FLAG {
 D3D11_BIND_VERTEX_BUFFER=1,
 D3D11_BIND_INDEX_BUFFER=2,
 D3D11_BIND_CONSTANT_BUFFER=4,
 D3D11_BIND_SHADER_RESOURCE=8,
 D3D11_BIND_STREAM_OUTPUT=16,
 D3D11_BIND_RENDER_TARGET=32,
 D3D11_BIND_DEPTH_STENCIL=64,
 D3D11_BIND_UNORDERED_ACCESS=128,
 D3D11_BIND_DECODER=512,
 D3D11_BIND_VIDEO_ENCODER=1024
} D3D11_BIND_FLAG;
typedef enum D3D11_CPU_ACCESS_FLAG {
 D3D11_CPU_ACCESS_WRITE=65536,
 D3D11_CPU_ACCESS_READ=131072
} D3D11_CPU_ACCESS_FLAG;
typedef enum D3D11_CREATE_DEVICE_FLAG {
 D3D11_CREATE_DEVICE_SINGLETHREADED=1,
 D3D11_CREATE_DEVICE_DEBUG=2,
 D3D11_CREATE_DEVICE_SWITCH_TO_REF=4,
 D3D11_CREATE_DEVICE_PREVENT_INTERNAL_THREADING_OPTIMIZATIONS=8,
 D3D11_CREATE_DEVICE_BGRA_SUPPORT=32,
 D3D11_CREATE_DEVICE_DEBUGGABLE=64,
 D3D11_CREATE_DEVICE_PREVENT_ALTERING_LAYER_SETTINGS_FROM_REGISTRY=128,
 D3D11_CREATE_DEVICE_DISABLE_GPU_TIMEOUT=256,
 D3D11_CREATE_DEVICE_VIDEO_SUPPORT=2048
} D3D11_CREATE_DEVICE_FLAG;
#define D3D11_SDK_VERSION 7
typedef struct D3D11_SUBRESOURCE_DATA { const void *pSysMem; UINT SysMemPitch,SysMemSlicePitch; } D3D11_SUBRESOURCE_DATA;
typedef struct D3D11_BUFFER_DESC { UINT ByteWidth; D3D11_USAGE Usage; UINT BindFlags,CPUAccessFlags,MiscFlags,StructureByteStride; } D3D11_BUFFER_DESC;
typedef struct D3D11_TEXTURE1D_DESC { UINT Width,MipLevels,ArraySize; DXGI_FORMAT Format; D3D11_USAGE Usage; UINT BindFlags,CPUAccessFlags,MiscFlags; } D3D11_TEXTURE1D_DESC;
typedef struct D3D11_TEXTURE2D_DESC { UINT Width,Height,MipLevels,ArraySize; DXGI_FORMAT Format; DXGI_SAMPLE_DESC SampleDesc; D3D11_USAGE Usage; UINT BindFlags,CPUAccessFlags,MiscFlags; } D3D11_TEXTURE2D_DESC;
typedef struct D3D11_TEXTURE3D_DESC { UINT Width,Height,Depth,MipLevels; DXGI_FORMAT Format; D3D11_USAGE Usage; UINT BindFlags,CPUAccessFlags,MiscFlags; } D3D11_TEXTURE3D_DESC;
typedef struct D3D11_VIEWPORT { FLOAT TopLeftX,TopLeftY,Width,Height,MinDepth,MaxDepth; } D3D11_VIEWPORT;
typedef struct D3D11_BOX { UINT left,top,front,right,bottom,back; } D3D11_BOX;
typedef struct D3D11_MAPPED_SUBRESOURCE { void *pData; UINT RowPitch,DepthPitch; } D3D11_MAPPED_SUBRESOURCE;
typedef RECT D3D11_RECT;
typedef int D3D11_FEATURE,D3D11_COUNTER_TYPE;
typedef struct D3D11_SHADER_RESOURCE_VIEW_DESC D3D11_SHADER_RESOURCE_VIEW_DESC;
typedef struct D3D11_UNORDERED_ACCESS_VIEW_DESC D3D11_UNORDERED_ACCESS_VIEW_DESC;
typedef struct D3D11_RENDER_TARGET_VIEW_DESC D3D11_RENDER_TARGET_VIEW_DESC;
typedef struct D3D11_DEPTH_STENCIL_VIEW_DESC D3D11_DEPTH_STENCIL_VIEW_DESC;
typedef struct D3D11_INPUT_ELEMENT_DESC D3D11_INPUT_ELEMENT_DESC;
typedef struct D3D11_SO_DECLARATION_ENTRY D3D11_SO_DECLARATION_ENTRY;
typedef struct D3D11_BLEND_DESC D3D11_BLEND_DESC;
typedef struct D3D11_DEPTH_STENCIL_DESC D3D11_DEPTH_STENCIL_DESC;
typedef struct D3D11_RASTERIZER_DESC D3D11_RASTERIZER_DESC;
typedef struct D3D11_SAMPLER_DESC D3D11_SAMPLER_DESC;
typedef struct D3D11_QUERY_DESC D3D11_QUERY_DESC;
typedef struct D3D11_COUNTER_DESC D3D11_COUNTER_DESC;
typedef struct D3D11_COUNTER_INFO D3D11_COUNTER_INFO;
typedef struct ID3D11DeviceVtbl {
 HRESULT (*QueryInterface)(ID3D11Device*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Device*);
 ULONG (*Release)(ID3D11Device*);
 HRESULT (*CreateBuffer)(ID3D11Device*, const D3D11_BUFFER_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Buffer**);
 HRESULT (*CreateTexture1D)(ID3D11Device*, const D3D11_TEXTURE1D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture1D**);
 HRESULT (*CreateTexture2D)(ID3D11Device*, const D3D11_TEXTURE2D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture2D**);
 HRESULT (*CreateTexture3D)(ID3D11Device*, const D3D11_TEXTURE3D_DESC*, const D3D11_SUBRESOURCE_DATA*, ID3D11Texture3D**);
 HRESULT (*CreateShaderResourceView)(ID3D11Device*, ID3D11Resource*, const D3D11_SHADER_RESOURCE_VIEW_DESC*, ID3D11ShaderResourceView**);
 HRESULT (*CreateUnorderedAccessView)(ID3D11Device*, ID3D11Resource*, const D3D11_UNORDERED_ACCESS_VIEW_DESC*, ID3D11UnorderedAccessView**);
 HRESULT (*CreateRenderTargetView)(ID3D11Device*, ID3D11Resource*, const D3D11_RENDER_TARGET_VIEW_DESC*, ID3D11RenderTargetView**);
 HRESULT (*CreateDepthStencilView)(ID3D11Device*, ID3D11Resource*, const D3D11_DEPTH_STENCIL_VIEW_DESC*, ID3D11DepthStencilView**);
 HRESULT (*CreateInputLayout)(ID3D11Device*, const D3D11_INPUT_ELEMENT_DESC*, UINT, const void*, SIZE_T, ID3D11InputLayout**);
 HRESULT (*CreateVertexShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11VertexShader**);
 HRESULT (*CreateGeometryShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11GeometryShader**);
 HRESULT (*CreateGeometryShaderWithStreamOutput)(ID3D11Device*, const void*, SIZE_T, const D3D11_SO_DECLARATION_ENTRY*, UINT, const UINT*, UINT, UINT, ID3D11ClassLinkage*, ID3D11GeometryShader**);
 HRESULT (*CreatePixelShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11PixelShader**);
 HRESULT (*CreateHullShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11HullShader**);
 HRESULT (*CreateDomainShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11DomainShader**);
 HRESULT (*CreateComputeShader)(ID3D11Device*, const void*, SIZE_T, ID3D11ClassLinkage*, ID3D11ComputeShader**);
 HRESULT (*CreateClassLinkage)(ID3D11Device*, ID3D11ClassLinkage**);
 HRESULT (*CreateBlendState)(ID3D11Device*, const D3D11_BLEND_DESC*, ID3D11BlendState**);
 HRESULT (*CreateDepthStencilState)(ID3D11Device*, const D3D11_DEPTH_STENCIL_DESC*, ID3D11DepthStencilState**);
 HRESULT (*CreateRasterizerState)(ID3D11Device*, const D3D11_RASTERIZER_DESC*, ID3D11RasterizerState**);
 HRESULT (*CreateSamplerState)(ID3D11Device*, const D3D11_SAMPLER_DESC*, ID3D11SamplerState**);
 HRESULT (*CreateQuery)(ID3D11Device*, const D3D11_QUERY_DESC*, ID3D11Query**);
 HRESULT (*CreatePredicate)(ID3D11Device*, const D3D11_QUERY_DESC*, ID3D11Predicate**);
 HRESULT (*CreateCounter)(ID3D11Device*, const D3D11_COUNTER_DESC*, ID3D11Counter**);
 HRESULT (*CreateDeferredContext)(ID3D11Device*, UINT, ID3D11DeviceContext**);
 HRESULT (*OpenSharedResource)(ID3D11Device*, HANDLE, REFIID, void**);
 HRESULT (*CheckFormatSupport)(ID3D11Device*, DXGI_FORMAT, UINT*);
 HRESULT (*CheckMultisampleQualityLevels)(ID3D11Device*, DXGI_FORMAT, UINT, UINT*);
 void (*CheckCounterInfo)(ID3D11Device*, D3D11_COUNTER_INFO*);
 HRESULT (*CheckCounter)(ID3D11Device*, const D3D11_COUNTER_DESC*, D3D11_COUNTER_TYPE*, UINT*, LPSTR, UINT*, LPSTR, UINT*, LPSTR, UINT*);
 HRESULT (*CheckFeatureSupport)(ID3D11Device*, D3D11_FEATURE, void*, UINT);
 HRESULT (*GetPrivateData)(ID3D11Device*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Device*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Device*, REFGUID, const IUnknown*);
 D3D_FEATURE_LEVEL (*GetFeatureLevel)(ID3D11Device*);
 UINT (*GetCreationFlags)(ID3D11Device*);
 HRESULT (*GetDeviceRemovedReason)(ID3D11Device*);
 void (*GetImmediateContext)(ID3D11Device*, ID3D11DeviceContext**);
 HRESULT (*SetExceptionMode)(ID3D11Device*, UINT);
 UINT (*GetExceptionMode)(ID3D11Device*);
} ID3D11DeviceVtbl;
struct ID3D11Device { const ID3D11DeviceVtbl *lpVtbl; };
static const GUID IID_ID3D11Device = {0xdb6f6ddb,0xac77,0x4e88,{0x82,0x53,0x81,0x9d,0xf9,0xbb,0xf1,0x40}};
#ifdef COBJMACROS
#define ID3D11Device_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Device_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Device_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Device_CreateBuffer(This,a0,a1,a2) ((This)->lpVtbl->CreateBuffer((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateTexture1D(This,a0,a1,a2) ((This)->lpVtbl->CreateTexture1D((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateTexture2D(This,a0,a1,a2) ((This)->lpVtbl->CreateTexture2D((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateTexture3D(This,a0,a1,a2) ((This)->lpVtbl->CreateTexture3D((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateShaderResourceView(This,a0,a1,a2) ((This)->lpVtbl->CreateShaderResourceView((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateUnorderedAccessView(This,a0,a1,a2) ((This)->lpVtbl->CreateUnorderedAccessView((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateRenderTargetView(This,a0,a1,a2) ((This)->lpVtbl->CreateRenderTargetView((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateDepthStencilView(This,a0,a1,a2) ((This)->lpVtbl->CreateDepthStencilView((This),(a0),(a1),(a2)))
#define ID3D11Device_CreateInputLayout(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateInputLayout((This),(a0),(a1),(a2),(a3),(a4)))
#define ID3D11Device_CreateVertexShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateVertexShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateGeometryShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateGeometryShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateGeometryShaderWithStreamOutput(This,a0,a1,a2,a3,a4,a5,a6,a7,a8) ((This)->lpVtbl->CreateGeometryShaderWithStreamOutput((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7),(a8)))
#define ID3D11Device_CreatePixelShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreatePixelShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateHullShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateHullShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateDomainShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateDomainShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateComputeShader(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateComputeShader((This),(a0),(a1),(a2),(a3)))
#define ID3D11Device_CreateClassLinkage(This,a0) ((This)->lpVtbl->CreateClassLinkage((This),(a0)))
#define ID3D11Device_CreateBlendState(This,a0,a1) ((This)->lpVtbl->CreateBlendState((This),(a0),(a1)))
#define ID3D11Device_CreateDepthStencilState(This,a0,a1) ((This)->lpVtbl->CreateDepthStencilState((This),(a0),(a1)))
#define ID3D11Device_CreateRasterizerState(This,a0,a1) ((This)->lpVtbl->CreateRasterizerState((This),(a0),(a1)))
#define ID3D11Device_CreateSamplerState(This,a0,a1) ((This)->lpVtbl->CreateSamplerState((This),(a0),(a1)))
#define ID3D11Device_CreateQuery(This,a0,a1) ((This)->lpVtbl->CreateQuery((This),(a0),(a1)))
#define ID3D11Device_CreatePredicate(This,a0,a1) ((This)->lpVtbl->CreatePredicate((This),(a0),(a1)))
#define ID3D11Device_CreateCounter(This,a0,a1) ((This)->lpVtbl->CreateCounter((This),(a0),(a1)))
#define ID3D11Device_CreateDeferredContext(This,a0,a1) ((This)->lpVtbl->CreateDeferredContext((This),(a0),(a1)))
#define ID3D11Device_OpenSharedResource(This,a0,a1,a2) ((This)->lpVtbl->OpenSharedResource((This),(a0),(a1),(a2)))
#define ID3D11Device_CheckFormatSupport(This,a0,a1) ((This)->lpVtbl->CheckFormatSupport((This),(a0),(a1)))
#define ID3D11Device_CheckMultisampleQualityLevels(This,a0,a1,a2) ((This)->lpVtbl->CheckMultisampleQualityLevels((This),(a0),(a1),(a2)))
#define ID3D11Device_CheckCounterInfo(This,a0) ((This)->lpVtbl->CheckCounterInfo((This),(a0)))
#define ID3D11Device_CheckCounter(This,a0,a1,a2,a3,a4,a5,a6,a7,a8) ((This)->lpVtbl->CheckCounter((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7),(a8)))
#define ID3D11Device_CheckFeatureSupport(This,a0,a1,a2) ((This)->lpVtbl->CheckFeatureSupport((This),(a0),(a1),(a2)))
#define ID3D11Device_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Device_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Device_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Device_GetFeatureLevel(This) ((This)->lpVtbl->GetFeatureLevel((This)))
#define ID3D11Device_GetCreationFlags(This) ((This)->lpVtbl->GetCreationFlags((This)))
#define ID3D11Device_GetDeviceRemovedReason(This) ((This)->lpVtbl->GetDeviceRemovedReason((This)))
#define ID3D11Device_GetImmediateContext(This,a0) ((This)->lpVtbl->GetImmediateContext((This),(a0)))
#define ID3D11Device_SetExceptionMode(This,a0) ((This)->lpVtbl->SetExceptionMode((This),(a0)))
#define ID3D11Device_GetExceptionMode(This) ((This)->lpVtbl->GetExceptionMode((This)))
#endif
typedef struct ID3D11DeviceChildVtbl {
 HRESULT (*QueryInterface)(ID3D11DeviceChild*, REFIID, void**);
 ULONG (*AddRef)(ID3D11DeviceChild*);
 ULONG (*Release)(ID3D11DeviceChild*);
 void (*GetDevice)(ID3D11DeviceChild*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11DeviceChild*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11DeviceChild*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11DeviceChild*, REFGUID, const IUnknown*);
} ID3D11DeviceChildVtbl;
struct ID3D11DeviceChild { const ID3D11DeviceChildVtbl *lpVtbl; };
static const GUID IID_ID3D11DeviceChild = {0x1841e5c8,0x16b0,0x489b,{0xbc,0xc8,0x44,0xcf,0xb0,0xd5,0xde,0xae}};
#ifdef COBJMACROS
#define ID3D11DeviceChild_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11DeviceChild_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11DeviceChild_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11DeviceChild_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11DeviceChild_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11DeviceChild_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11DeviceChild_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#endif
typedef struct ID3D11ResourceVtbl {
 HRESULT (*QueryInterface)(ID3D11Resource*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Resource*);
 ULONG (*Release)(ID3D11Resource*);
 void (*GetDevice)(ID3D11Resource*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11Resource*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Resource*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Resource*, REFGUID, const IUnknown*);
 void (*GetType)(ID3D11Resource*, D3D11_RESOURCE_DIMENSION*);
 void (*SetEvictionPriority)(ID3D11Resource*, UINT);
 UINT (*GetEvictionPriority)(ID3D11Resource*);
} ID3D11ResourceVtbl;
struct ID3D11Resource { const ID3D11ResourceVtbl *lpVtbl; };
static const GUID IID_ID3D11Resource = {0xdc8e63f3,0xd12b,0x4952,{0xb4,0x7b,0x5e,0x45,0x02,0x6a,0x86,0x2d}};
#ifdef COBJMACROS
#define ID3D11Resource_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Resource_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Resource_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Resource_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11Resource_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Resource_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Resource_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Resource_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define ID3D11Resource_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define ID3D11Resource_GetEvictionPriority(This) ((This)->lpVtbl->GetEvictionPriority((This)))
#endif
typedef struct ID3D11BufferVtbl {
 HRESULT (*QueryInterface)(ID3D11Buffer*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Buffer*);
 ULONG (*Release)(ID3D11Buffer*);
 void (*GetDevice)(ID3D11Buffer*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11Buffer*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Buffer*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Buffer*, REFGUID, const IUnknown*);
 void (*GetType)(ID3D11Buffer*, D3D11_RESOURCE_DIMENSION*);
 void (*SetEvictionPriority)(ID3D11Buffer*, UINT);
 UINT (*GetEvictionPriority)(ID3D11Buffer*);
 void (*GetDesc)(ID3D11Buffer*, D3D11_BUFFER_DESC*);
} ID3D11BufferVtbl;
struct ID3D11Buffer { const ID3D11BufferVtbl *lpVtbl; };
static const GUID IID_ID3D11Buffer = {0x48570b85,0xd1ee,0x4fcd,{0xa2,0x50,0xeb,0x35,0x07,0x22,0xb0,0x37}};
#ifdef COBJMACROS
#define ID3D11Buffer_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Buffer_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Buffer_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Buffer_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11Buffer_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Buffer_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Buffer_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Buffer_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define ID3D11Buffer_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define ID3D11Buffer_GetEvictionPriority(This) ((This)->lpVtbl->GetEvictionPriority((This)))
#define ID3D11Buffer_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#endif
typedef struct ID3D11Texture1DVtbl {
 HRESULT (*QueryInterface)(ID3D11Texture1D*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Texture1D*);
 ULONG (*Release)(ID3D11Texture1D*);
 void (*GetDevice)(ID3D11Texture1D*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11Texture1D*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Texture1D*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Texture1D*, REFGUID, const IUnknown*);
 void (*GetType)(ID3D11Texture1D*, D3D11_RESOURCE_DIMENSION*);
 void (*SetEvictionPriority)(ID3D11Texture1D*, UINT);
 UINT (*GetEvictionPriority)(ID3D11Texture1D*);
 void (*GetDesc)(ID3D11Texture1D*, D3D11_TEXTURE1D_DESC*);
} ID3D11Texture1DVtbl;
struct ID3D11Texture1D { const ID3D11Texture1DVtbl *lpVtbl; };
static const GUID IID_ID3D11Texture1D = {0xf8fb5c27,0xc6b3,0x4f75,{0xa4,0xc8,0x43,0x9a,0xf2,0xef,0x56,0x4c}};
#ifdef COBJMACROS
#define ID3D11Texture1D_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Texture1D_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Texture1D_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Texture1D_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11Texture1D_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture1D_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture1D_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Texture1D_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define ID3D11Texture1D_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define ID3D11Texture1D_GetEvictionPriority(This) ((This)->lpVtbl->GetEvictionPriority((This)))
#define ID3D11Texture1D_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#endif
typedef struct ID3D11Texture2DVtbl {
 HRESULT (*QueryInterface)(ID3D11Texture2D*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Texture2D*);
 ULONG (*Release)(ID3D11Texture2D*);
 void (*GetDevice)(ID3D11Texture2D*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11Texture2D*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Texture2D*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Texture2D*, REFGUID, const IUnknown*);
 void (*GetType)(ID3D11Texture2D*, D3D11_RESOURCE_DIMENSION*);
 void (*SetEvictionPriority)(ID3D11Texture2D*, UINT);
 UINT (*GetEvictionPriority)(ID3D11Texture2D*);
 void (*GetDesc)(ID3D11Texture2D*, D3D11_TEXTURE2D_DESC*);
} ID3D11Texture2DVtbl;
struct ID3D11Texture2D { const ID3D11Texture2DVtbl *lpVtbl; };
static const GUID IID_ID3D11Texture2D = {0x6f15aaf2,0xd208,0x4e89,{0x9a,0xb4,0x48,0x95,0x35,0xd3,0x4f,0x9c}};
#ifdef COBJMACROS
#define ID3D11Texture2D_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Texture2D_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Texture2D_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Texture2D_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11Texture2D_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture2D_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture2D_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Texture2D_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define ID3D11Texture2D_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define ID3D11Texture2D_GetEvictionPriority(This) ((This)->lpVtbl->GetEvictionPriority((This)))
#define ID3D11Texture2D_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#endif
typedef struct ID3D11Texture3DVtbl {
 HRESULT (*QueryInterface)(ID3D11Texture3D*, REFIID, void**);
 ULONG (*AddRef)(ID3D11Texture3D*);
 ULONG (*Release)(ID3D11Texture3D*);
 void (*GetDevice)(ID3D11Texture3D*, ID3D11Device**);
 HRESULT (*GetPrivateData)(ID3D11Texture3D*, REFGUID, UINT*, void*);
 HRESULT (*SetPrivateData)(ID3D11Texture3D*, REFGUID, UINT, const void*);
 HRESULT (*SetPrivateDataInterface)(ID3D11Texture3D*, REFGUID, const IUnknown*);
 void (*GetType)(ID3D11Texture3D*, D3D11_RESOURCE_DIMENSION*);
 void (*SetEvictionPriority)(ID3D11Texture3D*, UINT);
 UINT (*GetEvictionPriority)(ID3D11Texture3D*);
 void (*GetDesc)(ID3D11Texture3D*, D3D11_TEXTURE3D_DESC*);
} ID3D11Texture3DVtbl;
struct ID3D11Texture3D { const ID3D11Texture3DVtbl *lpVtbl; };
static const GUID IID_ID3D11Texture3D = {0x037e866e,0xf56d,0x4357,{0xa8,0xaf,0x9d,0xab,0xbe,0x6e,0x25,0x0e}};
#ifdef COBJMACROS
#define ID3D11Texture3D_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID3D11Texture3D_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID3D11Texture3D_Release(This) ((This)->lpVtbl->Release((This)))
#define ID3D11Texture3D_GetDevice(This,a0) ((This)->lpVtbl->GetDevice((This),(a0)))
#define ID3D11Texture3D_GetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->GetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture3D_SetPrivateData(This,a0,a1,a2) ((This)->lpVtbl->SetPrivateData((This),(a0),(a1),(a2)))
#define ID3D11Texture3D_SetPrivateDataInterface(This,a0,a1) ((This)->lpVtbl->SetPrivateDataInterface((This),(a0),(a1)))
#define ID3D11Texture3D_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define ID3D11Texture3D_SetEvictionPriority(This,a0) ((This)->lpVtbl->SetEvictionPriority((This),(a0)))
#define ID3D11Texture3D_GetEvictionPriority(This) ((This)->lpVtbl->GetEvictionPriority((This)))
#define ID3D11Texture3D_GetDesc(This,a0) ((This)->lpVtbl->GetDesc((This),(a0)))
#endif
#pragma wcc_lib d3d11
HRESULT D3D11CreateDevice(IDXGIAdapter*,D3D_DRIVER_TYPE,HMODULE,UINT,const D3D_FEATURE_LEVEL*,UINT,UINT,ID3D11Device**,D3D_FEATURE_LEVEL*,ID3D11DeviceContext**);
HRESULT D3D11CreateDeviceAndSwapChain(IDXGIAdapter*,D3D_DRIVER_TYPE,HMODULE,UINT,const D3D_FEATURE_LEVEL*,UINT,UINT,const DXGI_SWAP_CHAIN_DESC*,IDXGISwapChain**,ID3D11Device**,D3D_FEATURE_LEVEL*,ID3D11DeviceContext**);
