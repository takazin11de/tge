#pragma wcc_lib comctl32
#pragma once
#include <_wcc_win.h>
typedef struct {DWORD dwSize,dwICC;}INITCOMMONCONTROLSEX;
void InitCommonControls(void);
BOOL InitCommonControlsEx(const INITCOMMONCONTROLSEX*);

#define ICC_STANDARD_CLASSES 0x4000
#define ICC_WIN95_CLASSES 255


#include <winuser.h>
typedef HANDLE HIMAGELIST,HTREEITEM;
typedef const INITCOMMONCONTROLSEX *LPCINITCOMMONCONTROLSEX;
typedef LRESULT (*SUBCLASSPROC)(HWND,UINT,WPARAM,LPARAM,UINT_PTR,DWORD_PTR);
typedef int (*PFNLVCOMPARE)(LPARAM,LPARAM,LPARAM);
typedef int (*PFNTVCOMPARE)(LPARAM,LPARAM,LPARAM);
typedef struct _IMAGEINFO { HBITMAP hbmImage,hbmMask; int Unused1,Unused2; RECT rcImage; } IMAGEINFO,*LPIMAGEINFO;
typedef struct tagNMITEMACTIVATE { NMHDR hdr; int iItem,iSubItem; UINT uNewState,uOldState,uChanged; POINT ptAction; LPARAM lParam; UINT uKeyFlags; } NMITEMACTIVATE,*LPNMITEMACTIVATE;
typedef struct tagNMLISTVIEW { NMHDR hdr; int iItem,iSubItem; UINT uNewState,uOldState,uChanged; POINT ptAction; LPARAM lParam; } NMLISTVIEW,*LPNMLISTVIEW;
typedef struct tagLVHITTESTINFO { POINT pt; UINT flags; int iItem,iSubItem,iGroup; } LVHITTESTINFO,*LPLVHITTESTINFO;
typedef struct tagTVHITTESTINFO { POINT pt; UINT flags; HTREEITEM hItem; } TVHITTESTINFO,*LPTVHITTESTINFO;
typedef struct tagTVSORTCB { HTREEITEM hParent; PFNTVCOMPARE lpfnCompare; LPARAM lParam; } TVSORTCB,*LPTVSORTCB;
typedef struct tagTCHITTESTINFO { POINT pt; UINT flags; } TCHITTESTINFO,*LPTCHITTESTINFO;
typedef struct tagHDLAYOUT { RECT *prc; WINDOWPOS *pwpos; } HDLAYOUT,*LPHDLAYOUT;
typedef struct tagHDHITTESTINFO { POINT pt; UINT flags; int iItem; } HDHITTESTINFO,*LPHDHITTESTINFO;
typedef struct tagPBRANGE { int iLow,iHigh; } PBRANGE,*PPBRANGE;
typedef struct tagUDACCEL { UINT nSec,nInc; } UDACCEL,*LPUDACCEL;
typedef struct tagNMUPDOWN { NMHDR hdr; int iPos,iDelta; } NMUPDOWN,*LPNMUPDOWN;
typedef struct tagNMCUSTOMDRAW { NMHDR hdr; DWORD dwDrawStage; HDC hdc; RECT rc; DWORD_PTR dwItemSpec; UINT uItemState; LPARAM lItemlParam; } NMCUSTOMDRAW,*LPNMCUSTOMDRAW;
typedef struct tagTBBUTTON { int iBitmap,idCommand; BYTE fsState,fsStyle,bReserved[6]; DWORD_PTR dwData; INT_PTR iString; } TBBUTTON,*PTBBUTTON,*LPTBBUTTON;
typedef const TBBUTTON *LPCTBBUTTON;
typedef struct tagTBADDBITMAP { HINSTANCE hInst; UINT_PTR nID; } TBADDBITMAP,*LPTBADDBITMAP;
typedef struct tagBUTTON_IMAGELIST { HIMAGELIST himl; RECT margin; UINT uAlign; } BUTTON_IMAGELIST,*PBUTTON_IMAGELIST;
typedef struct tagNMSELCHANGE { NMHDR nmhdr; SYSTEMTIME stSelStart,stSelEnd; } NMSELCHANGE,*LPNMSELCHANGE;
typedef struct tagNMDATETIMECHANGE { NMHDR nmhdr; DWORD dwFlags; SYSTEMTIME st; } NMDATETIMECHANGE,*LPNMDATETIMECHANGE;
#define INDEXTOSTATEIMAGEMASK(i) ((i)<<12)
#define INDEXTOOVERLAYMASK(i) ((i)<<8)
#define TVI_ROOT ((HTREEITEM)(LONG_PTR)-65536)
#define TVI_FIRST ((HTREEITEM)(LONG_PTR)-65535)
#define TVI_LAST ((HTREEITEM)(LONG_PTR)-65534)
#define TVI_SORT ((HTREEITEM)(LONG_PTR)-65533)
#define ImageList_AddIcon(h,i) ImageList_ReplaceIcon((h),-1,(i))
#define ImageList_RemoveAll(h) ImageList_Remove((h),-1)
#define ImageList_ExtractIcon(inst,h,i) ImageList_GetIcon((h),(i),0)
#define MAKEIPADDRESS(a,b,c,d) ((LPARAM)(((DWORD)(a)<<24)|((DWORD)(b)<<16)|((DWORD)(c)<<8)|(DWORD)(d)))
#define MAKEIPRANGE(a,b) ((LPARAM)MAKEWORD((a),(b)))
typedef struct tagLVITEMA { UINT mask; int iItem,iSubItem; UINT state,stateMask; LPSTR pszText; int cchTextMax,iImage; LPARAM lParam; int iIndent,iGroupId; UINT cColumns; PUINT puColumns; int *piColFmt; int iGroup; } LVITEMA,*LPLVITEMA;

typedef struct tagLVITEMW { UINT mask; int iItem,iSubItem; UINT state,stateMask; LPWSTR pszText; int cchTextMax,iImage; LPARAM lParam; int iIndent,iGroupId; UINT cColumns; PUINT puColumns; int *piColFmt; int iGroup; } LVITEMW,*LPLVITEMW;

#ifdef UNICODE
#define LVITEM LVITEMW
#define LPLVITEM LPLVITEMW
#else
#define LVITEM LVITEMA
#define LPLVITEM LPLVITEMA
#endif
typedef struct tagLVCOLUMNA { UINT mask; int fmt,cx; LPSTR pszText; int cchTextMax,iSubItem,iImage,iOrder,cxMin,cxDefault,cxIdeal; } LVCOLUMNA,*LPLVCOLUMNA;

typedef struct tagLVCOLUMNW { UINT mask; int fmt,cx; LPWSTR pszText; int cchTextMax,iSubItem,iImage,iOrder,cxMin,cxDefault,cxIdeal; } LVCOLUMNW,*LPLVCOLUMNW;

#ifdef UNICODE
#define LVCOLUMN LVCOLUMNW
#define LPLVCOLUMN LPLVCOLUMNW
#else
#define LVCOLUMN LVCOLUMNA
#define LPLVCOLUMN LPLVCOLUMNA
#endif
typedef struct tagLVFINDINFOA { UINT flags; LPCSTR psz; LPARAM lParam; POINT pt; UINT vkDirection; } LVFINDINFOA,*LPLVFINDINFOA;

typedef struct tagLVFINDINFOW { UINT flags; LPCWSTR psz; LPARAM lParam; POINT pt; UINT vkDirection; } LVFINDINFOW,*LPLVFINDINFOW;

#ifdef UNICODE
#define LVFINDINFO LVFINDINFOW
#define LPLVFINDINFO LPLVFINDINFOW
#else
#define LVFINDINFO LVFINDINFOA
#define LPLVFINDINFO LPLVFINDINFOA
#endif
typedef struct tagNMLVDISPINFOA { NMHDR hdr; LVITEMA item; } NMLVDISPINFOA,*LPNMLVDISPINFOA;

typedef struct tagNMLVDISPINFOW { NMHDR hdr; LVITEMW item; } NMLVDISPINFOW,*LPNMLVDISPINFOW;

#ifdef UNICODE
#define NMLVDISPINFO NMLVDISPINFOW
#define LPNMLVDISPINFO LPNMLVDISPINFOW
#else
#define NMLVDISPINFO NMLVDISPINFOA
#define LPNMLVDISPINFO LPNMLVDISPINFOA
#endif
typedef struct tagTVITEMA { UINT mask; HTREEITEM hItem; UINT state,stateMask; LPSTR pszText; int cchTextMax,iImage,iSelectedImage,cChildren; LPARAM lParam; } TVITEMA,*LPTVITEMA;

typedef struct tagTVITEMW { UINT mask; HTREEITEM hItem; UINT state,stateMask; LPWSTR pszText; int cchTextMax,iImage,iSelectedImage,cChildren; LPARAM lParam; } TVITEMW,*LPTVITEMW;

