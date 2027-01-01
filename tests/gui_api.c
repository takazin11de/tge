#include <windows.h>
#include <stddef.h>
static_assert(sizeof(DEVMODEA)==156 && sizeof(DEVMODEW)==220);
static_assert(sizeof(BITMAPFILEHEADER)==14 && _Alignof(BITMAPFILEHEADER)==2);
static_assert(sizeof(BITMAPV5HEADER)==124 && sizeof(DIBSECTION)==104);
static_assert(sizeof(DLGTEMPLATE)==18 && _Alignof(DLGTEMPLATE)==2);
static_assert(sizeof(INPUT)==40 && sizeof(RAWINPUT)==48);
static_assert(offsetof(RAWMOUSE,usButtonData)==6);
static_assert(offsetof(DEVMODEW,dmPosition)==76);
static_assert(offsetof(PIXELFORMATDESCRIPTOR,dwLayerMask)==28);
static_assert(sizeof(NONCLIENTMETRICSA)==344 && sizeof(NONCLIENTMETRICSW)==504);
#ifdef UNICODE
static_assert(sizeof(MONITORINFOEX)==104 && sizeof(DEVMODE)==220);
#else
static_assert(sizeof(MONITORINFOEX)==72 && sizeof(DEVMODE)==156);
#endif

/* Only use in-memory graphics objects. No visible window or input injection. */
int main(void) {
    TCHAR label[3]={'a','b',0};
    if (CharUpperBuff(label,2)!=2 || label[0]!='A' || label[1]!='B') return 1;
    if (CharLowerBuff(label,2)!=2 || label[1]!='b') return 2;
    HMENU menu=CreatePopupMenu();
    if (!menu) return 3;
    MENUITEMINFO mi={0};
    mi.cbSize=sizeof(mi);
    mi.fMask=MIIM_STRING|MIIM_ID;
    mi.wID=43;
    mi.dwTypeData=label;
    if (!InsertMenuItem(menu,0,TRUE,&mi)) return 4;
    TCHAR result[8]={0};
    if (GetMenuString(menu,43,result,8,0)!=2 || result[0]!='a') return 5;
    if (!DestroyMenu(menu)) return 6;
    HRGN region=CreateRectRgn(1,2,8,12);
    if (!region || OffsetRgn(region,3,4)!=SIMPLEREGION) return 7;
    DWORD bytes=GetRegionData(region,0,0);
    if (bytes<sizeof(RGNDATAHEADER)+sizeof(RECT)) return 8;
    RGNDATA *data=HeapAlloc(GetProcessHeap(),0,bytes);
    if (!data || GetRegionData(region,bytes,data)!=bytes) return 9;
    if (data->rdh.nCount!=1 || data->rdh.rcBound.left!=4 || data->rdh.rcBound.bottom!=16) return 10;
    if (!HeapFree(GetProcessHeap(),0,data) || !DeleteObject(region)) return 11;
    HDC dc=CreateCompatibleDC(0);
    if (!dc) return 12;
    BITMAPINFO info={0};
    info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=8;
    info.bmiHeader.biHeight=-8;
    info.bmiHeader.biPlanes=1;
    info.bmiHeader.biBitCount=32;
    void *bits=0;
    HBITMAP bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,0,0);
    if (!bitmap || !bits) return 13;
    DIBSECTION ds={0};
    if (GetObject(bitmap,sizeof(ds),&ds)!=sizeof(ds) || ds.dsBm.bmBits!=bits) return 14;
    HGDIOBJ prev=SelectObject(dc,bitmap);
    if (!prev) return 15;
    RECT bounds={0,0,0,0};
    DRAWTEXTPARAMS params={0};
    params.cbSize=sizeof(params);
    if (!DrawTextEx(dc,label,2,&bounds,DT_SINGLELINE|DT_CALCRECT,&params)) return 16;
    if (bounds.right<=0 || bounds.bottom<=0) return 17;
    if (!SelectObject(dc,prev) || !DeleteObject(bitmap) || !DeleteDC(dc)) return 18;
    return 0;
}
