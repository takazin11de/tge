#pragma wcc_lib gdi32
#pragma once
#include <_wcc_win.h>
BOOL TextOutW(HDC,int,int,LPCWSTR,int);
HBRUSH CreateSolidBrush(COLORREF);
BOOL DeleteObject(HGDIOBJ);
HGDIOBJ SelectObject(HDC,HGDIOBJ);
BOOL Rectangle(HDC,int,int,int,int);
BOOL Ellipse(HDC,int,int,int,int);
BOOL MoveToEx(HDC,int,int,LPPOINT);
BOOL LineTo(HDC,int,int);
COLORREF SetTextColor(HDC,COLORREF);
int SetBkMode(HDC,int);

#define RGB(r,g,b) ((COLORREF)(BYTE)(r)|((DWORD)(BYTE)(g)<<8)|((DWORD)(BYTE)(b)<<16))
#define TRANSPARENT 1

typedef struct tagBLENDFUNCTION {BYTE BlendOp,BlendFlags,SourceConstantAlpha,AlphaFormat;} BLENDFUNCTION;
typedef struct tagRGBQUAD {BYTE rgbBlue,rgbGreen,rgbRed,rgbReserved;} RGBQUAD,*LPRGBQUAD;
typedef struct tagBITMAP {LONG bmType,bmWidth,bmHeight,bmWidthBytes;WORD bmPlanes,bmBitsPixel;LPVOID bmBits;} BITMAP,*LPBITMAP;
typedef struct tagBITMAPINFOHEADER {DWORD biSize; LONG biWidth,biHeight; WORD biPlanes,biBitCount;DWORD biCompression,biSizeImage;LONG biXPelsPerMeter,biYPelsPerMeter; DWORD biClrUsed,biClrImportant;} BITMAPINFOHEADER,*LPBITMAPINFOHEADER,*PBITMAPINFOHEADER;
typedef struct tagBITMAPINFO {BITMAPINFOHEADER bmiHeader; RGBQUAD bmiColors[1];} BITMAPINFO,*LPBITMAPINFO,*PBITMAPINFO;
typedef struct tagLOGBRUSH {UINT lbStyle; COLORREF lbColor; ULONG_PTR lbHatch;} LOGBRUSH,*LPLOGBRUSH;
typedef struct tagLOGPEN {UINT lopnStyle;POINT lopnWidth;COLORREF lopnColor;} LOGPEN,*LPLOGPEN;
typedef struct tagXFORM {FLOAT eM11,eM12,eM21,eM22,eDx,eDy;} XFORM,*LPXFORM;
#define GetRValue(rgb) ((BYTE)(rgb))
#define GetGValue(rgb) ((BYTE)((DWORD)(rgb)>>8))
#define GetBValue(rgb) ((BYTE)((DWORD)(rgb)>>16))
#define PALETTERGB(r,g,b) (0x02000000UL|RGB(r,g,b))
#define PALETTEINDEX(i) ((COLORREF)(0x01000000UL|(WORD)(i)))

typedef struct tagLOGFONTA {LONG lfHeight,lfWidth,lfEscapement,lfOrientation,lfWeight;BYTE lfItalic,lfUnderline,lfStrikeOut,lfCharSet,lfOutPrecision,lfClipPrecision,lfQuality,lfPitchAndFamily;CHAR lfFaceName[32];} LOGFONTA,*LPLOGFONTA;
typedef struct tagTEXTMETRICA {LONG tmHeight,tmAscent,tmDescent,tmInternalLeading,tmExternalLeading,tmAveCharWidth,tmMaxCharWidth,tmWeight,tmOverhang,tmDigitizedAspectX,tmDigitizedAspectY;CHAR tmFirstChar,tmLastChar,tmDefaultChar,tmBreakChar;BYTE tmItalic,tmUnderlined,tmStruckOut,tmPitchAndFamily,tmCharSet;} TEXTMETRICA,*LPTEXTMETRICA;
typedef struct tagLOGFONTW {LONG lfHeight,lfWidth,lfEscapement,lfOrientation,lfWeight;BYTE lfItalic,lfUnderline,lfStrikeOut,lfCharSet,lfOutPrecision,lfClipPrecision,lfQuality,lfPitchAndFamily;WCHAR lfFaceName[32];} LOGFONTW,*LPLOGFONTW;
typedef struct tagTEXTMETRICW {LONG tmHeight,tmAscent,tmDescent,tmInternalLeading,tmExternalLeading,tmAveCharWidth,tmMaxCharWidth,tmWeight,tmOverhang,tmDigitizedAspectX,tmDigitizedAspectY;WCHAR tmFirstChar,tmLastChar,tmDefaultChar,tmBreakChar;BYTE tmItalic,tmUnderlined,tmStruckOut,tmPitchAndFamily,tmCharSet;} TEXTMETRICW,*LPTEXTMETRICW;

#ifdef UNICODE
typedef LOGFONTW LOGFONT;
typedef LPLOGFONTW LPLOGFONT;
typedef TEXTMETRICW TEXTMETRIC;
typedef LPTEXTMETRICW LPTEXTMETRIC;
#else
typedef LOGFONTA LOGFONT;
typedef LPLOGFONTA LPLOGFONT;
typedef TEXTMETRICA TEXTMETRIC;
typedef LPTEXTMETRICA LPTEXTMETRIC;
#endif

