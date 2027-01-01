#pragma once
#include <_wcc_win.h>
#include <unknwn.h>
#include <winuser.h>
typedef struct IDWriteFactory IDWriteFactory;
typedef struct IDWriteFontCollection IDWriteFontCollection;
typedef struct IDWriteFontCollectionLoader IDWriteFontCollectionLoader;
typedef struct IDWriteFontFile IDWriteFontFile;
typedef struct IDWriteFontFileLoader IDWriteFontFileLoader;
typedef struct IDWriteFontFace IDWriteFontFace;
typedef struct IDWriteRenderingParams IDWriteRenderingParams;
typedef struct IDWriteTextFormat IDWriteTextFormat;
typedef struct IDWriteTypography IDWriteTypography;
typedef struct IDWriteGdiInterop IDWriteGdiInterop;
typedef struct IDWriteTextLayout IDWriteTextLayout;
typedef struct IDWriteInlineObject IDWriteInlineObject;
typedef struct IDWriteTextAnalyzer IDWriteTextAnalyzer;
typedef struct IDWriteNumberSubstitution IDWriteNumberSubstitution;
typedef struct IDWriteGlyphRunAnalysis IDWriteGlyphRunAnalysis;
typedef struct IDWriteTextRenderer IDWriteTextRenderer;
typedef struct IDWriteFontFamily IDWriteFontFamily;
typedef struct IDWriteFont IDWriteFont;
typedef struct IDWriteFontList IDWriteFontList;
typedef struct IDWriteLocalizedStrings IDWriteLocalizedStrings;
typedef enum DWRITE_FACTORY_TYPE {
 DWRITE_FACTORY_TYPE_SHARED,
 DWRITE_FACTORY_TYPE_ISOLATED
} DWRITE_FACTORY_TYPE;
typedef enum DWRITE_FONT_WEIGHT {
 DWRITE_FONT_WEIGHT_THIN=100,
 DWRITE_FONT_WEIGHT_EXTRA_LIGHT=200,
 DWRITE_FONT_WEIGHT_ULTRA_LIGHT=200,
 DWRITE_FONT_WEIGHT_LIGHT=300,
 DWRITE_FONT_WEIGHT_SEMI_LIGHT=350,
 DWRITE_FONT_WEIGHT_NORMAL=400,
 DWRITE_FONT_WEIGHT_REGULAR=400,
 DWRITE_FONT_WEIGHT_MEDIUM=500,
 DWRITE_FONT_WEIGHT_DEMI_BOLD=600,
 DWRITE_FONT_WEIGHT_SEMI_BOLD=600,
 DWRITE_FONT_WEIGHT_BOLD=700,
 DWRITE_FONT_WEIGHT_EXTRA_BOLD=800,
 DWRITE_FONT_WEIGHT_ULTRA_BOLD=800,
 DWRITE_FONT_WEIGHT_BLACK=900,
 DWRITE_FONT_WEIGHT_HEAVY=900,
 DWRITE_FONT_WEIGHT_EXTRA_BLACK=950,
 DWRITE_FONT_WEIGHT_ULTRA_BLACK=950
} DWRITE_FONT_WEIGHT;
typedef enum DWRITE_FONT_STYLE {
 DWRITE_FONT_STYLE_NORMAL,
 DWRITE_FONT_STYLE_OBLIQUE,
 DWRITE_FONT_STYLE_ITALIC
} DWRITE_FONT_STYLE;
typedef enum DWRITE_FONT_STRETCH {
 DWRITE_FONT_STRETCH_UNDEFINED,
 DWRITE_FONT_STRETCH_ULTRA_CONDENSED,
 DWRITE_FONT_STRETCH_EXTRA_CONDENSED,
 DWRITE_FONT_STRETCH_CONDENSED,
 DWRITE_FONT_STRETCH_SEMI_CONDENSED,
 DWRITE_FONT_STRETCH_NORMAL,
 DWRITE_FONT_STRETCH_MEDIUM=5,
 DWRITE_FONT_STRETCH_SEMI_EXPANDED,
 DWRITE_FONT_STRETCH_EXPANDED,
 DWRITE_FONT_STRETCH_EXTRA_EXPANDED,
 DWRITE_FONT_STRETCH_ULTRA_EXPANDED
} DWRITE_FONT_STRETCH;
typedef enum DWRITE_TEXT_ALIGNMENT {
 DWRITE_TEXT_ALIGNMENT_LEADING,
 DWRITE_TEXT_ALIGNMENT_TRAILING,
 DWRITE_TEXT_ALIGNMENT_CENTER,
 DWRITE_TEXT_ALIGNMENT_JUSTIFIED
} DWRITE_TEXT_ALIGNMENT;
typedef enum DWRITE_PARAGRAPH_ALIGNMENT {
 DWRITE_PARAGRAPH_ALIGNMENT_NEAR,
 DWRITE_PARAGRAPH_ALIGNMENT_FAR,
 DWRITE_PARAGRAPH_ALIGNMENT_CENTER
} DWRITE_PARAGRAPH_ALIGNMENT;
typedef enum DWRITE_WORD_WRAPPING {
 DWRITE_WORD_WRAPPING_WRAP,
 DWRITE_WORD_WRAPPING_NO_WRAP,
 DWRITE_WORD_WRAPPING_EMERGENCY_BREAK,
 DWRITE_WORD_WRAPPING_WHOLE_WORD,
 DWRITE_WORD_WRAPPING_CHARACTER
} DWRITE_WORD_WRAPPING;
typedef enum DWRITE_READING_DIRECTION {
 DWRITE_READING_DIRECTION_LEFT_TO_RIGHT,
 DWRITE_READING_DIRECTION_RIGHT_TO_LEFT,
 DWRITE_READING_DIRECTION_TOP_TO_BOTTOM,
 DWRITE_READING_DIRECTION_BOTTOM_TO_TOP
} DWRITE_READING_DIRECTION;
typedef enum DWRITE_FLOW_DIRECTION {
 DWRITE_FLOW_DIRECTION_TOP_TO_BOTTOM,
 DWRITE_FLOW_DIRECTION_BOTTOM_TO_TOP,
 DWRITE_FLOW_DIRECTION_LEFT_TO_RIGHT,
 DWRITE_FLOW_DIRECTION_RIGHT_TO_LEFT
} DWRITE_FLOW_DIRECTION;
typedef enum DWRITE_TRIMMING_GRANULARITY {
 DWRITE_TRIMMING_GRANULARITY_NONE,
 DWRITE_TRIMMING_GRANULARITY_CHARACTER,
 DWRITE_TRIMMING_GRANULARITY_WORD
} DWRITE_TRIMMING_GRANULARITY;
typedef enum DWRITE_LINE_SPACING_METHOD {
 DWRITE_LINE_SPACING_METHOD_DEFAULT,
 DWRITE_LINE_SPACING_METHOD_UNIFORM,
 DWRITE_LINE_SPACING_METHOD_PROPORTIONAL
} DWRITE_LINE_SPACING_METHOD;
typedef enum DWRITE_FONT_FACE_TYPE {
 DWRITE_FONT_FACE_TYPE_CFF,
 DWRITE_FONT_FACE_TYPE_TRUETYPE,
 DWRITE_FONT_FACE_TYPE_OPENTYPE_COLLECTION,
 DWRITE_FONT_FACE_TYPE_TYPE1,
 DWRITE_FONT_FACE_TYPE_VECTOR,
 DWRITE_FONT_FACE_TYPE_BITMAP,
 DWRITE_FONT_FACE_TYPE_UNKNOWN,
 DWRITE_FONT_FACE_TYPE_RAW_CFF,
 DWRITE_FONT_FACE_TYPE_TRUETYPE_COLLECTION=2
} DWRITE_FONT_FACE_TYPE;
typedef enum DWRITE_FONT_SIMULATIONS {
 DWRITE_FONT_SIMULATIONS_NONE,
 DWRITE_FONT_SIMULATIONS_BOLD,
 DWRITE_FONT_SIMULATIONS_OBLIQUE
} DWRITE_FONT_SIMULATIONS;
typedef enum DWRITE_PIXEL_GEOMETRY {
 DWRITE_PIXEL_GEOMETRY_FLAT,
 DWRITE_PIXEL_GEOMETRY_RGB,
 DWRITE_PIXEL_GEOMETRY_BGR
} DWRITE_PIXEL_GEOMETRY;
typedef enum DWRITE_RENDERING_MODE {
 DWRITE_RENDERING_MODE_DEFAULT,
 DWRITE_RENDERING_MODE_ALIASED,
 DWRITE_RENDERING_MODE_GDI_CLASSIC,
 DWRITE_RENDERING_MODE_GDI_NATURAL,
 DWRITE_RENDERING_MODE_NATURAL,
 DWRITE_RENDERING_MODE_NATURAL_SYMMETRIC,
 DWRITE_RENDERING_MODE_OUTLINE
} DWRITE_RENDERING_MODE;
typedef enum DWRITE_MEASURING_MODE {
 DWRITE_MEASURING_MODE_NATURAL,
 DWRITE_MEASURING_MODE_GDI_CLASSIC,
 DWRITE_MEASURING_MODE_GDI_NATURAL
} DWRITE_MEASURING_MODE;
typedef enum DWRITE_NUMBER_SUBSTITUTION_METHOD {
 DWRITE_NUMBER_SUBSTITUTION_METHOD_FROM_CULTURE,
 DWRITE_NUMBER_SUBSTITUTION_METHOD_CONTEXTUAL,
 DWRITE_NUMBER_SUBSTITUTION_METHOD_NONE,
 DWRITE_NUMBER_SUBSTITUTION_METHOD_NATIONAL,
 DWRITE_NUMBER_SUBSTITUTION_METHOD_TRADITIONAL
} DWRITE_NUMBER_SUBSTITUTION_METHOD;

