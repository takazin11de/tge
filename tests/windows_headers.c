#define COBJMACROS
#include <stddef.h>
#include <windows.h>
#include <commctrl.h>
#include <oleauto.h>
#include <wincrypt.h>
#include <d3d11.h>
#include <dcomp.h>
#include <stdio.h>
static_assert(_Alignof(IMAGE_OPTIONAL_HEADER64)==4);
static_assert(_Alignof(IMAGE_NT_HEADERS64)==4);
static_assert(sizeof(IMAGE_NT_HEADERS64)==264);
static_assert(sizeof(VARIANT)==24);
static_assert(sizeof(SAFEARRAY)==32);
static_assert(sizeof(DCB)==28);
static_assert(sizeof(D3D11_TEXTURE2D_DESC)==44);
static_assert(sizeof(DXGI_ADAPTER_DESC)==304);
static_assert(offsetof(IDWriteFactoryVtbl,CreateTextFormat)==120);
static_assert(offsetof(IWICImagingFactoryVtbl,CreateBitmap)==136);
static_assert(offsetof(ID2D1RenderTargetVtbl,EndDraw)==392);
static_assert(offsetof(IDCompositionDeviceVtbl,CreateVisual)==56);
#define CHECK(e) do { HRESULT hr=(e); if(FAILED(hr)){printf("line %d HRESULT %lx\n",__LINE__,(unsigned long)hr);return 1;} } while(0)
int main(void){
 LONG input=-42,output=0; CHECK(VarI4FromI4(input++,&output)); if(input!=-41||output!=-42)return 7;
 VARIANT v; VariantInit(&v); V_VT(&v)=VT_I4; V_I4(&v)=42;
 CHECK(VariantChangeType(&v,&v,0,VT_BSTR));
 if(SysStringLen(V_BSTR(&v))!=2)return 2;
 CHECK(VariantClear(&v));
 DWORD n=0;
 if(!CryptBinaryToStringA((const BYTE*)"ABC",3,CRYPT_STRING_BASE64|CRYPT_STRING_NOCRLF,NULL,&n)||n!=5)return 3;
 HIMAGELIST images=ImageList_Create(16,16,ILC_COLOR32,1,1);
 if(!images||!ImageList_Destroy(images))return 4;
 CHECK(CoInitializeEx(NULL,COINIT_APARTMENTTHREADED));
 IWICImagingFactory *wic=NULL; IWICBitmap *bmp=NULL;
 CHECK(CoCreateInstance(&CLSID_WICImagingFactory,NULL,CLSCTX_INPROC_SERVER,&IID_IWICImagingFactory,(void**)&wic));
 CHECK(IWICImagingFactory_CreateBitmap(wic,16,16,&GUID_WICPixelFormat32bppPBGRA,WICBitmapCacheOnLoad,&bmp));
 UINT x=0,y=0;CHECK(IWICBitmap_GetSize(bmp,&x,&y));if(x!=16||y!=16)return 5;
 ID2D1Factory *d=NULL; ID2D1RenderTarget *rt=NULL;
 CHECK(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&IID_ID2D1Factory,NULL,(void**)&d));
 D2D1_RENDER_TARGET_PROPERTIES p={0};
 p.type=D2D1_RENDER_TARGET_TYPE_SOFTWARE;
 CHECK(ID2D1Factory_CreateWicBitmapRenderTarget(d,bmp,&p,&rt));
 D2D1_COLOR_F red={1,0,0,1};
 ID2D1RenderTarget_BeginDraw(rt);ID2D1RenderTarget_Clear(rt,&red);
 CHECK(ID2D1RenderTarget_EndDraw(rt,NULL,NULL));
 ID2D1RenderTarget_Release(rt);
 BYTE pixels[1024];CHECK(IWICBitmap_CopyPixels(bmp,NULL,64,1024,pixels));
 if(pixels[2]!=255||pixels[3]!=255)return 6;
 ID2D1Factory_Release(d); IWICBitmap_Release(bmp); IWICImagingFactory_Release(wic);
 IDWriteFactory *dw=NULL;IDWriteFontCollection *fc=NULL;
 CHECK(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,&IID_IDWriteFactory,(IUnknown**)&dw));
 CHECK(IDWriteFactory_GetSystemFontCollection(dw,&fc,FALSE));
 IDWriteFontCollection_Release(fc);IDWriteFactory_Release(dw);
 IDXGIFactory1 *f=NULL;CHECK(CreateDXGIFactory1(&IID_IDXGIFactory1,(void**)&f));IDXGIFactory1_Release(f);
 ID3D11Device *dev=NULL;IDXGIDevice *dx=NULL;IDCompositionDevice *dc=NULL;
 CHECK(D3D11CreateDevice(NULL,D3D_DRIVER_TYPE_WARP,NULL,D3D11_CREATE_DEVICE_BGRA_SUPPORT,NULL,0,D3D11_SDK_VERSION,&dev,NULL,NULL));
 CHECK(ID3D11Device_QueryInterface(dev,&IID_IDXGIDevice,(void**)&dx));
 CHECK(DCompositionCreateDevice(dx,&IID_IDCompositionDevice,(void**)&dc));
 CHECK(IDCompositionDevice_Commit(dc));
 IDCompositionDevice_Release(dc);IDXGIDevice_Release(dx);ID3D11Device_Release(dev);
 CoUninitialize();return 0;
}