HDC CreateCompatibleDC(HDC);
BOOL DeleteDC(HDC);
int SaveDC(HDC);
BOOL RestoreDC(HDC,int);
int GetDeviceCaps(HDC,int);
HBITMAP CreateCompatibleBitmap(HDC,int,int);
HBITMAP CreateBitmap(int,int,UINT,UINT,LPCVOID);
HBITMAP CreateDIBSection(HDC,const BITMAPINFO*,UINT,void**,HANDLE,DWORD);
int GetDIBits(HDC,HBITMAP,UINT,UINT,LPVOID,LPBITMAPINFO,UINT);
int SetDIBits(HDC,HBITMAP,UINT,UINT,LPCVOID,const BITMAPINFO*,UINT);
BOOL BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
BOOL StretchBlt(HDC,int,int,int,int,HDC,int,int,int,int,DWORD);
BOOL PatBlt(HDC,int,int,int,int,DWORD);
int SetStretchBltMode(HDC,int);
int GetStretchBltMode(HDC);
BOOL GdiFlush(void);
HGDIOBJ GetStockObject(int);
HGDIOBJ GetCurrentObject(HDC,UINT);
DWORD GetObjectType(HGDIOBJ);
int GetObjectA(HANDLE,int,LPVOID);
int GetObjectW(HANDLE,int,LPVOID);
HPEN CreatePen(int,int,COLORREF);
HPEN CreatePenIndirect(const LOGPEN*);
HBRUSH CreateHatchBrush(int,COLORREF);
HBRUSH CreatePatternBrush(HBITMAP);
HBRUSH CreateBrushIndirect(const LOGBRUSH*);
COLORREF GetTextColor(HDC);
COLORREF GetBkColor(HDC);
COLORREF SetBkColor(HDC,COLORREF);
int GetBkMode(HDC);
COLORREF GetPixel(HDC,int,int);
COLORREF SetPixel(HDC,int,int,COLORREF);
BOOL SetPixelV(HDC,int,int,COLORREF);
BOOL RoundRect(HDC,int,int,int,int,int,int);
BOOL Polygon(HDC,const POINT*,int);
BOOL Polyline(HDC,const POINT*,int);
BOOL PolyBezier(HDC,const POINT*,DWORD);
BOOL Arc(HDC,int,int,int,int,int,int,int,int);
BOOL Pie(HDC,int,int,int,int,int,int,int,int);
HRGN CreateRectRgn(int,int,int,int);
HRGN CreateRectRgnIndirect(LPCRECT);
HRGN CreateEllipticRgn(int,int,int,int);
int CombineRgn(HRGN,HRGN,HRGN,int);
BOOL FillRgn(HDC,HRGN,HBRUSH);
BOOL PaintRgn(HDC,HRGN);
int SelectClipRgn(HDC,HRGN);
int GetClipBox(HDC,LPRECT);
int IntersectClipRect(HDC,int,int,int,int);
int ExcludeClipRect(HDC,int,int,int,int);
BOOL PtInRegion(HRGN,int,int);
BOOL RectInRegion(HRGN,LPCRECT);
BOOL GetCurrentPositionEx(HDC,LPPOINT);
BOOL SetViewportOrgEx(HDC,int,int,LPPOINT);
BOOL SetWindowOrgEx(HDC,int,int,LPPOINT);
BOOL SetViewportExtEx(HDC,int,int,LPSIZE);
BOOL SetWindowExtEx(HDC,int,int,LPSIZE);
int SetMapMode(HDC,int);
int GetMapMode(HDC);
UINT SetTextAlign(HDC,UINT);
UINT GetTextAlign(HDC);
BOOL GetTextExtentPoint32A(HDC,LPCSTR,int,LPSIZE);
BOOL GetTextExtentPoint32W(HDC,LPCWSTR,int,LPSIZE);
BOOL GetTextMetricsA(HDC,LPTEXTMETRICA);
BOOL GetTextMetricsW(HDC,LPTEXTMETRICW);
HFONT CreateFontIndirectA(const LOGFONTA*);
HFONT CreateFontIndirectW(const LOGFONTW*);
HFONT CreateFontA(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCSTR);
HFONT CreateFontW(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,LPCWSTR);
int GetTextFaceA(HDC,int,LPSTR);
int GetTextFaceW(HDC,int,LPWSTR);
BOOL BeginPath(HDC);
BOOL EndPath(HDC);
BOOL CloseFigure(HDC);
BOOL StrokePath(HDC);
BOOL FillPath(HDC);
BOOL StrokeAndFillPath(HDC);

#define LF_FACESIZE 32
#define OPAQUE 2
#define CLR_INVALID 0xffffffffUL
#define BI_RGB 0
#define BI_RLE8 1
#define BI_RLE4 2
#define BI_BITFIELDS 3
#define BI_JPEG 4
#define BI_PNG 5
#define DIB_RGB_COLORS 0
#define DIB_PAL_COLORS 1
#define SRCCOPY 0x00cc0020
#define SRCAND 0x008800c6
#define SRCPAINT 0x00ee0086
#define SRCINVERT 0x00660046
#define NOTSRCCOPY 0x00330008
#define PATCOPY 0x00f00021
#define BLACKNESS 0x00000042
#define WHITENESS 0x00ff0062
#define HALFTONE 4
#define COLORONCOLOR 3
#define WHITE_BRUSH 0
#define LTGRAY_BRUSH 1
#define GRAY_BRUSH 2
#define DKGRAY_BRUSH 3
#define BLACK_BRUSH 4
#define NULL_BRUSH 5
#define HOLLOW_BRUSH 5
#define WHITE_PEN 6
#define BLACK_PEN 7
#define NULL_PEN 8
#define OEM_FIXED_FONT 10
#define ANSI_FIXED_FONT 11
#define ANSI_VAR_FONT 12
#define SYSTEM_FONT 13
#define DEVICE_DEFAULT_FONT 14
#define DEFAULT_PALETTE 15
#define SYSTEM_FIXED_FONT 16
#define DEFAULT_GUI_FONT 17
#define DC_BRUSH 18
#define DC_PEN 19
#define PS_SOLID 0
#define PS_DASH 1
#define PS_DOT 2
#define PS_DASHDOT 3
#define PS_DASHDOTDOT 4
#define PS_NULL 5
#define PS_INSIDEFRAME 6
#define BS_SOLID 0
#define BS_NULL 1
#define BS_HATCHED 2
#define BS_PATTERN 3
#define FW_DONTCARE 0
#define FW_THIN 100
#define FW_EXTRALIGHT 200
#define FW_LIGHT 300
#define FW_NORMAL 400
#define FW_MEDIUM 500
#define FW_SEMIBOLD 600
#define FW_BOLD 700
#define FW_EXTRABOLD 800
#define FW_HEAVY 900
#define ANSI_CHARSET 0
#define DEFAULT_CHARSET 1
#define SHIFTJIS_CHARSET 128
#define DEFAULT_QUALITY 0
#define ANTIALIASED_QUALITY 4
#define CLEARTYPE_QUALITY 5
#define OUT_DEFAULT_PRECIS 0
#define CLIP_DEFAULT_PRECIS 0
#define DEFAULT_PITCH 0
#define FF_DONTCARE 0
#define HORZRES 8
#define VERTRES 10
#define BITSPIXEL 12
#define PLANES 14
#define LOGPIXELSX 88
#define LOGPIXELSY 90
#define MM_TEXT 1
#define RGN_AND 1
#define RGN_OR 2
#define RGN_XOR 3
#define RGN_DIFF 4
#define RGN_COPY 5
#define TA_LEFT 0
#define TA_CENTER 6
#define TA_RIGHT 2
#define TA_TOP 0
#define TA_BOTTOM 8
#define TA_BASELINE 24
#define AC_SRC_OVER 0
#define AC_SRC_ALPHA 1