#ifdef UNICODE
#define TVITEM TVITEMW
#define LPTVITEM LPTVITEMW
#else
#define TVITEM TVITEMA
#define LPTVITEM LPTVITEMA
#endif
typedef struct tagTVITEMEXA { UINT mask; HTREEITEM hItem; UINT state,stateMask; LPSTR pszText; int cchTextMax,iImage,iSelectedImage,cChildren; LPARAM lParam; int iIntegral; UINT uStateEx; HWND hwnd; int iExpandedImage,iReserved; } TVITEMEXA,*LPTVITEMEXA;

typedef struct tagTVITEMEXW { UINT mask; HTREEITEM hItem; UINT state,stateMask; LPWSTR pszText; int cchTextMax,iImage,iSelectedImage,cChildren; LPARAM lParam; int iIntegral; UINT uStateEx; HWND hwnd; int iExpandedImage,iReserved; } TVITEMEXW,*LPTVITEMEXW;

#ifdef UNICODE
#define TVITEMEX TVITEMEXW
#define LPTVITEMEX LPTVITEMEXW
#else
#define TVITEMEX TVITEMEXA
#define LPTVITEMEX LPTVITEMEXA
#endif
typedef struct tagTVINSERTSTRUCTA { HTREEITEM hParent,hInsertAfter; union { TVITEMEXA itemex; TVITEMA item; }; } TVINSERTSTRUCTA,*LPTVINSERTSTRUCTA;

typedef struct tagTVINSERTSTRUCTW { HTREEITEM hParent,hInsertAfter; union { TVITEMEXW itemex; TVITEMW item; }; } TVINSERTSTRUCTW,*LPTVINSERTSTRUCTW;

#ifdef UNICODE
#define TVINSERTSTRUCT TVINSERTSTRUCTW
#define LPTVINSERTSTRUCT LPTVINSERTSTRUCTW
#else
#define TVINSERTSTRUCT TVINSERTSTRUCTA
#define LPTVINSERTSTRUCT LPTVINSERTSTRUCTA
#endif
typedef struct tagNMTREEVIEWA { NMHDR hdr; UINT action; TVITEMA itemOld,itemNew; POINT ptDrag; } NMTREEVIEWA,*LPNMTREEVIEWA;

typedef struct tagNMTREEVIEWW { NMHDR hdr; UINT action; TVITEMW itemOld,itemNew; POINT ptDrag; } NMTREEVIEWW,*LPNMTREEVIEWW;

#ifdef UNICODE
#define NMTREEVIEW NMTREEVIEWW
#define LPNMTREEVIEW LPNMTREEVIEWW
#else
#define NMTREEVIEW NMTREEVIEWA
#define LPNMTREEVIEW LPNMTREEVIEWA
#endif
typedef struct tagNMTVDISPINFOA { NMHDR hdr; TVITEMA item; } NMTVDISPINFOA,*LPNMTVDISPINFOA;

typedef struct tagNMTVDISPINFOW { NMHDR hdr; TVITEMW item; } NMTVDISPINFOW,*LPNMTVDISPINFOW;

#ifdef UNICODE
#define NMTVDISPINFO NMTVDISPINFOW
#define LPNMTVDISPINFO LPNMTVDISPINFOW
#else
#define NMTVDISPINFO NMTVDISPINFOA
#define LPNMTVDISPINFO LPNMTVDISPINFOA
#endif
typedef struct tagTCITEMA { UINT mask; DWORD dwState,dwStateMask; LPSTR pszText; int cchTextMax,iImage; LPARAM lParam; } TCITEMA,*LPTCITEMA;

typedef struct tagTCITEMW { UINT mask; DWORD dwState,dwStateMask; LPWSTR pszText; int cchTextMax,iImage; LPARAM lParam; } TCITEMW,*LPTCITEMW;

#ifdef UNICODE
#define TCITEM TCITEMW
#define LPTCITEM LPTCITEMW
#else
#define TCITEM TCITEMA
#define LPTCITEM LPTCITEMA
#endif
typedef struct tagHDITEMA { UINT mask; int cxy; LPSTR pszText; HBITMAP hbm; int cchTextMax,fmt; LPARAM lParam; int iImage,iOrder; UINT type; void *pvFilter; UINT state; } HDITEMA,*LPHDITEMA;

typedef struct tagHDITEMW { UINT mask; int cxy; LPWSTR pszText; HBITMAP hbm; int cchTextMax,fmt; LPARAM lParam; int iImage,iOrder; UINT type; void *pvFilter; UINT state; } HDITEMW,*LPHDITEMW;

#ifdef UNICODE
#define HDITEM HDITEMW
#define LPHDITEM LPHDITEMW
#else
#define HDITEM HDITEMA
#define LPHDITEM LPHDITEMA
#endif
typedef struct tagNMHEADERA { NMHDR hdr; int iItem,iButton; HDITEMA *pitem; } NMHEADERA,*LPNMHEADERA;

typedef struct tagNMHEADERW { NMHDR hdr; int iItem,iButton; HDITEMW *pitem; } NMHEADERW,*LPNMHEADERW;

#ifdef UNICODE
#define NMHEADER NMHEADERW
#define LPNMHEADER LPNMHEADERW
#else
#define NMHEADER NMHEADERA
#define LPNMHEADER LPNMHEADERA
#endif
typedef struct tagTOOLINFOA { UINT cbSize,uFlags; HWND hwnd; UINT_PTR uId; RECT rect; HINSTANCE hinst; LPSTR lpszText; LPARAM lParam; void *lpReserved; } TOOLINFOA,*LPTOOLINFOA;

typedef struct tagTOOLINFOW { UINT cbSize,uFlags; HWND hwnd; UINT_PTR uId; RECT rect; HINSTANCE hinst; LPWSTR lpszText; LPARAM lParam; void *lpReserved; } TOOLINFOW,*LPTOOLINFOW;

#ifdef UNICODE
#define TOOLINFO TOOLINFOW
#define LPTOOLINFO LPTOOLINFOW
#else
#define TOOLINFO TOOLINFOA
#define LPTOOLINFO LPTOOLINFOA
#endif
typedef struct tagTBBUTTONINFOA { UINT cbSize; DWORD dwMask; int idCommand,iImage; BYTE fsState,fsStyle; WORD cx; DWORD_PTR lParam; LPSTR pszText; int cchText; } TBBUTTONINFOA,*LPTBBUTTONINFOA;

typedef struct tagTBBUTTONINFOW { UINT cbSize; DWORD dwMask; int idCommand,iImage; BYTE fsState,fsStyle; WORD cx; DWORD_PTR lParam; LPWSTR pszText; int cchText; } TBBUTTONINFOW,*LPTBBUTTONINFOW;

#ifdef UNICODE
#define TBBUTTONINFO TBBUTTONINFOW
#define LPTBBUTTONINFO LPTBBUTTONINFOW
#else
#define TBBUTTONINFO TBBUTTONINFOA
#define LPTBBUTTONINFO LPTBBUTTONINFOA
#endif
typedef struct tagCOMBOBOXEXITEMA { UINT mask; INT_PTR iItem; LPSTR pszText; int cchTextMax,iImage,iSelectedImage,iOverlay,iIndent; LPARAM lParam; } COMBOBOXEXITEMA,*LPCOMBOBOXEXITEMA;

typedef struct tagCOMBOBOXEXITEMW { UINT mask; INT_PTR iItem; LPWSTR pszText; int cchTextMax,iImage,iSelectedImage,iOverlay,iIndent; LPARAM lParam; } COMBOBOXEXITEMW,*LPCOMBOBOXEXITEMW;