typedef struct DWRITE_MATRIX { FLOAT m11,m12,m21,m22,dx,dy; } DWRITE_MATRIX;
typedef struct DWRITE_TEXT_RANGE { UINT32 startPosition,length; } DWRITE_TEXT_RANGE;
typedef struct DWRITE_TRIMMING { DWRITE_TRIMMING_GRANULARITY granularity; UINT32 delimiter,delimiterCount; } DWRITE_TRIMMING;
typedef struct DWRITE_GLYPH_OFFSET { FLOAT advanceOffset,ascenderOffset; } DWRITE_GLYPH_OFFSET;
typedef struct DWRITE_GLYPH_RUN { IDWriteFontFace *fontFace; FLOAT fontEmSize; UINT32 glyphCount; const UINT16 *glyphIndices; const FLOAT *glyphAdvances; const DWRITE_GLYPH_OFFSET *glyphOffsets; BOOL isSideways; UINT32 bidiLevel; } DWRITE_GLYPH_RUN;
typedef struct DWRITE_GLYPH_RUN_DESCRIPTION { const WCHAR *localeName,*string; UINT32 stringLength; const UINT16 *clusterMap; UINT32 textPosition; } DWRITE_GLYPH_RUN_DESCRIPTION;
typedef struct DWRITE_TEXT_METRICS { FLOAT left,top,width,widthIncludingTrailingWhitespace,height,layoutWidth,layoutHeight; UINT32 maxBidiReorderingDepth,lineCount; } DWRITE_TEXT_METRICS;
typedef struct DWRITE_LINE_METRICS { UINT32 length,trailingWhitespaceLength,newlineLength; FLOAT height,baseline; BOOL isTrimmed; } DWRITE_LINE_METRICS;
typedef struct DWRITE_OVERHANG_METRICS { FLOAT left,top,right,bottom; } DWRITE_OVERHANG_METRICS;
typedef struct DWRITE_CLUSTER_METRICS { FLOAT width; UINT16 length; UINT16 canWrapLineAfter:1,isWhitespace:1,isNewline:1,isSoftHyphen:1,isRightToLeft:1,padding:11; } DWRITE_CLUSTER_METRICS;
typedef struct DWRITE_HIT_TEST_METRICS { UINT32 textPosition,length; FLOAT left,top,width,height; UINT32 bidiLevel; BOOL isText,isTrimmed; } DWRITE_HIT_TEST_METRICS;
typedef struct DWRITE_FONT_METRICS { UINT16 designUnitsPerEm,ascent,descent; INT16 lineGap; UINT16 capHeight,xHeight; INT16 underlinePosition; UINT16 underlineThickness; INT16 strikethroughPosition; UINT16 strikethroughThickness; } DWRITE_FONT_METRICS;
typedef struct IDWriteFactoryVtbl {
 HRESULT (*QueryInterface)(IDWriteFactory*, REFIID, void**);
 ULONG (*AddRef)(IDWriteFactory*);
 ULONG (*Release)(IDWriteFactory*);
 HRESULT (*GetSystemFontCollection)(IDWriteFactory*, IDWriteFontCollection**, BOOL);
 HRESULT (*CreateCustomFontCollection)(IDWriteFactory*, IDWriteFontCollectionLoader*, const void*, UINT32, IDWriteFontCollection**);
 HRESULT (*RegisterFontCollectionLoader)(IDWriteFactory*, IDWriteFontCollectionLoader*);
 HRESULT (*UnregisterFontCollectionLoader)(IDWriteFactory*, IDWriteFontCollectionLoader*);
 HRESULT (*CreateFontFileReference)(IDWriteFactory*, LPCWSTR, const FILETIME*, IDWriteFontFile**);
 HRESULT (*CreateCustomFontFileReference)(IDWriteFactory*, const void*, UINT32, IDWriteFontFileLoader*, IDWriteFontFile**);
 HRESULT (*CreateFontFace)(IDWriteFactory*, DWRITE_FONT_FACE_TYPE, UINT32, IDWriteFontFile*const*, UINT32, DWRITE_FONT_SIMULATIONS, IDWriteFontFace**);
 HRESULT (*CreateRenderingParams)(IDWriteFactory*, IDWriteRenderingParams**);
 HRESULT (*CreateMonitorRenderingParams)(IDWriteFactory*, HMONITOR, IDWriteRenderingParams**);
 HRESULT (*CreateCustomRenderingParams)(IDWriteFactory*, FLOAT, FLOAT, FLOAT, DWRITE_PIXEL_GEOMETRY, DWRITE_RENDERING_MODE, IDWriteRenderingParams**);
 HRESULT (*RegisterFontFileLoader)(IDWriteFactory*, IDWriteFontFileLoader*);
 HRESULT (*UnregisterFontFileLoader)(IDWriteFactory*, IDWriteFontFileLoader*);
 HRESULT (*CreateTextFormat)(IDWriteFactory*, LPCWSTR, IDWriteFontCollection*, DWRITE_FONT_WEIGHT, DWRITE_FONT_STYLE, DWRITE_FONT_STRETCH, FLOAT, LPCWSTR, IDWriteTextFormat**);
 HRESULT (*CreateTypography)(IDWriteFactory*, IDWriteTypography**);
 HRESULT (*GetGdiInterop)(IDWriteFactory*, IDWriteGdiInterop**);
 HRESULT (*CreateTextLayout)(IDWriteFactory*, LPCWSTR, UINT32, IDWriteTextFormat*, FLOAT, FLOAT, IDWriteTextLayout**);
 HRESULT (*CreateGdiCompatibleTextLayout)(IDWriteFactory*, LPCWSTR, UINT32, IDWriteTextFormat*, FLOAT, FLOAT, FLOAT, const DWRITE_MATRIX*, BOOL, IDWriteTextLayout**);
 HRESULT (*CreateEllipsisTrimmingSign)(IDWriteFactory*, IDWriteTextFormat*, IDWriteInlineObject**);
 HRESULT (*CreateTextAnalyzer)(IDWriteFactory*, IDWriteTextAnalyzer**);
 HRESULT (*CreateNumberSubstitution)(IDWriteFactory*, DWRITE_NUMBER_SUBSTITUTION_METHOD, LPCWSTR, BOOL, IDWriteNumberSubstitution**);
 HRESULT (*CreateGlyphRunAnalysis)(IDWriteFactory*, const DWRITE_GLYPH_RUN*, FLOAT, const DWRITE_MATRIX*, DWRITE_RENDERING_MODE, DWRITE_MEASURING_MODE, FLOAT, FLOAT, IDWriteGlyphRunAnalysis**);
} IDWriteFactoryVtbl;
struct IDWriteFactory { const IDWriteFactoryVtbl *lpVtbl; };
static const GUID IID_IDWriteFactory = {0xb859ee5a,0xd838,0x4b5b,{0xa2,0xe8,0x1a,0xdc,0x7d,0x93,0xdb,0x48}};
#ifdef COBJMACROS
#define IDWriteFactory_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteFactory_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteFactory_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteFactory_GetSystemFontCollection(This,a0,a1) ((This)->lpVtbl->GetSystemFontCollection((This),(a0),(a1)))
#define IDWriteFactory_CreateCustomFontCollection(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateCustomFontCollection((This),(a0),(a1),(a2),(a3)))
#define IDWriteFactory_RegisterFontCollectionLoader(This,a0) ((This)->lpVtbl->RegisterFontCollectionLoader((This),(a0)))
#define IDWriteFactory_UnregisterFontCollectionLoader(This,a0) ((This)->lpVtbl->UnregisterFontCollectionLoader((This),(a0)))
#define IDWriteFactory_CreateFontFileReference(This,a0,a1,a2) ((This)->lpVtbl->CreateFontFileReference((This),(a0),(a1),(a2)))
#define IDWriteFactory_CreateCustomFontFileReference(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateCustomFontFileReference((This),(a0),(a1),(a2),(a3)))
#define IDWriteFactory_CreateFontFace(This,a0,a1,a2,a3,a4,a5) ((This)->lpVtbl->CreateFontFace((This),(a0),(a1),(a2),(a3),(a4),(a5)))
#define IDWriteFactory_CreateRenderingParams(This,a0) ((This)->lpVtbl->CreateRenderingParams((This),(a0)))
#define IDWriteFactory_CreateMonitorRenderingParams(This,a0,a1) ((This)->lpVtbl->CreateMonitorRenderingParams((This),(a0),(a1)))
#define IDWriteFactory_CreateCustomRenderingParams(This,a0,a1,a2,a3,a4,a5) ((This)->lpVtbl->CreateCustomRenderingParams((This),(a0),(a1),(a2),(a3),(a4),(a5)))
#define IDWriteFactory_RegisterFontFileLoader(This,a0) ((This)->lpVtbl->RegisterFontFileLoader((This),(a0)))
#define IDWriteFactory_UnregisterFontFileLoader(This,a0) ((This)->lpVtbl->UnregisterFontFileLoader((This),(a0)))
#define IDWriteFactory_CreateTextFormat(This,a0,a1,a2,a3,a4,a5,a6,a7) ((This)->lpVtbl->CreateTextFormat((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7)))
#define IDWriteFactory_CreateTypography(This,a0) ((This)->lpVtbl->CreateTypography((This),(a0)))
#define IDWriteFactory_GetGdiInterop(This,a0) ((This)->lpVtbl->GetGdiInterop((This),(a0)))
#define IDWriteFactory_CreateTextLayout(This,a0,a1,a2,a3,a4,a5) ((This)->lpVtbl->CreateTextLayout((This),(a0),(a1),(a2),(a3),(a4),(a5)))
#define IDWriteFactory_CreateGdiCompatibleTextLayout(This,a0,a1,a2,a3,a4,a5,a6,a7,a8) ((This)->lpVtbl->CreateGdiCompatibleTextLayout((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7),(a8)))
#define IDWriteFactory_CreateEllipsisTrimmingSign(This,a0,a1) ((This)->lpVtbl->CreateEllipsisTrimmingSign((This),(a0),(a1)))
#define IDWriteFactory_CreateTextAnalyzer(This,a0) ((This)->lpVtbl->CreateTextAnalyzer((This),(a0)))
#define IDWriteFactory_CreateNumberSubstitution(This,a0,a1,a2,a3) ((This)->lpVtbl->CreateNumberSubstitution((This),(a0),(a1),(a2),(a3)))
#define IDWriteFactory_CreateGlyphRunAnalysis(This,a0,a1,a2,a3,a4,a5,a6,a7) ((This)->lpVtbl->CreateGlyphRunAnalysis((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6),(a7)))
#endif
typedef struct IDWriteTextFormatVtbl {
 HRESULT (*QueryInterface)(IDWriteTextFormat*, REFIID, void**);
 ULONG (*AddRef)(IDWriteTextFormat*);
 ULONG (*Release)(IDWriteTextFormat*);
 HRESULT (*SetTextAlignment)(IDWriteTextFormat*, DWRITE_TEXT_ALIGNMENT);
 HRESULT (*SetParagraphAlignment)(IDWriteTextFormat*, DWRITE_PARAGRAPH_ALIGNMENT);
 HRESULT (*SetWordWrapping)(IDWriteTextFormat*, DWRITE_WORD_WRAPPING);
 HRESULT (*SetReadingDirection)(IDWriteTextFormat*, DWRITE_READING_DIRECTION);
 HRESULT (*SetFlowDirection)(IDWriteTextFormat*, DWRITE_FLOW_DIRECTION);
 HRESULT (*SetIncrementalTabStop)(IDWriteTextFormat*, FLOAT);
 HRESULT (*SetTrimming)(IDWriteTextFormat*, const DWRITE_TRIMMING*, IDWriteInlineObject*);
 HRESULT (*SetLineSpacing)(IDWriteTextFormat*, DWRITE_LINE_SPACING_METHOD, FLOAT, FLOAT);
 DWRITE_TEXT_ALIGNMENT (*GetTextAlignment)(IDWriteTextFormat*);
 DWRITE_PARAGRAPH_ALIGNMENT (*GetParagraphAlignment)(IDWriteTextFormat*);
 DWRITE_WORD_WRAPPING (*GetWordWrapping)(IDWriteTextFormat*);
 DWRITE_READING_DIRECTION (*GetReadingDirection)(IDWriteTextFormat*);
 DWRITE_FLOW_DIRECTION (*GetFlowDirection)(IDWriteTextFormat*);
 FLOAT (*GetIncrementalTabStop)(IDWriteTextFormat*);
 HRESULT (*GetTrimming)(IDWriteTextFormat*, DWRITE_TRIMMING*, IDWriteInlineObject**);
 HRESULT (*GetLineSpacing)(IDWriteTextFormat*, DWRITE_LINE_SPACING_METHOD*, FLOAT*, FLOAT*);
 HRESULT (*GetFontCollection)(IDWriteTextFormat*, IDWriteFontCollection**);
 UINT32 (*GetFontFamilyNameLength)(IDWriteTextFormat*);
 HRESULT (*GetFontFamilyName)(IDWriteTextFormat*, LPWSTR, UINT32);
 DWRITE_FONT_WEIGHT (*GetFontWeight)(IDWriteTextFormat*);
 DWRITE_FONT_STYLE (*GetFontStyle)(IDWriteTextFormat*);
 DWRITE_FONT_STRETCH (*GetFontStretch)(IDWriteTextFormat*);
 FLOAT (*GetFontSize)(IDWriteTextFormat*);
 UINT32 (*GetLocaleNameLength)(IDWriteTextFormat*);
 HRESULT (*GetLocaleName)(IDWriteTextFormat*, LPWSTR, UINT32);
} IDWriteTextFormatVtbl;
struct IDWriteTextFormat { const IDWriteTextFormatVtbl *lpVtbl; };
static const GUID IID_IDWriteTextFormat = {0x9c906818,0x31d7,0x4fd3,{0xa1,0x51,0x7c,0x5e,0x22,0x5d,0xb5,0x5a}};
#ifdef COBJMACROS
#define IDWriteTextFormat_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteTextFormat_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteTextFormat_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteTextFormat_SetTextAlignment(This,a0) ((This)->lpVtbl->SetTextAlignment((This),(a0)))
#define IDWriteTextFormat_SetParagraphAlignment(This,a0) ((This)->lpVtbl->SetParagraphAlignment((This),(a0)))
#define IDWriteTextFormat_SetWordWrapping(This,a0) ((This)->lpVtbl->SetWordWrapping((This),(a0)))
#define IDWriteTextFormat_SetReadingDirection(This,a0) ((This)->lpVtbl->SetReadingDirection((This),(a0)))
#define IDWriteTextFormat_SetFlowDirection(This,a0) ((This)->lpVtbl->SetFlowDirection((This),(a0)))
#define IDWriteTextFormat_SetIncrementalTabStop(This,a0) ((This)->lpVtbl->SetIncrementalTabStop((This),(a0)))
#define IDWriteTextFormat_SetTrimming(This,a0,a1) ((This)->lpVtbl->SetTrimming((This),(a0),(a1)))
#define IDWriteTextFormat_SetLineSpacing(This,a0,a1,a2) ((This)->lpVtbl->SetLineSpacing((This),(a0),(a1),(a2)))
#define IDWriteTextFormat_GetTextAlignment(This) ((This)->lpVtbl->GetTextAlignment((This)))
#define IDWriteTextFormat_GetParagraphAlignment(This) ((This)->lpVtbl->GetParagraphAlignment((This)))
#define IDWriteTextFormat_GetWordWrapping(This) ((This)->lpVtbl->GetWordWrapping((This)))
#define IDWriteTextFormat_GetReadingDirection(This) ((This)->lpVtbl->GetReadingDirection((This)))
#define IDWriteTextFormat_GetFlowDirection(This) ((This)->lpVtbl->GetFlowDirection((This)))
#define IDWriteTextFormat_GetIncrementalTabStop(This) ((This)->lpVtbl->GetIncrementalTabStop((This)))
#define IDWriteTextFormat_GetTrimming(This,a0,a1) ((This)->lpVtbl->GetTrimming((This),(a0),(a1)))
#define IDWriteTextFormat_GetLineSpacing(This,a0,a1,a2) ((This)->lpVtbl->GetLineSpacing((This),(a0),(a1),(a2)))
#define IDWriteTextFormat_GetFontCollection(This,a0) ((This)->lpVtbl->GetFontCollection((This),(a0)))
#define IDWriteTextFormat_GetFontFamilyNameLength(This) ((This)->lpVtbl->GetFontFamilyNameLength((This)))
#define IDWriteTextFormat_GetFontFamilyName(This,a0,a1) ((This)->lpVtbl->GetFontFamilyName((This),(a0),(a1)))
#define IDWriteTextFormat_GetFontWeight(This) ((This)->lpVtbl->GetFontWeight((This)))
#define IDWriteTextFormat_GetFontStyle(This) ((This)->lpVtbl->GetFontStyle((This)))
#define IDWriteTextFormat_GetFontStretch(This) ((This)->lpVtbl->GetFontStretch((This)))
#define IDWriteTextFormat_GetFontSize(This) ((This)->lpVtbl->GetFontSize((This)))
#define IDWriteTextFormat_GetLocaleNameLength(This) ((This)->lpVtbl->GetLocaleNameLength((This)))
#define IDWriteTextFormat_GetLocaleName(This,a0,a1) ((This)->lpVtbl->GetLocaleName((This),(a0),(a1)))
#endif
typedef struct IDWriteTextLayoutVtbl {
 HRESULT (*QueryInterface)(IDWriteTextLayout*, REFIID, void**);
 ULONG (*AddRef)(IDWriteTextLayout*);
 ULONG (*Release)(IDWriteTextLayout*);
 HRESULT (*SetTextAlignment)(IDWriteTextLayout*, DWRITE_TEXT_ALIGNMENT);
 HRESULT (*SetParagraphAlignment)(IDWriteTextLayout*, DWRITE_PARAGRAPH_ALIGNMENT);
 HRESULT (*SetWordWrapping)(IDWriteTextLayout*, DWRITE_WORD_WRAPPING);
 HRESULT (*SetReadingDirection)(IDWriteTextLayout*, DWRITE_READING_DIRECTION);
 HRESULT (*SetFlowDirection)(IDWriteTextLayout*, DWRITE_FLOW_DIRECTION);
 HRESULT (*SetIncrementalTabStop)(IDWriteTextLayout*, FLOAT);
 HRESULT (*SetTrimming)(IDWriteTextLayout*, const DWRITE_TRIMMING*, IDWriteInlineObject*);
 HRESULT (*SetLineSpacing)(IDWriteTextLayout*, DWRITE_LINE_SPACING_METHOD, FLOAT, FLOAT);
 DWRITE_TEXT_ALIGNMENT (*GetTextAlignment)(IDWriteTextLayout*);
 DWRITE_PARAGRAPH_ALIGNMENT (*GetParagraphAlignment)(IDWriteTextLayout*);
 DWRITE_WORD_WRAPPING (*GetWordWrapping)(IDWriteTextLayout*);
 DWRITE_READING_DIRECTION (*GetReadingDirection)(IDWriteTextLayout*);
 DWRITE_FLOW_DIRECTION (*GetFlowDirection)(IDWriteTextLayout*);
 FLOAT (*GetIncrementalTabStop)(IDWriteTextLayout*);
 HRESULT (*GetTrimming)(IDWriteTextLayout*, DWRITE_TRIMMING*, IDWriteInlineObject**);
 HRESULT (*GetLineSpacing)(IDWriteTextLayout*, DWRITE_LINE_SPACING_METHOD*, FLOAT*, FLOAT*);
 HRESULT (*GetFontCollection)(IDWriteTextLayout*, IDWriteFontCollection**);
 UINT32 (*GetFontFamilyNameLength)(IDWriteTextLayout*);
 HRESULT (*GetFontFamilyName)(IDWriteTextLayout*, LPWSTR, UINT32);
 DWRITE_FONT_WEIGHT (*GetFontWeight)(IDWriteTextLayout*);
 DWRITE_FONT_STYLE (*GetFontStyle)(IDWriteTextLayout*);
 DWRITE_FONT_STRETCH (*GetFontStretch)(IDWriteTextLayout*);
 FLOAT (*GetFontSize)(IDWriteTextLayout*);
 UINT32 (*GetLocaleNameLength)(IDWriteTextLayout*);
 HRESULT (*GetLocaleName)(IDWriteTextLayout*, LPWSTR, UINT32);
 HRESULT (*SetMaxWidth)(IDWriteTextLayout*, FLOAT);
 HRESULT (*SetMaxHeight)(IDWriteTextLayout*, FLOAT);
 HRESULT (*SetFontCollection)(IDWriteTextLayout*, IDWriteFontCollection*, DWRITE_TEXT_RANGE);
 HRESULT (*SetFontFamilyName)(IDWriteTextLayout*, LPCWSTR, DWRITE_TEXT_RANGE);
 HRESULT (*SetFontWeight)(IDWriteTextLayout*, DWRITE_FONT_WEIGHT, DWRITE_TEXT_RANGE);
 HRESULT (*SetFontStyle)(IDWriteTextLayout*, DWRITE_FONT_STYLE, DWRITE_TEXT_RANGE);
 HRESULT (*SetFontStretch)(IDWriteTextLayout*, DWRITE_FONT_STRETCH, DWRITE_TEXT_RANGE);
 HRESULT (*SetFontSize)(IDWriteTextLayout*, FLOAT, DWRITE_TEXT_RANGE);
 HRESULT (*SetUnderline)(IDWriteTextLayout*, BOOL, DWRITE_TEXT_RANGE);
 HRESULT (*SetStrikethrough)(IDWriteTextLayout*, BOOL, DWRITE_TEXT_RANGE);
 HRESULT (*SetDrawingEffect)(IDWriteTextLayout*, IUnknown*, DWRITE_TEXT_RANGE);
 HRESULT (*SetInlineObject)(IDWriteTextLayout*, IDWriteInlineObject*, DWRITE_TEXT_RANGE);
 HRESULT (*SetTypography)(IDWriteTextLayout*, IDWriteTypography*, DWRITE_TEXT_RANGE);
 HRESULT (*SetLocaleName)(IDWriteTextLayout*, LPCWSTR, DWRITE_TEXT_RANGE);
 FLOAT (*GetMaxWidth)(IDWriteTextLayout*);
 FLOAT (*GetMaxHeight)(IDWriteTextLayout*);
 HRESULT (*GetFontCollectionAtPosition)(IDWriteTextLayout*, UINT32, IDWriteFontCollection**, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontFamilyNameLengthAtPosition)(IDWriteTextLayout*, UINT32, UINT32*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontFamilyNameAtPosition)(IDWriteTextLayout*, UINT32, LPWSTR, UINT32, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontWeightAtPosition)(IDWriteTextLayout*, UINT32, DWRITE_FONT_WEIGHT*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontStyleAtPosition)(IDWriteTextLayout*, UINT32, DWRITE_FONT_STYLE*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontStretchAtPosition)(IDWriteTextLayout*, UINT32, DWRITE_FONT_STRETCH*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetFontSizeAtPosition)(IDWriteTextLayout*, UINT32, FLOAT*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetUnderline)(IDWriteTextLayout*, UINT32, BOOL*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetStrikethrough)(IDWriteTextLayout*, UINT32, BOOL*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetDrawingEffect)(IDWriteTextLayout*, UINT32, IUnknown**, DWRITE_TEXT_RANGE*);
 HRESULT (*GetInlineObject)(IDWriteTextLayout*, UINT32, IDWriteInlineObject**, DWRITE_TEXT_RANGE*);
 HRESULT (*GetTypography)(IDWriteTextLayout*, UINT32, IDWriteTypography**, DWRITE_TEXT_RANGE*);
 HRESULT (*GetLocaleNameLengthAtPosition)(IDWriteTextLayout*, UINT32, UINT32*, DWRITE_TEXT_RANGE*);
 HRESULT (*GetLocaleNameAtPosition)(IDWriteTextLayout*, UINT32, LPWSTR, UINT32, DWRITE_TEXT_RANGE*);
 HRESULT (*Draw)(IDWriteTextLayout*, void*, IDWriteTextRenderer*, FLOAT, FLOAT);
 HRESULT (*GetLineMetrics)(IDWriteTextLayout*, DWRITE_LINE_METRICS*, UINT32, UINT32*);
 HRESULT (*GetMetrics)(IDWriteTextLayout*, DWRITE_TEXT_METRICS*);
 HRESULT (*GetOverhangMetrics)(IDWriteTextLayout*, DWRITE_OVERHANG_METRICS*);
 HRESULT (*GetClusterMetrics)(IDWriteTextLayout*, DWRITE_CLUSTER_METRICS*, UINT32, UINT32*);
 HRESULT (*DetermineMinWidth)(IDWriteTextLayout*, FLOAT*);
 HRESULT (*HitTestPoint)(IDWriteTextLayout*, FLOAT, FLOAT, BOOL*, BOOL*, DWRITE_HIT_TEST_METRICS*);
 HRESULT (*HitTestTextPosition)(IDWriteTextLayout*, UINT32, BOOL, FLOAT*, FLOAT*, DWRITE_HIT_TEST_METRICS*);
 HRESULT (*HitTestTextRange)(IDWriteTextLayout*, UINT32, UINT32, FLOAT, FLOAT, DWRITE_HIT_TEST_METRICS*, UINT32, UINT32*);
} IDWriteTextLayoutVtbl;
struct IDWriteTextLayout { const IDWriteTextLayoutVtbl *lpVtbl; };
static const GUID IID_IDWriteTextLayout = {0x53737037,0x6d14,0x410b,{0x9b,0xfe,0x0b,0x18,0x2b,0xb7,0x09,0x61}};
#ifdef COBJMACROS
#define IDWriteTextLayout_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteTextLayout_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteTextLayout_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteTextLayout_SetTextAlignment(This,a0) ((This)->lpVtbl->SetTextAlignment((This),(a0)))
#define IDWriteTextLayout_SetParagraphAlignment(This,a0) ((This)->lpVtbl->SetParagraphAlignment((This),(a0)))
#define IDWriteTextLayout_SetWordWrapping(This,a0) ((This)->lpVtbl->SetWordWrapping((This),(a0)))
#define IDWriteTextLayout_SetReadingDirection(This,a0) ((This)->lpVtbl->SetReadingDirection((This),(a0)))
#define IDWriteTextLayout_SetFlowDirection(This,a0) ((This)->lpVtbl->SetFlowDirection((This),(a0)))
#define IDWriteTextLayout_SetIncrementalTabStop(This,a0) ((This)->lpVtbl->SetIncrementalTabStop((This),(a0)))
#define IDWriteTextLayout_SetTrimming(This,a0,a1) ((This)->lpVtbl->SetTrimming((This),(a0),(a1)))
#define IDWriteTextLayout_SetLineSpacing(This,a0,a1,a2) ((This)->lpVtbl->SetLineSpacing((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetTextAlignment(This) ((This)->lpVtbl->GetTextAlignment((This)))
#define IDWriteTextLayout_GetParagraphAlignment(This) ((This)->lpVtbl->GetParagraphAlignment((This)))
#define IDWriteTextLayout_GetWordWrapping(This) ((This)->lpVtbl->GetWordWrapping((This)))
#define IDWriteTextLayout_GetReadingDirection(This) ((This)->lpVtbl->GetReadingDirection((This)))
#define IDWriteTextLayout_GetFlowDirection(This) ((This)->lpVtbl->GetFlowDirection((This)))
#define IDWriteTextLayout_GetIncrementalTabStop(This) ((This)->lpVtbl->GetIncrementalTabStop((This)))
#define IDWriteTextLayout_GetTrimming(This,a0,a1) ((This)->lpVtbl->GetTrimming((This),(a0),(a1)))
#define IDWriteTextLayout_GetLineSpacing(This,a0,a1,a2) ((This)->lpVtbl->GetLineSpacing((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontCollection(This,a0) ((This)->lpVtbl->GetFontCollection((This),(a0)))
#define IDWriteTextLayout_GetFontFamilyNameLength(This) ((This)->lpVtbl->GetFontFamilyNameLength((This)))
#define IDWriteTextLayout_GetFontFamilyName(This,a0,a1) ((This)->lpVtbl->GetFontFamilyName((This),(a0),(a1)))
#define IDWriteTextLayout_GetFontWeight(This) ((This)->lpVtbl->GetFontWeight((This)))
#define IDWriteTextLayout_GetFontStyle(This) ((This)->lpVtbl->GetFontStyle((This)))
#define IDWriteTextLayout_GetFontStretch(This) ((This)->lpVtbl->GetFontStretch((This)))
#define IDWriteTextLayout_GetFontSize(This) ((This)->lpVtbl->GetFontSize((This)))
#define IDWriteTextLayout_GetLocaleNameLength(This) ((This)->lpVtbl->GetLocaleNameLength((This)))
#define IDWriteTextLayout_GetLocaleName(This,a0,a1) ((This)->lpVtbl->GetLocaleName((This),(a0),(a1)))
#define IDWriteTextLayout_SetMaxWidth(This,a0) ((This)->lpVtbl->SetMaxWidth((This),(a0)))
#define IDWriteTextLayout_SetMaxHeight(This,a0) ((This)->lpVtbl->SetMaxHeight((This),(a0)))
#define IDWriteTextLayout_SetFontCollection(This,a0,a1) ((This)->lpVtbl->SetFontCollection((This),(a0),(a1)))
#define IDWriteTextLayout_SetFontFamilyName(This,a0,a1) ((This)->lpVtbl->SetFontFamilyName((This),(a0),(a1)))
#define IDWriteTextLayout_SetFontWeight(This,a0,a1) ((This)->lpVtbl->SetFontWeight((This),(a0),(a1)))
#define IDWriteTextLayout_SetFontStyle(This,a0,a1) ((This)->lpVtbl->SetFontStyle((This),(a0),(a1)))
#define IDWriteTextLayout_SetFontStretch(This,a0,a1) ((This)->lpVtbl->SetFontStretch((This),(a0),(a1)))
#define IDWriteTextLayout_SetFontSize(This,a0,a1) ((This)->lpVtbl->SetFontSize((This),(a0),(a1)))
#define IDWriteTextLayout_SetUnderline(This,a0,a1) ((This)->lpVtbl->SetUnderline((This),(a0),(a1)))
#define IDWriteTextLayout_SetStrikethrough(This,a0,a1) ((This)->lpVtbl->SetStrikethrough((This),(a0),(a1)))
#define IDWriteTextLayout_SetDrawingEffect(This,a0,a1) ((This)->lpVtbl->SetDrawingEffect((This),(a0),(a1)))
#define IDWriteTextLayout_SetInlineObject(This,a0,a1) ((This)->lpVtbl->SetInlineObject((This),(a0),(a1)))
#define IDWriteTextLayout_SetTypography(This,a0,a1) ((This)->lpVtbl->SetTypography((This),(a0),(a1)))
#define IDWriteTextLayout_SetLocaleName(This,a0,a1) ((This)->lpVtbl->SetLocaleName((This),(a0),(a1)))
#define IDWriteTextLayout_GetMaxWidth(This) ((This)->lpVtbl->GetMaxWidth((This)))
#define IDWriteTextLayout_GetMaxHeight(This) ((This)->lpVtbl->GetMaxHeight((This)))
#define IDWriteTextLayout_GetFontCollectionAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontCollectionAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontFamilyNameLengthAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontFamilyNameLengthAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontFamilyNameAtPosition(This,a0,a1,a2,a3) ((This)->lpVtbl->GetFontFamilyNameAtPosition((This),(a0),(a1),(a2),(a3)))
#define IDWriteTextLayout_GetFontWeightAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontWeightAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontStyleAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontStyleAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontStretchAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontStretchAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetFontSizeAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetFontSizeAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetUnderline(This,a0,a1,a2) ((This)->lpVtbl->GetUnderline((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetStrikethrough(This,a0,a1,a2) ((This)->lpVtbl->GetStrikethrough((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetDrawingEffect(This,a0,a1,a2) ((This)->lpVtbl->GetDrawingEffect((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetInlineObject(This,a0,a1,a2) ((This)->lpVtbl->GetInlineObject((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetTypography(This,a0,a1,a2) ((This)->lpVtbl->GetTypography((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetLocaleNameLengthAtPosition(This,a0,a1,a2) ((This)->lpVtbl->GetLocaleNameLengthAtPosition((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetLocaleNameAtPosition(This,a0,a1,a2,a3) ((This)->lpVtbl->GetLocaleNameAtPosition((This),(a0),(a1),(a2),(a3)))
#define IDWriteTextLayout_Draw(This,a0,a1,a2,a3) ((This)->lpVtbl->Draw((This),(a0),(a1),(a2),(a3)))
#define IDWriteTextLayout_GetLineMetrics(This,a0,a1,a2) ((This)->lpVtbl->GetLineMetrics((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_GetMetrics(This,a0) ((This)->lpVtbl->GetMetrics((This),(a0)))
#define IDWriteTextLayout_GetOverhangMetrics(This,a0) ((This)->lpVtbl->GetOverhangMetrics((This),(a0)))
#define IDWriteTextLayout_GetClusterMetrics(This,a0,a1,a2) ((This)->lpVtbl->GetClusterMetrics((This),(a0),(a1),(a2)))
#define IDWriteTextLayout_DetermineMinWidth(This,a0) ((This)->lpVtbl->DetermineMinWidth((This),(a0)))
#define IDWriteTextLayout_HitTestPoint(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->HitTestPoint((This),(a0),(a1),(a2),(a3),(a4)))
#define IDWriteTextLayout_HitTestTextPosition(This,a0,a1,a2,a3,a4) ((This)->lpVtbl->HitTestTextPosition((This),(a0),(a1),(a2),(a3),(a4)))
#define IDWriteTextLayout_HitTestTextRange(This,a0,a1,a2,a3,a4,a5,a6) ((This)->lpVtbl->HitTestTextRange((This),(a0),(a1),(a2),(a3),(a4),(a5),(a6)))
#endif
typedef struct IDWriteFontCollectionVtbl {
 HRESULT (*QueryInterface)(IDWriteFontCollection*, REFIID, void**);
 ULONG (*AddRef)(IDWriteFontCollection*);
 ULONG (*Release)(IDWriteFontCollection*);
 UINT32 (*GetFontFamilyCount)(IDWriteFontCollection*);
 HRESULT (*GetFontFamily)(IDWriteFontCollection*, UINT32, IDWriteFontFamily**);
 HRESULT (*FindFamilyName)(IDWriteFontCollection*, LPCWSTR, UINT32*, BOOL*);
 HRESULT (*GetFontFromFontFace)(IDWriteFontCollection*, IDWriteFontFace*, IDWriteFont**);
} IDWriteFontCollectionVtbl;
struct IDWriteFontCollection { const IDWriteFontCollectionVtbl *lpVtbl; };
static const GUID IID_IDWriteFontCollection = {0xa84cee02,0x3eea,0x4eee,{0xa8,0x27,0x87,0xc1,0xa0,0x2a,0x0f,0xcc}};
#ifdef COBJMACROS
#define IDWriteFontCollection_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteFontCollection_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteFontCollection_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteFontCollection_GetFontFamilyCount(This) ((This)->lpVtbl->GetFontFamilyCount((This)))
#define IDWriteFontCollection_GetFontFamily(This,a0,a1) ((This)->lpVtbl->GetFontFamily((This),(a0),(a1)))
#define IDWriteFontCollection_FindFamilyName(This,a0,a1,a2) ((This)->lpVtbl->FindFamilyName((This),(a0),(a1),(a2)))
#define IDWriteFontCollection_GetFontFromFontFace(This,a0,a1) ((This)->lpVtbl->GetFontFromFontFace((This),(a0),(a1)))
#endif
typedef struct IDWriteFontListVtbl {
 HRESULT (*QueryInterface)(IDWriteFontList*, REFIID, void**);
 ULONG (*AddRef)(IDWriteFontList*);
 ULONG (*Release)(IDWriteFontList*);
 HRESULT (*GetFontCollection)(IDWriteFontList*, IDWriteFontCollection**);
 UINT32 (*GetFontCount)(IDWriteFontList*);
 HRESULT (*GetFont)(IDWriteFontList*, UINT32, IDWriteFont**);
} IDWriteFontListVtbl;
struct IDWriteFontList { const IDWriteFontListVtbl *lpVtbl; };
static const GUID IID_IDWriteFontList = {0x1a0d8438,0x1d97,0x4ec1,{0xae,0xf9,0xa2,0xfb,0x86,0xed,0x6a,0xcb}};
#ifdef COBJMACROS
#define IDWriteFontList_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteFontList_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteFontList_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteFontList_GetFontCollection(This,a0) ((This)->lpVtbl->GetFontCollection((This),(a0)))
#define IDWriteFontList_GetFontCount(This) ((This)->lpVtbl->GetFontCount((This)))
#define IDWriteFontList_GetFont(This,a0,a1) ((This)->lpVtbl->GetFont((This),(a0),(a1)))
#endif
typedef struct IDWriteFontFamilyVtbl {
 HRESULT (*QueryInterface)(IDWriteFontFamily*, REFIID, void**);
 ULONG (*AddRef)(IDWriteFontFamily*);
 ULONG (*Release)(IDWriteFontFamily*);
 HRESULT (*GetFontCollection)(IDWriteFontFamily*, IDWriteFontCollection**);
 UINT32 (*GetFontCount)(IDWriteFontFamily*);
 HRESULT (*GetFont)(IDWriteFontFamily*, UINT32, IDWriteFont**);
 HRESULT (*GetFamilyNames)(IDWriteFontFamily*, IDWriteLocalizedStrings**);
 HRESULT (*GetFirstMatchingFont)(IDWriteFontFamily*, DWRITE_FONT_WEIGHT, DWRITE_FONT_STRETCH, DWRITE_FONT_STYLE, IDWriteFont**);
 HRESULT (*GetMatchingFonts)(IDWriteFontFamily*, DWRITE_FONT_WEIGHT, DWRITE_FONT_STRETCH, DWRITE_FONT_STYLE, IDWriteFontList**);
} IDWriteFontFamilyVtbl;
struct IDWriteFontFamily { const IDWriteFontFamilyVtbl *lpVtbl; };
static const GUID IID_IDWriteFontFamily = {0xda20d8ef,0x812a,0x4c43,{0x98,0x02,0x62,0xec,0x4a,0xbd,0x7a,0xdd}};
#ifdef COBJMACROS
#define IDWriteFontFamily_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteFontFamily_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteFontFamily_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteFontFamily_GetFontCollection(This,a0) ((This)->lpVtbl->GetFontCollection((This),(a0)))
#define IDWriteFontFamily_GetFontCount(This) ((This)->lpVtbl->GetFontCount((This)))
#define IDWriteFontFamily_GetFont(This,a0,a1) ((This)->lpVtbl->GetFont((This),(a0),(a1)))
#define IDWriteFontFamily_GetFamilyNames(This,a0) ((This)->lpVtbl->GetFamilyNames((This),(a0)))
#define IDWriteFontFamily_GetFirstMatchingFont(This,a0,a1,a2,a3) ((This)->lpVtbl->GetFirstMatchingFont((This),(a0),(a1),(a2),(a3)))
#define IDWriteFontFamily_GetMatchingFonts(This,a0,a1,a2,a3) ((This)->lpVtbl->GetMatchingFonts((This),(a0),(a1),(a2),(a3)))
#endif
typedef struct IDWriteLocalizedStringsVtbl {
 HRESULT (*QueryInterface)(IDWriteLocalizedStrings*, REFIID, void**);
 ULONG (*AddRef)(IDWriteLocalizedStrings*);
 ULONG (*Release)(IDWriteLocalizedStrings*);
 UINT32 (*GetCount)(IDWriteLocalizedStrings*);
 HRESULT (*FindLocaleName)(IDWriteLocalizedStrings*, LPCWSTR, UINT32*, BOOL*);
 HRESULT (*GetLocaleNameLength)(IDWriteLocalizedStrings*, UINT32, UINT32*);
 HRESULT (*GetLocaleName)(IDWriteLocalizedStrings*, UINT32, LPWSTR, UINT32);
 HRESULT (*GetStringLength)(IDWriteLocalizedStrings*, UINT32, UINT32*);
 HRESULT (*GetString)(IDWriteLocalizedStrings*, UINT32, LPWSTR, UINT32);
} IDWriteLocalizedStringsVtbl;
struct IDWriteLocalizedStrings { const IDWriteLocalizedStringsVtbl *lpVtbl; };
static const GUID IID_IDWriteLocalizedStrings = {0x08256209,0x099a,0x4b34,{0xb8,0x6d,0xc2,0x2b,0x11,0x0e,0x77,0x71}};
#ifdef COBJMACROS
#define IDWriteLocalizedStrings_QueryInterface(This,a0,a1) ((This)->lpVtbl->QueryInterface((This),(a0),(a1)))
#define IDWriteLocalizedStrings_AddRef(This) ((This)->lpVtbl->AddRef((This)))
#define IDWriteLocalizedStrings_Release(This) ((This)->lpVtbl->Release((This)))
#define IDWriteLocalizedStrings_GetCount(This) ((This)->lpVtbl->GetCount((This)))
#define IDWriteLocalizedStrings_FindLocaleName(This,a0,a1,a2) ((This)->lpVtbl->FindLocaleName((This),(a0),(a1),(a2)))
#define IDWriteLocalizedStrings_GetLocaleNameLength(This,a0,a1) ((This)->lpVtbl->GetLocaleNameLength((This),(a0),(a1)))
#define IDWriteLocalizedStrings_GetLocaleName(This,a0,a1,a2) ((This)->lpVtbl->GetLocaleName((This),(a0),(a1),(a2)))
#define IDWriteLocalizedStrings_GetStringLength(This,a0,a1) ((This)->lpVtbl->GetStringLength((This),(a0),(a1)))
#define IDWriteLocalizedStrings_GetString(This,a0,a1,a2) ((This)->lpVtbl->GetString((This),(a0),(a1),(a2)))
#endif
#pragma wcc_lib dwrite
HRESULT DWriteCreateFactory(DWRITE_FACTORY_TYPE,REFIID,IUnknown**);