BOOL TextOutA(HDC,int,int,LPCSTR,int);

#ifdef UNICODE
#define TextOut TextOutW
#define GetObject GetObjectW
#define GetTextExtentPoint32 GetTextExtentPoint32W
#define GetTextMetrics GetTextMetricsW
#define CreateFontIndirect CreateFontIndirectW
#define CreateFont CreateFontW
#define GetTextFace GetTextFaceW
#else
#define TextOut TextOutA
#define GetObject GetObjectA
#define GetTextExtentPoint32 GetTextExtentPoint32A
#define GetTextMetrics GetTextMetricsA
#define CreateFontIndirect CreateFontIndirectA
#define CreateFont CreateFontA
#define GetTextFace GetTextFaceA
#endif


typedef struct tagPALETTEENTRY { BYTE peRed,peGreen,peBlue,peFlags; } PALETTEENTRY,*PPALETTEENTRY,*LPPALETTEENTRY;
typedef struct tagLOGPALETTE { WORD palVersion,palNumEntries; PALETTEENTRY palPalEntry[1]; } LOGPALETTE,*PLOGPALETTE,*LPLOGPALETTE;
typedef struct tagABC { int abcA; UINT abcB; int abcC; } ABC,*PABC,*LPABC;
typedef struct tagABCFLOAT { FLOAT abcfA,abcfB,abcfC; } ABCFLOAT,*PABCFLOAT,*LPABCFLOAT;
typedef struct tagFIXED { WORD fract; short value; } FIXED;
typedef struct tagMAT2 { FIXED eM11,eM12,eM21,eM22; } MAT2,*LPMAT2;
typedef struct tagGLYPHMETRICS { UINT gmBlackBoxX,gmBlackBoxY; POINT gmptGlyphOrigin; short gmCellIncX,gmCellIncY; } GLYPHMETRICS,*LPGLYPHMETRICS;
typedef BOOL (*ABORTPROC)(HDC,int);

