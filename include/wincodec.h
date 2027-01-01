#pragma once
#include <_wcc_win.h>
#include <objbase.h>
#include <guiddef.h>
#include <winuser.h>
typedef struct IStream IStream;
typedef struct IEnumUnknown IEnumUnknown;
typedef struct IPropertyBag2 IPropertyBag2;
typedef struct IWICImagingFactory IWICImagingFactory;
typedef struct IWICPalette IWICPalette;
typedef struct IWICBitmapSource IWICBitmapSource;
typedef struct IWICBitmap IWICBitmap;
typedef struct IWICBitmapLock IWICBitmapLock;
typedef struct IWICBitmapDecoder IWICBitmapDecoder;
typedef struct IWICBitmapFrameDecode IWICBitmapFrameDecode;
typedef struct IWICBitmapEncoder IWICBitmapEncoder;
typedef struct IWICBitmapFrameEncode IWICBitmapFrameEncode;
typedef struct IWICFormatConverter IWICFormatConverter;
typedef struct IWICBitmapScaler IWICBitmapScaler;
typedef struct IWICBitmapClipper IWICBitmapClipper;
typedef struct IWICBitmapFlipRotator IWICBitmapFlipRotator;
typedef struct IWICColorContext IWICColorContext;
typedef struct IWICColorTransform IWICColorTransform;
typedef struct IWICStream IWICStream;
typedef struct IWICComponentInfo IWICComponentInfo;
typedef struct IWICComponentFactory IWICComponentFactory;
typedef struct IWICFastMetadataEncoder IWICFastMetadataEncoder;
typedef struct IWICMetadataQueryReader IWICMetadataQueryReader;
typedef struct IWICMetadataQueryWriter IWICMetadataQueryWriter;
typedef struct IWICBitmapDecoderInfo IWICBitmapDecoderInfo;
typedef struct IWICBitmapEncoderInfo IWICBitmapEncoderInfo;