#ifdef UNICODE
#define COMBOBOXEXITEM COMBOBOXEXITEMW
#define LPCOMBOBOXEXITEM LPCOMBOBOXEXITEMW
#else
#define COMBOBOXEXITEM COMBOBOXEXITEMA
#define LPCOMBOBOXEXITEM LPCOMBOBOXEXITEMA
#endif
#define WC_LISTVIEWA "SysListView32"
#define WC_LISTVIEWW L"SysListView32"
#ifdef UNICODE
#define WC_LISTVIEW WC_LISTVIEWW
#else
#define WC_LISTVIEW WC_LISTVIEWA
#endif
#define WC_TREEVIEWA "SysTreeView32"
#define WC_TREEVIEWW L"SysTreeView32"
#ifdef UNICODE
#define WC_TREEVIEW WC_TREEVIEWW
#else
#define WC_TREEVIEW WC_TREEVIEWA
#endif
#define WC_TABCONTROLA "SysTabControl32"
#define WC_TABCONTROLW L"SysTabControl32"
#ifdef UNICODE
#define WC_TABCONTROL WC_TABCONTROLW
#else
#define WC_TABCONTROL WC_TABCONTROLA
#endif
#define WC_HEADERA "SysHeader32"
#define WC_HEADERW L"SysHeader32"
#ifdef UNICODE
#define WC_HEADER WC_HEADERW
#else
#define WC_HEADER WC_HEADERA
#endif
#define PROGRESS_CLASSA "msctls_progress32"
#define PROGRESS_CLASSW L"msctls_progress32"
#ifdef UNICODE
#define PROGRESS_CLASS PROGRESS_CLASSW
#else
#define PROGRESS_CLASS PROGRESS_CLASSA
#endif
#define TRACKBAR_CLASSA "msctls_trackbar32"
#define TRACKBAR_CLASSW L"msctls_trackbar32"
#ifdef UNICODE
#define TRACKBAR_CLASS TRACKBAR_CLASSW
#else
#define TRACKBAR_CLASS TRACKBAR_CLASSA
#endif
#define UPDOWN_CLASSA "msctls_updown32"
#define UPDOWN_CLASSW L"msctls_updown32"
#ifdef UNICODE
#define UPDOWN_CLASS UPDOWN_CLASSW
#else
#define UPDOWN_CLASS UPDOWN_CLASSA
#endif
#define TOOLBARCLASSNAMEA "ToolbarWindow32"
#define TOOLBARCLASSNAMEW L"ToolbarWindow32"
#ifdef UNICODE
#define TOOLBARCLASSNAME TOOLBARCLASSNAMEW
#else
#define TOOLBARCLASSNAME TOOLBARCLASSNAMEA
#endif
#define STATUSCLASSNAMEA "msctls_statusbar32"
#define STATUSCLASSNAMEW L"msctls_statusbar32"
#ifdef UNICODE
#define STATUSCLASSNAME STATUSCLASSNAMEW
#else
#define STATUSCLASSNAME STATUSCLASSNAMEA
#endif
#define TOOLTIPS_CLASSA "tooltips_class32"
#define TOOLTIPS_CLASSW L"tooltips_class32"
#ifdef UNICODE
#define TOOLTIPS_CLASS TOOLTIPS_CLASSW
#else
#define TOOLTIPS_CLASS TOOLTIPS_CLASSA
#endif
#define DATETIMEPICK_CLASSA "SysDateTimePick32"
#define DATETIMEPICK_CLASSW L"SysDateTimePick32"
#ifdef UNICODE
#define DATETIMEPICK_CLASS DATETIMEPICK_CLASSW
#else
#define DATETIMEPICK_CLASS DATETIMEPICK_CLASSA
#endif
#define MONTHCAL_CLASSA "SysMonthCal32"
#define MONTHCAL_CLASSW L"SysMonthCal32"
#ifdef UNICODE
#define MONTHCAL_CLASS MONTHCAL_CLASSW
#else
#define MONTHCAL_CLASS MONTHCAL_CLASSA
#endif
#define WC_COMBOBOXEXA "ComboBoxEx32"
#define WC_COMBOBOXEXW L"ComboBoxEx32"
#ifdef UNICODE
#define WC_COMBOBOXEX WC_COMBOBOXEXW
#else
#define WC_COMBOBOXEX WC_COMBOBOXEXA
#endif
#define REBARCLASSNAMEA "ReBarWindow32"
#define REBARCLASSNAMEW L"ReBarWindow32"
#ifdef UNICODE
#define REBARCLASSNAME REBARCLASSNAMEW
#else
#define REBARCLASSNAME REBARCLASSNAMEA
#endif
#define WC_LINKA "SysLink"
#define WC_LINKW L"SysLink"
#ifdef UNICODE
#define WC_LINK WC_LINKW
#else
#define WC_LINK WC_LINKA
#endif
#define ANIMATE_CLASSA "SysAnimate32"
#define ANIMATE_CLASSW L"SysAnimate32"
#ifdef UNICODE
#define ANIMATE_CLASS ANIMATE_CLASSW
#else
#define ANIMATE_CLASS ANIMATE_CLASSA
#endif
#define WC_IPADDRESSA "SysIPAddress32"
#define WC_IPADDRESSW L"SysIPAddress32"
#ifdef UNICODE
#define WC_IPADDRESS WC_IPADDRESSW
#else
#define WC_IPADDRESS WC_IPADDRESSA
#endif
#pragma wcc_lib comctl32
HIMAGELIST ImageList_Create(int,int,UINT,int,int);
BOOL ImageList_Destroy(HIMAGELIST);
int ImageList_GetImageCount(HIMAGELIST);
BOOL ImageList_SetImageCount(HIMAGELIST,UINT);
int ImageList_Add(HIMAGELIST,HBITMAP,HBITMAP);
int ImageList_AddMasked(HIMAGELIST,HBITMAP,COLORREF);
BOOL ImageList_Replace(HIMAGELIST,int,HBITMAP,HBITMAP);
int ImageList_ReplaceIcon(HIMAGELIST,int,HICON);
BOOL ImageList_Remove(HIMAGELIST,int);
BOOL ImageList_GetIconSize(HIMAGELIST,int*,int*);
BOOL ImageList_SetIconSize(HIMAGELIST,int,int);
HICON ImageList_GetIcon(HIMAGELIST,int,UINT);
BOOL ImageList_GetImageInfo(HIMAGELIST,int,IMAGEINFO*);
BOOL ImageList_SetOverlayImage(HIMAGELIST,int,int);
COLORREF ImageList_GetBkColor(HIMAGELIST);
COLORREF ImageList_SetBkColor(HIMAGELIST,COLORREF);
BOOL ImageList_Draw(HIMAGELIST,int,HDC,int,int,UINT);
BOOL ImageList_DrawEx(HIMAGELIST,int,HDC,int,int,int,int,COLORREF,COLORREF,UINT);
HIMAGELIST ImageList_LoadImageA(HINSTANCE,LPCSTR,int,int,COLORREF,UINT,UINT);
HIMAGELIST ImageList_LoadImageW(HINSTANCE,LPCWSTR,int,int,COLORREF,UINT,UINT);
HIMAGELIST ImageList_Duplicate(HIMAGELIST);
HIMAGELIST ImageList_Merge(HIMAGELIST,int,HIMAGELIST,int,int,int);
BOOL ImageList_Copy(HIMAGELIST,int,HIMAGELIST,int,UINT);
BOOL ImageList_BeginDrag(HIMAGELIST,int,int,int);
void ImageList_EndDrag(void);
BOOL ImageList_DragEnter(HWND,int,int);
BOOL ImageList_DragLeave(HWND);
BOOL ImageList_DragMove(int,int);
BOOL ImageList_DragShowNolock(BOOL);
BOOL ImageList_SetDragCursorImage(HIMAGELIST,int,int,int);
HIMAGELIST ImageList_GetDragImage(POINT*,POINT*);
BOOL SetWindowSubclass(HWND,SUBCLASSPROC,UINT_PTR,DWORD_PTR);
BOOL GetWindowSubclass(HWND,SUBCLASSPROC,UINT_PTR,DWORD_PTR*);
BOOL RemoveWindowSubclass(HWND,SUBCLASSPROC,UINT_PTR);
LRESULT DefSubclassProc(HWND,UINT,WPARAM,LPARAM);
HWND CreateStatusWindowA(LONG,LPCSTR,HWND,UINT);
HWND CreateStatusWindowW(LONG,LPCWSTR,HWND,UINT);
void DrawStatusTextA(HDC,LPCRECT,LPCSTR,UINT);
void DrawStatusTextW(HDC,LPCRECT,LPCWSTR,UINT);
HWND CreateUpDownControl(DWORD,int,int,int,int,HWND,int,HINSTANCE,HWND,int,int,int);
BOOL MakeDragList(HWND);
void DrawInsert(HWND,HWND,int);
int LBItemFromPt(HWND,POINT,BOOL);
LANGID GetMUILanguage(void);
void InitMUILanguage(LANGID);
#ifdef UNICODE
#define ImageList_LoadImage ImageList_LoadImageW
#define CreateStatusWindow CreateStatusWindowW
#define DrawStatusText DrawStatusTextW
#else
#define ImageList_LoadImage ImageList_LoadImageA
#define CreateStatusWindow CreateStatusWindowA
#define DrawStatusText DrawStatusTextA
#endif
#define ICC_LISTVIEW_CLASSES 1
#define ICC_TREEVIEW_CLASSES 2
#define ICC_BAR_CLASSES 4
#define ICC_TAB_CLASSES 8
#define ICC_UPDOWN_CLASS 16
#define ICC_PROGRESS_CLASS 32
#define ICC_HOTKEY_CLASS 64
#define ICC_ANIMATE_CLASS 128
#define ICC_DATE_CLASSES 256
#define ICC_USEREX_CLASSES 512
#define ICC_COOL_CLASSES 1024
#define ICC_INTERNET_CLASSES 2048
#define ICC_PAGESCROLLER_CLASS 4096
#define ICC_NATIVEFNTCTL_CLASS 8192
#define ICC_LINK_CLASS 32768
#define LVS_ICON 0
#define LVS_REPORT 1
#define LVS_SMALLICON 2
#define LVS_LIST 3
#define LVS_SINGLESEL 4
#define LVS_SHOWSELALWAYS 8
#define LVS_SORTASCENDING 16
#define LVS_SORTDESCENDING 32
#define LVS_SHAREIMAGELISTS 64
#define LVS_NOLABELWRAP 128
#define LVS_AUTOARRANGE 256
#define LVS_EDITLABELS 512
#define LVS_OWNERDATA 4096
#define LVS_NOCOLUMNHEADER 16384
#define LVS_NOSORTHEADER 32768
#define LVS_EX_GRIDLINES 1
#define LVS_EX_SUBITEMIMAGES 2
#define LVS_EX_CHECKBOXES 4
#define LVS_EX_TRACKSELECT 8
#define LVS_EX_HEADERDRAGDROP 16
#define LVS_EX_FULLROWSELECT 32
#define LVS_EX_DOUBLEBUFFER 65536
#define LVIF_TEXT 1
#define LVIF_IMAGE 2
#define LVIF_PARAM 4
#define LVIF_STATE 8
#define LVIF_INDENT 16
#define LVIF_GROUPID 256
#define LVIS_FOCUSED 1
#define LVIS_SELECTED 2
#define LVIS_CUT 4
#define LVIS_DROPHILITED 8
#define LVIS_STATEIMAGEMASK 0xf000
#define LVNI_ALL 0
#define LVNI_FOCUSED 1
#define LVNI_SELECTED 2
#define LVSIL_NORMAL 0
#define LVSIL_SMALL 1
#define LVSIL_STATE 2
#define LVCF_FMT 1
#define LVCF_WIDTH 2
#define LVCF_TEXT 4
#define LVCF_SUBITEM 8
#define LVCF_IMAGE 16
#define LVCF_ORDER 32
#define LVCFMT_LEFT 0
#define LVCFMT_RIGHT 1
#define LVCFMT_CENTER 2
#define TVS_HASBUTTONS 1
#define TVS_HASLINES 2
#define TVS_LINESATROOT 4
#define TVS_EDITLABELS 8
#define TVS_SHOWSELALWAYS 32
#define TVS_CHECKBOXES 256
#define TVS_FULLROWSELECT 4096
#define TVIF_TEXT 1
#define TVIF_IMAGE 2
#define TVIF_PARAM 4
#define TVIF_STATE 8
#define TVIF_HANDLE 16
#define TVIF_SELECTEDIMAGE 32
#define TVIF_CHILDREN 64
#define TVIS_SELECTED 2
#define TVIS_EXPANDED 32
#define TVE_COLLAPSE 1
#define TVE_EXPAND 2
#define TVE_TOGGLE 3
#define TVSIL_NORMAL 0
#define TVSIL_STATE 2
#define TVGN_ROOT 0
#define TVGN_NEXT 1
#define TVGN_PREVIOUS 2
#define TVGN_PARENT 3
#define TVGN_CHILD 4
#define TVGN_FIRSTVISIBLE 5
#define TVGN_NEXTVISIBLE 6
#define TVGN_PREVIOUSVISIBLE 7
#define TVGN_DROPHILITE 8
#define TVGN_CARET 9
#define TVGN_LASTVISIBLE 10
#define TCIF_TEXT 1
#define TCIF_IMAGE 2
#define TCIF_PARAM 8
#define TCIF_STATE 16
#define TCS_TABS 0
#define TCS_BUTTONS 256
#define TCS_MULTILINE 512
#define HDI_WIDTH 1
#define HDI_TEXT 2
#define HDI_FORMAT 4
#define HDI_LPARAM 8
#define HDF_STRING 16384
#define ILC_MASK 1
#define ILC_COLOR 0
#define ILC_COLOR4 4
#define ILC_COLOR8 8
#define ILC_COLOR16 16
#define ILC_COLOR24 24
#define ILC_COLOR32 32
#define ILD_NORMAL 0
#define ILD_TRANSPARENT 1
#define ILD_MASK 16
#define ILD_IMAGE 32
#define PBS_SMOOTH 1
#define PBS_VERTICAL 4
#define PBS_MARQUEE 8
#define PBM_SETRANGE 1025
#define PBM_SETPOS 1026
#define PBM_DELTAPOS 1027
#define PBM_SETSTEP 1028
#define PBM_STEPIT 1029
#define PBM_SETRANGE32 1030
#define PBM_GETRANGE 1031
#define PBM_GETPOS 1032
#define PBM_SETBARCOLOR 1033
#define PBM_SETMARQUEE 1034
#define LVM_FIRST 4096
#define TV_FIRST 4352
#define HDM_FIRST 4608
#define TCM_FIRST 4864
#define LVM_GETBKCOLOR 4096
#define ListView_GetBkColor(h) ((COLORREF)SendMessage((h),LVM_GETBKCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETBKCOLOR 4097
#define ListView_SetBkColor(h,a) ((BOOL)SendMessage((h),LVM_SETBKCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETIMAGELIST 4098
#define ListView_GetImageList(h,a) ((HIMAGELIST)SendMessage((h),LVM_GETIMAGELIST,(WPARAM)(a),(LPARAM)(0)))
#define LVM_SETIMAGELIST 4099
#define ListView_SetImageList(h,a,b) ((HIMAGELIST)SendMessage((h),LVM_SETIMAGELIST,(WPARAM)(b),(LPARAM)(a)))
#define LVM_GETITEMCOUNT 4100
#define ListView_GetItemCount(h) ((int)SendMessage((h),LVM_GETITEMCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETITEMA 4101
#define LVM_GETITEMW 4171
#ifdef UNICODE
#define LVM_GETITEM LVM_GETITEMW
#else
#define LVM_GETITEM LVM_GETITEMA
#endif
#define ListView_GetItem(h,a) ((BOOL)SendMessage((h),LVM_GETITEM,(WPARAM)(0),(LPARAM)(a)))
#define LVM_SETITEMA 4102
#define LVM_SETITEMW 4172
#ifdef UNICODE
#define LVM_SETITEM LVM_SETITEMW
#else
#define LVM_SETITEM LVM_SETITEMA
#endif
#define ListView_SetItem(h,a) ((BOOL)SendMessage((h),LVM_SETITEM,(WPARAM)(0),(LPARAM)(a)))
#define LVM_INSERTITEMA 4103
#define LVM_INSERTITEMW 4173
#ifdef UNICODE
#define LVM_INSERTITEM LVM_INSERTITEMW
#else
#define LVM_INSERTITEM LVM_INSERTITEMA
#endif
#define ListView_InsertItem(h,a) ((int)SendMessage((h),LVM_INSERTITEM,(WPARAM)(0),(LPARAM)(a)))
#define LVM_DELETEITEM 4104
#define ListView_DeleteItem(h,a) ((BOOL)SendMessage((h),LVM_DELETEITEM,(WPARAM)(a),(LPARAM)(0)))
#define LVM_DELETEALLITEMS 4105
#define ListView_DeleteAllItems(h) ((BOOL)SendMessage((h),LVM_DELETEALLITEMS,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETNEXTITEM 4108
#define ListView_GetNextItem(h,a,b) ((int)SendMessage((h),LVM_GETNEXTITEM,(WPARAM)(a),(LPARAM)(b)))
#define LVM_FINDITEMA 4109
#define LVM_FINDITEMW 4179
#ifdef UNICODE
#define LVM_FINDITEM LVM_FINDITEMW
#else
#define LVM_FINDITEM LVM_FINDITEMA
#endif
#define ListView_FindItem(h,a,b) ((int)SendMessage((h),LVM_FINDITEM,(WPARAM)(a),(LPARAM)(b)))
#define LVM_SETITEMPOSITION 4111
#define ListView_SetItemPosition(h,a,b,c) ((BOOL)SendMessage((h),LVM_SETITEMPOSITION,(WPARAM)(a),(LPARAM)(MAKELPARAM((b),(c)))))
#define LVM_GETITEMPOSITION 4112
#define ListView_GetItemPosition(h,a,b) ((BOOL)SendMessage((h),LVM_GETITEMPOSITION,(WPARAM)(a),(LPARAM)(b)))
#define LVM_GETSTRINGWIDTHA 4113
#define LVM_GETSTRINGWIDTHW 4183
#ifdef UNICODE
#define LVM_GETSTRINGWIDTH LVM_GETSTRINGWIDTHW
#else
#define LVM_GETSTRINGWIDTH LVM_GETSTRINGWIDTHA
#endif
#define ListView_GetStringWidth(h,a) ((int)SendMessage((h),LVM_GETSTRINGWIDTH,(WPARAM)(0),(LPARAM)(a)))
#define LVM_HITTEST 4114
#define ListView_HitTest(h,a) ((int)SendMessage((h),LVM_HITTEST,(WPARAM)(0),(LPARAM)(a)))
#define LVM_ENSUREVISIBLE 4115
#define ListView_EnsureVisible(h,a,b) ((BOOL)SendMessage((h),LVM_ENSUREVISIBLE,(WPARAM)(a),(LPARAM)(b)))
#define LVM_SCROLL 4116
#define ListView_Scroll(h,a,b) ((BOOL)SendMessage((h),LVM_SCROLL,(WPARAM)(a),(LPARAM)(b)))
#define LVM_REDRAWITEMS 4117
#define ListView_RedrawItems(h,a,b) ((BOOL)SendMessage((h),LVM_REDRAWITEMS,(WPARAM)(a),(LPARAM)(b)))
#define LVM_ARRANGE 4118
#define ListView_Arrange(h,a) ((BOOL)SendMessage((h),LVM_ARRANGE,(WPARAM)(a),(LPARAM)(0)))
#define LVM_EDITLABELA 4119
#define LVM_EDITLABELW 4214
#ifdef UNICODE
#define LVM_EDITLABEL LVM_EDITLABELW
#else
#define LVM_EDITLABEL LVM_EDITLABELA
#endif
#define ListView_EditLabel(h,a) ((HWND)SendMessage((h),LVM_EDITLABEL,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETEDITCONTROL 4120
#define ListView_GetEditControl(h) ((HWND)SendMessage((h),LVM_GETEDITCONTROL,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETCOLUMNA 4121
#define LVM_GETCOLUMNW 4191
#ifdef UNICODE
#define LVM_GETCOLUMN LVM_GETCOLUMNW
#else
#define LVM_GETCOLUMN LVM_GETCOLUMNA
#endif
#define ListView_GetColumn(h,a,b) ((BOOL)SendMessage((h),LVM_GETCOLUMN,(WPARAM)(a),(LPARAM)(b)))
#define LVM_SETCOLUMNA 4122
#define LVM_SETCOLUMNW 4192
#ifdef UNICODE
#define LVM_SETCOLUMN LVM_SETCOLUMNW
#else
#define LVM_SETCOLUMN LVM_SETCOLUMNA
#endif
#define ListView_SetColumn(h,a,b) ((BOOL)SendMessage((h),LVM_SETCOLUMN,(WPARAM)(a),(LPARAM)(b)))
#define LVM_INSERTCOLUMNA 4123
#define LVM_INSERTCOLUMNW 4193
#ifdef UNICODE
#define LVM_INSERTCOLUMN LVM_INSERTCOLUMNW
#else
#define LVM_INSERTCOLUMN LVM_INSERTCOLUMNA
#endif
#define ListView_InsertColumn(h,a,b) ((int)SendMessage((h),LVM_INSERTCOLUMN,(WPARAM)(a),(LPARAM)(b)))
#define LVM_DELETECOLUMN 4124
#define ListView_DeleteColumn(h,a) ((BOOL)SendMessage((h),LVM_DELETECOLUMN,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETCOLUMNWIDTH 4125
#define ListView_GetColumnWidth(h,a) ((int)SendMessage((h),LVM_GETCOLUMNWIDTH,(WPARAM)(a),(LPARAM)(0)))
#define LVM_SETCOLUMNWIDTH 4126
#define ListView_SetColumnWidth(h,a,b) ((BOOL)SendMessage((h),LVM_SETCOLUMNWIDTH,(WPARAM)(a),(LPARAM)(b)))
#define LVM_GETHEADER 4127
#define ListView_GetHeader(h) ((HWND)SendMessage((h),LVM_GETHEADER,(WPARAM)(0),(LPARAM)(0)))
#define LVM_CREATEDRAGIMAGE 4129
#define ListView_CreateDragImage(h,a,b) ((HIMAGELIST)SendMessage((h),LVM_CREATEDRAGIMAGE,(WPARAM)(a),(LPARAM)(b)))
#define LVM_GETVIEWRECT 4130
#define ListView_GetViewRect(h,a) ((BOOL)SendMessage((h),LVM_GETVIEWRECT,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETTEXTCOLOR 4131
#define ListView_GetTextColor(h) ((COLORREF)SendMessage((h),LVM_GETTEXTCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETTEXTCOLOR 4132
#define ListView_SetTextColor(h,a) ((BOOL)SendMessage((h),LVM_SETTEXTCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETTEXTBKCOLOR 4133
#define ListView_GetTextBkColor(h) ((COLORREF)SendMessage((h),LVM_GETTEXTBKCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETTEXTBKCOLOR 4134
#define ListView_SetTextBkColor(h,a) ((BOOL)SendMessage((h),LVM_SETTEXTBKCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETTOPINDEX 4135
#define ListView_GetTopIndex(h) ((int)SendMessage((h),LVM_GETTOPINDEX,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETCOUNTPERPAGE 4136
#define ListView_GetCountPerPage(h) ((int)SendMessage((h),LVM_GETCOUNTPERPAGE,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETORIGIN 4137
#define ListView_GetOrigin(h,a) ((BOOL)SendMessage((h),LVM_GETORIGIN,(WPARAM)(0),(LPARAM)(a)))
#define LVM_UPDATE 4138
#define ListView_Update(h,a) ((BOOL)SendMessage((h),LVM_UPDATE,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETITEMSTATE 4140
#define ListView_GetItemState(h,a,b) ((int)SendMessage((h),LVM_GETITEMSTATE,(WPARAM)(a),(LPARAM)(b)))
#define LVM_SETITEMCOUNT 4143
#define ListView_SetItemCount(h,a) ((void)SendMessage((h),LVM_SETITEMCOUNT,(WPARAM)(a),(LPARAM)(0)))
#define LVM_SORTITEMS 4144
#define ListView_SortItems(h,a,b) ((BOOL)SendMessage((h),LVM_SORTITEMS,(WPARAM)(b),(LPARAM)(a)))
#define LVM_GETSELECTEDCOUNT 4146
#define ListView_GetSelectedCount(h) ((UINT)SendMessage((h),LVM_GETSELECTEDCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define LVM_GETITEMSPACING 4147
#define ListView_GetItemSpacing(h,a) ((DWORD)SendMessage((h),LVM_GETITEMSPACING,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETISEARCHSTRINGA 4148
#define LVM_GETISEARCHSTRINGW 4213
#ifdef UNICODE
#define LVM_GETISEARCHSTRING LVM_GETISEARCHSTRINGW
#else
#define LVM_GETISEARCHSTRING LVM_GETISEARCHSTRINGA
#endif
#define ListView_GetISearchString(h,a) ((BOOL)SendMessage((h),LVM_GETISEARCHSTRING,(WPARAM)(0),(LPARAM)(a)))
#define LVM_SETEXTENDEDLISTVIEWSTYLE 4150
#define ListView_SetExtendedListViewStyle(h,a) ((DWORD)SendMessage((h),LVM_SETEXTENDEDLISTVIEWSTYLE,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETEXTENDEDLISTVIEWSTYLE 4151
#define ListView_GetExtendedListViewStyle(h) ((DWORD)SendMessage((h),LVM_GETEXTENDEDLISTVIEWSTYLE,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SUBITEMHITTEST 4153
#define ListView_SubItemHitTest(h,a) ((int)SendMessage((h),LVM_SUBITEMHITTEST,(WPARAM)(0),(LPARAM)(a)))
#define LVM_SETCOLUMNORDERARRAY 4154
#define ListView_SetColumnOrderArray(h,a,b) ((BOOL)SendMessage((h),LVM_SETCOLUMNORDERARRAY,(WPARAM)(a),(LPARAM)(b)))
#define LVM_GETCOLUMNORDERARRAY 4155
#define ListView_GetColumnOrderArray(h,a,b) ((BOOL)SendMessage((h),LVM_GETCOLUMNORDERARRAY,(WPARAM)(a),(LPARAM)(b)))
#define LVM_GETHOTITEM 4157
#define ListView_GetHotItem(h) ((int)SendMessage((h),LVM_GETHOTITEM,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETHOTITEM 4156
#define ListView_SetHotItem(h,a) ((int)SendMessage((h),LVM_SETHOTITEM,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETSELECTIONMARK 4162
#define ListView_GetSelectionMark(h) ((int)SendMessage((h),LVM_GETSELECTIONMARK,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETSELECTIONMARK 4163
#define ListView_SetSelectionMark(h,a) ((int)SendMessage((h),LVM_SETSELECTIONMARK,(WPARAM)(0),(LPARAM)(a)))
#define LVM_SETHOVERTIME 4167
#define ListView_SetHoverTime(h,a) ((DWORD)SendMessage((h),LVM_SETHOVERTIME,(WPARAM)(0),(LPARAM)(a)))
#define LVM_GETHOVERTIME 4168
#define ListView_GetHoverTime(h) ((DWORD)SendMessage((h),LVM_GETHOVERTIME,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETTOOLTIPS 4170
#define ListView_SetToolTips(h,a) ((HWND)SendMessage((h),LVM_SETTOOLTIPS,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETTOOLTIPS 4174
#define ListView_GetToolTips(h) ((HWND)SendMessage((h),LVM_GETTOOLTIPS,(WPARAM)(0),(LPARAM)(0)))
#define LVM_SETVIEW 4238
#define ListView_SetView(h,a) ((int)SendMessage((h),LVM_SETVIEW,(WPARAM)(a),(LPARAM)(0)))
#define LVM_GETVIEW 4239
#define ListView_GetView(h) ((int)SendMessage((h),LVM_GETVIEW,(WPARAM)(0),(LPARAM)(0)))
#define TVM_INSERTITEMA 4352
#define TVM_INSERTITEMW 4402
#ifdef UNICODE
#define TVM_INSERTITEM TVM_INSERTITEMW
#else
#define TVM_INSERTITEM TVM_INSERTITEMA
#endif
#define TreeView_InsertItem(h,a) ((HTREEITEM)SendMessage((h),TVM_INSERTITEM,(WPARAM)(0),(LPARAM)(a)))
#define TVM_DELETEITEM 4353
#define TreeView_DeleteItem(h,a) ((BOOL)SendMessage((h),TVM_DELETEITEM,(WPARAM)(0),(LPARAM)(a)))
#define TVM_EXPAND 4354
#define TreeView_Expand(h,a,b) ((BOOL)SendMessage((h),TVM_EXPAND,(WPARAM)(b),(LPARAM)(a)))
#define TVM_GETCOUNT 4357
#define TreeView_GetCount(h) ((UINT)SendMessage((h),TVM_GETCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define TVM_GETINDENT 4358
#define TreeView_GetIndent(h) ((UINT)SendMessage((h),TVM_GETINDENT,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETINDENT 4359
#define TreeView_SetIndent(h,a) ((void)SendMessage((h),TVM_SETINDENT,(WPARAM)(a),(LPARAM)(0)))
#define TVM_GETIMAGELIST 4360
#define TreeView_GetImageList(h,a) ((HIMAGELIST)SendMessage((h),TVM_GETIMAGELIST,(WPARAM)(a),(LPARAM)(0)))
#define TVM_SETIMAGELIST 4361
#define TreeView_SetImageList(h,a,b) ((HIMAGELIST)SendMessage((h),TVM_SETIMAGELIST,(WPARAM)(b),(LPARAM)(a)))
#define TVM_GETNEXTITEM 4362
#define TreeView_GetNextItem(h,a,b) ((HTREEITEM)SendMessage((h),TVM_GETNEXTITEM,(WPARAM)(b),(LPARAM)(a)))
#define TVM_SELECT 4363
#define TreeView_Select(h,a,b) ((BOOL)SendMessage((h),TVM_SELECT,(WPARAM)(b),(LPARAM)(a)))
#define TVM_GETITEMA 4364
#define TVM_GETITEMW 4414
#ifdef UNICODE
#define TVM_GETITEM TVM_GETITEMW
#else
#define TVM_GETITEM TVM_GETITEMA
#endif
#define TreeView_GetItem(h,a) ((BOOL)SendMessage((h),TVM_GETITEM,(WPARAM)(0),(LPARAM)(a)))
#define TVM_SETITEMA 4365
#define TVM_SETITEMW 4415
#ifdef UNICODE
#define TVM_SETITEM TVM_SETITEMW
#else
#define TVM_SETITEM TVM_SETITEMA
#endif
#define TreeView_SetItem(h,a) ((BOOL)SendMessage((h),TVM_SETITEM,(WPARAM)(0),(LPARAM)(a)))
#define TVM_EDITLABELA 4366
#define TVM_EDITLABELW 4417
#ifdef UNICODE
#define TVM_EDITLABEL TVM_EDITLABELW
#else
#define TVM_EDITLABEL TVM_EDITLABELA
#endif
#define TreeView_EditLabel(h,a) ((HWND)SendMessage((h),TVM_EDITLABEL,(WPARAM)(0),(LPARAM)(a)))
#define TVM_GETEDITCONTROL 4367
#define TreeView_GetEditControl(h) ((HWND)SendMessage((h),TVM_GETEDITCONTROL,(WPARAM)(0),(LPARAM)(0)))
#define TVM_GETVISIBLECOUNT 4368
#define TreeView_GetVisibleCount(h) ((UINT)SendMessage((h),TVM_GETVISIBLECOUNT,(WPARAM)(0),(LPARAM)(0)))
#define TVM_HITTEST 4369
#define TreeView_HitTest(h,a) ((HTREEITEM)SendMessage((h),TVM_HITTEST,(WPARAM)(0),(LPARAM)(a)))
#define TVM_CREATEDRAGIMAGE 4370
#define TreeView_CreateDragImage(h,a) ((HIMAGELIST)SendMessage((h),TVM_CREATEDRAGIMAGE,(WPARAM)(0),(LPARAM)(a)))
#define TVM_SORTCHILDREN 4371
#define TreeView_SortChildren(h,a,b) ((BOOL)SendMessage((h),TVM_SORTCHILDREN,(WPARAM)(b),(LPARAM)(a)))
#define TVM_ENSUREVISIBLE 4372
#define TreeView_EnsureVisible(h,a) ((BOOL)SendMessage((h),TVM_ENSUREVISIBLE,(WPARAM)(0),(LPARAM)(a)))
#define TVM_SORTCHILDRENCB 4373
#define TreeView_SortChildrenCB(h,a,b) ((BOOL)SendMessage((h),TVM_SORTCHILDRENCB,(WPARAM)(b),(LPARAM)(a)))
#define TVM_ENDEDITLABELNOW 4374
#define TreeView_EndEditLabelNow(h,a) ((BOOL)SendMessage((h),TVM_ENDEDITLABELNOW,(WPARAM)(a),(LPARAM)(0)))
#define TVM_GETISEARCHSTRINGA 4375
#define TVM_GETISEARCHSTRINGW 4416
#ifdef UNICODE
#define TVM_GETISEARCHSTRING TVM_GETISEARCHSTRINGW
#else
#define TVM_GETISEARCHSTRING TVM_GETISEARCHSTRINGA
#endif
#define TreeView_GetISearchString(h,a) ((BOOL)SendMessage((h),TVM_GETISEARCHSTRING,(WPARAM)(0),(LPARAM)(a)))
#define TVM_SETTOOLTIPS 4376
#define TreeView_SetToolTips(h,a) ((HWND)SendMessage((h),TVM_SETTOOLTIPS,(WPARAM)(a),(LPARAM)(0)))
#define TVM_GETTOOLTIPS 4377
#define TreeView_GetToolTips(h) ((HWND)SendMessage((h),TVM_GETTOOLTIPS,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETITEMHEIGHT 4379
#define TreeView_SetItemHeight(h,a) ((int)SendMessage((h),TVM_SETITEMHEIGHT,(WPARAM)(a),(LPARAM)(0)))
#define TVM_GETITEMHEIGHT 4380
#define TreeView_GetItemHeight(h) ((int)SendMessage((h),TVM_GETITEMHEIGHT,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETBKCOLOR 4381
#define TreeView_SetBkColor(h,a) ((COLORREF)SendMessage((h),TVM_SETBKCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define TVM_SETTEXTCOLOR 4382
#define TreeView_SetTextColor(h,a) ((COLORREF)SendMessage((h),TVM_SETTEXTCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define TVM_GETBKCOLOR 4383
#define TreeView_GetBkColor(h) ((COLORREF)SendMessage((h),TVM_GETBKCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define TVM_GETTEXTCOLOR 4384
#define TreeView_GetTextColor(h) ((COLORREF)SendMessage((h),TVM_GETTEXTCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETSCROLLTIME 4385
#define TreeView_SetScrollTime(h,a) ((UINT)SendMessage((h),TVM_SETSCROLLTIME,(WPARAM)(a),(LPARAM)(0)))
#define TVM_GETSCROLLTIME 4386
#define TreeView_GetScrollTime(h) ((UINT)SendMessage((h),TVM_GETSCROLLTIME,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETINSERTMARKCOLOR 4389
#define TreeView_SetInsertMarkColor(h,a) ((COLORREF)SendMessage((h),TVM_SETINSERTMARKCOLOR,(WPARAM)(0),(LPARAM)(a)))
#define TVM_GETINSERTMARKCOLOR 4390
#define TreeView_GetInsertMarkColor(h) ((COLORREF)SendMessage((h),TVM_GETINSERTMARKCOLOR,(WPARAM)(0),(LPARAM)(0)))
#define TVM_SETLINECOLOR 4392
#define TreeView_SetLineColor(h,a) ((COLORREF)SendMessage((h),TVM_SETLINECOLOR,(WPARAM)(0),(LPARAM)(a)))
#define TVM_GETLINECOLOR 4393
#define TreeView_GetLineColor(h) ((COLORREF)SendMessage((h),TVM_GETLINECOLOR,(WPARAM)(0),(LPARAM)(0)))
#define TCM_GETIMAGELIST 4866
#define TabCtrl_GetImageList(h) ((HIMAGELIST)SendMessage((h),TCM_GETIMAGELIST,(WPARAM)(0),(LPARAM)(0)))
#define TCM_SETIMAGELIST 4867
#define TabCtrl_SetImageList(h,a) ((HIMAGELIST)SendMessage((h),TCM_SETIMAGELIST,(WPARAM)(0),(LPARAM)(a)))
#define TCM_GETITEMCOUNT 4868
#define TabCtrl_GetItemCount(h) ((int)SendMessage((h),TCM_GETITEMCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define TCM_GETITEMA 4869
#define TCM_GETITEMW 4924
#ifdef UNICODE
#define TCM_GETITEM TCM_GETITEMW
#else
#define TCM_GETITEM TCM_GETITEMA
#endif
#define TabCtrl_GetItem(h,a,b) ((BOOL)SendMessage((h),TCM_GETITEM,(WPARAM)(a),(LPARAM)(b)))
#define TCM_SETITEMA 4870
#define TCM_SETITEMW 4925
#ifdef UNICODE
#define TCM_SETITEM TCM_SETITEMW
#else
#define TCM_SETITEM TCM_SETITEMA
#endif
#define TabCtrl_SetItem(h,a,b) ((BOOL)SendMessage((h),TCM_SETITEM,(WPARAM)(a),(LPARAM)(b)))
#define TCM_INSERTITEMA 4871
#define TCM_INSERTITEMW 4926
#ifdef UNICODE
#define TCM_INSERTITEM TCM_INSERTITEMW
#else
#define TCM_INSERTITEM TCM_INSERTITEMA
#endif
#define TabCtrl_InsertItem(h,a,b) ((int)SendMessage((h),TCM_INSERTITEM,(WPARAM)(a),(LPARAM)(b)))
#define TCM_DELETEITEM 4872
#define TabCtrl_DeleteItem(h,a) ((BOOL)SendMessage((h),TCM_DELETEITEM,(WPARAM)(a),(LPARAM)(0)))
#define TCM_DELETEALLITEMS 4873
#define TabCtrl_DeleteAllItems(h) ((BOOL)SendMessage((h),TCM_DELETEALLITEMS,(WPARAM)(0),(LPARAM)(0)))
#define TCM_GETITEMRECT 4874
#define TabCtrl_GetItemRect(h,a,b) ((BOOL)SendMessage((h),TCM_GETITEMRECT,(WPARAM)(a),(LPARAM)(b)))
#define TCM_GETCURSEL 4875
#define TabCtrl_GetCurSel(h) ((int)SendMessage((h),TCM_GETCURSEL,(WPARAM)(0),(LPARAM)(0)))
#define TCM_SETCURSEL 4876
#define TabCtrl_SetCurSel(h,a) ((int)SendMessage((h),TCM_SETCURSEL,(WPARAM)(a),(LPARAM)(0)))
#define TCM_HITTEST 4877
#define TabCtrl_HitTest(h,a) ((int)SendMessage((h),TCM_HITTEST,(WPARAM)(0),(LPARAM)(a)))
#define TCM_SETITEMEXTRA 4878
#define TabCtrl_SetItemExtra(h,a) ((BOOL)SendMessage((h),TCM_SETITEMEXTRA,(WPARAM)(a),(LPARAM)(0)))
#define TCM_ADJUSTRECT 4904
#define TabCtrl_AdjustRect(h,a,b) ((void)SendMessage((h),TCM_ADJUSTRECT,(WPARAM)(a),(LPARAM)(b)))
#define TCM_REMOVEIMAGE 4906
#define TabCtrl_RemoveImage(h,a) ((void)SendMessage((h),TCM_REMOVEIMAGE,(WPARAM)(a),(LPARAM)(0)))
#define TCM_GETROWCOUNT 4908
#define TabCtrl_GetRowCount(h) ((int)SendMessage((h),TCM_GETROWCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define TCM_GETTOOLTIPS 4909
#define TabCtrl_GetToolTips(h) ((HWND)SendMessage((h),TCM_GETTOOLTIPS,(WPARAM)(0),(LPARAM)(0)))
#define TCM_SETTOOLTIPS 4910
#define TabCtrl_SetToolTips(h,a) ((void)SendMessage((h),TCM_SETTOOLTIPS,(WPARAM)(a),(LPARAM)(0)))
#define TCM_GETCURFOCUS 4911
#define TabCtrl_GetCurFocus(h) ((int)SendMessage((h),TCM_GETCURFOCUS,(WPARAM)(0),(LPARAM)(0)))
#define TCM_SETCURFOCUS 4912
#define TabCtrl_SetCurFocus(h,a) ((void)SendMessage((h),TCM_SETCURFOCUS,(WPARAM)(a),(LPARAM)(0)))
#define TCM_SETMINTABWIDTH 4913
#define TabCtrl_SetMinTabWidth(h,a) ((int)SendMessage((h),TCM_SETMINTABWIDTH,(WPARAM)(0),(LPARAM)(a)))
#define TCM_DESELECTALL 4914
#define TabCtrl_DeselectAll(h,a) ((void)SendMessage((h),TCM_DESELECTALL,(WPARAM)(a),(LPARAM)(0)))
#define TCM_HIGHLIGHTITEM 4915
#define TabCtrl_HighlightItem(h,a,b) ((BOOL)SendMessage((h),TCM_HIGHLIGHTITEM,(WPARAM)(a),(LPARAM)(b)))
#define TCM_GETEXTENDEDSTYLE 4917
#define TabCtrl_GetExtendedStyle(h) ((DWORD)SendMessage((h),TCM_GETEXTENDEDSTYLE,(WPARAM)(0),(LPARAM)(0)))
#define HDM_GETITEMCOUNT 4608
#define Header_GetItemCount(h) ((int)SendMessage((h),HDM_GETITEMCOUNT,(WPARAM)(0),(LPARAM)(0)))
#define HDM_INSERTITEMA 4609
#define HDM_INSERTITEMW 4618
#ifdef UNICODE
#define HDM_INSERTITEM HDM_INSERTITEMW
#else
#define HDM_INSERTITEM HDM_INSERTITEMA
#endif
#define Header_InsertItem(h,a,b) ((int)SendMessage((h),HDM_INSERTITEM,(WPARAM)(a),(LPARAM)(b)))
#define HDM_DELETEITEM 4610
#define Header_DeleteItem(h,a) ((BOOL)SendMessage((h),HDM_DELETEITEM,(WPARAM)(a),(LPARAM)(0)))
#define HDM_GETITEMA 4611
#define HDM_GETITEMW 4619
#ifdef UNICODE
#define HDM_GETITEM HDM_GETITEMW
#else
#define HDM_GETITEM HDM_GETITEMA
#endif
#define Header_GetItem(h,a,b) ((BOOL)SendMessage((h),HDM_GETITEM,(WPARAM)(a),(LPARAM)(b)))
#define HDM_SETITEMA 4612
#define HDM_SETITEMW 4620
#ifdef UNICODE
#define HDM_SETITEM HDM_SETITEMW
#else
#define HDM_SETITEM HDM_SETITEMA
#endif
#define Header_SetItem(h,a,b) ((BOOL)SendMessage((h),HDM_SETITEM,(WPARAM)(a),(LPARAM)(b)))
#define HDM_LAYOUT 4613
#define Header_Layout(h,a) ((BOOL)SendMessage((h),HDM_LAYOUT,(WPARAM)(0),(LPARAM)(a)))
#define HDM_HITTEST 4614
#define Header_HitTest(h,a) ((int)SendMessage((h),HDM_HITTEST,(WPARAM)(0),(LPARAM)(a)))
#define HDM_GETITEMRECT 4615
#define Header_GetItemRect(h,a,b) ((BOOL)SendMessage((h),HDM_GETITEMRECT,(WPARAM)(a),(LPARAM)(b)))
#define HDM_SETIMAGELIST 4616
#define Header_SetImageList(h,a) ((HIMAGELIST)SendMessage((h),HDM_SETIMAGELIST,(WPARAM)(0),(LPARAM)(a)))
#define HDM_GETIMAGELIST 4617
#define Header_GetImageList(h) ((HIMAGELIST)SendMessage((h),HDM_GETIMAGELIST,(WPARAM)(0),(LPARAM)(0)))
#define HDM_ORDERTOINDEX 4623
#define Header_OrderToIndex(h,a) ((int)SendMessage((h),HDM_ORDERTOINDEX,(WPARAM)(a),(LPARAM)(0)))
#define HDM_CREATEDRAGIMAGE 4624
#define Header_CreateDragImage(h,a) ((HIMAGELIST)SendMessage((h),HDM_CREATEDRAGIMAGE,(WPARAM)(a),(LPARAM)(0)))
#define HDM_GETORDERARRAY 4625
#define Header_GetOrderArray(h,a,b) ((BOOL)SendMessage((h),HDM_GETORDERARRAY,(WPARAM)(a),(LPARAM)(b)))
#define HDM_SETORDERARRAY 4626
#define Header_SetOrderArray(h,a,b) ((BOOL)SendMessage((h),HDM_SETORDERARRAY,(WPARAM)(a),(LPARAM)(b)))
#define HDM_SETHOTDIVIDER 4627
#define Header_SetHotDivider(h,a,b) ((int)SendMessage((h),HDM_SETHOTDIVIDER,(WPARAM)(a),(LPARAM)(b)))
#define HDM_GETBITMAPMARGIN 4629
#define Header_GetBitmapMargin(h) ((int)SendMessage((h),HDM_GETBITMAPMARGIN,(WPARAM)(0),(LPARAM)(0)))
#define TreeView_GetRoot(h) TreeView_GetNextItem((h),0,TVGN_ROOT)
#define TreeView_GetSelection(h) TreeView_GetNextItem((h),0,TVGN_CARET)
#define TreeView_GetFirstVisible(h) TreeView_GetNextItem((h),0,TVGN_FIRSTVISIBLE)
#define TreeView_GetLastVisible(h) TreeView_GetNextItem((h),0,TVGN_LASTVISIBLE)
#define TreeView_GetDropHilight(h) TreeView_GetNextItem((h),0,TVGN_DROPHILITE)
#define TreeView_GetParent(h,i) TreeView_GetNextItem((h),(i),TVGN_PARENT)
#define TreeView_GetChild(h,i) TreeView_GetNextItem((h),(i),TVGN_CHILD)
#define TreeView_GetNextSibling(h,i) TreeView_GetNextItem((h),(i),TVGN_NEXT)
#define TreeView_GetPrevSibling(h,i) TreeView_GetNextItem((h),(i),TVGN_PREVIOUS)
#define TreeView_GetNextVisible(h,i) TreeView_GetNextItem((h),(i),TVGN_NEXTVISIBLE)
#define TreeView_GetPrevVisible(h,i) TreeView_GetNextItem((h),(i),TVGN_PREVIOUSVISIBLE)