BOOL AbortPath(HDC);
BOOL FlattenPath(HDC);
BOOL WidenPath(HDC);
BOOL SelectClipPath(HDC,int);
HRGN PathToRegion(HDC);
int GetPath(HDC,LPPOINT,LPBYTE,int);
BOOL PolyBezierTo(HDC,const POINT*,DWORD);
BOOL PolylineTo(HDC,const POINT*,DWORD);
BOOL PolyPolyline(HDC,const POINT*,const DWORD*,DWORD);
BOOL PolyPolygon(HDC,const POINT*,const INT*,int);
BOOL PolyDraw(HDC,const POINT*,const BYTE*,int);
BOOL ArcTo(HDC,int,int,int,int,int,int,int,int);
BOOL AngleArc(HDC,int,int,DWORD,FLOAT,FLOAT);
BOOL Chord(HDC,int,int,int,int,int,int,int,int);
int GetArcDirection(HDC);
int SetArcDirection(HDC,int);
int GetGraphicsMode(HDC);
int SetGraphicsMode(HDC,int);
BOOL GetWorldTransform(HDC,LPXFORM);
BOOL SetWorldTransform(HDC,const XFORM*);
BOOL ModifyWorldTransform(HDC,const XFORM*,DWORD);
BOOL CombineTransform(LPXFORM,const XFORM*,const XFORM*);
BOOL GetMiterLimit(HDC,FLOAT*);
BOOL SetMiterLimit(HDC,FLOAT,FLOAT*);
BOOL GetViewportOrgEx(HDC,LPPOINT);
BOOL GetWindowOrgEx(HDC,LPPOINT);
BOOL GetViewportExtEx(HDC,LPSIZE);
BOOL GetWindowExtEx(HDC,LPSIZE);
BOOL OffsetViewportOrgEx(HDC,int,int,LPPOINT);
BOOL OffsetWindowOrgEx(HDC,int,int,LPPOINT);
BOOL ScaleViewportExtEx(HDC,int,int,int,int,LPSIZE);
BOOL ScaleWindowExtEx(HDC,int,int,int,int,LPSIZE);
BOOL GetBrushOrgEx(HDC,LPPOINT);
BOOL SetBrushOrgEx(HDC,int,int,LPPOINT);
BOOL GetDCOrgEx(HDC,LPPOINT);
BOOL GetAspectRatioFilterEx(HDC,LPSIZE);
UINT GetBoundsRect(HDC,LPRECT,UINT);
UINT SetBoundsRect(HDC,LPCRECT,UINT);
DWORD GetLayout(HDC);
DWORD SetLayout(HDC,DWORD);
int GetROP2(HDC);
int SetROP2(HDC,int);
int GetPolyFillMode(HDC);
int SetPolyFillMode(HDC,int);
COLORREF GetDCBrushColor(HDC);
COLORREF SetDCBrushColor(HDC,COLORREF);
COLORREF GetDCPenColor(HDC);
COLORREF SetDCPenColor(HDC,COLORREF);
COLORREF GetNearestColor(HDC,COLORREF);
BOOL FloodFill(HDC,int,int,COLORREF);
BOOL ExtFloodFill(HDC,int,int,COLORREF,UINT);
DWORD GdiGetBatchLimit(void);
DWORD GdiSetBatchLimit(DWORD);
HRGN CreateEllipticRgnIndirect(LPCRECT);
HRGN CreatePolygonRgn(const POINT*,int,int);
HRGN CreatePolyPolygonRgn(const POINT*,const INT*,int,int);
HRGN CreateRoundRectRgn(int,int,int,int,int,int);
BOOL SetRectRgn(HRGN,int,int,int,int);
BOOL EqualRgn(HRGN,HRGN);
BOOL InvertRgn(HDC,HRGN);
BOOL FrameRgn(HDC,HRGN,HBRUSH,int,int);
BOOL PtVisible(HDC,int,int);
BOOL RectVisible(HDC,LPCRECT);
int GetRgnBox(HRGN,LPRECT);
int GetClipRgn(HDC,HRGN);
int GetMetaRgn(HDC,HRGN);
int SetMetaRgn(HDC);
int OffsetClipRgn(HDC,int,int);
int ExtSelectClipRgn(HDC,HRGN,int);
int GetRandomRgn(HDC,HRGN,INT);
LONG GetBitmapBits(HBITMAP,LONG,LPVOID);
LONG SetBitmapBits(HBITMAP,DWORD,LPCVOID);
BOOL GetBitmapDimensionEx(HBITMAP,LPSIZE);
BOOL SetBitmapDimensionEx(HBITMAP,int,int,LPSIZE);
UINT GetDIBColorTable(HDC,UINT,UINT,RGBQUAD*);
UINT SetDIBColorTable(HDC,UINT,UINT,const RGBQUAD*);
HPALETTE CreatePalette(const LOGPALETTE*);
HPALETTE CreateHalftonePalette(HDC);
HPALETTE SelectPalette(HDC,HPALETTE,BOOL);
UINT RealizePalette(HDC);
BOOL ResizePalette(HPALETTE,UINT);
BOOL UpdateColors(HDC);
BOOL AnimatePalette(HPALETTE,UINT,UINT,const PALETTEENTRY*);
UINT GetPaletteEntries(HPALETTE,UINT,UINT,LPPALETTEENTRY);
UINT SetPaletteEntries(HPALETTE,UINT,UINT,const PALETTEENTRY*);
UINT GetSystemPaletteEntries(HDC,UINT,UINT,LPPALETTEENTRY);
UINT GetNearestPaletteIndex(HPALETTE,COLORREF);
UINT GetSystemPaletteUse(HDC);
UINT SetSystemPaletteUse(HDC,UINT);
int GetTextCharset(HDC);
int GetTextCharacterExtra(HDC);
int SetTextCharacterExtra(HDC,int);
BOOL SetTextJustification(HDC,int,int);
DWORD GetFontData(HDC,DWORD,DWORD,LPVOID,DWORD);
DWORD GetFontLanguageInfo(HDC);
DWORD SetMapperFlags(HDC,DWORD);
BOOL GetCharABCWidthsA(HDC,UINT,UINT,LPABC);
BOOL GetCharABCWidthsW(HDC,UINT,UINT,LPABC);
BOOL GetCharABCWidthsFloatA(HDC,UINT,UINT,LPABCFLOAT);
BOOL GetCharABCWidthsFloatW(HDC,UINT,UINT,LPABCFLOAT);
BOOL GetCharWidth32A(HDC,UINT,UINT,LPINT);
BOOL GetCharWidth32W(HDC,UINT,UINT,LPINT);
BOOL GetCharWidthFloatA(HDC,UINT,UINT,FLOAT*);
BOOL GetCharWidthFloatW(HDC,UINT,UINT,FLOAT*);
DWORD GetGlyphOutlineA(HDC,UINT,UINT,LPGLYPHMETRICS,DWORD,LPVOID,const MAT2*);
DWORD GetGlyphOutlineW(HDC,UINT,UINT,LPGLYPHMETRICS,DWORD,LPVOID,const MAT2*);
DWORD GetGlyphIndicesA(HDC,LPCSTR,int,WORD*,DWORD);
DWORD GetGlyphIndicesW(HDC,LPCWSTR,int,WORD*,DWORD);
BOOL GetTextExtentExPointA(HDC,LPCSTR,int,int,LPINT,LPINT,LPSIZE);
BOOL GetTextExtentExPointW(HDC,LPCWSTR,int,int,LPINT,LPINT,LPSIZE);
int AddFontResourceA(LPCSTR);
int AddFontResourceW(LPCWSTR);
BOOL RemoveFontResourceA(LPCSTR);
BOOL RemoveFontResourceW(LPCWSTR);
int AddFontResourceExA(LPCSTR,DWORD,PVOID);
int AddFontResourceExW(LPCWSTR,DWORD,PVOID);
BOOL RemoveFontResourceExA(LPCSTR,DWORD,PVOID);
BOOL RemoveFontResourceExW(LPCWSTR,DWORD,PVOID);
int StartPage(HDC);
int EndPage(HDC);
int EndDoc(HDC);
int AbortDoc(HDC);
int SetAbortProc(HDC,ABORTPROC);
#ifdef UNICODE
#define GetCharABCWidths GetCharABCWidthsW
#define GetCharABCWidthsFloat GetCharABCWidthsFloatW
#define GetCharWidth32 GetCharWidth32W
#define GetCharWidthFloat GetCharWidthFloatW
#define GetGlyphOutline GetGlyphOutlineW
#define GetGlyphIndices GetGlyphIndicesW
#define GetTextExtentExPoint GetTextExtentExPointW
#define AddFontResource AddFontResourceW
#define RemoveFontResource RemoveFontResourceW
#define AddFontResourceEx AddFontResourceExW
#define RemoveFontResourceEx RemoveFontResourceExW
#else
#define GetCharABCWidths GetCharABCWidthsA
#define GetCharABCWidthsFloat GetCharABCWidthsFloatA
#define GetCharWidth32 GetCharWidth32A
#define GetCharWidthFloat GetCharWidthFloatA
#define GetGlyphOutline GetGlyphOutlineA
#define GetGlyphIndices GetGlyphIndicesA
#define GetTextExtentExPoint GetTextExtentExPointA
#define AddFontResource AddFontResourceA
#define RemoveFontResource RemoveFontResourceA
#define AddFontResourceEx AddFontResourceExA
#define RemoveFontResourceEx RemoveFontResourceExA
#endif
#define GM_COMPATIBLE 1
#define GM_ADVANCED 2
#define MWT_IDENTITY 1
#define MWT_LEFTMULTIPLY 2
#define MWT_RIGHTMULTIPLY 3
#define AD_COUNTERCLOCKWISE 1
#define AD_CLOCKWISE 2
#define ALTERNATE 1
#define WINDING 2
#define FLOODFILLBORDER 0
#define FLOODFILLSURFACE 1
#define PC_RESERVED 1
#define PC_EXPLICIT 2
#define PC_NOCOLLAPSE 4
#define GGO_METRICS 0
#define GGO_BITMAP 1
#define GGO_NATIVE 2
#define GGO_BEZIER 3
#define GGO_GRAY2_BITMAP 4
#define GGO_GRAY4_BITMAP 5
#define GGO_GRAY8_BITMAP 6
#define GGO_GLYPH_INDEX 128
#define GGO_UNHINTED 256
#define PT_CLOSEFIGURE 1
#define PT_LINETO 2
#define PT_BEZIERTO 4
#define PT_MOVETO 6