typedef GUID WICPixelFormatGUID;
typedef const GUID *REFWICPixelFormatGUID;
typedef UINT32 WICColor;
typedef struct WICRect { INT X,Y,Width,Height; } WICRect;
typedef enum WICDecodeOptions {
 WICDecodeMetadataCacheOnDemand,
 WICDecodeMetadataCacheOnLoad
} WICDecodeOptions;
typedef enum WICBitmapCreateCacheOption {
 WICBitmapNoCache,
 WICBitmapCacheOnDemand,
 WICBitmapCacheOnLoad
} WICBitmapCreateCacheOption;
typedef enum WICBitmapEncoderCacheOption {
 WICBitmapEncoderCacheInMemory,
 WICBitmapEncoderCacheTempFile,
 WICBitmapEncoderNoCache
} WICBitmapEncoderCacheOption;
typedef enum WICBitmapLockFlags {
 WICBitmapLockRead=1,
 WICBitmapLockWrite=2
} WICBitmapLockFlags;
typedef enum WICBitmapAlphaChannelOption {
 WICBitmapUseAlpha,
 WICBitmapUsePremultipliedAlpha,
 WICBitmapIgnoreAlpha
} WICBitmapAlphaChannelOption;
typedef enum WICBitmapInterpolationMode {
 WICBitmapInterpolationModeNearestNeighbor,
 WICBitmapInterpolationModeLinear,
 WICBitmapInterpolationModeCubic,
 WICBitmapInterpolationModeFant,
 WICBitmapInterpolationModeHighQualityCubic
} WICBitmapInterpolationMode;
typedef enum WICBitmapTransformOptions {
 WICBitmapTransformRotate0,
 WICBitmapTransformRotate90,
 WICBitmapTransformRotate180,
 WICBitmapTransformRotate270,
 WICBitmapTransformFlipHorizontal=8,
 WICBitmapTransformFlipVertical=16
} WICBitmapTransformOptions;
typedef enum WICBitmapDitherType {
 WICBitmapDitherTypeNone,
 WICBitmapDitherTypeSolid=0,
 WICBitmapDitherTypeOrdered4x4,
 WICBitmapDitherTypeOrdered8x8,
 WICBitmapDitherTypeOrdered16x16,
 WICBitmapDitherTypeSpiral4x4,
 WICBitmapDitherTypeSpiral8x8,
 WICBitmapDitherTypeDualSpiral4x4,
 WICBitmapDitherTypeDualSpiral8x8,
 WICBitmapDitherTypeErrorDiffusion
} WICBitmapDitherType;
typedef enum WICBitmapPaletteType {
 WICBitmapPaletteTypeCustom,
 WICBitmapPaletteTypeMedianCut,
 WICBitmapPaletteTypeFixedBW,
 WICBitmapPaletteTypeFixedHalftone8,
 WICBitmapPaletteTypeFixedHalftone27,
 WICBitmapPaletteTypeFixedHalftone64,
 WICBitmapPaletteTypeFixedHalftone125,
 WICBitmapPaletteTypeFixedHalftone216,
 WICBitmapPaletteTypeFixedWebPalette=7,
 WICBitmapPaletteTypeFixedHalftone252,
 WICBitmapPaletteTypeFixedHalftone256,
 WICBitmapPaletteTypeFixedGray4,
 WICBitmapPaletteTypeFixedGray16,
 WICBitmapPaletteTypeFixedGray256
} WICBitmapPaletteType;
static const GUID CLSID_WICImagingFactory = {0xcacaf262,0x9370,0x4615,{0xa1,0x3b,0x9f,0x55,0x39,0xda,0x4c,0x0a}};
static const GUID GUID_ContainerFormatPng = {0x1b7cfaf4,0x713f,0x473c,{0xbb,0xcd,0x61,0x37,0x42,0x5f,0xae,0xaf}};
static const GUID GUID_ContainerFormatJpeg = {0x19e4a5aa,0x5662,0x4fc5,{0xa0,0xc0,0x17,0x58,0x02,0x8e,0x10,0x57}};
static const GUID GUID_ContainerFormatBmp = {0x0af1d87e,0xfcfe,0x4188,{0xbd,0xeb,0xa7,0x90,0x64,0x71,0xcb,0xe3}};
static const GUID GUID_ContainerFormatGif = {0x1f8a5601,0x7d4d,0x4cbd,{0x9c,0x82,0x1b,0xc8,0xd4,0xee,0xb9,0xa5}};
static const GUID GUID_ContainerFormatTiff = {0x163bcc30,0xe2e9,0x4f0b,{0x96,0x1d,0xa3,0xe9,0xfd,0xb7,0x88,0xa3}};
static const GUID GUID_WICPixelFormat32bppRGBA = {0xf5c7ad2d,0x6a8d,0x43dd,{0xa7,0xa8,0xa2,0x99,0x35,0x26,0x1a,0xe9}};
static const GUID GUID_WICPixelFormatDontCare = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x00}};
static const GUID GUID_WICPixelFormat1bppIndexed = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x01}};
static const GUID GUID_WICPixelFormat2bppIndexed = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x02}};
static const GUID GUID_WICPixelFormat4bppIndexed = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x03}};
static const GUID GUID_WICPixelFormat8bppIndexed = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x04}};
static const GUID GUID_WICPixelFormatBlackWhite = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x05}};
static const GUID GUID_WICPixelFormat2bppGray = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x06}};
static const GUID GUID_WICPixelFormat4bppGray = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x07}};
static const GUID GUID_WICPixelFormat8bppGray = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x08}};
static const GUID GUID_WICPixelFormat16bppBGR555 = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x09}};
static const GUID GUID_WICPixelFormat16bppBGR565 = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0a}};
static const GUID GUID_WICPixelFormat16bppGray = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0b}};
static const GUID GUID_WICPixelFormat24bppBGR = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0c}};
static const GUID GUID_WICPixelFormat24bppRGB = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0d}};
static const GUID GUID_WICPixelFormat32bppBGR = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0e}};
static const GUID GUID_WICPixelFormat32bppBGRA = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x0f}};
static const GUID GUID_WICPixelFormat32bppPBGRA = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x10}};
static const GUID GUID_WICPixelFormat32bppGrayFloat = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x11}};
static const GUID GUID_WICPixelFormat48bppRGB = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x12}};
static const GUID GUID_WICPixelFormat64bppRGBA = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x13}};
static const GUID GUID_WICPixelFormat64bppPRGBA = {0x6fddc324,0x4e03,0x4bfe,{0xb1,0x85,0x3d,0x77,0x76,0x8d,0xc9,0x14}};
typedef struct IWICImagingFactoryVtbl {
 HRESULT (*QueryInterface)(IWICImagingFactory*, REFIID, void**);
 ULONG (*AddRef)(IWICImagingFactory*);
 ULONG (*Release)(IWICImagingFactory*);
 HRESULT (*CreateDecoderFromFilename)(IWICImagingFactory*, LPCWSTR, const GUID*, DWORD, WICDecodeOptions, IWICBitmapDecoder**);
 HRESULT (*CreateDecoderFromStream)(IWICImagingFactory*, IStream*, const GUID*, WICDecodeOptions, IWICBitmapDecoder**);
 HRESULT (*CreateDecoderFromFileHandle)(IWICImagingFactory*, ULONG_PTR, const GUID*, WICDecodeOptions, IWICBitmapDecoder**);
 HRESULT (*CreateComponentInfo)(IWICImagingFactory*, REFCLSID, IWICComponentInfo**);
 HRESULT (*CreateDecoder)(IWICImagingFactory*, REFGUID, const GUID*, IWICBitmapDecoder**);
 HRESULT (*CreateEncoder)(IWICImagingFactory*, REFGUID, const GUID*, IWICBitmapEncoder**);
 HRESULT (*CreatePalette)(IWICImagingFactory*, IWICPalette**);
 HRESULT (*CreateFormatConverter)(IWICImagingFactory*, IWICFormatConverter**);
 HRESULT (*CreateBitmapScaler)(IWICImagingFactory*, IWICBitmapScaler**);
 HRESULT (*CreateBitmapClipper)(IWICImagingFactory*, IWICBitmapClipper**);
 HRESULT (*CreateBitmapFlipRotator)(IWICImagingFactory*, IWICBitmapFlipRotator**);
 HRESULT (*CreateStream)(IWICImagingFactory*, IWICStream**);
 HRESULT (*CreateColorContext)(IWICImagingFactory*, IWICColorContext**);
 HRESULT (*CreateColorTransformer)(IWICImagingFactory*, IWICColorTransform**);
 HRESULT (*CreateBitmap)(IWICImagingFactory*, UINT, UINT, REFWICPixelFormatGUID, WICBitmapCreateCacheOption, IWICBitmap**);
 HRESULT (*CreateBitmapFromSource)(IWICImagingFactory*, IWICBitmapSource*, WICBitmapCreateCacheOption, IWICBitmap**);
 HRESULT (*CreateBitmapFromSourceRect)(IWICImagingFactory*, IWICBitmapSource*, UINT, UINT, UINT, UINT, IWICBitmap**);
 HRESULT (*CreateBitmapFromMemory)(IWICImagingFactory*, UINT, UINT, REFWICPixelFormatGUID, UINT, UINT, BYTE*, IWICBitmap**);
 HRESULT (*CreateBitmapFromHBITMAP)(IWICImagingFactory*, HBITMAP, HPALETTE, WICBitmapAlphaChannelOption, IWICBitmap**);
 HRESULT (*CreateBitmapFromHICON)(IWICImagingFactory*, HICON, IWICBitmap**);
 HRESULT (*CreateComponentEnumerator)(IWICImagingFactory*, DWORD, DWORD, IEnumUnknown**);
 HRESULT (*CreateFastMetadataEncoderFromDecoder)(IWICImagingFactory*, IWICBitmapDecoder*, IWICFastMetadataEncoder**);
 HRESULT (*CreateFastMetadataEncoderFromFrameDecode)(IWICImagingFactory*, IWICBitmapFrameDecode*, IWICFastMetadataEncoder**);
 HRESULT (*CreateQueryWriter)(IWICImagingFactory*, REFGUID, const GUID*, IWICMetadataQueryWriter**);
 HRESULT (*CreateQueryWriterFromReader)(IWICImagingFactory*, IWICMetadataQueryReader*, const GUID*, IWICMetadataQueryWriter**);
} IWICImagingFactoryVtbl;
struct IWICImagingFactory { const IWICImagingFactoryVtbl *lpVtbl; };
static const GUID IID_IWICImagingFactory = {0xec5ec8a9,0xc395,0x4314,{0x9c,0x77,0x54,0xd7,0xa9,0x35,0xff,0x70}};
#ifdef COBJMACROS
#define IWICImagingFactory_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICImagingFactory_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICImagingFactory_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICImagingFactory_CreateDecoderFromFilename(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateDecoderFromFilename((This),(a0),(a1),(a2),(a3),(a4)))
#define IWICImagingFactory_CreateDecoderFromStream(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateDecoderFromStream((This),(a0),(a1),(a2),(a3)))
#define IWICImagingFactory_CreateDecoderFromFileHandle(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateDecoderFromFileHandle((This),(a0),(a1),(a2),(a3)))
#define IWICImagingFactory_CreateComponentInfo(This,a0,a1) ((This)->lpVtbl->CreateComponentInfo((This),(a0),(a1)))
#define IWICImagingFactory_CreateDecoder(This,a0,a1,a2) ((This)->lpVtbl->CreateDecoder((This),(a0),(a1),(a2)))
#define IWICImagingFactory_CreateEncoder(This,a0,a1,a2) ((This)->lpVtbl->CreateEncoder((This),(a0),(a1),(a2)))
#define IWICImagingFactory_CreatePalette(This,a0) ((This)->lpVtbl->CreatePalette((This),(a0)))
#define IWICImagingFactory_CreateFormatConverter(This,a0) ((This)->lpVtbl->CreateFormatConverter((This),(a0)))
#define IWICImagingFactory_CreateBitmapScaler(This,a0) ((This)->lpVtbl->CreateBitmapScaler((This),(a0)))
#define IWICImagingFactory_CreateBitmapClipper(This,a0) ((This)->lpVtbl->CreateBitmapClipper((This),(a0)))
#define IWICImagingFactory_CreateBitmapFlipRotator(This,a0) ((This)->lpVtbl->CreateBitmapFlipRotator((This),(a0)))
#define IWICImagingFactory_CreateStream(This,a0) ((This)->lpVtbl->CreateStream((This),(a0)))
#define IWICImagingFactory_CreateColorContext(This,a0) ((This)->lpVtbl->CreateColorContext((This),(a0)))
#define IWICImagingFactory_CreateColorTransformer(This,a0) ((This)->lpVtbl->CreateColorTransformer((This),(a0)))
#define IWICImagingFactory_CreateBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define IWICImagingFactory_CreateBitmapFromSource(This,a0,a1,a2) ((This)->lpVtbl->CreateBitmapFromSource((This),(a0),(a1),(a2)))
#define IWICImagingFactory_CreateBitmapFromSourceRect(This,a0,a1,a2,a3,a4,a5) ((This)->lpVtbl->CreateBitmapFromSourceRect((This),(a0),(a1),(a2),(a3),(a4),(a5)))
#define IWICImagingFactory_CreateBitmapFromMemory(This,a0,a1,a2,a3,a4,a5,a6) ((This)->lpVtbl->CreateBitmapFromMemory((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6)))
#define IWICImagingFactory_CreateBitmapFromHBITMAP(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateBitmapFromHBITMAP((This),(a0),(a1),(a2),(a3)))
#define IWICImagingFactory_CreateBitmapFromHICON(This,a0,a1) ((This)->lpVtbl->CreateBitmapFromHICON((This),(a0),(a1)))
#define IWICImagingFactory_CreateComponentEnumerator(This,a0,a1,a2) ((This)->lpVtbl->CreateComponentEnumerator((This),(a0),(a1),(a2)))
#define IWICImagingFactory_CreateFastMetadataEncoderFromDecoder(This,a0,a1) ((This)->lpVtbl->CreateFastMetadataEncoderFromDecoder((This),(a0),(a1)))
#define IWICImagingFactory_CreateFastMetadataEncoderFromFrameDecode(This,a0,a1) ((This)->lpVtbl->CreateFastMetadataEncoderFromFrameDecode((This),(a0),(a1)))
#define IWICImagingFactory_CreateQueryWriter(This,a0,a1,a2) ((This)->lpVtbl->CreateQueryWriter((This),(a0),(a1),(a2)))
#define IWICImagingFactory_CreateQueryWriterFromReader(This,a0,a1,a2) ((This)->lpVtbl->CreateQueryWriterFromReader((This),(a0),(a1),(a2)))
#endif
typedef struct IWICBitmapSourceVtbl {
 HRESULT (*QueryInterface)(IWICBitmapSource*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapSource*);
 ULONG (*Release)(IWICBitmapSource*);
 HRESULT (*GetSize)(IWICBitmapSource*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmapSource*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmapSource*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmapSource*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmapSource*, const WICRect*, UINT, UINT, BYTE*);
} IWICBitmapSourceVtbl;
struct IWICBitmapSource { const IWICBitmapSourceVtbl *lpVtbl; };
static const GUID IID_IWICBitmapSource = {0x00000120,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmapSource_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapSource_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapSource_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapSource_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapSource_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmapSource_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmapSource_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapSource_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#endif
typedef struct IWICBitmapVtbl {
 HRESULT (*QueryInterface)(IWICBitmap*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmap*);
 ULONG (*Release)(IWICBitmap*);
 HRESULT (*GetSize)(IWICBitmap*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmap*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmap*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmap*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmap*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*Lock)(IWICBitmap*, const WICRect*, DWORD, IWICBitmapLock**);
 HRESULT (*SetPalette)(IWICBitmap*, IWICPalette*);
 HRESULT (*SetResolution)(IWICBitmap*, double, double);
} IWICBitmapVtbl;
struct IWICBitmap { const IWICBitmapVtbl *lpVtbl; };
static const GUID IID_IWICBitmap = {0x00000121,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmap_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmap_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmap_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmap_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmap_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmap_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmap_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmap_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmap_Lock(This,a0,a1,a2) ((This)->lpVtbl->Lock((This),(a0),(a1),(a2)))
#define IWICBitmap_SetPalette(This,a0) ((This)->lpVtbl->SetPalette((This),(a0)))
#define IWICBitmap_SetResolution(This,a0,a1) ((This)->lpVtbl->SetResolution((This),(a0),(a1)))
#endif
typedef struct IWICBitmapLockVtbl {
 HRESULT (*QueryInterface)(IWICBitmapLock*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapLock*);
 ULONG (*Release)(IWICBitmapLock*);
 HRESULT (*GetSize)(IWICBitmapLock*, UINT*, UINT*);
 HRESULT (*GetStride)(IWICBitmapLock*, UINT*);
 HRESULT (*GetDataPointer)(IWICBitmapLock*, UINT*, BYTE**);
 HRESULT (*GetPixelFormat)(IWICBitmapLock*, WICPixelFormatGUID*);
} IWICBitmapLockVtbl;
struct IWICBitmapLock { const IWICBitmapLockVtbl *lpVtbl; };
static const GUID IID_IWICBitmapLock = {0x00000123,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmapLock_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapLock_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapLock_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapLock_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapLock_GetStride(This,a0) ((This)->lpVtbl->GetStride((This),(a0)))
#define IWICBitmapLock_GetDataPointer(This,a0,a1) ((This)->lpVtbl->GetDataPointer((This),(a0),(a1)))
#define IWICBitmapLock_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#endif
typedef struct IWICBitmapDecoderVtbl {
 HRESULT (*QueryInterface)(IWICBitmapDecoder*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapDecoder*);
 ULONG (*Release)(IWICBitmapDecoder*);
 HRESULT (*QueryCapability)(IWICBitmapDecoder*, IStream*, DWORD*);
 HRESULT (*Initialize)(IWICBitmapDecoder*, IStream*, WICDecodeOptions);
 HRESULT (*GetContainerFormat)(IWICBitmapDecoder*, GUID*);
 HRESULT (*GetDecoderInfo)(IWICBitmapDecoder*, IWICBitmapDecoderInfo**);
 HRESULT (*CopyPalette)(IWICBitmapDecoder*, IWICPalette*);
 HRESULT (*GetMetadataQueryReader)(IWICBitmapDecoder*, IWICMetadataQueryReader**);
 HRESULT (*GetPreview)(IWICBitmapDecoder*, IWICBitmapSource**);
 HRESULT (*GetColorContexts)(IWICBitmapDecoder*, UINT, IWICColorContext**, UINT*);
 HRESULT (*GetThumbnail)(IWICBitmapDecoder*, IWICBitmapSource**);
 HRESULT (*GetFrameCount)(IWICBitmapDecoder*, UINT*);
 HRESULT (*GetFrame)(IWICBitmapDecoder*, UINT, IWICBitmapFrameDecode**);
} IWICBitmapDecoderVtbl;
struct IWICBitmapDecoder { const IWICBitmapDecoderVtbl *lpVtbl; };
static const GUID IID_IWICBitmapDecoder = {0x9edde9e7,0x8dee,0x47ea,{0x99,0xdf,0xe6,0xfa,0xf2,0xed,0x44,0xbf}};
#ifdef COBJMACROS
#define IWICBitmapDecoder_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapDecoder_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapDecoder_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapDecoder_QueryCapability(This,a0,a1) ((This)->lpVtbl->QueryCapability((This),(a0),(a1)))
#define IWICBitmapDecoder_Initialize(This,a0,a1) ((This)->lpVtbl->Initialize((This),(a0),(a1)))
#define IWICBitmapDecoder_GetContainerFormat(This,a0) ((This)->lpVtbl->GetContainerFormat((This),(a0)))
#define IWICBitmapDecoder_GetDecoderInfo(This,a0) ((This)->lpVtbl->GetDecoderInfo((This),(a0)))
#define IWICBitmapDecoder_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapDecoder_GetMetadataQueryReader(This,a0) ((This)->lpVtbl->GetMetadataQueryReader((This),(a0)))
#define IWICBitmapDecoder_GetPreview(This,a0) ((This)->lpVtbl->GetPreview((This),(a0)))
#define IWICBitmapDecoder_GetColorContexts(This,a0,a1,a2) ((This)->lpVtbl->GetColorContexts((This),(a0),(a1),(a2)))
#define IWICBitmapDecoder_GetThumbnail(This,a0) ((This)->lpVtbl->GetThumbnail((This),(a0)))
#define IWICBitmapDecoder_GetFrameCount(This,a0) ((This)->lpVtbl->GetFrameCount((This),(a0)))
#define IWICBitmapDecoder_GetFrame(This,a0,a1) ((This)->lpVtbl->GetFrame((This),(a0),(a1)))
#endif
typedef struct IWICBitmapFrameDecodeVtbl {
 HRESULT (*QueryInterface)(IWICBitmapFrameDecode*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapFrameDecode*);
 ULONG (*Release)(IWICBitmapFrameDecode*);
 HRESULT (*GetSize)(IWICBitmapFrameDecode*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmapFrameDecode*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmapFrameDecode*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmapFrameDecode*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmapFrameDecode*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*GetMetadataQueryReader)(IWICBitmapFrameDecode*, IWICMetadataQueryReader**);
 HRESULT (*GetColorContexts)(IWICBitmapFrameDecode*, UINT, IWICColorContext**, UINT*);
 HRESULT (*GetThumbnail)(IWICBitmapFrameDecode*, IWICBitmapSource**);
} IWICBitmapFrameDecodeVtbl;
struct IWICBitmapFrameDecode { const IWICBitmapFrameDecodeVtbl *lpVtbl; };
static const GUID IID_IWICBitmapFrameDecode = {0x3b16811b,0x6a43,0x4ec9,{0xa8,0x13,0x3d,0x93,0x0c,0x13,0xb9,0x40}};
#ifdef COBJMACROS
#define IWICBitmapFrameDecode_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapFrameDecode_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapFrameDecode_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapFrameDecode_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapFrameDecode_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmapFrameDecode_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmapFrameDecode_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapFrameDecode_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmapFrameDecode_GetMetadataQueryReader(This,a0) ((This)->lpVtbl->GetMetadataQueryReader((This),(a0)))
#define IWICBitmapFrameDecode_GetColorContexts(This,a0,a1,a2) ((This)->lpVtbl->GetColorContexts((This),(a0),(a1),(a2)))
#define IWICBitmapFrameDecode_GetThumbnail(This,a0) ((This)->lpVtbl->GetThumbnail((This),(a0)))
#endif
typedef struct IWICFormatConverterVtbl {
 HRESULT (*QueryInterface)(IWICFormatConverter*, REFIID, void**);
 ULONG (*AddRef)(IWICFormatConverter*);
 ULONG (*Release)(IWICFormatConverter*);
 HRESULT (*GetSize)(IWICFormatConverter*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICFormatConverter*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICFormatConverter*, double*, double*);
 HRESULT (*CopyPalette)(IWICFormatConverter*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICFormatConverter*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*Initialize)(IWICFormatConverter*, IWICBitmapSource*, REFWICPixelFormatGUID, WICBitmapDitherType, IWICPalette*, double, WICBitmapPaletteType);
 HRESULT (*CanConvert)(IWICFormatConverter*, REFWICPixelFormatGUID, REFWICPixelFormatGUID, BOOL*);
} IWICFormatConverterVtbl;
struct IWICFormatConverter { const IWICFormatConverterVtbl *lpVtbl; };
static const GUID IID_IWICFormatConverter = {0x00000301,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICFormatConverter_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICFormatConverter_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICFormatConverter_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICFormatConverter_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICFormatConverter_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICFormatConverter_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICFormatConverter_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICFormatConverter_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICFormatConverter_Initialize(This,a0,a1,a2,a3,a4,a5) ((This)->lpVtbl->Initialize((This),(a0),(a1),(a2),(a3),(a4),(a5)))
#define IWICFormatConverter_CanConvert(This,a0,a1,a2) ((This)->lpVtbl->CanConvert((This),(a0),(a1),(a2)))
#endif
typedef struct IWICBitmapScalerVtbl {
 HRESULT (*QueryInterface)(IWICBitmapScaler*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapScaler*);
 ULONG (*Release)(IWICBitmapScaler*);
 HRESULT (*GetSize)(IWICBitmapScaler*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmapScaler*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmapScaler*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmapScaler*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmapScaler*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*Initialize)(IWICBitmapScaler*, IWICBitmapSource*, UINT, UINT, WICBitmapInterpolationMode);
} IWICBitmapScalerVtbl;
struct IWICBitmapScaler { const IWICBitmapScalerVtbl *lpVtbl; };
static const GUID IID_IWICBitmapScaler = {0x00000302,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmapScaler_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapScaler_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapScaler_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapScaler_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapScaler_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmapScaler_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmapScaler_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapScaler_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmapScaler_Initialize(This,a0,a1,a2,a3) ((This)->lpVtbl->Initialize((This),(a0),(a1),(a2),(a3)))
#endif
typedef struct IWICBitmapClipperVtbl {
 HRESULT (*QueryInterface)(IWICBitmapClipper*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapClipper*);
 ULONG (*Release)(IWICBitmapClipper*);
 HRESULT (*GetSize)(IWICBitmapClipper*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmapClipper*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmapClipper*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmapClipper*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmapClipper*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*Initialize)(IWICBitmapClipper*, IWICBitmapSource*, const WICRect*);
} IWICBitmapClipperVtbl;
struct IWICBitmapClipper { const IWICBitmapClipperVtbl *lpVtbl; };
static const GUID IID_IWICBitmapClipper = {0xe4fbcf03,0x223d,0x4e81,{0x93,0x33,0xd6,0x35,0x55,0x6d,0xd1,0xb5}};
#ifdef COBJMACROS
#define IWICBitmapClipper_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapClipper_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapClipper_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapClipper_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapClipper_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmapClipper_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmapClipper_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapClipper_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmapClipper_Initialize(This,a0,a1) ((This)->lpVtbl->Initialize((This),(a0),(a1)))
#endif
typedef struct IWICBitmapFlipRotatorVtbl {
 HRESULT (*QueryInterface)(IWICBitmapFlipRotator*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapFlipRotator*);
 ULONG (*Release)(IWICBitmapFlipRotator*);
 HRESULT (*GetSize)(IWICBitmapFlipRotator*, UINT*, UINT*);
 HRESULT (*GetPixelFormat)(IWICBitmapFlipRotator*, WICPixelFormatGUID*);
 HRESULT (*GetResolution)(IWICBitmapFlipRotator*, double*, double*);
 HRESULT (*CopyPalette)(IWICBitmapFlipRotator*, IWICPalette*);
 HRESULT (*CopyPixels)(IWICBitmapFlipRotator*, const WICRect*, UINT, UINT, BYTE*);
 HRESULT (*Initialize)(IWICBitmapFlipRotator*, IWICBitmapSource*, WICBitmapTransformOptions);
} IWICBitmapFlipRotatorVtbl;
struct IWICBitmapFlipRotator { const IWICBitmapFlipRotatorVtbl *lpVtbl; };
static const GUID IID_IWICBitmapFlipRotator = {0x5009834f,0x2d6a,0x41ce,{0x9e,0x1b,0x17,0xc5,0xaf,0xf7,0xa7,0x82}};
#ifdef COBJMACROS
#define IWICBitmapFlipRotator_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapFlipRotator_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapFlipRotator_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapFlipRotator_GetSize(This,a0,a1) ((This)->lpVtbl->GetSize((This),(a0),(a1)))
#define IWICBitmapFlipRotator_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define IWICBitmapFlipRotator_GetResolution(This,a0,a1) ((This)->lpVtbl->GetResolution((This),(a0),(a1)))
#define IWICBitmapFlipRotator_CopyPalette(This,a0) ((This)->lpVtbl->CopyPalette((This),(a0)))
#define IWICBitmapFlipRotator_CopyPixels(This,a0,a1,a2,a3) ((This)->lpVtbl->CopyPixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmapFlipRotator_Initialize(This,a0,a1) ((This)->lpVtbl->Initialize((This),(a0),(a1)))
#endif
typedef struct IWICPaletteVtbl {
 HRESULT (*QueryInterface)(IWICPalette*, REFIID, void**);
 ULONG (*AddRef)(IWICPalette*);
 ULONG (*Release)(IWICPalette*);
 HRESULT (*InitializePredefined)(IWICPalette*, WICBitmapPaletteType, BOOL);
 HRESULT (*InitializeCustom)(IWICPalette*, WICColor*, UINT);
 HRESULT (*InitializeFromBitmap)(IWICPalette*, IWICBitmapSource*, UINT, BOOL);
 HRESULT (*InitializeFromPalette)(IWICPalette*, IWICPalette*);
 HRESULT (*GetType)(IWICPalette*, WICBitmapPaletteType*);
 HRESULT (*GetColorCount)(IWICPalette*, UINT*);
 HRESULT (*GetColors)(IWICPalette*, UINT, WICColor*, UINT*);
 HRESULT (*IsBlackWhite)(IWICPalette*, BOOL*);
 HRESULT (*IsGrayscale)(IWICPalette*, BOOL*);
 HRESULT (*HasAlpha)(IWICPalette*, BOOL*);
} IWICPaletteVtbl;
struct IWICPalette { const IWICPaletteVtbl *lpVtbl; };
static const GUID IID_IWICPalette = {0x00000040,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICPalette_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICPalette_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICPalette_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICPalette_InitializePredefined(This,a0,a1) ((This)->lpVtbl->InitializePredefined((This),(a0),(a1)))
#define IWICPalette_InitializeCustom(This,a0,a1) ((This)->lpVtbl->InitializeCustom((This),(a0),(a1)))
#define IWICPalette_InitializeFromBitmap(This,a0,a1,a2) ((This)->lpVtbl->InitializeFromBitmap((This),(a0),(a1),(a2)))
#define IWICPalette_InitializeFromPalette(This,a0) ((This)->lpVtbl->InitializeFromPalette((This),(a0)))
#define IWICPalette_GetType(This,a0) ((This)->lpVtbl->GetType((This),(a0)))
#define IWICPalette_GetColorCount(This,a0) ((This)->lpVtbl->GetColorCount((This),(a0)))
#define IWICPalette_GetColors(This,a0,a1,a2) ((This)->lpVtbl->GetColors((This),(a0),(a1),(a2)))
#define IWICPalette_IsBlackWhite(This,a0) ((This)->lpVtbl->IsBlackWhite((This),(a0)))
#define IWICPalette_IsGrayscale(This,a0) ((This)->lpVtbl->IsGrayscale((This),(a0)))
#define IWICPalette_HasAlpha(This,a0) ((This)->lpVtbl->HasAlpha((This),(a0)))
#endif
typedef struct IWICBitmapEncoderVtbl {
 HRESULT (*QueryInterface)(IWICBitmapEncoder*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapEncoder*);
 ULONG (*Release)(IWICBitmapEncoder*);
 HRESULT (*Initialize)(IWICBitmapEncoder*, IStream*, WICBitmapEncoderCacheOption);
 HRESULT (*GetContainerFormat)(IWICBitmapEncoder*, GUID*);
 HRESULT (*GetEncoderInfo)(IWICBitmapEncoder*, IWICBitmapEncoderInfo**);
 HRESULT (*SetColorContexts)(IWICBitmapEncoder*, UINT, IWICColorContext**);
 HRESULT (*SetPalette)(IWICBitmapEncoder*, IWICPalette*);
 HRESULT (*SetThumbnail)(IWICBitmapEncoder*, IWICBitmapSource*);
 HRESULT (*SetPreview)(IWICBitmapEncoder*, IWICBitmapSource*);
 HRESULT (*CreateNewFrame)(IWICBitmapEncoder*, IWICBitmapFrameEncode**, IPropertyBag2**);
 HRESULT (*Commit)(IWICBitmapEncoder*);
 HRESULT (*GetMetadataQueryWriter)(IWICBitmapEncoder*, IWICMetadataQueryWriter**);
} IWICBitmapEncoderVtbl;
struct IWICBitmapEncoder { const IWICBitmapEncoderVtbl *lpVtbl; };
static const GUID IID_IWICBitmapEncoder = {0x00000103,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmapEncoder_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapEncoder_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapEncoder_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapEncoder_Initialize(This,a0,a1) ((This)->lpVtbl->Initialize((This),(a0),(a1)))
#define IWICBitmapEncoder_GetContainerFormat(This,a0) ((This)->lpVtbl->GetContainerFormat((This),(a0)))
#define IWICBitmapEncoder_GetEncoderInfo(This,a0) ((This)->lpVtbl->GetEncoderInfo((This),(a0)))
#define IWICBitmapEncoder_SetColorContexts(This,a0,a1) ((This)->lpVtbl->SetColorContexts((This),(a0),(a1)))
#define IWICBitmapEncoder_SetPalette(This,a0) ((This)->lpVtbl->SetPalette((This),(a0)))
#define IWICBitmapEncoder_SetThumbnail(This,a0) ((This)->lpVtbl->SetThumbnail((This),(a0)))
#define IWICBitmapEncoder_SetPreview(This,a0) ((This)->lpVtbl->SetPreview((This),(a0)))
#define IWICBitmapEncoder_CreateNewFrame(This,a0,a1) ((This)->lpVtbl->CreateNewFrame((This),(a0),(a1)))
#define IWICBitmapEncoder_Commit(This) ((This)->lpVtbl->Commit((This)))
#define IWICBitmapEncoder_GetMetadataQueryWriter(This,a0) ((This)->lpVtbl->GetMetadataQueryWriter((This),(a0)))
#endif
typedef struct IWICBitmapFrameEncodeVtbl {
 HRESULT (*QueryInterface)(IWICBitmapFrameEncode*, REFIID, void**);
 ULONG (*AddRef)(IWICBitmapFrameEncode*);
 ULONG (*Release)(IWICBitmapFrameEncode*);
 HRESULT (*Initialize)(IWICBitmapFrameEncode*, IPropertyBag2*);
 HRESULT (*SetSize)(IWICBitmapFrameEncode*, UINT, UINT);
 HRESULT (*SetResolution)(IWICBitmapFrameEncode*, double, double);
 HRESULT (*SetPixelFormat)(IWICBitmapFrameEncode*, WICPixelFormatGUID*);
 HRESULT (*SetColorContexts)(IWICBitmapFrameEncode*, UINT, IWICColorContext**);
 HRESULT (*SetPalette)(IWICBitmapFrameEncode*, IWICPalette*);
 HRESULT (*SetThumbnail)(IWICBitmapFrameEncode*, IWICBitmapSource*);
 HRESULT (*WritePixels)(IWICBitmapFrameEncode*, UINT, UINT, UINT, BYTE*);
 HRESULT (*WriteSource)(IWICBitmapFrameEncode*, IWICBitmapSource*, WICRect*);
 HRESULT (*Commit)(IWICBitmapFrameEncode*);
 HRESULT (*GetMetadataQueryWriter)(IWICBitmapFrameEncode*, IWICMetadataQueryWriter**);
} IWICBitmapFrameEncodeVtbl;
struct IWICBitmapFrameEncode { const IWICBitmapFrameEncodeVtbl *lpVtbl; };
static const GUID IID_IWICBitmapFrameEncode = {0x00000105,0xa8f2,0x4877,{0xba,0x0a,0xfd,0x2b,0x66,0x45,0xfb,0x94}};
#ifdef COBJMACROS
#define IWICBitmapFrameEncode_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IWICBitmapFrameEncode_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IWICBitmapFrameEncode_Release(This) ((This)->lpVtbl->Release((This)))
#define IWICBitmapFrameEncode_Initialize(This,a0) ((This)->lpVtbl->Initialize((This),(a0)))
#define IWICBitmapFrameEncode_SetSize(This,a0,a1) ((This)->lpVtbl->SetSize((This),(a0),(a1)))
#define IWICBitmapFrameEncode_SetResolution(This,a0,a1) ((This)->lpVtbl->SetResolution((This),(a0),(a1)))
#define IWICBitmapFrameEncode_SetPixelFormat(This,a0) ((This)->lpVtbl->SetPixelFormat((This),(a0)))
#define IWICBitmapFrameEncode_SetColorContexts(This,a0,a1) ((This)->lpVtbl->SetColorContexts((This),(a0),(a1)))
#define IWICBitmapFrameEncode_SetPalette(This,a0) ((This)->lpVtbl->SetPalette((This),(a0)))
#define IWICBitmapFrameEncode_SetThumbnail(This,a0) ((This)->lpVtbl->SetThumbnail((This),(a0)))
#define IWICBitmapFrameEncode_WritePixels(This,a0,a1,a2,a3) ((This)->lpVtbl->WritePixels((This),(a0),(a1),(a2),(a3)))
#define IWICBitmapFrameEncode_WriteSource(This,a0,a1) ((This)->lpVtbl->WriteSource((This),(a0),(a1)))
#define IWICBitmapFrameEncode_Commit(This) ((This)->lpVtbl->Commit((This)))
#define IWICBitmapFrameEncode_GetMetadataQueryWriter(This,a0) ((This)->lpVtbl->GetMetadataQueryWriter((This),(a0)))
#endif
#pragma wcc_lib windowscodecs
HRESULT WICConvertBitmapSource(REFWICPixelFormatGUID,IWICBitmapSource*,IWICBitmapSource**);
HRESULT WICCreateBitmapFromSection(UINT,UINT,REFWICPixelFormatGUID,HANDLE,UINT,UINT,IWICBitmap**);
HRESULT WICMapGuidToShortName(REFGUID,UINT,WCHAR*,UINT*);
HRESULT WICMapShortNameToGuid(PCWSTR,GUID*);
HRESULT WICMapSchemaToName(REFGUID,LPWSTR,UINT,WCHAR*,UINT*);