#define TreeView_DeleteAllItems(h) TreeView_DeleteItem((h),TVI_ROOT)
#define TreeView_SelectItem(h,i) TreeView_Select((h),(i),TVGN_CARET)
#define TreeView_SelectDropTarget(h,i) TreeView_Select((h),(i),TVGN_DROPHILITE)
#define TreeView_SelectSetFirstVisible(h,i) TreeView_Select((h),(i),TVGN_FIRSTVISIBLE)
#define LVM_SETITEMSTATE 4139
#define LVM_GETITEMTEXTA 4141
#define LVM_GETITEMTEXTW 4211
#define LVM_SETITEMTEXTA 4142
#define LVM_SETITEMTEXTW 4212
#define ListView_SetItemState(h,i,d,m) do { LVITEM _wcc_lv={0}; _wcc_lv.state=(d); _wcc_lv.stateMask=(m); SendMessage((h),LVM_SETITEMSTATE,(i),(LPARAM)&_wcc_lv); } while(0)
#define ListView_SetItemText(h,i,j,t) do { LVITEM _wcc_lv={0}; _wcc_lv.iSubItem=(j); _wcc_lv.pszText=(t); SendMessage((h),LVM_SETITEMTEXT,(i),(LPARAM)&_wcc_lv); } while(0)
#define ListView_GetItemText(h,i,j,t,n) do { LVITEM _wcc_lv={0}; _wcc_lv.iSubItem=(j); _wcc_lv.pszText=(t); _wcc_lv.cchTextMax=(n); SendMessage((h),LVM_GETITEMTEXT,(i),(LPARAM)&_wcc_lv); } while(0)
#define ListView_SetCheckState(h,i,b) ListView_SetItemState((h),(i),INDEXTOSTATEIMAGEMASK((b)?2:1),LVIS_STATEIMAGEMASK)
#define ListView_GetCheckState(h,i) ((ListView_GetItemState((h),(i),LVIS_STATEIMAGEMASK)>>12)-1)
#define ListView_SetExtendedListViewStyleEx(h,m,v) ((DWORD)SendMessage((h),LVM_SETEXTENDEDLISTVIEWSTYLE,(m),(v)))
#define ListView_SetItemCountEx(h,n,f) ((BOOL)SendMessage((h),LVM_SETITEMCOUNT,(n),(f)))
#define TCM_SETITEMSIZE 4905
#define TCM_SETPADDING 4907
#define TabCtrl_SetItemSize(h,x,y) ((DWORD)SendMessage((h),TCM_SETITEMSIZE,0,MAKELPARAM((x),(y))))
#define TabCtrl_SetPadding(h,x,y) ((void)SendMessage((h),TCM_SETPADDING,0,MAKELPARAM((x),(y))))
#ifdef UNICODE
#define LVM_SETITEMTEXT LVM_SETITEMTEXTW
#define LVM_GETITEMTEXT LVM_GETITEMTEXTW
#else
#define LVM_SETITEMTEXT LVM_SETITEMTEXTA
#define LVM_GETITEMTEXT LVM_GETITEMTEXTA
#endif