#define CCHDEVICENAME 32
#define CCHFORMNAME 32
typedef struct tagRGBTRIPLE { BYTE rgbtBlue,rgbtGreen,rgbtRed; } RGBTRIPLE,*PRGBTRIPLE,*LPRGBTRIPLE;
#pragma pack(push,2)
typedef struct tagBITMAPFILEHEADER { WORD bfType; DWORD bfSize; WORD bfReserved1,bfReserved2; DWORD bfOffBits; } BITMAPFILEHEADER,*PBITMAPFILEHEADER,*LPBITMAPFILEHEADER;
#pragma pack(pop)
typedef struct tagBITMAPCOREHEADER { DWORD bcSize; WORD bcWidth,bcHeight,bcPlanes,bcBitCount; } BITMAPCOREHEADER,*LPBITMAPCOREHEADER,*PBITMAPCOREHEADER;
typedef struct tagBITMAPCOREINFO { BITMAPCOREHEADER bmciHeader; RGBTRIPLE bmciColors[1]; } BITMAPCOREINFO,*LPBITMAPCOREINFO,*PBITMAPCOREINFO;
typedef struct tagDIBSECTION {
 BITMAP dsBm; BITMAPINFOHEADER dsBmih; DWORD dsBitfields[3]; HANDLE dshSection; DWORD dsOffset;
} DIBSECTION,*LPDIBSECTION,*PDIBSECTION;
typedef LONG FXPT2DOT30;
typedef struct tagCIEXYZ { FXPT2DOT30 ciexyzX,ciexyzY,ciexyzZ; } CIEXYZ,*LPCIEXYZ;
typedef struct tagCIEXYZTRIPLE { CIEXYZ ciexyzRed,ciexyzGreen,ciexyzBlue; } CIEXYZTRIPLE,*LPCIEXYZTRIPLE;
typedef struct tagBITMAPV4HEADER {
 DWORD bV4Size; LONG bV4Width,bV4Height; WORD bV4Planes,bV4BitCount;
 DWORD bV4V4Compression,bV4SizeImage; LONG bV4XPelsPerMeter,bV4YPelsPerMeter;
 DWORD bV4ClrUsed,bV4ClrImportant,bV4RedMask,bV4GreenMask,bV4BlueMask,bV4AlphaMask,bV4CSType;
 CIEXYZTRIPLE bV4Endpoints; DWORD bV4GammaRed,bV4GammaGreen,bV4GammaBlue;
} BITMAPV4HEADER,*LPBITMAPV4HEADER,*PBITMAPV4HEADER;
typedef struct tagBITMAPV5HEADER {
 DWORD bV5Size; LONG bV5Width,bV5Height; WORD bV5Planes,bV5BitCount;
 DWORD bV5Compression,bV5SizeImage; LONG bV5XPelsPerMeter,bV5YPelsPerMeter;
 DWORD bV5ClrUsed,bV5ClrImportant,bV5RedMask,bV5GreenMask,bV5BlueMask,bV5AlphaMask,bV5CSType;
 CIEXYZTRIPLE bV5Endpoints; DWORD bV5GammaRed,bV5GammaGreen,bV5GammaBlue;
 DWORD bV5Intent,bV5ProfileData,bV5ProfileSize,bV5Reserved;
} BITMAPV5HEADER,*LPBITMAPV5HEADER,*PBITMAPV5HEADER;
typedef struct _RGNDATAHEADER { DWORD dwSize,iType,nCount,nRgnSize; RECT rcBound; } RGNDATAHEADER,*PRGNDATAHEADER;
typedef struct _RGNDATA { RGNDATAHEADER rdh; char Buffer[1]; } RGNDATA,*PRGNDATA,*LPRGNDATA;
typedef struct tagEXTLOGPEN { DWORD elpPenStyle,elpWidth; UINT elpBrushStyle; COLORREF elpColor; ULONG_PTR elpHatch; DWORD elpNumEntries,elpStyleEntry[1]; } EXTLOGPEN,*PEXTLOGPEN,*LPEXTLOGPEN;
typedef struct tagKERNINGPAIR { WORD wFirst,wSecond; int iKernAmount; } KERNINGPAIR,*LPKERNINGPAIR;
typedef struct tagFONTSIGNATURE { DWORD fsUsb[4],fsCsb[2]; } FONTSIGNATURE,*PFONTSIGNATURE,*LPFONTSIGNATURE;
typedef struct tagCHARSETINFO { UINT ciCharset,ciACP; FONTSIGNATURE fs; } CHARSETINFO,*PCHARSETINFO,*LPCHARSETINFO;
typedef struct tagWCRANGE { WCHAR wcLow; USHORT cGlyphs; } WCRANGE,*PWCRANGE,*LPWCRANGE;
typedef struct tagGLYPHSET { DWORD cbThis,flAccel,cGlyphsSupported,cRanges; WCRANGE ranges[1]; } GLYPHSET,*PGLYPHSET,*LPGLYPHSET;
typedef struct tagPOINTFX { FIXED x,y; } POINTFX,*LPPOINTFX;
typedef struct tagTTPOLYCURVE { WORD wType,cpfx; POINTFX apfx[1]; } TTPOLYCURVE,*LPTTPOLYCURVE;
typedef struct tagTTPOLYGONHEADER { DWORD cb,dwType; POINTFX pfxStart; } TTPOLYGONHEADER,*LPTTPOLYGONHEADER;
typedef struct tagRASTERIZER_STATUS { short nSize,wFlags,nLanguageID; } RASTERIZER_STATUS,*LPRASTERIZER_STATUS;
typedef USHORT COLOR16;
typedef struct _TRIVERTEX { LONG x,y; COLOR16 Red,Green,Blue,Alpha; } TRIVERTEX,*PTRIVERTEX,*LPTRIVERTEX;
typedef struct _GRADIENT_RECT { ULONG UpperLeft,LowerRight; } GRADIENT_RECT,*PGRADIENT_RECT,*LPGRADIENT_RECT;
typedef struct _GRADIENT_TRIANGLE { ULONG Vertex1,Vertex2,Vertex3; } GRADIENT_TRIANGLE,*PGRADIENT_TRIANGLE,*LPGRADIENT_TRIANGLE;
typedef struct tagCOLORADJUSTMENT {
 WORD caSize,caFlags,caIlluminantIndex,caRedGamma,caGreenGamma,caBlueGamma,caReferenceBlack,caReferenceWhite;
 SHORT caContrast,caBrightness,caColorfulness,caRedGreenTint;
} COLORADJUSTMENT,*PCOLORADJUSTMENT,*LPCOLORADJUSTMENT;
typedef struct tagPIXELFORMATDESCRIPTOR {
 WORD nSize,nVersion; DWORD dwFlags;
 BYTE iPixelType,cColorBits,cRedBits,cRedShift,cGreenBits,cGreenShift,cBlueBits,cBlueShift,cAlphaBits,cAlphaShift;
 BYTE cAccumBits,cAccumRedBits,cAccumGreenBits,cAccumBlueBits,cAccumAlphaBits,cDepthBits,cStencilBits,cAuxBuffers,iLayerType,bReserved;
 DWORD dwLayerMask,dwVisibleMask,dwDamageMask;
} PIXELFORMATDESCRIPTOR,*PPIXELFORMATDESCRIPTOR,*LPPIXELFORMATDESCRIPTOR;
typedef void (*LINEDDAPROC)(int,int,LPARAM);
typedef int (*GOBJENUMPROC)(LPVOID,LPARAM);

