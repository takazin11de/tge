#pragma once
#include <_wcc_win.h>
#include <d2d1.h>
typedef enum DXGI_ALPHA_MODE {
 DXGI_ALPHA_MODE_UNSPECIFIED,
 DXGI_ALPHA_MODE_PREMULTIPLIED,
 DXGI_ALPHA_MODE_STRAIGHT,
 DXGI_ALPHA_MODE_IGNORE
} DXGI_ALPHA_MODE;
typedef struct IDCompositionDevice IDCompositionDevice;
typedef struct IDCompositionTarget IDCompositionTarget;
typedef struct IDCompositionVisual IDCompositionVisual;
typedef struct IDCompositionSurface IDCompositionSurface;
typedef struct IDCompositionVirtualSurface IDCompositionVirtualSurface;
typedef struct IDCompositionTransform IDCompositionTransform;
typedef struct IDCompositionTransform3D IDCompositionTransform3D;
typedef struct IDCompositionEffect IDCompositionEffect;
typedef struct IDCompositionClip IDCompositionClip;
typedef struct IDCompositionTranslateTransform IDCompositionTranslateTransform;
typedef struct IDCompositionScaleTransform IDCompositionScaleTransform;
typedef struct IDCompositionRotateTransform IDCompositionRotateTransform;
typedef struct IDCompositionSkewTransform IDCompositionSkewTransform;
typedef struct IDCompositionMatrixTransform IDCompositionMatrixTransform;
typedef struct IDCompositionTranslateTransform3D IDCompositionTranslateTransform3D;
typedef struct IDCompositionScaleTransform3D IDCompositionScaleTransform3D;
typedef struct IDCompositionRotateTransform3D IDCompositionRotateTransform3D;
typedef struct IDCompositionMatrixTransform3D IDCompositionMatrixTransform3D;
typedef struct IDCompositionEffectGroup IDCompositionEffectGroup;
typedef struct IDCompositionRectangleClip IDCompositionRectangleClip;
typedef struct IDCompositionAnimation IDCompositionAnimation;
typedef struct DCOMPOSITION_FRAME_STATISTICS { LARGE_INTEGER lastFrameTime; DXGI_RATIONAL currentCompositionRate; LARGE_INTEGER currentTime,timeFrequency,nextEstimatedFrameTime; } DCOMPOSITION_FRAME_STATISTICS;
typedef struct IDCompositionDeviceVtbl {
 HRESULT (*QueryInterface)(IDCompositionDevice*, REFIID, void**);
 ULONG (*AddRef)(IDCompositionDevice*);
 ULONG (*Release)(IDCompositionDevice*);
 HRESULT (*Commit)(IDCompositionDevice*);
 HRESULT (*WaitForCommitCompletion)(IDCompositionDevice*);
 HRESULT (*GetFrameStatistics)(IDCompositionDevice*, DCOMPOSITION_FRAME_STATISTICS*);
 HRESULT (*CreateTargetForHwnd)(IDCompositionDevice*, HWND, BOOL, IDCompositionTarget**);
 HRESULT (*CreateVisual)(IDCompositionDevice*, IDCompositionVisual**);
 HRESULT (*CreateSurface)(IDCompositionDevice*, UINT, UINT, DXGI_FORMAT, DXGI_ALPHA_MODE, IDCompositionSurface**);
 HRESULT (*CreateVirtualSurface)(IDCompositionDevice*, UINT, UINT, DXGI_FORMAT, DXGI_ALPHA_MODE, IDCompositionVirtualSurface**);
 HRESULT (*CreateSurfaceFromHandle)(IDCompositionDevice*, HANDLE, IUnknown**);
 HRESULT (*CreateSurfaceFromHwnd)(IDCompositionDevice*, HWND, IUnknown**);
 HRESULT (*CreateTranslateTransform)(IDCompositionDevice*, IDCompositionTranslateTransform**);
 HRESULT (*CreateScaleTransform)(IDCompositionDevice*, IDCompositionScaleTransform**);
 HRESULT (*CreateRotateTransform)(IDCompositionDevice*, IDCompositionRotateTransform**);
 HRESULT (*CreateSkewTransform)(IDCompositionDevice*, IDCompositionSkewTransform**);
 HRESULT (*CreateMatrixTransform)(IDCompositionDevice*, IDCompositionMatrixTransform**);
 HRESULT (*CreateTransformGroup)(IDCompositionDevice*, IDCompositionTransform**, UINT, IDCompositionTransform**);
 HRESULT (*CreateTranslateTransform3D)(IDCompositionDevice*, IDCompositionTranslateTransform3D**);
 HRESULT (*CreateScaleTransform3D)(IDCompositionDevice*, IDCompositionScaleTransform3D**);
 HRESULT (*CreateRotateTransform3D)(IDCompositionDevice*, IDCompositionRotateTransform3D**);
 HRESULT (*CreateMatrixTransform3D)(IDCompositionDevice*, IDCompositionMatrixTransform3D**);
 HRESULT (*CreateTransform3DGroup)(IDCompositionDevice*, IDCompositionTransform3D**, UINT, IDCompositionTransform3D**);
 HRESULT (*CreateEffectGroup)(IDCompositionDevice*, IDCompositionEffectGroup**);
 HRESULT (*CreateRectangleClip)(IDCompositionDevice*, IDCompositionRectangleClip**);
 HRESULT (*CreateAnimation)(IDCompositionDevice*, IDCompositionAnimation**);
 HRESULT (*CheckDeviceState)(IDCompositionDevice*, BOOL*);
} IDCompositionDeviceVtbl;
struct IDCompositionDevice { const IDCompositionDeviceVtbl *lpVtbl; };
static const GUID IID_IDCompositionDevice = {0xc37ea93a,0xe7aa,0x450d,{0xb1,0x6f,0x97,0x46,0xcb,0x04,0x07,0xf3}};
#ifdef COBJMACROS
#define IDCompositionDevice_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDCompositionDevice_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDCompositionDevice_Release(This) ((This)->lpVtbl->Release((This)))
#define IDCompositionDevice_Commit(This) ((This)->lpVtbl->Commit((This)))
#define IDCompositionDevice_WaitForCommitCompletion(This) ((This)->lpVtbl->WaitForCommitCompletion((This)))
#define IDCompositionDevice_GetFrameStatistics(This,a0) ((This)->lpVtbl->GetFrameStatistics((This),(a0)))
#define IDCompositionDevice_CreateTargetForHwnd(This,a0,a1,a2) ((This)->lpVtbl->CreateTargetForHwnd((This),(a0),(a1),(a2)))
#define IDCompositionDevice_CreateVisual(This,a0) ((This)->lpVtbl->CreateVisual((This),(a0)))
#define IDCompositionDevice_CreateSurface(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateSurface((This),(a0),(a1),(a2),(a3),(a4)))
#define IDCompositionDevice_CreateVirtualSurface(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->CreateVirtualSurface((This),(a0),(a1),(a2),(a3),(a4)))
#define IDCompositionDevice_CreateSurfaceFromHandle(This,a0,a1) ((This)->lpVtbl->CreateSurfaceFromHandle((This),(a0),(a1)))
#define IDCompositionDevice_CreateSurfaceFromHwnd(This,a0,a1) ((This)->lpVtbl->CreateSurfaceFromHwnd((This),(a0),(a1)))
#define IDCompositionDevice_CreateTranslateTransform(This,a0) ((This)->lpVtbl->CreateTranslateTransform((This),(a0)))
#define IDCompositionDevice_CreateScaleTransform(This,a0) ((This)->lpVtbl->CreateScaleTransform((This),(a0)))
#define IDCompositionDevice_CreateRotateTransform(This,a0) ((This)->lpVtbl->CreateRotateTransform((This),(a0)))
#define IDCompositionDevice_CreateSkewTransform(This,a0) ((This)->lpVtbl->CreateSkewTransform((This),(a0)))
#define IDCompositionDevice_CreateMatrixTransform(This,a0) ((This)->lpVtbl->CreateMatrixTransform((This),(a0)))
#define IDCompositionDevice_CreateTransformGroup(This,a0,a1,a2) ((This)->lpVtbl->CreateTransformGroup((This),(a0),(a1),(a2)))
#define IDCompositionDevice_CreateTranslateTransform3D(This,a0) ((This)->lpVtbl->CreateTranslateTransform3D((This),(a0)))
#define IDCompositionDevice_CreateScaleTransform3D(This,a0) ((This)->lpVtbl->CreateScaleTransform3D((This),(a0)))
#define IDCompositionDevice_CreateRotateTransform3D(This,a0) ((This)->lpVtbl->CreateRotateTransform3D((This),(a0)))
#define IDCompositionDevice_CreateMatrixTransform3D(This,a0) ((This)->lpVtbl->CreateMatrixTransform3D((This),(a0)))
#define IDCompositionDevice_CreateTransform3DGroup(This,a0,a1,a2) ((This)->lpVtbl->CreateTransform3DGroup((This),(a0),(a1),(a2)))
#define IDCompositionDevice_CreateEffectGroup(This,a0) ((This)->lpVtbl->CreateEffectGroup((This),(a0)))
#define IDCompositionDevice_CreateRectangleClip(This,a0) ((This)->lpVtbl->CreateRectangleClip((This),(a0)))
#define IDCompositionDevice_CreateAnimation(This,a0) ((This)->lpVtbl->CreateAnimation((This),(a0)))
#define IDCompositionDevice_CheckDeviceState(This,a0) ((This)->lpVtbl->CheckDeviceState((This),(a0)))
#endif
typedef struct IDCompositionTargetVtbl {
 HRESULT (*QueryInterface)(IDCompositionTarget*, REFIID, void**);
 ULONG (*AddRef)(IDCompositionTarget*);
 ULONG (*Release)(IDCompositionTarget*);
 HRESULT (*SetRoot)(IDCompositionTarget*, IDCompositionVisual*);
} IDCompositionTargetVtbl;
struct IDCompositionTarget { const IDCompositionTargetVtbl *lpVtbl; };
static const GUID IID_IDCompositionTarget = {0xeacdd04c,0x117e,0x4e17,{0x88,0xf4,0xd1,0xb1,0x2b,0x0e,0x3d,0x89}};
#ifdef COBJMACROS
#define IDCompositionTarget_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDCompositionTarget_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDCompositionTarget_Release(This) ((This)->lpVtbl->Release((This)))
#define IDCompositionTarget_SetRoot(This,a0) ((This)->lpVtbl->SetRoot((This),(a0)))
#endif
typedef struct IDCompositionSurfaceVtbl {
 HRESULT (*QueryInterface)(IDCompositionSurface*, REFIID, void**);
 ULONG (*AddRef)(IDCompositionSurface*);
 ULONG (*Release)(IDCompositionSurface*);
 HRESULT (*BeginDraw)(IDCompositionSurface*, const RECT*, REFIID, void**, POINT*);
 HRESULT (*EndDraw)(IDCompositionSurface*);
 HRESULT (*SuspendDraw)(IDCompositionSurface*);
 HRESULT (*ResumeDraw)(IDCompositionSurface*);
 HRESULT (*Scroll)(IDCompositionSurface*, const RECT*, const RECT*, int, int);
} IDCompositionSurfaceVtbl;
struct IDCompositionSurface { const IDCompositionSurfaceVtbl *lpVtbl; };
static const GUID IID_IDCompositionSurface = {0xbb8a4953,0x2c99,0x4f5a,{0x96,0xf5,0x48,0x19,0x02,0x7f,0xa3,0xac}};
#ifdef COBJMACROS
#define IDCompositionSurface_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDCompositionSurface_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDCompositionSurface_Release(This) ((This)->lpVtbl->Release((This)))
#define IDCompositionSurface_BeginDraw(This,a0,a1,a2,a3) ((This)->lpVtbl->BeginDraw((This),(a0),(a1),(a2),(a3)))
#define IDCompositionSurface_EndDraw(This) ((This)->lpVtbl->EndDraw((This)))
#define IDCompositionSurface_SuspendDraw(This) ((This)->lpVtbl->SuspendDraw((This)))
#define IDCompositionSurface_ResumeDraw(This) ((This)->lpVtbl->ResumeDraw((This)))
#define IDCompositionSurface_Scroll(This,a0,a1,a2,a3) ((This)->lpVtbl->Scroll((This),(a0),(a1),(a2),(a3)))
#endif
typedef struct IDCompositionVirtualSurfaceVtbl {
 HRESULT (*QueryInterface)(IDCompositionVirtualSurface*, REFIID, void**);
 ULONG (*AddRef)(IDCompositionVirtualSurface*);
 ULONG (*Release)(IDCompositionVirtualSurface*);
 HRESULT (*BeginDraw)(IDCompositionVirtualSurface*, const RECT*, REFIID, void**, POINT*);
 HRESULT (*EndDraw)(IDCompositionVirtualSurface*);
 HRESULT (*SuspendDraw)(IDCompositionVirtualSurface*);
 HRESULT (*ResumeDraw)(IDCompositionVirtualSurface*);
 HRESULT (*Scroll)(IDCompositionVirtualSurface*, const RECT*, const RECT*, int, int);
 HRESULT (*Resize)(IDCompositionVirtualSurface*, UINT, UINT);
 HRESULT (*Trim)(IDCompositionVirtualSurface*, const RECT*, UINT);
} IDCompositionVirtualSurfaceVtbl;
struct IDCompositionVirtualSurface { const IDCompositionVirtualSurfaceVtbl *lpVtbl; };
#ifdef COBJMACROS
#define IDCompositionVirtualSurface_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDCompositionVirtualSurface_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDCompositionVirtualSurface_Release(This) ((This)->lpVtbl->Release((This)))
#define IDCompositionVirtualSurface_BeginDraw(This,a0,a1,a2,a3) ((This)->lpVtbl->BeginDraw((This),(a0),(a1),(a2),(a3)))
#define IDCompositionVirtualSurface_EndDraw(This) ((This)->lpVtbl->EndDraw((This)))
#define IDCompositionVirtualSurface_SuspendDraw(This) ((This)->lpVtbl->SuspendDraw((This)))
#define IDCompositionVirtualSurface_ResumeDraw(This) ((This)->lpVtbl->ResumeDraw((This)))
#define IDCompositionVirtualSurface_Scroll(This,a0,a1,a2,a3) ((This)->lpVtbl->Scroll((This),(a0),(a1),(a2),(a3)))
#define IDCompositionVirtualSurface_Resize(This,a0,a1) ((This)->lpVtbl->Resize((This),(a0),(a1)))
#define IDCompositionVirtualSurface_Trim(This,a0,a1) ((This)->lpVtbl->Trim((This),(a0),(a1)))
#endif
typedef struct IDCompositionAnimationVtbl {
 HRESULT (*QueryInterface)(IDCompositionAnimation*, REFIID, void**);
 ULONG (*AddRef)(IDCompositionAnimation*);
 ULONG (*Release)(IDCompositionAnimation*);
 HRESULT (*Reset)(IDCompositionAnimation*);
 HRESULT (*SetAbsoluteBeginTime)(IDCompositionAnimation*, LARGE_INTEGER);
 HRESULT (*AddCubic)(IDCompositionAnimation*, double, FLOAT, FLOAT, FLOAT, FLOAT);
 HRESULT (*AddSinusoidal)(IDCompositionAnimation*, double, FLOAT, FLOAT, FLOAT, FLOAT);
 HRESULT (*AddRepeat)(IDCompositionAnimation*, double, double);
 HRESULT (*End)(IDCompositionAnimation*, double, FLOAT);
} IDCompositionAnimationVtbl;
struct IDCompositionAnimation { const IDCompositionAnimationVtbl *lpVtbl; };
#ifdef COBJMACROS
#define IDCompositionAnimation_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDCompositionAnimation_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDCompositionAnimation_Release(This) ((This)->lpVtbl->Release((This)))
#define IDCompositionAnimation_Reset(This) ((This)->lpVtbl->Reset((This)))
#define IDCompositionAnimation_SetAbsoluteBeginTime(This,a0) ((This)->lpVtbl->SetAbsoluteBeginTime((This),(a0)))
#define IDCompositionAnimation_AddCubic(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->AddCubic((This),(a0),(a1),(a2),(a3),(a4)))
#define IDCompositionAnimation_AddSinusoidal(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->AddSinusoidal((This),(a0),(a1),(a2),(a3),(a4)))
#define IDCompositionAnimation_AddRepeat(This,a0,a1) ((This)->lpVtbl->AddRepeat((This),(a0),(a1)))
#define IDCompositionAnimation_End(This,a0,a1) ((This)->lpVtbl->End((This),(a0),(a1)))
#endif
#pragma wcc_lib dcomp
HRESULT DCompositionCreateDevice(IDXGIDevice*,REFIID,void**);
HRESULT DCompositionCreateDevice2(IUnknown*,REFIID,void**);
HRESULT DCompositionCreateDevice3(IUnknown*,REFIID,void**);
HRESULT DCompositionCreateSurfaceHandle(DWORD,SECURITY_ATTRIBUTES*,HANDLE*);
HRESULT DCompositionAttachMouseWheelToHwnd(IDCompositionVisual*,HWND,BOOL);
HRESULT DCompositionAttachMouseDragToHwnd(IDCompositionVisual*,HWND,BOOL);