// Task dialogs require Common Controls version 6.
#define TDF_ENABLE_HYPERLINKS 1
#define TDF_USE_HICON_MAIN 2
#define TDF_USE_HICON_FOOTER 4
#define TDF_ALLOW_DIALOG_CANCELLATION 8
#define TDF_USE_COMMAND_LINKS 16
#define TDF_USE_COMMAND_LINKS_NO_ICON 32
#define TDF_VERIFICATION_FLAG_CHECKED 256
#define TDF_SHOW_PROGRESS_BAR 512
#define TDF_CALLBACK_TIMER 2048
#define TDF_POSITION_RELATIVE_TO_WINDOW 4096
#define TDCBF_OK_BUTTON 1
#define TDCBF_YES_BUTTON 2
#define TDCBF_NO_BUTTON 4
#define TDCBF_CANCEL_BUTTON 8
#define TDCBF_RETRY_BUTTON 16
#define TDCBF_CLOSE_BUTTON 32
#define TD_WARNING_ICON MAKEINTRESOURCEW(-1)
#define TD_ERROR_ICON MAKEINTRESOURCEW(-2)
#define TD_INFORMATION_ICON MAKEINTRESOURCEW(-3)
#define TD_SHIELD_ICON MAKEINTRESOURCEW(-4)
#define TDN_CREATED 0
#define TDN_BUTTON_CLICKED 2
#define TDN_HYPERLINK_CLICKED 3
#define TDN_TIMER 4
#define TDN_DESTROYED 5
typedef int TASKDIALOG_FLAGS,TASKDIALOG_COMMON_BUTTON_FLAGS;
typedef HRESULT (CALLBACK *PFTASKDIALOGCALLBACK)(HWND,UINT,WPARAM,LPARAM,LONG_PTR);
#pragma pack(push,1)
typedef struct _TASKDIALOG_BUTTON {int nButtonID;PCWSTR pszButtonText;} TASKDIALOG_BUTTON;
typedef struct _TASKDIALOGCONFIG {
 UINT cbSize; HWND hwndParent; HINSTANCE hInstance; TASKDIALOG_FLAGS dwFlags;
 TASKDIALOG_COMMON_BUTTON_FLAGS dwCommonButtons; PCWSTR pszWindowTitle;
 union {HICON hMainIcon;PCWSTR pszMainIcon;};
 PCWSTR pszMainInstruction,pszContent;
 UINT cButtons; const TASKDIALOG_BUTTON *pButtons; int nDefaultButton;
 UINT cRadioButtons; const TASKDIALOG_BUTTON *pRadioButtons; int nDefaultRadioButton;
 PCWSTR pszVerificationText,pszExpandedInformation,pszExpandedControlText,pszCollapsedControlText;
 union {HICON hFooterIcon;PCWSTR pszFooterIcon;};
 PCWSTR pszFooter; PFTASKDIALOGCALLBACK pfCallback; LONG_PTR lpCallbackData; UINT cxWidth;
} TASKDIALOGCONFIG;
#pragma pack(pop)
HRESULT WINAPI TaskDialogIndirect(const TASKDIALOGCONFIG*,int*,int*,BOOL*);
HRESULT WINAPI TaskDialog(HWND,HINSTANCE,PCWSTR,PCWSTR,PCWSTR,TASKDIALOG_COMMON_BUTTON_FLAGS,PCWSTR,int*);