typedef struct _devicemodeA {
 BYTE dmDeviceName[CCHDEVICENAME]; WORD dmSpecVersion,dmDriverVersion,dmSize,dmDriverExtra; DWORD dmFields;
 union {
  struct { short dmOrientation,dmPaperSize,dmPaperLength,dmPaperWidth,dmScale,dmCopies,dmDefaultSource,dmPrintQuality; };
  struct { POINTL dmPosition; DWORD dmDisplayOrientation,dmDisplayFixedOutput; };
 };
 short dmColor,dmDuplex,dmYResolution,dmTTOption,dmCollate; BYTE dmFormName[CCHFORMNAME];
 WORD dmLogPixels; DWORD dmBitsPerPel,dmPelsWidth,dmPelsHeight; union { DWORD dmDisplayFlags,dmNup; };
 DWORD dmDisplayFrequency,dmICMMethod,dmICMIntent,dmMediaType,dmDitherType,dmReserved1,dmReserved2,dmPanningWidth,dmPanningHeight;
} DEVMODEA,*PDEVMODEA,*LPDEVMODEA;
typedef struct _DISPLAY_DEVICEA { DWORD cb; CHAR DeviceName[32],DeviceString[128]; DWORD StateFlags; CHAR DeviceID[128],DeviceKey[128]; } DISPLAY_DEVICEA,*PDISPLAY_DEVICEA,*LPDISPLAY_DEVICEA;
typedef struct _DOCINFOA { int cbSize; LPCSTR lpszDocName,lpszOutput,lpszDatatype; DWORD fwType; } DOCINFOA,*LPDOCINFOA;
typedef struct tagPOLYTEXTA { int x,y; UINT n; LPCSTR lpstr; UINT uiFlags; RECT rcl; int *pdx; } POLYTEXTA,*PPOLYTEXTA,*LPPOLYTEXTA;
typedef struct tagENUMLOGFONTA { LOGFONTA elfLogFont; BYTE elfFullName[64],elfStyle[32]; } ENUMLOGFONTA,*LPENUMLOGFONTA;
typedef struct tagENUMLOGFONTEXA { LOGFONTA elfLogFont; BYTE elfFullName[64],elfStyle[32],elfScript[32]; } ENUMLOGFONTEXA,*LPENUMLOGFONTEXA;
typedef int (*FONTENUMPROCA)(const LOGFONTA*,const TEXTMETRICA*,DWORD,LPARAM);
typedef int (*ICMENUMPROCA)(LPSTR,LPARAM);


typedef struct _devicemodeW {
 WCHAR dmDeviceName[CCHDEVICENAME]; WORD dmSpecVersion,dmDriverVersion,dmSize,dmDriverExtra; DWORD dmFields;
 union {
  struct { short dmOrientation,dmPaperSize,dmPaperLength,dmPaperWidth,dmScale,dmCopies,dmDefaultSource,dmPrintQuality; };
  struct { POINTL dmPosition; DWORD dmDisplayOrientation,dmDisplayFixedOutput; };
 };
 short dmColor,dmDuplex,dmYResolution,dmTTOption,dmCollate; WCHAR dmFormName[CCHFORMNAME];
 WORD dmLogPixels; DWORD dmBitsPerPel,dmPelsWidth,dmPelsHeight; union { DWORD dmDisplayFlags,dmNup; };
 DWORD dmDisplayFrequency,dmICMMethod,dmICMIntent,dmMediaType,dmDitherType,dmReserved1,dmReserved2,dmPanningWidth,dmPanningHeight;
} DEVMODEW,*PDEVMODEW,*LPDEVMODEW;
typedef struct _DISPLAY_DEVICEW { DWORD cb; WCHAR DeviceName[32],DeviceString[128]; DWORD StateFlags; WCHAR DeviceID[128],DeviceKey[128]; } DISPLAY_DEVICEW,*PDISPLAY_DEVICEW,*LPDISPLAY_DEVICEW;
typedef struct _DOCINFOW { int cbSize; LPCWSTR lpszDocName,lpszOutput,lpszDatatype; DWORD fwType; } DOCINFOW,*LPDOCINFOW;
typedef struct tagPOLYTEXTW { int x,y; UINT n; LPCWSTR lpstr; UINT uiFlags; RECT rcl; int *pdx; } POLYTEXTW,*PPOLYTEXTW,*LPPOLYTEXTW;
typedef struct tagENUMLOGFONTW { LOGFONTW elfLogFont; WCHAR elfFullName[64],elfStyle[32]; } ENUMLOGFONTW,*LPENUMLOGFONTW;
typedef struct tagENUMLOGFONTEXW { LOGFONTW elfLogFont; WCHAR elfFullName[64],elfStyle[32],elfScript[32]; } ENUMLOGFONTEXW,*LPENUMLOGFONTEXW;
typedef int (*FONTENUMPROCW)(const LOGFONTW*,const TEXTMETRICW*,DWORD,LPARAM);
typedef int (*ICMENUMPROCW)(LPWSTR,LPARAM);

