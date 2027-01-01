#pragma once
#include <_wcc_win.h>
#include <dxgi.h>
#include <dwrite.h>
#include <wincodec.h>
typedef struct ID2D1Factory ID2D1Factory;
typedef struct ID2D1Resource ID2D1Resource;
typedef struct ID2D1RenderTarget ID2D1RenderTarget;
typedef struct ID2D1HwndRenderTarget ID2D1HwndRenderTarget;
typedef struct ID2D1DCRenderTarget ID2D1DCRenderTarget;
typedef struct ID2D1BitmapRenderTarget ID2D1BitmapRenderTarget;
typedef struct ID2D1Bitmap ID2D1Bitmap;
typedef struct ID2D1BitmapBrush ID2D1BitmapBrush;
typedef struct ID2D1Brush ID2D1Brush;
typedef struct ID2D1SolidColorBrush ID2D1SolidColorBrush;
typedef struct ID2D1StrokeStyle ID2D1StrokeStyle;
typedef struct ID2D1Geometry ID2D1Geometry;
typedef struct ID2D1RectangleGeometry ID2D1RectangleGeometry;
typedef struct ID2D1RoundedRectangleGeometry ID2D1RoundedRectangleGeometry;
typedef struct ID2D1EllipseGeometry ID2D1EllipseGeometry;
typedef struct ID2D1GeometryGroup ID2D1GeometryGroup;
typedef struct ID2D1TransformedGeometry ID2D1TransformedGeometry;
typedef struct ID2D1PathGeometry ID2D1PathGeometry;
typedef struct ID2D1DrawingStateBlock ID2D1DrawingStateBlock;
typedef struct ID2D1GradientStopCollection ID2D1GradientStopCollection;
typedef struct ID2D1LinearGradientBrush ID2D1LinearGradientBrush;
typedef struct ID2D1RadialGradientBrush ID2D1RadialGradientBrush;
typedef struct ID2D1Layer ID2D1Layer;
typedef struct ID2D1Mesh ID2D1Mesh;
typedef enum D2D1_FACTORY_TYPE {
 D2D1_FACTORY_TYPE_SINGLE_THREADED,
 D2D1_FACTORY_TYPE_MULTI_THREADED
} D2D1_FACTORY_TYPE;
typedef enum D2D1_DEBUG_LEVEL {
 D2D1_DEBUG_LEVEL_NONE,
 D2D1_DEBUG_LEVEL_ERROR,
 D2D1_DEBUG_LEVEL_WARNING,
 D2D1_DEBUG_LEVEL_INFORMATION
} D2D1_DEBUG_LEVEL;
typedef enum D2D1_ALPHA_MODE {
 D2D1_ALPHA_MODE_UNKNOWN,
 D2D1_ALPHA_MODE_PREMULTIPLIED,
 D2D1_ALPHA_MODE_STRAIGHT,
 D2D1_ALPHA_MODE_IGNORE
} D2D1_ALPHA_MODE;
typedef enum D2D1_RENDER_TARGET_TYPE {
 D2D1_RENDER_TARGET_TYPE_DEFAULT,
 D2D1_RENDER_TARGET_TYPE_SOFTWARE,
 D2D1_RENDER_TARGET_TYPE_HARDWARE
} D2D1_RENDER_TARGET_TYPE;
typedef enum D2D1_RENDER_TARGET_USAGE {
 D2D1_RENDER_TARGET_USAGE_NONE,
 D2D1_RENDER_TARGET_USAGE_FORCE_BITMAP_REMOTING,
 D2D1_RENDER_TARGET_USAGE_GDI_COMPATIBLE
} D2D1_RENDER_TARGET_USAGE;
typedef enum D2D1_FEATURE_LEVEL {
 D2D1_FEATURE_LEVEL_DEFAULT,
 D2D1_FEATURE_LEVEL_9=0x9100,
 D2D1_FEATURE_LEVEL_10=0xa000
} D2D1_FEATURE_LEVEL;
typedef enum D2D1_PRESENT_OPTIONS {
 D2D1_PRESENT_OPTIONS_NONE,
 D2D1_PRESENT_OPTIONS_RETAIN_CONTENTS,
 D2D1_PRESENT_OPTIONS_IMMEDIATELY
} D2D1_PRESENT_OPTIONS;
typedef enum D2D1_FILL_MODE {
 D2D1_FILL_MODE_ALTERNATE,
 D2D1_FILL_MODE_WINDING
} D2D1_FILL_MODE;
typedef enum D2D1_GAMMA {
 D2D1_GAMMA_2_2,
 D2D1_GAMMA_1_0
} D2D1_GAMMA;
typedef enum D2D1_EXTEND_MODE {
 D2D1_EXTEND_MODE_CLAMP,
 D2D1_EXTEND_MODE_WRAP,
 D2D1_EXTEND_MODE_MIRROR
} D2D1_EXTEND_MODE;
typedef enum D2D1_ANTIALIAS_MODE {
 D2D1_ANTIALIAS_MODE_PER_PRIMITIVE,
 D2D1_ANTIALIAS_MODE_ALIASED
} D2D1_ANTIALIAS_MODE;
typedef enum D2D1_TEXT_ANTIALIAS_MODE {
 D2D1_TEXT_ANTIALIAS_MODE_DEFAULT,
 D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE,
 D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE,
 D2D1_TEXT_ANTIALIAS_MODE_ALIASED
} D2D1_TEXT_ANTIALIAS_MODE;
typedef enum D2D1_BITMAP_INTERPOLATION_MODE {
 D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
 D2D1_BITMAP_INTERPOLATION_MODE_LINEAR
} D2D1_BITMAP_INTERPOLATION_MODE;
typedef enum D2D1_WINDOW_STATE {
 D2D1_WINDOW_STATE_NONE,
 D2D1_WINDOW_STATE_OCCLUDED
} D2D1_WINDOW_STATE;
typedef enum D2D1_DRAW_TEXT_OPTIONS {
 D2D1_DRAW_TEXT_OPTIONS_NONE,
 D2D1_DRAW_TEXT_OPTIONS_NO_SNAP,
 D2D1_DRAW_TEXT_OPTIONS_CLIP,
 D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT=4
} D2D1_DRAW_TEXT_OPTIONS;
typedef enum D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS {
 D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_NONE,
 D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS_GDI_COMPATIBLE
} D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS;
typedef enum D2D1_OPACITY_MASK_CONTENT {
 D2D1_OPACITY_MASK_CONTENT_GRAPHICS,
 D2D1_OPACITY_MASK_CONTENT_TEXT_NATURAL,
 D2D1_OPACITY_MASK_CONTENT_TEXT_GDI_COMPATIBLE
} D2D1_OPACITY_MASK_CONTENT;
typedef UINT64 D2D1_TAG;
typedef struct D2D1_POINT_2F { FLOAT x,y; } D2D1_POINT_2F;
typedef struct D2D1_SIZE_F { FLOAT width,height; } D2D1_SIZE_F;
typedef struct D2D1_SIZE_U { UINT32 width,height; } D2D1_SIZE_U;
typedef struct D2D1_RECT_F { FLOAT left,top,right,bottom; } D2D1_RECT_F;
typedef struct D2D1_COLOR_F { FLOAT r,g,b,a; } D2D1_COLOR_F;
typedef struct D2D1_MATRIX_3X2_F { FLOAT _11,_12,_21,_22,_31,_32; } D2D1_MATRIX_3X2_F;
typedef struct D2D1_PIXEL_FORMAT { DXGI_FORMAT format; D2D1_ALPHA_MODE alphaMode; } D2D1_PIXEL_FORMAT;
typedef struct D2D1_FACTORY_OPTIONS { D2D1_DEBUG_LEVEL debugLevel; } D2D1_FACTORY_OPTIONS;
typedef struct D2D1_ROUNDED_RECT { D2D1_RECT_F rect; FLOAT radiusX,radiusY; } D2D1_ROUNDED_RECT;
typedef struct D2D1_ELLIPSE { D2D1_POINT_2F point; FLOAT radiusX,radiusY; } D2D1_ELLIPSE;
typedef struct D2D1_RENDER_TARGET_PROPERTIES { D2D1_RENDER_TARGET_TYPE type; D2D1_PIXEL_FORMAT pixelFormat; FLOAT dpiX,dpiY; D2D1_RENDER_TARGET_USAGE usage; D2D1_FEATURE_LEVEL minLevel; } D2D1_RENDER_TARGET_PROPERTIES;
typedef struct D2D1_HWND_RENDER_TARGET_PROPERTIES { HWND hwnd; D2D1_SIZE_U pixelSize; D2D1_PRESENT_OPTIONS presentOptions; } D2D1_HWND_RENDER_TARGET_PROPERTIES;
typedef struct D2D1_BRUSH_PROPERTIES { FLOAT opacity; D2D1_MATRIX_3X2_F transform; } D2D1_BRUSH_PROPERTIES;
typedef struct D2D1_BITMAP_PROPERTIES { D2D1_PIXEL_FORMAT pixelFormat; FLOAT dpiX,dpiY; } D2D1_BITMAP_PROPERTIES;
typedef struct D2D1_GRADIENT_STOP { FLOAT position; D2D1_COLOR_F color; } D2D1_GRADIENT_STOP;
typedef struct D2D1_BITMAP_BRUSH_PROPERTIES { D2D1_EXTEND_MODE extendModeX,extendModeY; D2D1_BITMAP_INTERPOLATION_MODE interpolationMode; } D2D1_BITMAP_BRUSH_PROPERTIES;
typedef struct D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES { D2D1_POINT_2F startPoint,endPoint; } D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES;
typedef struct D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES { D2D1_POINT_2F center,gradientOriginOffset; FLOAT radiusX,radiusY; } D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES;
typedef struct D2D1_STROKE_STYLE_PROPERTIES D2D1_STROKE_STYLE_PROPERTIES;
typedef struct D2D1_DRAWING_STATE_DESCRIPTION D2D1_DRAWING_STATE_DESCRIPTION;
typedef struct D2D1_LAYER_PARAMETERS D2D1_LAYER_PARAMETERS;
typedef struct ID2D1FactoryVtbl {
 HRESULT (*QueryInterface)(ID2D1Factory*, REFIID, void**);
 ULONG (*AddRef)(ID2D1Factory*);
 ULONG (*Release)(ID2D1Factory*);
 HRESULT (*ReloadSystemMetrics)(ID2D1Factory*);
 void (*GetDesktopDpi)(ID2D1Factory*, FLOAT*, FLOAT*);
 HRESULT (*CreateRectangleGeometry)(ID2D1Factory*, const D2D1_RECT_F*, ID2D1RectangleGeometry**);
 HRESULT (*CreateRoundedRectangleGeometry)(ID2D1Factory*, const D2D1_ROUNDED_RECT*, ID2D1RoundedRectangleGeometry**);
 HRESULT (*CreateEllipseGeometry)(ID2D1Factory*, const D2D1_ELLIPSE*, ID2D1EllipseGeometry**);
 HRESULT (*CreateGeometryGroup)(ID2D1Factory*, D2D1_FILL_MODE, ID2D1Geometry**, UINT32, ID2D1GeometryGroup**);
 HRESULT (*CreateTransformedGeometry)(ID2D1Factory*, ID2D1Geometry*, const D2D1_MATRIX_3X2_F*, ID2D1TransformedGeometry**);
 HRESULT (*CreatePathGeometry)(ID2D1Factory*, ID2D1PathGeometry**);
 HRESULT (*CreateStrokeStyle)(ID2D1Factory*, const D2D1_STROKE_STYLE_PROPERTIES*, const FLOAT*, UINT32, ID2D1StrokeStyle**);
 HRESULT (*CreateDrawingStateBlock)(ID2D1Factory*, const D2D1_DRAWING_STATE_DESCRIPTION*, IDWriteRenderingParams*, ID2D1DrawingStateBlock**);
 HRESULT (*CreateWicBitmapRenderTarget)(ID2D1Factory*, IWICBitmap*, const D2D1_RENDER_TARGET_PROPERTIES*, ID2D1RenderTarget**);
 HRESULT (*CreateHwndRenderTarget)(ID2D1Factory*, const D2D1_RENDER_TARGET_PROPERTIES*, const D2D1_HWND_RENDER_TARGET_PROPERTIES*, ID2D1HwndRenderTarget**);
 HRESULT (*CreateDxgiSurfaceRenderTarget)(ID2D1Factory*, IDXGISurface*, const D2D1_RENDER_TARGET_PROPERTIES*, ID2D1RenderTarget**);
 HRESULT (*CreateDCRenderTarget)(ID2D1Factory*, const D2D1_RENDER_TARGET_PROPERTIES*, ID2D1DCRenderTarget**);
} ID2D1FactoryVtbl;
struct ID2D1Factory { const ID2D1FactoryVtbl *lpVtbl; };
static const GUID IID_ID2D1Factory = {0x06152247,0x6f50,0x465a,{0x92,0x45,0x11,0x8b,0xfd,0x3b,0x60,0x07}};
#ifdef COBJMACROS
#define ID2D1Factory_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1Factory_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1Factory_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1Factory_ReloadSystemMetrics(This) ((This)->lpVtbl->ReloadSystemMetrics((This)))
#define ID2D1Factory_GetDesktopDpi(This,a0,a1) ((This)->lpVtbl->GetDesktopDpi((This),(a0),(a1)))
#define ID2D1Factory_CreateRectangleGeometry(This,a0,a1) ((This)->lpVtbl->CreateRectangleGeometry((This),(a0),(a1)))
#define ID2D1Factory_CreateRoundedRectangleGeometry(This,a0,a1) ((This)->lpVtbl->CreateRoundedRectangleGeometry((This),(a0),(a1)))
#define ID2D1Factory_CreateEllipseGeometry(This,a0,a1) ((This)->lpVtbl->CreateEllipseGeometry((This),(a0),(a1)))
#define ID2D1Factory_CreateGeometryGroup(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateGeometryGroup((This),(a0),(a1),(a2),(a3)))
#define ID2D1Factory_CreateTransformedGeometry(This,a0,a1,a2) ((This)->lpVtbl->CreateTransformedGeometry((This),(a0),(a1),(a2)))
#define ID2D1Factory_CreatePathGeometry(This,a0) ((This)->lpVtbl->CreatePathGeometry((This),(a0)))
#define ID2D1Factory_CreateStrokeStyle(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateStrokeStyle((This),(a0),(a1),(a2),(a3)))
#define ID2D1Factory_CreateDrawingStateBlock(This,a0,a1,a2) ((This)->lpVtbl->CreateDrawingStateBlock((This),(a0),(a1),(a2)))
#define ID2D1Factory_CreateWicBitmapRenderTarget(This,a0,a1,a2) ((This)->lpVtbl->CreateWicBitmapRenderTarget((This),(a0),(a1),(a2)))
#define ID2D1Factory_CreateHwndRenderTarget(This,a0,a1,a2) ((This)->lpVtbl->CreateHwndRenderTarget((This),(a0),(a1),(a2)))
#define ID2D1Factory_CreateDxgiSurfaceRenderTarget(This,a0,a1,a2) ((This)->lpVtbl->CreateDxgiSurfaceRenderTarget((This),(a0),(a1),(a2)))
#define ID2D1Factory_CreateDCRenderTarget(This,a0,a1) ((This)->lpVtbl->CreateDCRenderTarget((This),(a0),(a1)))
#endif
typedef struct ID2D1ResourceVtbl {
 HRESULT (*QueryInterface)(ID2D1Resource*, REFIID, void**);
 ULONG (*AddRef)(ID2D1Resource*);
 ULONG (*Release)(ID2D1Resource*);
 void (*GetFactory)(ID2D1Resource*, ID2D1Factory**);
} ID2D1ResourceVtbl;
struct ID2D1Resource { const ID2D1ResourceVtbl *lpVtbl; };
#ifdef COBJMACROS
#define ID2D1Resource_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1Resource_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1Resource_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1Resource_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#endif
typedef struct ID2D1RenderTargetVtbl {
 HRESULT (*QueryInterface)(ID2D1RenderTarget*, REFIID, void**);
 ULONG (*AddRef)(ID2D1RenderTarget*);
 ULONG (*Release)(ID2D1RenderTarget*);
 void (*GetFactory)(ID2D1RenderTarget*, ID2D1Factory**);
 HRESULT (*CreateBitmap)(ID2D1RenderTarget*, D2D1_SIZE_U, const void*, UINT32, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapFromWicBitmap)(ID2D1RenderTarget*, IWICBitmapSource*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateSharedBitmap)(ID2D1RenderTarget*, REFIID, void*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapBrush)(ID2D1RenderTarget*, ID2D1Bitmap*, const D2D1_BITMAP_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1BitmapBrush**);
 HRESULT (*CreateSolidColorBrush)(ID2D1RenderTarget*, const D2D1_COLOR_F*, const D2D1_BRUSH_PROPERTIES*, ID2D1SolidColorBrush**);
 HRESULT (*CreateGradientStopCollection)(ID2D1RenderTarget*, const D2D1_GRADIENT_STOP*, UINT32, D2D1_GAMMA, D2D1_EXTEND_MODE, ID2D1GradientStopCollection**);
 HRESULT (*CreateLinearGradientBrush)(ID2D1RenderTarget*, const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1LinearGradientBrush**);
 HRESULT (*CreateRadialGradientBrush)(ID2D1RenderTarget*, const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1RadialGradientBrush**);
 HRESULT (*CreateCompatibleRenderTarget)(ID2D1RenderTarget*, const D2D1_SIZE_F*, const D2D1_SIZE_U*, const D2D1_PIXEL_FORMAT*, D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS, ID2D1BitmapRenderTarget**);
 HRESULT (*CreateLayer)(ID2D1RenderTarget*, const D2D1_SIZE_F*, ID2D1Layer**);
 HRESULT (*CreateMesh)(ID2D1RenderTarget*, ID2D1Mesh**);
 void (*DrawLine)(ID2D1RenderTarget*, D2D1_POINT_2F, D2D1_POINT_2F, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*DrawRectangle)(ID2D1RenderTarget*, const D2D1_RECT_F*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRectangle)(ID2D1RenderTarget*, const D2D1_RECT_F*, ID2D1Brush*);
 void (*DrawRoundedRectangle)(ID2D1RenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRoundedRectangle)(ID2D1RenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*);
 void (*DrawEllipse)(ID2D1RenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillEllipse)(ID2D1RenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*);
 void (*DrawGeometry)(ID2D1RenderTarget*, ID2D1Geometry*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillGeometry)(ID2D1RenderTarget*, ID2D1Geometry*, ID2D1Brush*, ID2D1Brush*);
 void (*FillMesh)(ID2D1RenderTarget*, ID2D1Mesh*, ID2D1Brush*);
 void (*FillOpacityMask)(ID2D1RenderTarget*, ID2D1Bitmap*, ID2D1Brush*, D2D1_OPACITY_MASK_CONTENT, const D2D1_RECT_F*, const D2D1_RECT_F*);
 void (*DrawBitmap)(ID2D1RenderTarget*, ID2D1Bitmap*, const D2D1_RECT_F*, FLOAT, D2D1_BITMAP_INTERPOLATION_MODE, const D2D1_RECT_F*);
 void (*DrawText)(ID2D1RenderTarget*, const WCHAR*, UINT32, IDWriteTextFormat*, const D2D1_RECT_F*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS, DWRITE_MEASURING_MODE);
 void (*DrawTextLayout)(ID2D1RenderTarget*, D2D1_POINT_2F, IDWriteTextLayout*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS);
 void (*DrawGlyphRun)(ID2D1RenderTarget*, D2D1_POINT_2F, const DWRITE_GLYPH_RUN*, ID2D1Brush*, DWRITE_MEASURING_MODE);
 void (*SetTransform)(ID2D1RenderTarget*, const D2D1_MATRIX_3X2_F*);
 void (*GetTransform)(ID2D1RenderTarget*, D2D1_MATRIX_3X2_F*);
 void (*SetAntialiasMode)(ID2D1RenderTarget*, D2D1_ANTIALIAS_MODE);
 D2D1_ANTIALIAS_MODE (*GetAntialiasMode)(ID2D1RenderTarget*);
 void (*SetTextAntialiasMode)(ID2D1RenderTarget*, D2D1_TEXT_ANTIALIAS_MODE);
 D2D1_TEXT_ANTIALIAS_MODE (*GetTextAntialiasMode)(ID2D1RenderTarget*);
 void (*SetTextRenderingParams)(ID2D1RenderTarget*, IDWriteRenderingParams*);
 void (*GetTextRenderingParams)(ID2D1RenderTarget*, IDWriteRenderingParams**);
 void (*SetTags)(ID2D1RenderTarget*, D2D1_TAG, D2D1_TAG);
 void (*GetTags)(ID2D1RenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*PushLayer)(ID2D1RenderTarget*, const D2D1_LAYER_PARAMETERS*, ID2D1Layer*);
 void (*PopLayer)(ID2D1RenderTarget*);
 HRESULT (*Flush)(ID2D1RenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*SaveDrawingState)(ID2D1RenderTarget*, ID2D1DrawingStateBlock*);
 void (*RestoreDrawingState)(ID2D1RenderTarget*, ID2D1DrawingStateBlock*);
 void (*PushAxisAlignedClip)(ID2D1RenderTarget*, const D2D1_RECT_F*, D2D1_ANTIALIAS_MODE);
 void (*PopAxisAlignedClip)(ID2D1RenderTarget*);
 void (*Clear)(ID2D1RenderTarget*, const D2D1_COLOR_F*);
 void (*BeginDraw)(ID2D1RenderTarget*);
 HRESULT (*EndDraw)(ID2D1RenderTarget*, D2D1_TAG*, D2D1_TAG*);
 D2D1_PIXEL_FORMAT* (*GetPixelFormat)(ID2D1RenderTarget*, D2D1_PIXEL_FORMAT*);
 void (*SetDpi)(ID2D1RenderTarget*, FLOAT, FLOAT);
 void (*GetDpi)(ID2D1RenderTarget*, FLOAT*, FLOAT*);
 D2D1_SIZE_F* (*GetSize)(ID2D1RenderTarget*, D2D1_SIZE_F*);
 D2D1_SIZE_U* (*GetPixelSize)(ID2D1RenderTarget*, D2D1_SIZE_U*);
 UINT32 (*GetMaximumBitmapSize)(ID2D1RenderTarget*);
 BOOL (*IsSupported)(ID2D1RenderTarget*, const D2D1_RENDER_TARGET_PROPERTIES*);
} ID2D1RenderTargetVtbl;
struct ID2D1RenderTarget { const ID2D1RenderTargetVtbl *lpVtbl; };
static const GUID IID_ID2D1RenderTarget = {0x2cd90694,0x12e2,0x11dc,{0x9f,0xed,0x00,0x11,0x43,0xa0,0x55,0xf9}};
#ifdef COBJMACROS
#define ID2D1RenderTarget_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1RenderTarget_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1RenderTarget_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1RenderTarget_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#define ID2D1RenderTarget_CreateBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_CreateBitmapFromWicBitmap(This,a0,a1,a2) ((This)->lpVtbl->CreateBitmapFromWicBitmap((This),(a0),(a1),(a2)))
#define ID2D1RenderTarget_CreateSharedBitmap(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateSharedBitmap((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_CreateBitmapBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateBitmapBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_CreateSolidColorBrush(This,a0,a1,a2) ((This)->lpVtbl->CreateSolidColorBrush((This),(a0),(a1),(a2)))
#define ID2D1RenderTarget_CreateGradientStopCollection(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateGradientStopCollection((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_CreateLinearGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateLinearGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_CreateRadialGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateRadialGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_CreateCompatibleRenderTarget(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateCompatibleRenderTarget((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_CreateLayer(This,a0,a1) ((This)->lpVtbl->CreateLayer((This),(a0),(a1)))
#define ID2D1RenderTarget_CreateMesh(This,a0) ((This)->lpVtbl->CreateMesh((This),(a0)))
#define ID2D1RenderTarget_DrawLine(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawLine((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_DrawRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_FillRectangle(This,a0,a1) ((This)->lpVtbl->FillRectangle((This),(a0),(a1)))
#define ID2D1RenderTarget_DrawRoundedRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRoundedRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_FillRoundedRectangle(This,a0,a1) ((This)->lpVtbl->FillRoundedRectangle((This),(a0),(a1)))
#define ID2D1RenderTarget_DrawEllipse(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawEllipse((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_FillEllipse(This,a0,a1) ((This)->lpVtbl->FillEllipse((This),(a0),(a1)))
#define ID2D1RenderTarget_DrawGeometry(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGeometry((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_FillGeometry(This,a0,a1,a2) ((This)->lpVtbl->FillGeometry((This),(a0),(a1),(a2)))
#define ID2D1RenderTarget_FillMesh(This,a0,a1) ((This)->lpVtbl->FillMesh((This),(a0),(a1)))
#define ID2D1RenderTarget_FillOpacityMask(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->FillOpacityMask((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_DrawBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1RenderTarget_DrawText(This,a0,a1,a2,a3,a4,a5,a6) ((This)->lpVtbl->DrawText((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6)))
#define ID2D1RenderTarget_DrawTextLayout(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawTextLayout((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_DrawGlyphRun(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGlyphRun((This),(a0),(a1),(a2),(a3)))
#define ID2D1RenderTarget_SetTransform(This,a0) ((This)->lpVtbl->SetTransform((This),(a0)))
#define ID2D1RenderTarget_GetTransform(This,a0) ((This)->lpVtbl->GetTransform((This),(a0)))
#define ID2D1RenderTarget_SetAntialiasMode(This,a0) ((This)->lpVtbl->SetAntialiasMode((This),(a0)))
#define ID2D1RenderTarget_GetAntialiasMode(This) ((This)->lpVtbl->GetAntialiasMode((This)))
#define ID2D1RenderTarget_SetTextAntialiasMode(This,a0) ((This)->lpVtbl->SetTextAntialiasMode((This),(a0)))
#define ID2D1RenderTarget_GetTextAntialiasMode(This) ((This)->lpVtbl->GetTextAntialiasMode((This)))
#define ID2D1RenderTarget_SetTextRenderingParams(This,a0) ((This)->lpVtbl->SetTextRenderingParams((This),(a0)))
#define ID2D1RenderTarget_GetTextRenderingParams(This,a0) ((This)->lpVtbl->GetTextRenderingParams((This),(a0)))
#define ID2D1RenderTarget_SetTags(This,a0,a1) ((This)->lpVtbl->SetTags((This),(a0),(a1)))
#define ID2D1RenderTarget_GetTags(This,a0,a1) ((This)->lpVtbl->GetTags((This),(a0),(a1)))
#define ID2D1RenderTarget_PushLayer(This,a0,a1) ((This)->lpVtbl->PushLayer((This),(a0),(a1)))
#define ID2D1RenderTarget_PopLayer(This) ((This)->lpVtbl->PopLayer((This)))
#define ID2D1RenderTarget_Flush(This,a0,a1) ((This)->lpVtbl->Flush((This),(a0),(a1)))
#define ID2D1RenderTarget_SaveDrawingState(This,a0) ((This)->lpVtbl->SaveDrawingState((This),(a0)))
#define ID2D1RenderTarget_RestoreDrawingState(This,a0) ((This)->lpVtbl->RestoreDrawingState((This),(a0)))
#define ID2D1RenderTarget_PushAxisAlignedClip(This,a0,a1) ((This)->lpVtbl->PushAxisAlignedClip((This),(a0),(a1)))
#define ID2D1RenderTarget_PopAxisAlignedClip(This) ((This)->lpVtbl->PopAxisAlignedClip((This)))
#define ID2D1RenderTarget_Clear(This,a0) ((This)->lpVtbl->Clear((This),(a0)))
#define ID2D1RenderTarget_BeginDraw(This) ((This)->lpVtbl->BeginDraw((This)))
#define ID2D1RenderTarget_EndDraw(This,a0,a1) ((This)->lpVtbl->EndDraw((This),(a0),(a1)))
#define ID2D1RenderTarget_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define ID2D1RenderTarget_SetDpi(This,a0,a1) ((This)->lpVtbl->SetDpi((This),(a0),(a1)))
#define ID2D1RenderTarget_GetDpi(This,a0,a1) ((This)->lpVtbl->GetDpi((This),(a0),(a1)))
#define ID2D1RenderTarget_GetSize(This,a0) ((This)->lpVtbl->GetSize((This),(a0)))
#define ID2D1RenderTarget_GetPixelSize(This,a0) ((This)->lpVtbl->GetPixelSize((This),(a0)))
#define ID2D1RenderTarget_GetMaximumBitmapSize(This) ((This)->lpVtbl->GetMaximumBitmapSize((This)))
#define ID2D1RenderTarget_IsSupported(This,a0) ((This)->lpVtbl->IsSupported((This),(a0)))
#endif
typedef struct ID2D1HwndRenderTargetVtbl {
 HRESULT (*QueryInterface)(ID2D1HwndRenderTarget*, REFIID, void**);
 ULONG (*AddRef)(ID2D1HwndRenderTarget*);
 ULONG (*Release)(ID2D1HwndRenderTarget*);
 void (*GetFactory)(ID2D1HwndRenderTarget*, ID2D1Factory**);
 HRESULT (*CreateBitmap)(ID2D1HwndRenderTarget*, D2D1_SIZE_U, const void*, UINT32, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapFromWicBitmap)(ID2D1HwndRenderTarget*, IWICBitmapSource*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateSharedBitmap)(ID2D1HwndRenderTarget*, REFIID, void*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapBrush)(ID2D1HwndRenderTarget*, ID2D1Bitmap*, const D2D1_BITMAP_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1BitmapBrush**);
 HRESULT (*CreateSolidColorBrush)(ID2D1HwndRenderTarget*, const D2D1_COLOR_F*, const D2D1_BRUSH_PROPERTIES*, ID2D1SolidColorBrush**);
 HRESULT (*CreateGradientStopCollection)(ID2D1HwndRenderTarget*, const D2D1_GRADIENT_STOP*, UINT32, D2D1_GAMMA, D2D1_EXTEND_MODE, ID2D1GradientStopCollection**);
 HRESULT (*CreateLinearGradientBrush)(ID2D1HwndRenderTarget*, const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1LinearGradientBrush**);
 HRESULT (*CreateRadialGradientBrush)(ID2D1HwndRenderTarget*, const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1RadialGradientBrush**);
 HRESULT (*CreateCompatibleRenderTarget)(ID2D1HwndRenderTarget*, const D2D1_SIZE_F*, const D2D1_SIZE_U*, const D2D1_PIXEL_FORMAT*, D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS, ID2D1BitmapRenderTarget**);
 HRESULT (*CreateLayer)(ID2D1HwndRenderTarget*, const D2D1_SIZE_F*, ID2D1Layer**);
 HRESULT (*CreateMesh)(ID2D1HwndRenderTarget*, ID2D1Mesh**);
 void (*DrawLine)(ID2D1HwndRenderTarget*, D2D1_POINT_2F, D2D1_POINT_2F, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*DrawRectangle)(ID2D1HwndRenderTarget*, const D2D1_RECT_F*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRectangle)(ID2D1HwndRenderTarget*, const D2D1_RECT_F*, ID2D1Brush*);
 void (*DrawRoundedRectangle)(ID2D1HwndRenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRoundedRectangle)(ID2D1HwndRenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*);
 void (*DrawEllipse)(ID2D1HwndRenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillEllipse)(ID2D1HwndRenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*);
 void (*DrawGeometry)(ID2D1HwndRenderTarget*, ID2D1Geometry*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillGeometry)(ID2D1HwndRenderTarget*, ID2D1Geometry*, ID2D1Brush*, ID2D1Brush*);
 void (*FillMesh)(ID2D1HwndRenderTarget*, ID2D1Mesh*, ID2D1Brush*);
 void (*FillOpacityMask)(ID2D1HwndRenderTarget*, ID2D1Bitmap*, ID2D1Brush*, D2D1_OPACITY_MASK_CONTENT, const D2D1_RECT_F*, const D2D1_RECT_F*);
 void (*DrawBitmap)(ID2D1HwndRenderTarget*, ID2D1Bitmap*, const D2D1_RECT_F*, FLOAT, D2D1_BITMAP_INTERPOLATION_MODE, const D2D1_RECT_F*);
 void (*DrawText)(ID2D1HwndRenderTarget*, const WCHAR*, UINT32, IDWriteTextFormat*, const D2D1_RECT_F*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS, DWRITE_MEASURING_MODE);
 void (*DrawTextLayout)(ID2D1HwndRenderTarget*, D2D1_POINT_2F, IDWriteTextLayout*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS);
 void (*DrawGlyphRun)(ID2D1HwndRenderTarget*, D2D1_POINT_2F, const DWRITE_GLYPH_RUN*, ID2D1Brush*, DWRITE_MEASURING_MODE);
 void (*SetTransform)(ID2D1HwndRenderTarget*, const D2D1_MATRIX_3X2_F*);
 void (*GetTransform)(ID2D1HwndRenderTarget*, D2D1_MATRIX_3X2_F*);
 void (*SetAntialiasMode)(ID2D1HwndRenderTarget*, D2D1_ANTIALIAS_MODE);
 D2D1_ANTIALIAS_MODE (*GetAntialiasMode)(ID2D1HwndRenderTarget*);
 void (*SetTextAntialiasMode)(ID2D1HwndRenderTarget*, D2D1_TEXT_ANTIALIAS_MODE);
 D2D1_TEXT_ANTIALIAS_MODE (*GetTextAntialiasMode)(ID2D1HwndRenderTarget*);
 void (*SetTextRenderingParams)(ID2D1HwndRenderTarget*, IDWriteRenderingParams*);
 void (*GetTextRenderingParams)(ID2D1HwndRenderTarget*, IDWriteRenderingParams**);
 void (*SetTags)(ID2D1HwndRenderTarget*, D2D1_TAG, D2D1_TAG);
 void (*GetTags)(ID2D1HwndRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*PushLayer)(ID2D1HwndRenderTarget*, const D2D1_LAYER_PARAMETERS*, ID2D1Layer*);
 void (*PopLayer)(ID2D1HwndRenderTarget*);
 HRESULT (*Flush)(ID2D1HwndRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*SaveDrawingState)(ID2D1HwndRenderTarget*, ID2D1DrawingStateBlock*);
 void (*RestoreDrawingState)(ID2D1HwndRenderTarget*, ID2D1DrawingStateBlock*);
 void (*PushAxisAlignedClip)(ID2D1HwndRenderTarget*, const D2D1_RECT_F*, D2D1_ANTIALIAS_MODE);
 void (*PopAxisAlignedClip)(ID2D1HwndRenderTarget*);
 void (*Clear)(ID2D1HwndRenderTarget*, const D2D1_COLOR_F*);
 void (*BeginDraw)(ID2D1HwndRenderTarget*);
 HRESULT (*EndDraw)(ID2D1HwndRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 D2D1_PIXEL_FORMAT* (*GetPixelFormat)(ID2D1HwndRenderTarget*, D2D1_PIXEL_FORMAT*);
 void (*SetDpi)(ID2D1HwndRenderTarget*, FLOAT, FLOAT);
 void (*GetDpi)(ID2D1HwndRenderTarget*, FLOAT*, FLOAT*);
 D2D1_SIZE_F* (*GetSize)(ID2D1HwndRenderTarget*, D2D1_SIZE_F*);
 D2D1_SIZE_U* (*GetPixelSize)(ID2D1HwndRenderTarget*, D2D1_SIZE_U*);
 UINT32 (*GetMaximumBitmapSize)(ID2D1HwndRenderTarget*);
 BOOL (*IsSupported)(ID2D1HwndRenderTarget*, const D2D1_RENDER_TARGET_PROPERTIES*);
 D2D1_WINDOW_STATE (*CheckWindowState)(ID2D1HwndRenderTarget*);
 HRESULT (*Resize)(ID2D1HwndRenderTarget*, const D2D1_SIZE_U*);
 HWND (*GetHwnd)(ID2D1HwndRenderTarget*);
} ID2D1HwndRenderTargetVtbl;
struct ID2D1HwndRenderTarget { const ID2D1HwndRenderTargetVtbl *lpVtbl; };
#ifdef COBJMACROS
#define ID2D1HwndRenderTarget_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1HwndRenderTarget_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1HwndRenderTarget_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#define ID2D1HwndRenderTarget_CreateBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_CreateBitmapFromWicBitmap(This,a0,a1,a2) ((This)->lpVtbl->CreateBitmapFromWicBitmap((This),(a0),(a1),(a2)))
#define ID2D1HwndRenderTarget_CreateSharedBitmap(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateSharedBitmap((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_CreateBitmapBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateBitmapBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_CreateSolidColorBrush(This,a0,a1,a2) ((This)->lpVtbl->CreateSolidColorBrush((This),(a0),(a1),(a2)))
#define ID2D1HwndRenderTarget_CreateGradientStopCollection(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateGradientStopCollection((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_CreateLinearGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateLinearGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_CreateRadialGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateRadialGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_CreateCompatibleRenderTarget(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateCompatibleRenderTarget((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_CreateLayer(This,a0,a1) ((This)->lpVtbl->CreateLayer((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_CreateMesh(This,a0) ((This)->lpVtbl->CreateMesh((This),(a0)))
#define ID2D1HwndRenderTarget_DrawLine(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawLine((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_DrawRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_FillRectangle(This,a0,a1) ((This)->lpVtbl->FillRectangle((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_DrawRoundedRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRoundedRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_FillRoundedRectangle(This,a0,a1) ((This)->lpVtbl->FillRoundedRectangle((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_DrawEllipse(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawEllipse((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_FillEllipse(This,a0,a1) ((This)->lpVtbl->FillEllipse((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_DrawGeometry(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGeometry((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_FillGeometry(This,a0,a1,a2) ((This)->lpVtbl->FillGeometry((This),(a0),(a1),(a2)))
#define ID2D1HwndRenderTarget_FillMesh(This,a0,a1) ((This)->lpVtbl->FillMesh((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_FillOpacityMask(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->FillOpacityMask((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_DrawBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1HwndRenderTarget_DrawText(This,a0,a1,a2,a3,a4,a5,a6) ((This)->lpVtbl->DrawText((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6)))
#define ID2D1HwndRenderTarget_DrawTextLayout(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawTextLayout((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_DrawGlyphRun(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGlyphRun((This),(a0),(a1),(a2),(a3)))
#define ID2D1HwndRenderTarget_SetTransform(This,a0) ((This)->lpVtbl->SetTransform((This),(a0)))
#define ID2D1HwndRenderTarget_GetTransform(This,a0) ((This)->lpVtbl->GetTransform((This),(a0)))
#define ID2D1HwndRenderTarget_SetAntialiasMode(This,a0) ((This)->lpVtbl->SetAntialiasMode((This),(a0)))
#define ID2D1HwndRenderTarget_GetAntialiasMode(This) ((This)->lpVtbl->GetAntialiasMode((This)))
#define ID2D1HwndRenderTarget_SetTextAntialiasMode(This,a0) ((This)->lpVtbl->SetTextAntialiasMode((This),(a0)))
#define ID2D1HwndRenderTarget_GetTextAntialiasMode(This) ((This)->lpVtbl->GetTextAntialiasMode((This)))
#define ID2D1HwndRenderTarget_SetTextRenderingParams(This,a0) ((This)->lpVtbl->SetTextRenderingParams((This),(a0)))
#define ID2D1HwndRenderTarget_GetTextRenderingParams(This,a0) ((This)->lpVtbl->GetTextRenderingParams((This),(a0)))
#define ID2D1HwndRenderTarget_SetTags(This,a0,a1) ((This)->lpVtbl->SetTags((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_GetTags(This,a0,a1) ((This)->lpVtbl->GetTags((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_PushLayer(This,a0,a1) ((This)->lpVtbl->PushLayer((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_PopLayer(This) ((This)->lpVtbl->PopLayer((This)))
#define ID2D1HwndRenderTarget_Flush(This,a0,a1) ((This)->lpVtbl->Flush((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_SaveDrawingState(This,a0) ((This)->lpVtbl->SaveDrawingState((This),(a0)))
#define ID2D1HwndRenderTarget_RestoreDrawingState(This,a0) ((This)->lpVtbl->RestoreDrawingState((This),(a0)))
#define ID2D1HwndRenderTarget_PushAxisAlignedClip(This,a0,a1) ((This)->lpVtbl->PushAxisAlignedClip((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_PopAxisAlignedClip(This) ((This)->lpVtbl->PopAxisAlignedClip((This)))
#define ID2D1HwndRenderTarget_Clear(This,a0) ((This)->lpVtbl->Clear((This),(a0)))
#define ID2D1HwndRenderTarget_BeginDraw(This) ((This)->lpVtbl->BeginDraw((This)))
#define ID2D1HwndRenderTarget_EndDraw(This,a0,a1) ((This)->lpVtbl->EndDraw((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define ID2D1HwndRenderTarget_SetDpi(This,a0,a1) ((This)->lpVtbl->SetDpi((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_GetDpi(This,a0,a1) ((This)->lpVtbl->GetDpi((This),(a0),(a1)))
#define ID2D1HwndRenderTarget_GetSize(This,a0) ((This)->lpVtbl->GetSize((This),(a0)))
#define ID2D1HwndRenderTarget_GetPixelSize(This,a0) ((This)->lpVtbl->GetPixelSize((This),(a0)))
#define ID2D1HwndRenderTarget_GetMaximumBitmapSize(This) ((This)->lpVtbl->GetMaximumBitmapSize((This)))
#define ID2D1HwndRenderTarget_IsSupported(This,a0) ((This)->lpVtbl->IsSupported((This),(a0)))
#define ID2D1HwndRenderTarget_CheckWindowState(This) ((This)->lpVtbl->CheckWindowState((This)))
#define ID2D1HwndRenderTarget_Resize(This,a0) ((This)->lpVtbl->Resize((This),(a0)))
#define ID2D1HwndRenderTarget_GetHwnd(This) ((This)->lpVtbl->GetHwnd((This)))
#endif
typedef struct ID2D1DCRenderTargetVtbl {
 HRESULT (*QueryInterface)(ID2D1DCRenderTarget*, REFIID, void**);
 ULONG (*AddRef)(ID2D1DCRenderTarget*);
 ULONG (*Release)(ID2D1DCRenderTarget*);
 void (*GetFactory)(ID2D1DCRenderTarget*, ID2D1Factory**);
 HRESULT (*CreateBitmap)(ID2D1DCRenderTarget*, D2D1_SIZE_U, const void*, UINT32, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapFromWicBitmap)(ID2D1DCRenderTarget*, IWICBitmapSource*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateSharedBitmap)(ID2D1DCRenderTarget*, REFIID, void*, const D2D1_BITMAP_PROPERTIES*, ID2D1Bitmap**);
 HRESULT (*CreateBitmapBrush)(ID2D1DCRenderTarget*, ID2D1Bitmap*, const D2D1_BITMAP_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1BitmapBrush**);
 HRESULT (*CreateSolidColorBrush)(ID2D1DCRenderTarget*, const D2D1_COLOR_F*, const D2D1_BRUSH_PROPERTIES*, ID2D1SolidColorBrush**);
 HRESULT (*CreateGradientStopCollection)(ID2D1DCRenderTarget*, const D2D1_GRADIENT_STOP*, UINT32, D2D1_GAMMA, D2D1_EXTEND_MODE, ID2D1GradientStopCollection**);
 HRESULT (*CreateLinearGradientBrush)(ID2D1DCRenderTarget*, const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1LinearGradientBrush**);
 HRESULT (*CreateRadialGradientBrush)(ID2D1DCRenderTarget*, const D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES*, const D2D1_BRUSH_PROPERTIES*, ID2D1GradientStopCollection*, ID2D1RadialGradientBrush**);
 HRESULT (*CreateCompatibleRenderTarget)(ID2D1DCRenderTarget*, const D2D1_SIZE_F*, const D2D1_SIZE_U*, const D2D1_PIXEL_FORMAT*, D2D1_COMPATIBLE_RENDER_TARGET_OPTIONS, ID2D1BitmapRenderTarget**);
 HRESULT (*CreateLayer)(ID2D1DCRenderTarget*, const D2D1_SIZE_F*, ID2D1Layer**);
 HRESULT (*CreateMesh)(ID2D1DCRenderTarget*, ID2D1Mesh**);
 void (*DrawLine)(ID2D1DCRenderTarget*, D2D1_POINT_2F, D2D1_POINT_2F, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*DrawRectangle)(ID2D1DCRenderTarget*, const D2D1_RECT_F*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRectangle)(ID2D1DCRenderTarget*, const D2D1_RECT_F*, ID2D1Brush*);
 void (*DrawRoundedRectangle)(ID2D1DCRenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillRoundedRectangle)(ID2D1DCRenderTarget*, const D2D1_ROUNDED_RECT*, ID2D1Brush*);
 void (*DrawEllipse)(ID2D1DCRenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillEllipse)(ID2D1DCRenderTarget*, const D2D1_ELLIPSE*, ID2D1Brush*);
 void (*DrawGeometry)(ID2D1DCRenderTarget*, ID2D1Geometry*, ID2D1Brush*, FLOAT, ID2D1StrokeStyle*);
 void (*FillGeometry)(ID2D1DCRenderTarget*, ID2D1Geometry*, ID2D1Brush*, ID2D1Brush*);
 void (*FillMesh)(ID2D1DCRenderTarget*, ID2D1Mesh*, ID2D1Brush*);
 void (*FillOpacityMask)(ID2D1DCRenderTarget*, ID2D1Bitmap*, ID2D1Brush*, D2D1_OPACITY_MASK_CONTENT, const D2D1_RECT_F*, const D2D1_RECT_F*);
 void (*DrawBitmap)(ID2D1DCRenderTarget*, ID2D1Bitmap*, const D2D1_RECT_F*, FLOAT, D2D1_BITMAP_INTERPOLATION_MODE, const D2D1_RECT_F*);
 void (*DrawText)(ID2D1DCRenderTarget*, const WCHAR*, UINT32, IDWriteTextFormat*, const D2D1_RECT_F*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS, DWRITE_MEASURING_MODE);
 void (*DrawTextLayout)(ID2D1DCRenderTarget*, D2D1_POINT_2F, IDWriteTextLayout*, ID2D1Brush*, D2D1_DRAW_TEXT_OPTIONS);
 void (*DrawGlyphRun)(ID2D1DCRenderTarget*, D2D1_POINT_2F, const DWRITE_GLYPH_RUN*, ID2D1Brush*, DWRITE_MEASURING_MODE);
 void (*SetTransform)(ID2D1DCRenderTarget*, const D2D1_MATRIX_3X2_F*);
 void (*GetTransform)(ID2D1DCRenderTarget*, D2D1_MATRIX_3X2_F*);
 void (*SetAntialiasMode)(ID2D1DCRenderTarget*, D2D1_ANTIALIAS_MODE);
 D2D1_ANTIALIAS_MODE (*GetAntialiasMode)(ID2D1DCRenderTarget*);
 void (*SetTextAntialiasMode)(ID2D1DCRenderTarget*, D2D1_TEXT_ANTIALIAS_MODE);
 D2D1_TEXT_ANTIALIAS_MODE (*GetTextAntialiasMode)(ID2D1DCRenderTarget*);
 void (*SetTextRenderingParams)(ID2D1DCRenderTarget*, IDWriteRenderingParams*);
 void (*GetTextRenderingParams)(ID2D1DCRenderTarget*, IDWriteRenderingParams**);
 void (*SetTags)(ID2D1DCRenderTarget*, D2D1_TAG, D2D1_TAG);
 void (*GetTags)(ID2D1DCRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*PushLayer)(ID2D1DCRenderTarget*, const D2D1_LAYER_PARAMETERS*, ID2D1Layer*);
 void (*PopLayer)(ID2D1DCRenderTarget*);
 HRESULT (*Flush)(ID2D1DCRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 void (*SaveDrawingState)(ID2D1DCRenderTarget*, ID2D1DrawingStateBlock*);
 void (*RestoreDrawingState)(ID2D1DCRenderTarget*, ID2D1DrawingStateBlock*);
 void (*PushAxisAlignedClip)(ID2D1DCRenderTarget*, const D2D1_RECT_F*, D2D1_ANTIALIAS_MODE);
 void (*PopAxisAlignedClip)(ID2D1DCRenderTarget*);
 void (*Clear)(ID2D1DCRenderTarget*, const D2D1_COLOR_F*);
 void (*BeginDraw)(ID2D1DCRenderTarget*);
 HRESULT (*EndDraw)(ID2D1DCRenderTarget*, D2D1_TAG*, D2D1_TAG*);
 D2D1_PIXEL_FORMAT* (*GetPixelFormat)(ID2D1DCRenderTarget*, D2D1_PIXEL_FORMAT*);
 void (*SetDpi)(ID2D1DCRenderTarget*, FLOAT, FLOAT);
 void (*GetDpi)(ID2D1DCRenderTarget*, FLOAT*, FLOAT*);
 D2D1_SIZE_F* (*GetSize)(ID2D1DCRenderTarget*, D2D1_SIZE_F*);
 D2D1_SIZE_U* (*GetPixelSize)(ID2D1DCRenderTarget*, D2D1_SIZE_U*);
 UINT32 (*GetMaximumBitmapSize)(ID2D1DCRenderTarget*);
 BOOL (*IsSupported)(ID2D1DCRenderTarget*, const D2D1_RENDER_TARGET_PROPERTIES*);
 HRESULT (*BindDC)(ID2D1DCRenderTarget*, HDC, const RECT*);
} ID2D1DCRenderTargetVtbl;
struct ID2D1DCRenderTarget { const ID2D1DCRenderTargetVtbl *lpVtbl; };
#ifdef COBJMACROS
#define ID2D1DCRenderTarget_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1DCRenderTarget_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1DCRenderTarget_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1DCRenderTarget_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#define ID2D1DCRenderTarget_CreateBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_CreateBitmapFromWicBitmap(This,a0,a1,a2) ((This)->lpVtbl->CreateBitmapFromWicBitmap((This),(a0),(a1),(a2)))
#define ID2D1DCRenderTarget_CreateSharedBitmap(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateSharedBitmap((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_CreateBitmapBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateBitmapBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_CreateSolidColorBrush(This,a0,a1,a2) ((This)->lpVtbl->CreateSolidColorBrush((This),(a0),(a1),(a2)))
#define ID2D1DCRenderTarget_CreateGradientStopCollection(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateGradientStopCollection((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_CreateLinearGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateLinearGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_CreateRadialGradientBrush(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateRadialGradientBrush((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_CreateCompatibleRenderTarget(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateCompatibleRenderTarget((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_CreateLayer(This,a0,a1) ((This)->lpVtbl->CreateLayer((This),(a0),(a1)))
#define ID2D1DCRenderTarget_CreateMesh(This,a0) ((This)->lpVtbl->CreateMesh((This),(a0)))
#define ID2D1DCRenderTarget_DrawLine(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawLine((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_DrawRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_FillRectangle(This,a0,a1) ((This)->lpVtbl->FillRectangle((This),(a0),(a1)))
#define ID2D1DCRenderTarget_DrawRoundedRectangle(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawRoundedRectangle((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_FillRoundedRectangle(This,a0,a1) ((This)->lpVtbl->FillRoundedRectangle((This),(a0),(a1)))
#define ID2D1DCRenderTarget_DrawEllipse(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawEllipse((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_FillEllipse(This,a0,a1) ((This)->lpVtbl->FillEllipse((This),(a0),(a1)))
#define ID2D1DCRenderTarget_DrawGeometry(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGeometry((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_FillGeometry(This,a0,a1,a2) ((This)->lpVtbl->FillGeometry((This),(a0),(a1),(a2)))
#define ID2D1DCRenderTarget_FillMesh(This,a0,a1) ((This)->lpVtbl->FillMesh((This),(a0),(a1)))
#define ID2D1DCRenderTarget_FillOpacityMask(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->FillOpacityMask((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_DrawBitmap(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->DrawBitmap((This),(a0),(a1),(a2),(a3),(a4)))
#define ID2D1DCRenderTarget_DrawText(This,a0,a1,a2,a3,a4,a5,a6) ((This)->lpVtbl->DrawText((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6)))
#define ID2D1DCRenderTarget_DrawTextLayout(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawTextLayout((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_DrawGlyphRun(This,a0,a1,a2,a3) ((This)->lpVtbl->DrawGlyphRun((This),(a0),(a1),(a2),(a3)))
#define ID2D1DCRenderTarget_SetTransform(This,a0) ((This)->lpVtbl->SetTransform((This),(a0)))
#define ID2D1DCRenderTarget_GetTransform(This,a0) ((This)->lpVtbl->GetTransform((This),(a0)))
#define ID2D1DCRenderTarget_SetAntialiasMode(This,a0) ((This)->lpVtbl->SetAntialiasMode((This),(a0)))
#define ID2D1DCRenderTarget_GetAntialiasMode(This) ((This)->lpVtbl->GetAntialiasMode((This)))
#define ID2D1DCRenderTarget_SetTextAntialiasMode(This,a0) ((This)->lpVtbl->SetTextAntialiasMode((This),(a0)))
#define ID2D1DCRenderTarget_GetTextAntialiasMode(This) ((This)->lpVtbl->GetTextAntialiasMode((This)))
#define ID2D1DCRenderTarget_SetTextRenderingParams(This,a0) ((This)->lpVtbl->SetTextRenderingParams((This),(a0)))
#define ID2D1DCRenderTarget_GetTextRenderingParams(This,a0) ((This)->lpVtbl->GetTextRenderingParams((This),(a0)))
#define ID2D1DCRenderTarget_SetTags(This,a0,a1) ((This)->lpVtbl->SetTags((This),(a0),(a1)))
#define ID2D1DCRenderTarget_GetTags(This,a0,a1) ((This)->lpVtbl->GetTags((This),(a0),(a1)))
#define ID2D1DCRenderTarget_PushLayer(This,a0,a1) ((This)->lpVtbl->PushLayer((This),(a0),(a1)))
#define ID2D1DCRenderTarget_PopLayer(This) ((This)->lpVtbl->PopLayer((This)))
#define ID2D1DCRenderTarget_Flush(This,a0,a1) ((This)->lpVtbl->Flush((This),(a0),(a1)))
#define ID2D1DCRenderTarget_SaveDrawingState(This,a0) ((This)->lpVtbl->SaveDrawingState((This),(a0)))
#define ID2D1DCRenderTarget_RestoreDrawingState(This,a0) ((This)->lpVtbl->RestoreDrawingState((This),(a0)))
#define ID2D1DCRenderTarget_PushAxisAlignedClip(This,a0,a1) ((This)->lpVtbl->PushAxisAlignedClip((This),(a0),(a1)))
#define ID2D1DCRenderTarget_PopAxisAlignedClip(This) ((This)->lpVtbl->PopAxisAlignedClip((This)))
#define ID2D1DCRenderTarget_Clear(This,a0) ((This)->lpVtbl->Clear((This),(a0)))
#define ID2D1DCRenderTarget_BeginDraw(This) ((This)->lpVtbl->BeginDraw((This)))
#define ID2D1DCRenderTarget_EndDraw(This,a0,a1) ((This)->lpVtbl->EndDraw((This),(a0),(a1)))
#define ID2D1DCRenderTarget_GetPixelFormat(This,a0) ((This)->lpVtbl->GetPixelFormat((This),(a0)))
#define ID2D1DCRenderTarget_SetDpi(This,a0,a1) ((This)->lpVtbl->SetDpi((This),(a0),(a1)))
#define ID2D1DCRenderTarget_GetDpi(This,a0,a1) ((This)->lpVtbl->GetDpi((This),(a0),(a1)))
#define ID2D1DCRenderTarget_GetSize(This,a0) ((This)->lpVtbl->GetSize((This),(a0)))
#define ID2D1DCRenderTarget_GetPixelSize(This,a0) ((This)->lpVtbl->GetPixelSize((This),(a0)))
#define ID2D1DCRenderTarget_GetMaximumBitmapSize(This) ((This)->lpVtbl->GetMaximumBitmapSize((This)))
#define ID2D1DCRenderTarget_IsSupported(This,a0) ((This)->lpVtbl->IsSupported((This),(a0)))
#define ID2D1DCRenderTarget_BindDC(This,a0,a1) ((This)->lpVtbl->BindDC((This),(a0),(a1)))
#endif
typedef struct ID2D1BrushVtbl {
 HRESULT (*QueryInterface)(ID2D1Brush*, REFIID, void**);
 ULONG (*AddRef)(ID2D1Brush*);
 ULONG (*Release)(ID2D1Brush*);
 void (*GetFactory)(ID2D1Brush*, ID2D1Factory**);
 void (*SetOpacity)(ID2D1Brush*, FLOAT);
 void (*SetTransform)(ID2D1Brush*, const D2D1_MATRIX_3X2_F*);
 FLOAT (*GetOpacity)(ID2D1Brush*);
 void (*GetTransform)(ID2D1Brush*, D2D1_MATRIX_3X2_F*);
} ID2D1BrushVtbl;
struct ID2D1Brush { const ID2D1BrushVtbl *lpVtbl; };
#ifdef COBJMACROS
#define ID2D1Brush_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1Brush_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1Brush_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1Brush_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#define ID2D1Brush_SetOpacity(This,a0) ((This)->lpVtbl->SetOpacity((This),(a0)))
#define ID2D1Brush_SetTransform(This,a0) ((This)->lpVtbl->SetTransform((This),(a0)))
#define ID2D1Brush_GetOpacity(This) ((This)->lpVtbl->GetOpacity((This)))
#define ID2D1Brush_GetTransform(This,a0) ((This)->lpVtbl->GetTransform((This),(a0)))
#endif
typedef struct ID2D1SolidColorBrushVtbl {
 HRESULT (*QueryInterface)(ID2D1SolidColorBrush*, REFIID, void**);
 ULONG (*AddRef)(ID2D1SolidColorBrush*);
 ULONG (*Release)(ID2D1SolidColorBrush*);
 void (*GetFactory)(ID2D1SolidColorBrush*, ID2D1Factory**);
 void (*SetOpacity)(ID2D1SolidColorBrush*, FLOAT);
 void (*SetTransform)(ID2D1SolidColorBrush*, const D2D1_MATRIX_3X2_F*);
 FLOAT (*GetOpacity)(ID2D1SolidColorBrush*);
 void (*GetTransform)(ID2D1SolidColorBrush*, D2D1_MATRIX_3X2_F*);
 void (*SetColor)(ID2D1SolidColorBrush*, const D2D1_COLOR_F*);
 D2D1_COLOR_F* (*GetColor)(ID2D1SolidColorBrush*, D2D1_COLOR_F*);
} ID2D1SolidColorBrushVtbl;
struct ID2D1SolidColorBrush { const ID2D1SolidColorBrushVtbl *lpVtbl; };
#ifdef COBJMACROS
#define ID2D1SolidColorBrush_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define ID2D1SolidColorBrush_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define ID2D1SolidColorBrush_Release(This) ((This)->lpVtbl->Release((This)))
#define ID2D1SolidColorBrush_GetFactory(This,a0) ((This)->lpVtbl->GetFactory((This),(a0)))
#define ID2D1SolidColorBrush_SetOpacity(This,a0) ((This)->lpVtbl->SetOpacity((This),(a0)))
#define ID2D1SolidColorBrush_SetTransform(This,a0) ((This)->lpVtbl->SetTransform((This),(a0)))
#define ID2D1SolidColorBrush_GetOpacity(This) ((This)->lpVtbl->GetOpacity((This)))
#define ID2D1SolidColorBrush_GetTransform(This,a0) ((This)->lpVtbl->GetTransform((This),(a0)))
#define ID2D1SolidColorBrush_SetColor(This,a0) ((This)->lpVtbl->SetColor((This),(a0)))
#define ID2D1SolidColorBrush_GetColor(This,a0) ((This)->lpVtbl->GetColor((This),(a0)))
#endif
#pragma wcc_lib d2d1
HRESULT D2D1CreateFactory(D2D1_FACTORY_TYPE,REFIID,const D2D1_FACTORY_OPTIONS*,void**);
void D2D1MakeRotateMatrix(FLOAT,D2D1_POINT_2F,D2D1_MATRIX_3X2_F*);
void D2D1MakeSkewMatrix(FLOAT,FLOAT,D2D1_POINT_2F,D2D1_MATRIX_3X2_F*);
BOOL D2D1InvertMatrix(D2D1_MATRIX_3X2_F*);
BOOL D2D1IsMatrixInvertible(const D2D1_MATRIX_3X2_F*);