#ifdef UNICODE
typedef DEVMODEW DEVMODE;
typedef PDEVMODEW PDEVMODE;
typedef LPDEVMODEW LPDEVMODE;
typedef DISPLAY_DEVICEW DISPLAY_DEVICE;
typedef PDISPLAY_DEVICEW PDISPLAY_DEVICE;
typedef LPDISPLAY_DEVICEW LPDISPLAY_DEVICE;
typedef DOCINFOW DOCINFO;
typedef LPDOCINFOW LPDOCINFO;
typedef POLYTEXTW POLYTEXT;
typedef PPOLYTEXTW PPOLYTEXT;
typedef LPPOLYTEXTW LPPOLYTEXT;
typedef ENUMLOGFONTW ENUMLOGFONT;
typedef LPENUMLOGFONTW LPENUMLOGFONT;
typedef ENUMLOGFONTEXW ENUMLOGFONTEX;
typedef LPENUMLOGFONTEXW LPENUMLOGFONTEX;
typedef FONTENUMPROCW FONTENUMPROC;
typedef ICMENUMPROCW ICMENUMPROC;
#else
typedef DEVMODEA DEVMODE;
typedef PDEVMODEA PDEVMODE;
typedef LPDEVMODEA LPDEVMODE;
typedef DISPLAY_DEVICEA DISPLAY_DEVICE;
typedef PDISPLAY_DEVICEA PDISPLAY_DEVICE;
typedef LPDISPLAY_DEVICEA LPDISPLAY_DEVICE;
typedef DOCINFOA DOCINFO;
typedef LPDOCINFOA LPDOCINFO;
typedef POLYTEXTA POLYTEXT;
typedef PPOLYTEXTA PPOLYTEXT;
typedef LPPOLYTEXTA LPPOLYTEXT;
typedef ENUMLOGFONTA ENUMLOGFONT;
typedef LPENUMLOGFONTA LPENUMLOGFONT;
typedef ENUMLOGFONTEXA ENUMLOGFONTEX;
typedef LPENUMLOGFONTEXA LPENUMLOGFONTEX;
typedef FONTENUMPROCA FONTENUMPROC;
typedef ICMENUMPROCA ICMENUMPROC;
#endif

HDC CreateDCA(LPCSTR,LPCSTR,LPCSTR,const DEVMODEA*);
HDC CreateDCW(LPCWSTR,LPCWSTR,LPCWSTR,const DEVMODEW*);
HDC CreateICA(LPCSTR,LPCSTR,LPCSTR,const DEVMODEA*);
HDC CreateICW(LPCWSTR,LPCWSTR,LPCWSTR,const DEVMODEW*);
HDC ResetDCA(HDC,const DEVMODEA*);
HDC ResetDCW(HDC,const DEVMODEW*);
BOOL CancelDC(HDC);
int StartDocA(HDC,const DOCINFOA*);
int StartDocW(HDC,const DOCINFOW*);
BOOL DPtoLP(HDC,LPPOINT,int);
BOOL LPtoDP(HDC,LPPOINT,int);
BOOL LineDDA(int,int,int,int,LINEDDAPROC,LPARAM);
int OffsetRgn(HRGN,int,int);
DWORD GetRegionData(HRGN,DWORD,LPRGNDATA);
HRGN ExtCreateRegion(const XFORM*,DWORD,const RGNDATA*);
HPEN ExtCreatePen(DWORD,DWORD,const LOGBRUSH*,DWORD,const DWORD*);
BOOL UnrealizeObject(HGDIOBJ);
int EnumObjects(HDC,int,GOBJENUMPROC,LPARAM);
HBITMAP CreateBitmapIndirect(const BITMAP*);
HBITMAP CreateDIBitmap(HDC,const BITMAPINFOHEADER*,DWORD,const void*,const BITMAPINFO*,UINT);
HBITMAP CreateDiscardableBitmap(HDC,int,int);
HBRUSH CreateDIBPatternBrush(HGLOBAL,UINT);
HBRUSH CreateDIBPatternBrushPt(const void*,UINT);
int SetDIBitsToDevice(HDC,int,int,DWORD,DWORD,int,int,UINT,UINT,const void*,const BITMAPINFO*,UINT);
int StretchDIBits(HDC,int,int,int,int,int,int,int,int,const void*,const BITMAPINFO*,UINT,DWORD);
BOOL MaskBlt(HDC,int,int,int,int,HDC,int,int,HBITMAP,int,int,DWORD);
BOOL PlgBlt(HDC,const POINT*,HDC,int,int,int,int,HBITMAP,int,int);
BOOL GdiGradientFill(HDC,PTRIVERTEX,ULONG,PVOID,ULONG,ULONG);
BOOL GdiTransparentBlt(HDC,int,int,int,int,HDC,int,int,int,int,UINT);
BOOL GdiAlphaBlend(HDC,int,int,int,int,HDC,int,int,int,int,BLENDFUNCTION);
BOOL GetColorAdjustment(HDC,LPCOLORADJUSTMENT);
BOOL SetColorAdjustment(HDC,const COLORADJUSTMENT*);
BOOL GetDeviceGammaRamp(HDC,LPVOID);
BOOL SetDeviceGammaRamp(HDC,LPVOID);
int SetICMMode(HDC,int);
BOOL GetICMProfileA(HDC,LPDWORD,LPSTR);
BOOL GetICMProfileW(HDC,LPDWORD,LPWSTR);
BOOL SetICMProfileA(HDC,LPSTR);
BOOL SetICMProfileW(HDC,LPWSTR);
int EnumICMProfilesA(HDC,ICMENUMPROCA,LPARAM);
int EnumICMProfilesW(HDC,ICMENUMPROCW,LPARAM);
int ChoosePixelFormat(HDC,const PIXELFORMATDESCRIPTOR*);
int DescribePixelFormat(HDC,int,UINT,LPPIXELFORMATDESCRIPTOR);
int GetPixelFormat(HDC);
BOOL SetPixelFormat(HDC,int,const PIXELFORMATDESCRIPTOR*);
BOOL SwapBuffers(HDC);
int EnumFontFamiliesA(HDC,LPCSTR,FONTENUMPROCA,LPARAM);
int EnumFontFamiliesW(HDC,LPCWSTR,FONTENUMPROCW,LPARAM);
int EnumFontFamiliesExA(HDC,LPLOGFONTA,FONTENUMPROCA,LPARAM,DWORD);
int EnumFontFamiliesExW(HDC,LPLOGFONTW,FONTENUMPROCW,LPARAM,DWORD);
int EnumFontsA(HDC,LPCSTR,FONTENUMPROCA,LPARAM);
int EnumFontsW(HDC,LPCWSTR,FONTENUMPROCW,LPARAM);
BOOL ExtTextOutA(HDC,int,int,UINT,const RECT*,LPCSTR,UINT,const INT*);
BOOL ExtTextOutW(HDC,int,int,UINT,const RECT*,LPCWSTR,UINT,const INT*);
BOOL PolyTextOutA(HDC,const POLYTEXTA*,int);
BOOL PolyTextOutW(HDC,const POLYTEXTW*,int);
DWORD GetKerningPairsA(HDC,DWORD,LPKERNINGPAIR);
DWORD GetKerningPairsW(HDC,DWORD,LPKERNINGPAIR);
BOOL GetCharWidthA(HDC,UINT,UINT,LPINT);
BOOL GetCharWidthW(HDC,UINT,UINT,LPINT);
BOOL GetCharWidthI(HDC,UINT,UINT,LPWORD,LPINT);
BOOL GetCharABCWidthsI(HDC,UINT,UINT,LPWORD,LPABC);
BOOL GetTextExtentPointA(HDC,LPCSTR,int,LPSIZE);
BOOL GetTextExtentPointW(HDC,LPCWSTR,int,LPSIZE);
BOOL GetTextExtentPointI(HDC,LPWORD,int,LPSIZE);
BOOL GetTextExtentExPointI(HDC,LPWORD,int,int,LPINT,LPINT,LPSIZE);
int GetTextCharsetInfo(HDC,LPFONTSIGNATURE,DWORD);
BOOL TranslateCharsetInfo(DWORD*,LPCHARSETINFO,DWORD);
DWORD GetFontUnicodeRanges(HDC,LPGLYPHSET);
BOOL GetRasterizerCaps(LPRASTERIZER_STATUS,UINT);
HANDLE AddFontMemResourceEx(PVOID,DWORD,PVOID,DWORD*);
BOOL RemoveFontMemResourceEx(HANDLE);
BOOL CreateScalableFontResourceA(DWORD,LPCSTR,LPCSTR,LPCSTR);
BOOL CreateScalableFontResourceW(DWORD,LPCWSTR,LPCWSTR,LPCWSTR);
int Escape(HDC,int,int,LPCSTR,LPVOID);
int ExtEscape(HDC,int,int,LPCSTR,int,LPSTR);
int DrawEscape(HDC,int,int,LPCSTR);
#ifdef UNICODE
#define CreateDC CreateDCW
#define CreateIC CreateICW
#define ResetDC ResetDCW
#define StartDoc StartDocW
#define GetICMProfile GetICMProfileW
#define SetICMProfile SetICMProfileW
#define EnumICMProfiles EnumICMProfilesW
#define EnumFontFamilies EnumFontFamiliesW
#define EnumFontFamiliesEx EnumFontFamiliesExW
#define EnumFonts EnumFontsW
#define ExtTextOut ExtTextOutW
#define PolyTextOut PolyTextOutW
#define GetKerningPairs GetKerningPairsW
#define GetCharWidth GetCharWidthW
#define GetTextExtentPoint GetTextExtentPointW
#define CreateScalableFontResource CreateScalableFontResourceW
#else
#define CreateDC CreateDCA
#define CreateIC CreateICA
#define ResetDC ResetDCA
#define StartDoc StartDocA
#define GetICMProfile GetICMProfileA
#define SetICMProfile SetICMProfileA
#define EnumICMProfiles EnumICMProfilesA
#define EnumFontFamilies EnumFontFamiliesA
#define EnumFontFamiliesEx EnumFontFamiliesExA
#define EnumFonts EnumFontsA
#define ExtTextOut ExtTextOutA
#define PolyTextOut PolyTextOutA
#define GetKerningPairs GetKerningPairsA
#define GetCharWidth GetCharWidthA
#define GetTextExtentPoint GetTextExtentPointA
#define CreateScalableFontResource CreateScalableFontResourceA
#endif
#define LF_FULLFACESIZE 64
#define GRADIENT_FILL_RECT_H 0
#define GRADIENT_FILL_RECT_V 1
#define GRADIENT_FILL_TRIANGLE 2
#define PFD_TYPE_RGBA 0
#define PFD_TYPE_COLORINDEX 1
#define PFD_MAIN_PLANE 0
#define PFD_DOUBLEBUFFER 1
#define PFD_STEREO 2
#define PFD_DRAW_TO_WINDOW 4
#define PFD_DRAW_TO_BITMAP 8
#define PFD_SUPPORT_GDI 16
#define PFD_SUPPORT_OPENGL 32
#define PFD_GENERIC_FORMAT 64
#define PFD_NEED_PALETTE 128
#define PFD_SWAP_EXCHANGE 512
#define PFD_SWAP_COPY 1024
#define DM_POSITION 32
#define DM_DISPLAYORIENTATION 128
#define DM_BITSPERPEL 0x40000
#define DM_PELSWIDTH 0x80000
#define DM_PELSHEIGHT 0x100000
#define DM_DISPLAYFLAGS 0x200000
#define DM_DISPLAYFREQUENCY 0x400000
#define DISPLAY_DEVICE_ATTACHED_TO_DESKTOP 1
#define DISPLAY_DEVICE_PRIMARY_DEVICE 4
#define DISPLAY_DEVICE_MIRRORING_DRIVER 8
#define DISPLAY_DEVICE_ACTIVE 1
#define ETO_OPAQUE 2
#define ETO_CLIPPED 4
#define ETO_GLYPH_INDEX 16
#define ETO_RTLREADING 128
#define ETO_PDY 8192
#define CBM_INIT 4
#define RDH_RECTANGLES 1
#define PS_GEOMETRIC 0x10000
#define PS_COSMETIC 0
#define PS_USERSTYLE 7
#define PS_ENDCAP_FLAT 512
#define PS_JOIN_MITER 8192
#define TT_POLYGON_TYPE 24
#define TT_PRIM_LINE 1
#define TT_PRIM_QSPLINE 2
#define TT_PRIM_CSPLINE 3
#define NULLREGION 1
#define SIMPLEREGION 2
#define COMPLEXREGION 3
