#pragma wcc_lib user32
#pragma once
#include <_wcc_win.h>
typedef WORD ATOM;typedef LRESULT(*WNDPROC)(HWND,UINT,WPARAM,LPARAM);typedef struct tagMSG{HWND hwnd;UINT message;WPARAM wParam;LPARAM lParam;DWORD time;POINT pt;DWORD lPrivate;}MSG;
typedef struct tagWNDCLASSW{UINT style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCWSTR lpszMenuName,lpszClassName;}WNDCLASSW;
typedef struct tagWNDCLASSA{UINT style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCSTR lpszMenuName,lpszClassName;}WNDCLASSA;
typedef struct {HDC hdc;BOOL fErase;RECT rcPaint;BOOL fRestore,fIncUpdate;BYTE rgbReserved[32];}PAINTSTRUCT;
int MessageBoxW(HWND,LPCWSTR,LPCWSTR,UINT);
ATOM RegisterClassW(const WNDCLASSW*);
HWND CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);
BOOL ShowWindow(HWND,int);
BOOL UpdateWindow(HWND);
BOOL DestroyWindow(HWND);
BOOL GetMessageW(MSG*,HWND,UINT,UINT);
BOOL TranslateMessage(const MSG*);
LRESULT DispatchMessageW(const MSG*);
LRESULT DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
void PostQuitMessage(int);
HDC BeginPaint(HWND,PAINTSTRUCT*);
BOOL EndPaint(HWND,const PAINTSTRUCT*);
BOOL GetClientRect(HWND,LPRECT);
HCURSOR LoadCursorW(HINSTANCE,LPCWSTR);
HICON LoadIconW(HINSTANCE,LPCWSTR);
HDC GetDC(HWND);
int ReleaseDC(HWND,HDC);
BOOL SetWindowTextW(HWND,LPCWSTR);
LRESULT SendMessageW(HWND,UINT,WPARAM,LPARAM);
BOOL PostMessageW(HWND,UINT,WPARAM,LPARAM);

#define COLOR_WINDOW 5
#define IDC_ARROW MAKEINTRESOURCE(32512)
#define SW_HIDE 0
#define SW_SHOWNORMAL 1
#define SW_SHOW 5
#define CW_USEDEFAULT (-2147483647-1)
#define WS_VISIBLE 0x10000000L
#define WS_OVERLAPPEDWINDOW 0x00cf0000L
#define WM_COMMAND 273
#define WM_QUIT 18
#define WM_CLOSE 16
#define WM_PAINT 15
#define WM_DESTROY 2
#define WM_CREATE 1
#define IDCANCEL 2
#define IDOK 1
#define MB_ICONERROR 16
#define MB_ICONINFORMATION 64
#define MB_YESNO 4
#define MB_OKCANCEL 1
#define MB_OK 0
#define CreateWindowA(...) CreateWindowExA(0,__VA_ARGS__)
#define DialogBoxA(a,b,c,d) DialogBoxParamA(a,b,c,d,0)
#define DialogBoxW(a,b,c,d) DialogBoxParamW(a,b,c,d,0)
#define CreateDialogA(a,b,c,d) CreateDialogParamA(a,b,c,d,0)
#define CreateDialogW(a,b,c,d) CreateDialogParamW(a,b,c,d,0)
#define CreateWindowW(...) CreateWindowExW(0,__VA_ARGS__)

typedef struct tagWNDCLASSEXA {UINT cbSize,style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCSTR lpszMenuName,lpszClassName;HICON hIconSm;} WNDCLASSEXA,*PWNDCLASSEXA,*LPWNDCLASSEXA;
typedef struct tagCREATESTRUCTA {LPVOID lpCreateParams;HINSTANCE hInstance;HMENU hMenu;HWND hwndParent;int cy,cx,y,x;LONG style;LPCSTR lpszName,lpszClass;DWORD dwExStyle;} CREATESTRUCTA,*LPCREATESTRUCTA;
typedef struct tagMENUITEMINFOA {UINT cbSize,fMask,fType,fState,wID;HMENU hSubMenu;HBITMAP hbmpChecked,hbmpUnchecked;ULONG_PTR dwItemData;LPSTR dwTypeData;UINT cch;HBITMAP hbmpItem;} MENUITEMINFOA,*LPMENUITEMINFOA;
typedef WNDCLASSA *PWNDCLASSA,*LPWNDCLASSA;
typedef struct tagWNDCLASSEXW {UINT cbSize,style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HICON hIcon;HCURSOR hCursor;HBRUSH hbrBackground;LPCWSTR lpszMenuName,lpszClassName;HICON hIconSm;} WNDCLASSEXW,*PWNDCLASSEXW,*LPWNDCLASSEXW;
typedef struct tagCREATESTRUCTW {LPVOID lpCreateParams;HINSTANCE hInstance;HMENU hMenu;HWND hwndParent;int cy,cx,y,x;LONG style;LPCWSTR lpszName,lpszClass;DWORD dwExStyle;} CREATESTRUCTW,*LPCREATESTRUCTW;
typedef struct tagMENUITEMINFOW {UINT cbSize,fMask,fType,fState,wID;HMENU hSubMenu;HBITMAP hbmpChecked,hbmpUnchecked;ULONG_PTR dwItemData;LPWSTR dwTypeData;UINT cch;HBITMAP hbmpItem;} MENUITEMINFOW,*LPMENUITEMINFOW;
typedef WNDCLASSW *PWNDCLASSW,*LPWNDCLASSW;

#ifdef UNICODE
typedef WNDCLASSW WNDCLASS;
typedef PWNDCLASSW PWNDCLASS;
typedef LPWNDCLASSW LPWNDCLASS;
typedef WNDCLASSEXW WNDCLASSEX;
typedef PWNDCLASSEXW PWNDCLASSEX;
typedef LPWNDCLASSEXW LPWNDCLASSEX;
typedef CREATESTRUCTW CREATESTRUCT;
typedef LPCREATESTRUCTW LPCREATESTRUCT;
typedef MENUITEMINFOW MENUITEMINFO;
typedef LPMENUITEMINFOW LPMENUITEMINFO;
#else
typedef WNDCLASSA WNDCLASS;
typedef PWNDCLASSA PWNDCLASS;
typedef LPWNDCLASSA LPWNDCLASS;
typedef WNDCLASSEXA WNDCLASSEX;
typedef PWNDCLASSEXA PWNDCLASSEX;
typedef LPWNDCLASSEXA LPWNDCLASSEX;
typedef CREATESTRUCTA CREATESTRUCT;
typedef LPCREATESTRUCTA LPCREATESTRUCT;
typedef MENUITEMINFOA MENUITEMINFO;
typedef LPMENUITEMINFOA LPMENUITEMINFO;
#endif

typedef MSG *PMSG,*LPMSG;typedef PAINTSTRUCT *PPAINTSTRUCT,*LPPAINTSTRUCT;
typedef BOOL (*WNDENUMPROC)(HWND,LPARAM); typedef void (*TIMERPROC)(HWND,UINT,UINT_PTR,DWORD);
typedef INT_PTR (*DLGPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct tagWINDOWPOS {HWND hwnd,hwndInsertAfter;int x,y,cx,cy;UINT flags;} WINDOWPOS,*LPWINDOWPOS;
typedef struct tagMINMAXINFO {POINT ptReserved,ptMaxSize,ptMaxPosition,ptMinTrackSize,ptMaxTrackSize;} MINMAXINFO,*LPMINMAXINFO;
typedef struct tagWINDOWPLACEMENT {UINT length,flags,showCmd;POINT ptMinPosition,ptMaxPosition;RECT rcNormalPosition;} WINDOWPLACEMENT;
typedef struct tagMONITORINFO {DWORD cbSize;RECT rcMonitor,rcWork;DWORD dwFlags;} MONITORINFO,*LPMONITORINFO;
typedef struct tagTRACKMOUSEEVENT {DWORD cbSize,dwFlags;HWND hwndTrack;DWORD dwHoverTime;} TRACKMOUSEEVENT,*LPTRACKMOUSEEVENT;
typedef struct tagSCROLLINFO {UINT cbSize,fMask;int nMin,nMax;UINT nPage;int nPos,nTrackPos;} SCROLLINFO,*LPSCROLLINFO;
typedef struct tagCOPYDATASTRUCT {ULONG_PTR dwData;DWORD cbData;PVOID lpData;} COPYDATASTRUCT,*PCOPYDATASTRUCT;
typedef struct tagACCEL {BYTE fVirt;WORD key;WORD cmd;} ACCEL,*LPACCEL;
typedef struct tagNMHDR {HWND hwndFrom;UINT_PTR idFrom;UINT code;} NMHDR,*LPNMHDR;
typedef struct tagDRAWITEMSTRUCT {UINT CtlType,CtlID,itemID,itemAction,itemState;HWND hwndItem;HDC hDC;RECT rcItem;ULONG_PTR itemData;} DRAWITEMSTRUCT,*LPDRAWITEMSTRUCT;
typedef struct tagMEASUREITEMSTRUCT {UINT CtlType,CtlID,itemID,itemWidth,itemHeight;ULONG_PTR itemData;} MEASUREITEMSTRUCT,*LPMEASUREITEMSTRUCT;
typedef struct tagTPMPARAMS {UINT cbSize;RECT rcExclude;} TPMPARAMS,*LPTPMPARAMS;

ATOM RegisterClassExA(const WNDCLASSEXA*);
ATOM RegisterClassExW(const WNDCLASSEXW*);
BOOL UnregisterClassA(LPCSTR,HINSTANCE);
BOOL UnregisterClassW(LPCWSTR,HINSTANCE);
BOOL GetClassInfoA(HINSTANCE,LPCSTR,LPWNDCLASSA);
BOOL GetClassInfoW(HINSTANCE,LPCWSTR,LPWNDCLASSW);
BOOL GetClassInfoExA(HINSTANCE,LPCSTR,LPWNDCLASSEXA);
BOOL GetClassInfoExW(HINSTANCE,LPCWSTR,LPWNDCLASSEXW);
int GetClassNameA(HWND,LPSTR,int);
int GetClassNameW(HWND,LPWSTR,int);
int GetWindowTextA(HWND,LPSTR,int);
int GetWindowTextW(HWND,LPWSTR,int);
int GetWindowTextLengthA(HWND);
int GetWindowTextLengthW(HWND);
BOOL PeekMessageA(LPMSG,HWND,UINT,UINT,UINT);
BOOL PeekMessageW(LPMSG,HWND,UINT,UINT,UINT);
BOOL PostThreadMessageA(DWORD,UINT,WPARAM,LPARAM);
BOOL PostThreadMessageW(DWORD,UINT,WPARAM,LPARAM);
LONG GetWindowLongA(HWND,int);
LONG GetWindowLongW(HWND,int);
LONG SetWindowLongA(HWND,int,LONG);
LONG SetWindowLongW(HWND,int,LONG);
LONG_PTR GetWindowLongPtrA(HWND,int);
LONG_PTR GetWindowLongPtrW(HWND,int);
LONG_PTR SetWindowLongPtrA(HWND,int,LONG_PTR);
LONG_PTR SetWindowLongPtrW(HWND,int,LONG_PTR);
ULONG_PTR GetClassLongPtrA(HWND,int);
ULONG_PTR GetClassLongPtrW(HWND,int);
LRESULT CallWindowProcA(WNDPROC,HWND,UINT,WPARAM,LPARAM);
LRESULT CallWindowProcW(WNDPROC,HWND,UINT,WPARAM,LPARAM);
HWND FindWindowA(LPCSTR,LPCSTR);
HWND FindWindowW(LPCWSTR,LPCWSTR);
HWND FindWindowExA(HWND,HWND,LPCSTR,LPCSTR);
HWND FindWindowExW(HWND,HWND,LPCWSTR,LPCWSTR);
int LoadStringA(HINSTANCE,UINT,LPSTR,int);
int LoadStringW(HINSTANCE,UINT,LPWSTR,int);
HANDLE LoadImageA(HINSTANCE,LPCSTR,UINT,int,int,UINT);
HANDLE LoadImageW(HINSTANCE,LPCWSTR,UINT,int,int,UINT);
HBITMAP LoadBitmapA(HINSTANCE,LPCSTR);
HBITMAP LoadBitmapW(HINSTANCE,LPCWSTR);
HMENU LoadMenuA(HINSTANCE,LPCSTR);
HMENU LoadMenuW(HINSTANCE,LPCWSTR);
HACCEL LoadAcceleratorsA(HINSTANCE,LPCSTR);
HACCEL LoadAcceleratorsW(HINSTANCE,LPCWSTR);
int TranslateAcceleratorA(HWND,HACCEL,LPMSG);
int TranslateAcceleratorW(HWND,HACCEL,LPMSG);
BOOL IsDialogMessageA(HWND,LPMSG);
BOOL IsDialogMessageW(HWND,LPMSG);
INT_PTR DialogBoxParamA(HINSTANCE,LPCSTR,HWND,DLGPROC,LPARAM);
INT_PTR DialogBoxParamW(HINSTANCE,LPCWSTR,HWND,DLGPROC,LPARAM);
HWND CreateDialogParamA(HINSTANCE,LPCSTR,HWND,DLGPROC,LPARAM);
HWND CreateDialogParamW(HINSTANCE,LPCWSTR,HWND,DLGPROC,LPARAM);
BOOL SetDlgItemTextA(HWND,int,LPCSTR);
BOOL SetDlgItemTextW(HWND,int,LPCWSTR);
UINT GetDlgItemTextA(HWND,int,LPSTR,int);
UINT GetDlgItemTextW(HWND,int,LPWSTR,int);
LRESULT SendDlgItemMessageA(HWND,int,UINT,WPARAM,LPARAM);
LRESULT SendDlgItemMessageW(HWND,int,UINT,WPARAM,LPARAM);
BOOL AppendMenuA(HMENU,UINT,UINT_PTR,LPCSTR);
BOOL AppendMenuW(HMENU,UINT,UINT_PTR,LPCWSTR);
BOOL InsertMenuA(HMENU,UINT,UINT,UINT_PTR,LPCSTR);
BOOL InsertMenuW(HMENU,UINT,UINT,UINT_PTR,LPCWSTR);
BOOL GetMenuItemInfoA(HMENU,UINT,BOOL,LPMENUITEMINFOA);
BOOL GetMenuItemInfoW(HMENU,UINT,BOOL,LPMENUITEMINFOW);
BOOL GetMonitorInfoA(HMONITOR,LPMONITORINFO);
BOOL GetMonitorInfoW(HMONITOR,LPMONITORINFO);
int DrawTextA(HDC,LPCSTR,int,LPRECT,UINT);
int DrawTextW(HDC,LPCWSTR,int,LPRECT,UINT);
int MessageBoxExA(HWND,LPCSTR,LPCSTR,UINT,WORD);
int MessageBoxExW(HWND,LPCWSTR,LPCWSTR,UINT,WORD);
BOOL EnumWindows(WNDENUMPROC,LPARAM);
BOOL EnumChildWindows(HWND,WNDENUMPROC,LPARAM);
BOOL IsWindow(HWND);
BOOL IsWindowVisible(HWND);
BOOL IsWindowEnabled(HWND);
BOOL EnableWindow(HWND,BOOL);
BOOL IsIconic(HWND);
BOOL IsZoomed(HWND);
BOOL IsChild(HWND,HWND);
BOOL IsWindowUnicode(HWND);
BOOL IsMenu(HMENU);
BOOL IsRectEmpty(LPCRECT);
BOOL EqualRect(LPCRECT,LPCRECT);
BOOL CopyRect(LPRECT,LPCRECT);
BOOL SetRect(LPRECT,int,int,int,int);
BOOL SetRectEmpty(LPRECT);
BOOL OffsetRect(LPRECT,int,int);
BOOL InflateRect(LPRECT,int,int);
BOOL IntersectRect(LPRECT,LPCRECT,LPCRECT);
BOOL UnionRect(LPRECT,LPCRECT,LPCRECT);
BOOL SubtractRect(LPRECT,LPCRECT,LPCRECT);
BOOL PtInRect(LPCRECT,POINT);
BOOL GetWindowRect(HWND,LPRECT);
BOOL GetWindowPlacement(HWND,WINDOWPLACEMENT*);
BOOL SetWindowPlacement(HWND,const WINDOWPLACEMENT*);
BOOL AdjustWindowRect(LPRECT,DWORD,BOOL);
BOOL AdjustWindowRectEx(LPRECT,DWORD,BOOL,DWORD);
BOOL MoveWindow(HWND,int,int,int,int,BOOL);
BOOL SetWindowPos(HWND,HWND,int,int,int,int,UINT);
BOOL BringWindowToTop(HWND);
BOOL CloseWindow(HWND);
BOOL OpenIcon(HWND);
BOOL ShowWindowAsync(HWND,int);
BOOL RedrawWindow(HWND,LPCRECT,HRGN,UINT);
BOOL InvalidateRect(HWND,LPCRECT,BOOL);
BOOL ValidateRect(HWND,LPCRECT);
BOOL GetUpdateRect(HWND,LPRECT,BOOL);
BOOL ScreenToClient(HWND,LPPOINT);
BOOL ClientToScreen(HWND,LPPOINT);
int MapWindowPoints(HWND,HWND,LPPOINT,UINT);
HWND GetDesktopWindow(void);
HWND GetParent(HWND);
HWND GetWindow(HWND,UINT);
HWND GetAncestor(HWND,UINT);
HWND GetTopWindow(HWND);
HWND SetParent(HWND,HWND);
HWND GetForegroundWindow(void);
BOOL SetForegroundWindow(HWND);
HWND GetActiveWindow(void);
HWND SetActiveWindow(HWND);
HWND GetFocus(void);
HWND SetFocus(HWND);
HWND GetCapture(void);
HWND SetCapture(HWND);
BOOL ReleaseCapture(void);
HWND WindowFromPoint(POINT);
DWORD GetWindowThreadProcessId(HWND,LPDWORD);
BOOL GetCursorPos(LPPOINT);
BOOL SetCursorPos(int,int);
HCURSOR SetCursor(HCURSOR);
HCURSOR GetCursor(void);
int ShowCursor(BOOL);
BOOL DestroyCursor(HCURSOR);
BOOL DestroyIcon(HICON);
BOOL TrackMouseEvent(LPTRACKMOUSEEVENT);
UINT GetDoubleClickTime(void);
int GetSystemMetrics(int);
COLORREF GetSysColor(int);
HBRUSH GetSysColorBrush(int);
HDC GetWindowDC(HWND);
int FillRect(HDC,LPCRECT,HBRUSH);
int FrameRect(HDC,LPCRECT,HBRUSH);
BOOL InvertRect(HDC,LPCRECT);
BOOL DrawFocusRect(HDC,LPCRECT);
BOOL DrawIcon(HDC,int,int,HICON);
BOOL DrawIconEx(HDC,int,int,HICON,int,int,UINT,HBRUSH,UINT);
BOOL MessageBeep(UINT);
BOOL WaitMessage(void);
LONG GetMessageTime(void);
DWORD GetMessagePos(void);
UINT_PTR SetTimer(HWND,UINT_PTR,UINT,TIMERPROC);
BOOL KillTimer(HWND,UINT_PTR);
BOOL EndDialog(HWND,INT_PTR);
HWND GetDlgItem(HWND,int);
int GetDlgCtrlID(HWND);
BOOL SetDlgItemInt(HWND,int,UINT,BOOL);
UINT GetDlgItemInt(HWND,int,BOOL*,BOOL);
BOOL CheckDlgButton(HWND,int,UINT);
UINT IsDlgButtonChecked(HWND,int);
HMENU CreateMenu(void);
HMENU CreatePopupMenu(void);
HMENU GetMenu(HWND);
BOOL SetMenu(HWND,HMENU);
BOOL DestroyMenu(HMENU);
BOOL DrawMenuBar(HWND);
HMENU GetSubMenu(HMENU,int);
int GetMenuItemCount(HMENU);
UINT GetMenuItemID(HMENU,int);
BOOL DeleteMenu(HMENU,UINT,UINT);
BOOL RemoveMenu(HMENU,UINT,UINT);
BOOL TrackPopupMenu(HMENU,UINT,int,int,int,HWND,LPCRECT);
BOOL TrackPopupMenuEx(HMENU,UINT,int,int,HWND,LPTPMPARAMS);
BOOL ShowScrollBar(HWND,int,BOOL);
BOOL GetScrollInfo(HWND,int,LPSCROLLINFO);
int SetScrollInfo(HWND,int,const SCROLLINFO*,BOOL);
HMONITOR MonitorFromWindow(HWND,DWORD);
HMONITOR MonitorFromPoint(POINT,DWORD);
HMONITOR MonitorFromRect(LPCRECT,DWORD);
UINT GetDpiForWindow(HWND);
UINT GetDpiForSystem(void);
BOOL AdjustWindowRectExForDpi(LPRECT,DWORD,BOOL,DWORD,UINT);
int GetSystemMetricsForDpi(int,UINT);

#ifdef UNICODE
#define CreateWindow CreateWindowW
#define DialogBox DialogBoxW
#define CreateDialog CreateDialogW
#else
#define CreateWindow CreateWindowA
#define DialogBox DialogBoxA
#define CreateDialog CreateDialogA
#endif

#define HWND_TOP ((HWND)0)
#define HWND_BOTTOM ((HWND)1)
#define HWND_TOPMOST ((HWND)-1)
#define HWND_NOTOPMOST ((HWND)-2)
#define HWND_MESSAGE ((HWND)-3)
#define HWND_BROADCAST ((HWND)0xffff)
#define CS_VREDRAW 1
#define CS_HREDRAW 2
#define CS_DBLCLKS 8
#define CS_OWNDC 32
#define CS_CLASSDC 64
#define CS_PARENTDC 128
#define CS_NOCLOSE 512
#define CS_SAVEBITS 2048
#define CS_BYTEALIGNCLIENT 4096
#define CS_BYTEALIGNWINDOW 8192
#define CS_GLOBALCLASS 16384
#define CS_DROPSHADOW 0x20000
#define WS_OVERLAPPED 0
#define WS_POPUP 0x80000000L
#define WS_CHILD 0x40000000L
#define WS_MINIMIZE 0x20000000L
#define WS_DISABLED 0x08000000L
#define WS_CLIPSIBLINGS 0x04000000L
#define WS_CLIPCHILDREN 0x02000000L
#define WS_MAXIMIZE 0x01000000L
#define WS_CAPTION 0xc00000L
#define WS_BORDER 0x800000L
#define WS_DLGFRAME 0x400000L
#define WS_VSCROLL 0x200000L
#define WS_HSCROLL 0x100000L
#define WS_SYSMENU 0x80000L
#define WS_THICKFRAME 0x40000L
#define WS_GROUP 0x20000L
#define WS_TABSTOP 0x10000L
#define WS_MINIMIZEBOX 0x20000L
#define WS_MAXIMIZEBOX 0x10000L
#define WS_TILED 0
#define WS_ICONIC WS_MINIMIZE
#define WS_SIZEBOX WS_THICKFRAME
#define WS_POPUPWINDOW 0x80880000L
#define WS_CHILDWINDOW WS_CHILD
#define WS_TILEDWINDOW WS_OVERLAPPEDWINDOW
#define WS_EX_DLGMODALFRAME 1
#define WS_EX_NOPARENTNOTIFY 4
#define WS_EX_TOPMOST 8
#define WS_EX_ACCEPTFILES 16
#define WS_EX_TRANSPARENT 32
#define WS_EX_TOOLWINDOW 128
#define WS_EX_WINDOWEDGE 256
#define WS_EX_CLIENTEDGE 512
#define WS_EX_CONTEXTHELP 1024
#define WS_EX_RIGHT 4096
#define WS_EX_LEFT 0
#define WS_EX_STATICEDGE 0x20000
#define WS_EX_APPWINDOW 0x40000
#define WS_EX_LAYERED 0x80000
#define WS_EX_NOACTIVATE 0x08000000
#define SW_NORMAL 1
#define SW_SHOWMINIMIZED 2
#define SW_SHOWMAXIMIZED 3
#define SW_MAXIMIZE 3
#define SW_SHOWNOACTIVATE 4
#define SW_MINIMIZE 6
#define SW_SHOWMINNOACTIVE 7
#define SW_SHOWNA 8
#define SW_RESTORE 9
#define SW_SHOWDEFAULT 10
#define SW_FORCEMINIMIZE 11
#define SWP_NOSIZE 1
#define SWP_NOMOVE 2
#define SWP_NOZORDER 4
#define SWP_NOREDRAW 8
#define SWP_NOACTIVATE 16
#define SWP_FRAMECHANGED 32
#define SWP_SHOWWINDOW 64
#define SWP_HIDEWINDOW 128
#define SWP_NOCOPYBITS 256
#define SWP_NOOWNERZORDER 512
#define SWP_NOSENDCHANGING 1024
#define SWP_ASYNCWINDOWPOS 0x4000
#define GWLP_WNDPROC (-4)
#define GWLP_HINSTANCE (-6)
#define GWLP_HWNDPARENT (-8)
#define GWLP_ID (-12)
#define GWL_STYLE (-16)
#define GWL_EXSTYLE (-20)
#define GWLP_USERDATA (-21)
#define GW_HWNDFIRST 0
#define GW_HWNDLAST 1
#define GW_HWNDNEXT 2
#define GW_HWNDPREV 3
#define GW_OWNER 4
#define GW_CHILD 5
#define GA_PARENT 1
#define GA_ROOT 2
#define GA_ROOTOWNER 3
#define PM_NOREMOVE 0
#define PM_REMOVE 1
#define PM_NOYIELD 2
#define MB_ABORTRETRYIGNORE 2
#define MB_YESNOCANCEL 3
#define MB_RETRYCANCEL 5
#define MB_CANCELTRYCONTINUE 6
#define MB_ICONHAND 16
#define MB_ICONQUESTION 32
#define MB_ICONEXCLAMATION 48
#define MB_ICONWARNING 48
#define MB_ICONASTERISK 64
#define MB_ICONSTOP 16
#define MB_DEFBUTTON1 0
#define MB_DEFBUTTON2 256
#define MB_DEFBUTTON3 512
#define MB_DEFBUTTON4 768
#define MB_SYSTEMMODAL 4096
#define MB_TASKMODAL 8192
#define MB_TOPMOST 0x40000
#define MB_SETFOREGROUND 0x10000
#define IDABORT 3
#define IDRETRY 4
#define IDIGNORE 5
#define IDYES 6
#define IDNO 7
#define IDCLOSE 8
#define IDHELP 9
#define IDTRYAGAIN 10
#define IDCONTINUE 11
#define IDC_IBEAM MAKEINTRESOURCE(32513)
#define IDC_WAIT MAKEINTRESOURCE(32514)
#define IDC_CROSS MAKEINTRESOURCE(32515)
#define IDC_HAND MAKEINTRESOURCE(32649)
#define IDI_APPLICATION MAKEINTRESOURCE(32512)
#define IDI_ERROR MAKEINTRESOURCE(32513)
#define IDI_QUESTION MAKEINTRESOURCE(32514)
#define IDI_WARNING MAKEINTRESOURCE(32515)
#define IDI_INFORMATION MAKEINTRESOURCE(32516)
#define MF_STRING 0
#define MF_POPUP 16
#define MF_SEPARATOR 2048
#define MF_CHECKED 8
#define MF_UNCHECKED 0
#define MF_BYCOMMAND 0
#define MF_BYPOSITION 1024
#define MF_GRAYED 1
#define MF_DISABLED 2
#define MF_ENABLED 0
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define SM_CXVSCROLL 2
#define SM_CYHSCROLL 3
#define SM_CYCAPTION 4
#define SM_CXBORDER 5
#define SM_CYBORDER 6
#define SM_CXICON 11
#define SM_CYICON 12
#define SM_CXCURSOR 13
#define SM_CYCURSOR 14
#define SM_CXFULLSCREEN 16
#define SM_CYFULLSCREEN 17
#define SM_CMONITORS 80
#define DT_TOP 0
#define DT_LEFT 0
#define DT_CENTER 1
#define DT_RIGHT 2
#define DT_VCENTER 4
#define DT_BOTTOM 8
#define DT_WORDBREAK 16
#define DT_SINGLELINE 32
#define DT_EXPANDTABS 64
#define DT_NOCLIP 256
#define DT_CALCRECT 1024
#define DT_NOPREFIX 2048
#define DT_END_ELLIPSIS 32768
#define COLOR_WINDOWTEXT 8
#define COLOR_BTNFACE 15
#define COLOR_BTNTEXT 18
#define COLOR_HIGHLIGHT 13
#define COLOR_HIGHLIGHTTEXT 14
#define COLOR_MENU 4
#define COLOR_BACKGROUND 1
#define TME_HOVER 1
#define TME_LEAVE 2
#define HOVER_DEFAULT 0xffffffffUL
#define MONITOR_DEFAULTTONULL 0
#define MONITOR_DEFAULTTOPRIMARY 1
#define MONITOR_DEFAULTTONEAREST 2
#define MONITORINFOF_PRIMARY 1
#define BS_PUSHBUTTON 0
#define BS_DEFPUSHBUTTON 1
#define BS_CHECKBOX 2
#define BS_AUTOCHECKBOX 3
#define BS_RADIOBUTTON 4
#define BS_GROUPBOX 7
#define BN_CLICKED 0
#define BST_UNCHECKED 0
#define BST_CHECKED 1
#define ES_LEFT 0
#define ES_CENTER 1
#define ES_RIGHT 2
#define ES_MULTILINE 4
#define ES_AUTOHSCROLL 128
#define ES_READONLY 2048
#define SS_LEFT 0
#define SS_CENTER 1
#define SS_RIGHT 2
#define WM_NULL 0
#define WM_MOVE 3
#define WM_SIZE 5
#define WM_ACTIVATE 6
#define WM_SETFOCUS 7
#define WM_KILLFOCUS 8
#define WM_ENABLE 10
#define WM_SETREDRAW 11
#define WM_SETTEXT 12
#define WM_GETTEXT 13
#define WM_GETTEXTLENGTH 14
#define WM_QUERYENDSESSION 17
#define WM_QUERYOPEN 19
#define WM_ERASEBKGND 20
#define WM_SYSCOLORCHANGE 21
#define WM_ENDSESSION 22
#define WM_SHOWWINDOW 24
#define WM_SETTINGCHANGE 26
#define WM_DEVMODECHANGE 27
#define WM_ACTIVATEAPP 28
#define WM_FONTCHANGE 29
#define WM_TIMECHANGE 30
#define WM_CANCELMODE 31
#define WM_SETCURSOR 32
#define WM_MOUSEACTIVATE 33
#define WM_CHILDACTIVATE 34
#define WM_QUEUESYNC 35
#define WM_GETMINMAXINFO 36
#define WM_DRAWITEM 43
#define WM_MEASUREITEM 44
#define WM_DELETEITEM 45
#define WM_VKEYTOITEM 46
#define WM_CHARTOITEM 47
#define WM_SETFONT 48
#define WM_GETFONT 49
#define WM_SETHOTKEY 50
#define WM_GETHOTKEY 51
#define WM_GETOBJECT 61
#define WM_WINDOWPOSCHANGING 70
#define WM_WINDOWPOSCHANGED 71
#define WM_COPYDATA 74
#define WM_NOTIFY 78
#define WM_CONTEXTMENU 123
#define WM_STYLECHANGING 124
#define WM_STYLECHANGED 125
#define WM_DISPLAYCHANGE 126
#define WM_GETICON 127
#define WM_SETICON 128
#define WM_NCCREATE 129
#define WM_NCDESTROY 130
#define WM_NCCALCSIZE 131
#define WM_NCHITTEST 132
#define WM_NCPAINT 133
#define WM_NCACTIVATE 134
#define WM_GETDLGCODE 135
#define WM_KEYDOWN 256
#define WM_KEYUP 257
#define WM_CHAR 258
#define WM_DEADCHAR 259
#define WM_SYSKEYDOWN 260
#define WM_SYSKEYUP 261
#define WM_SYSCHAR 262
#define WM_SYSDEADCHAR 263
#define WM_INITDIALOG 272
#define WM_SYSCOMMAND 274
#define WM_TIMER 275
#define WM_HSCROLL 276
#define WM_VSCROLL 277
#define WM_INITMENU 278
#define WM_INITMENUPOPUP 279
#define WM_MENUSELECT 287
#define WM_MENUCHAR 288
#define WM_ENTERIDLE 289
#define WM_CTLCOLORMSGBOX 306
#define WM_CTLCOLOREDIT 307
#define WM_CTLCOLORLISTBOX 308
#define WM_CTLCOLORBTN 309
#define WM_CTLCOLORDLG 310
#define WM_CTLCOLORSCROLLBAR 311
#define WM_CTLCOLORSTATIC 312
#define WM_MOUSEMOVE 512
#define WM_LBUTTONDOWN 513
#define WM_LBUTTONUP 514
#define WM_LBUTTONDBLCLK 515
#define WM_RBUTTONDOWN 516
#define WM_RBUTTONUP 517
#define WM_RBUTTONDBLCLK 518
#define WM_MBUTTONDOWN 519
#define WM_MBUTTONUP 520
#define WM_MBUTTONDBLCLK 521
#define WM_MOUSEWHEEL 522
#define WM_XBUTTONDOWN 523
#define WM_XBUTTONUP 524
#define WM_XBUTTONDBLCLK 525
#define WM_MOUSEHWHEEL 526
#define WM_PARENTNOTIFY 528
#define WM_ENTERMENULOOP 529
#define WM_EXITMENULOOP 530
#define WM_NEXTMENU 531
#define WM_SIZING 532
#define WM_CAPTURECHANGED 533
#define WM_MOVING 534
#define WM_ENTERSIZEMOVE 561
#define WM_EXITSIZEMOVE 562
#define WM_DROPFILES 563
#define WM_MOUSEHOVER 673
#define WM_MOUSELEAVE 675
#define WM_DPICHANGED 736
#define WM_CUT 768
#define WM_COPY 769
#define WM_PASTE 770
#define WM_CLEAR 771
#define WM_UNDO 772
#define WM_USER 1024
#define WM_APP 32768
#define VK_LBUTTON 1
#define VK_RBUTTON 2
#define VK_CANCEL 3
#define VK_MBUTTON 4
#define VK_XBUTTON1 5
#define VK_XBUTTON2 6
#define VK_BACK 8
#define VK_TAB 9
#define VK_CLEAR 12
#define VK_RETURN 13
#define VK_SHIFT 16
#define VK_CONTROL 17
#define VK_MENU 18
#define VK_PAUSE 19
#define VK_CAPITAL 20
#define VK_ESCAPE 27
#define VK_SPACE 32
#define VK_PRIOR 33
#define VK_NEXT 34
#define VK_END 35
#define VK_HOME 36
#define VK_LEFT 37
#define VK_UP 38
#define VK_RIGHT 39
#define VK_DOWN 40
#define VK_SELECT 41
#define VK_PRINT 42
#define VK_EXECUTE 43
#define VK_SNAPSHOT 44
#define VK_INSERT 45
#define VK_DELETE 46
#define VK_HELP 47
#define VK_LWIN 91
#define VK_RWIN 92
#define VK_APPS 93
#define VK_NUMPAD0 96
#define VK_NUMPAD1 97
#define VK_NUMPAD2 98
#define VK_NUMPAD3 99
#define VK_NUMPAD4 100
#define VK_NUMPAD5 101
#define VK_NUMPAD6 102
#define VK_NUMPAD7 103
#define VK_NUMPAD8 104
#define VK_NUMPAD9 105
#define VK_MULTIPLY 106
#define VK_ADD 107
#define VK_SEPARATOR 108
#define VK_SUBTRACT 109
#define VK_DECIMAL 110
#define VK_DIVIDE 111
#define VK_F1 112
#define VK_F2 113
#define VK_F3 114
#define VK_F4 115
#define VK_F5 116
#define VK_F6 117
#define VK_F7 118
#define VK_F8 119
#define VK_F9 120
#define VK_F10 121
#define VK_F11 122
#define VK_F12 123
#define VK_F13 124
#define VK_F14 125
#define VK_F15 126
#define VK_F16 127
#define VK_F17 128
#define VK_F18 129
#define VK_F19 130
#define VK_F20 131
#define VK_F21 132
#define VK_F22 133
#define VK_F23 134
#define VK_F24 135
#define VK_NUMLOCK 144
#define VK_SCROLL 145
#define VK_LSHIFT 160
#define VK_RSHIFT 161
#define VK_LCONTROL 162
#define VK_RCONTROL 163
#define VK_LMENU 164
#define VK_RMENU 165
#define BM_GETCHECK 240
#define BM_SETCHECK 241
#define BM_GETSTATE 242
#define BM_SETSTATE 243
#define BM_SETSTYLE 244
#define BM_CLICK 245
#define WHEEL_DELTA 120
#define MK_LBUTTON 1
#define MK_RBUTTON 2
#define MK_SHIFT 4
#define MK_CONTROL 8
#define MK_MBUTTON 16
#define GET_WHEEL_DELTA_WPARAM(w) ((short)HIWORD(w))
#define GET_KEYSTATE_WPARAM(w) LOWORD(w)

int MessageBoxA(HWND,LPCSTR,LPCSTR,UINT);

ATOM RegisterClassA(const WNDCLASSA*);

BOOL GetMessageA(MSG*,HWND,UINT,UINT);

LRESULT DispatchMessageA(const MSG*);

LRESULT DefWindowProcA(HWND,UINT,WPARAM,LPARAM);

HCURSOR LoadCursorA(HINSTANCE,LPCSTR);

HICON LoadIconA(HINSTANCE,LPCSTR);

BOOL SetWindowTextA(HWND,LPCSTR);

LRESULT SendMessageA(HWND,UINT,WPARAM,LPARAM);

BOOL PostMessageA(HWND,UINT,WPARAM,LPARAM);

#ifdef UNICODE
#define MessageBox MessageBoxW
#define RegisterClass RegisterClassW
#define CreateWindowEx CreateWindowExW
#define GetMessage GetMessageW
#define DispatchMessage DispatchMessageW
#define DefWindowProc DefWindowProcW
#define LoadCursor LoadCursorW
#define LoadIcon LoadIconW
#define SetWindowText SetWindowTextW
#define SendMessage SendMessageW
#define PostMessage PostMessageW
#define RegisterClassEx RegisterClassExW
#define UnregisterClass UnregisterClassW
#define GetClassInfo GetClassInfoW
#define GetClassInfoEx GetClassInfoExW
#define GetClassName GetClassNameW
#define GetWindowText GetWindowTextW
#define GetWindowTextLength GetWindowTextLengthW
#define PeekMessage PeekMessageW
#define PostThreadMessage PostThreadMessageW
#define GetWindowLong GetWindowLongW
#define SetWindowLong SetWindowLongW
#define GetWindowLongPtr GetWindowLongPtrW
#define SetWindowLongPtr SetWindowLongPtrW
#define GetClassLongPtr GetClassLongPtrW
#define CallWindowProc CallWindowProcW
#define FindWindow FindWindowW
#define FindWindowEx FindWindowExW
#define LoadString LoadStringW
#define LoadImage LoadImageW
#define LoadBitmap LoadBitmapW
#define LoadMenu LoadMenuW
#define LoadAccelerators LoadAcceleratorsW
#define TranslateAccelerator TranslateAcceleratorW
#define IsDialogMessage IsDialogMessageW
#define DialogBoxParam DialogBoxParamW
#define CreateDialogParam CreateDialogParamW
#define SetDlgItemText SetDlgItemTextW
#define GetDlgItemText GetDlgItemTextW
#define SendDlgItemMessage SendDlgItemMessageW
#define AppendMenu AppendMenuW
#define InsertMenu InsertMenuW
#define GetMenuItemInfo GetMenuItemInfoW
#define GetMonitorInfo GetMonitorInfoW
#define DrawText DrawTextW
#define MessageBoxEx MessageBoxExW
#else
#define MessageBox MessageBoxA
#define RegisterClass RegisterClassA
#define CreateWindowEx CreateWindowExA
#define GetMessage GetMessageA
#define DispatchMessage DispatchMessageA
#define DefWindowProc DefWindowProcA
#define LoadCursor LoadCursorA
#define LoadIcon LoadIconA
#define SetWindowText SetWindowTextA
#define SendMessage SendMessageA
#define PostMessage PostMessageA
#define RegisterClassEx RegisterClassExA
#define UnregisterClass UnregisterClassA
#define GetClassInfo GetClassInfoA
#define GetClassInfoEx GetClassInfoExA
#define GetClassName GetClassNameA
#define GetWindowText GetWindowTextA
#define GetWindowTextLength GetWindowTextLengthA
#define PeekMessage PeekMessageA
#define PostThreadMessage PostThreadMessageA
#define GetWindowLong GetWindowLongA
#define SetWindowLong SetWindowLongA
#define GetWindowLongPtr GetWindowLongPtrA
#define SetWindowLongPtr SetWindowLongPtrA
#define GetClassLongPtr GetClassLongPtrA
#define CallWindowProc CallWindowProcA
#define FindWindow FindWindowA
#define FindWindowEx FindWindowExA
#define LoadString LoadStringA
#define LoadImage LoadImageA
#define LoadBitmap LoadBitmapA
#define LoadMenu LoadMenuA
#define LoadAccelerators LoadAcceleratorsA
#define TranslateAccelerator TranslateAcceleratorA
#define IsDialogMessage IsDialogMessageA
#define DialogBoxParam DialogBoxParamA
#define CreateDialogParam CreateDialogParamA
#define SetDlgItemText SetDlgItemTextA
#define GetDlgItemText GetDlgItemTextA
#define SendDlgItemMessage SendDlgItemMessageA
#define AppendMenu AppendMenuA
#define InsertMenu InsertMenuA
#define GetMenuItemInfo GetMenuItemInfoA
#define GetMonitorInfo GetMonitorInfoA
#define DrawText DrawTextA
#define MessageBoxEx MessageBoxExA
#endif

HWND CreateWindowExA(DWORD,LPCSTR,LPCSTR,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,LPVOID);


typedef HANDLE HKL,HDWP;
typedef BOOL (*MONITORENUMPROC)(HMONITOR,HDC,LPRECT,LPARAM);
typedef LRESULT (*HOOKPROC)(int,WPARAM,LPARAM);
typedef struct tagLASTINPUTINFO { UINT cbSize; DWORD dwTime; } LASTINPUTINFO,*PLASTINPUTINFO;
typedef struct tagCURSORINFO { DWORD cbSize,flags; HCURSOR hCursor; POINT ptScreenPos; } CURSORINFO,*PCURSORINFO;
typedef struct tagICONINFO { BOOL fIcon; DWORD xHotspot,yHotspot; HBITMAP hbmMask,hbmColor; } ICONINFO,*PICONINFO;
typedef struct tagWINDOWINFO {
 DWORD cbSize; RECT rcWindow,rcClient; DWORD dwStyle,dwExStyle,dwWindowStatus;
 UINT cxWindowBorders,cyWindowBorders; ATOM atomWindowType; WORD wCreatorVersion;
} WINDOWINFO,*PWINDOWINFO,*LPWINDOWINFO;
typedef struct tagCOMBOBOXINFO {
 DWORD cbSize; RECT rcItem,rcButton; DWORD stateButton; HWND hwndCombo,hwndItem,hwndList;
} COMBOBOXINFO,*PCOMBOBOXINFO,*LPCOMBOBOXINFO;
typedef struct tagGUITHREADINFO {
 DWORD cbSize,flags; HWND hwndActive,hwndFocus,hwndCapture,hwndMenuOwner,hwndMoveSize,hwndCaret; RECT rcCaret;
} GUITHREADINFO,*PGUITHREADINFO,*LPGUITHREADINFO;
typedef struct tagMENUBARINFO {
 DWORD cbSize; RECT rcBar; HMENU hMenu; HWND hwndMenu; BOOL fBarFocused:1; BOOL fFocused:1;
} MENUBARINFO,*PMENUBARINFO,*LPMENUBARINFO;
typedef struct tagMENUINFO { DWORD cbSize; DWORD fMask,dwStyle; UINT cyMax; HBRUSH hbrBack; DWORD dwContextHelpID; ULONG_PTR dwMenuData; } MENUINFO,*LPMENUINFO;
typedef const MENUINFO *LPCMENUINFO;
typedef struct tagSCROLLBARINFO { DWORD cbSize; RECT rcScrollBar; int dxyLineButton,xyThumbTop,xyThumbBottom,reserved; DWORD rgstate[6]; } SCROLLBARINFO,*PSCROLLBARINFO,*LPSCROLLBARINFO;
typedef struct tagTITLEBARINFO { DWORD cbSize; RECT rcTitleBar; DWORD rgstate[6]; } TITLEBARINFO,*PTITLEBARINFO,*LPTITLEBARINFO;

BOOL GetWindowInfo(HWND,PWINDOWINFO);
BOOL GetGUIThreadInfo(DWORD,PGUITHREADINFO);
BOOL GetLastInputInfo(PLASTINPUTINFO);
BOOL GetComboBoxInfo(HWND,PCOMBOBOXINFO);
BOOL GetTitleBarInfo(HWND,PTITLEBARINFO);
BOOL GetScrollBarInfo(HWND,LONG,PSCROLLBARINFO);
BOOL GetCursorInfo(PCURSORINFO);
BOOL GetIconInfo(HICON,PICONINFO);
HICON CreateIconIndirect(PICONINFO);
HICON CopyIcon(HICON);
BOOL ClipCursor(LPCRECT);
BOOL GetClipCursor(LPRECT);
BOOL GetPhysicalCursorPos(LPPOINT);
BOOL SetPhysicalCursorPos(int,int);
BOOL SetSystemCursor(HCURSOR,DWORD);
BOOL CreateCaret(HWND,HBITMAP,int,int);
BOOL DestroyCaret(void);
BOOL ShowCaret(HWND);
BOOL HideCaret(HWND);
BOOL SetCaretPos(int,int);
BOOL GetCaretPos(LPPOINT);
UINT GetCaretBlinkTime(void);
BOOL SetCaretBlinkTime(UINT);
BOOL SetDoubleClickTime(UINT);
SHORT GetAsyncKeyState(int);
SHORT GetKeyState(int);
BOOL GetKeyboardState(LPBYTE);
BOOL SetKeyboardState(LPBYTE);
int GetKeyboardType(int);
HKL GetKeyboardLayout(DWORD);
int GetKeyboardLayoutList(int,HKL*);
HKL ActivateKeyboardLayout(HKL,UINT);
BOOL UnloadKeyboardLayout(HKL);
HKL LoadKeyboardLayoutA(LPCSTR,UINT);
HKL LoadKeyboardLayoutW(LPCWSTR,UINT);
BOOL GetKeyboardLayoutNameA(LPSTR);
BOOL GetKeyboardLayoutNameW(LPWSTR);
int GetKeyNameTextA(LONG,LPSTR,int);
int GetKeyNameTextW(LONG,LPWSTR,int);
UINT MapVirtualKeyA(UINT,UINT);
UINT MapVirtualKeyW(UINT,UINT);
UINT MapVirtualKeyExA(UINT,UINT,HKL);
UINT MapVirtualKeyExW(UINT,UINT,HKL);
BOOL GetInputState(void);
DWORD GetQueueStatus(UINT);
LPARAM GetMessageExtraInfo(void);
LPARAM SetMessageExtraInfo(LPARAM);
BOOL InSendMessage(void);
DWORD InSendMessageEx(LPVOID);
BOOL ReplyMessage(LRESULT);
BOOL CallMsgFilterA(LPMSG,int);
BOOL CallMsgFilterW(LPMSG,int);
BOOL AttachThreadInput(DWORD,DWORD,BOOL);
BOOL RegisterHotKey(HWND,int,UINT,UINT);
BOOL UnregisterHotKey(HWND,int);
BOOL EnumDisplayMonitors(HDC,LPCRECT,MONITORENUMPROC,LPARAM);
BOOL EnumDesktopWindows(HDESK,WNDENUMPROC,LPARAM);
BOOL EnumThreadWindows(DWORD,WNDENUMPROC,LPARAM);
HWND GetShellWindow(void);
HWND GetLastActivePopup(HWND);
HWND GetNextDlgGroupItem(HWND,HWND,BOOL);
HWND GetNextDlgTabItem(HWND,HWND,BOOL);
LONG GetDialogBaseUnits(void);
BOOL MapDialogRect(HWND,LPRECT);
BOOL IsHungAppWindow(HWND);
BOOL IsGUIThread(BOOL);
BOOL IsProcessDPIAware(void);
BOOL SetProcessDPIAware(void);
BOOL ShowOwnedPopups(HWND,BOOL);
BOOL AnimateWindow(HWND,DWORD,DWORD);
BOOL AllowSetForegroundWindow(DWORD);
BOOL LockSetForegroundWindow(UINT);
BOOL LockWindowUpdate(HWND);
UINT ArrangeIconicWindows(HWND);
HDWP BeginDeferWindowPos(int);
HDWP DeferWindowPos(HDWP,HWND,HWND,int,int,int,int,UINT);
BOOL EndDeferWindowPos(HDWP);
BOOL GetLayeredWindowAttributes(HWND,COLORREF*,LPBYTE,LPDWORD);
BOOL SetLayeredWindowAttributes(HWND,COLORREF,BYTE,DWORD);
BOOL GetWindowDisplayAffinity(HWND,LPDWORD);
BOOL SetWindowDisplayAffinity(HWND,DWORD);
DWORD GetWindowContextHelpId(HWND);
BOOL SetWindowContextHelpId(HWND,DWORD);
int GetWindowRgn(HWND,HRGN);
int GetWindowRgnBox(HWND,LPRECT);
int SetWindowRgn(HWND,HRGN,BOOL);
HDC GetDCEx(HWND,HRGN,DWORD);
int GetUpdateRgn(HWND,HRGN,BOOL);
BOOL InvalidateRgn(HWND,HRGN,BOOL);
BOOL ValidateRgn(HWND,HRGN);
BOOL DrawEdge(HDC,LPRECT,UINT,UINT);
BOOL DrawFrameControl(HDC,LPRECT,UINT,UINT);
BOOL DrawCaption(HWND,HDC,LPCRECT,UINT);
BOOL DrawAnimatedRects(HWND,int,LPCRECT,LPCRECT);
BOOL ScrollWindow(HWND,int,int,LPCRECT,LPCRECT);
int ScrollWindowEx(HWND,int,int,LPCRECT,LPCRECT,HRGN,LPRECT,UINT);
BOOL ScrollDC(HDC,int,int,LPCRECT,LPCRECT,HRGN,LPRECT);
BOOL EnableScrollBar(HWND,UINT,UINT);
int GetScrollPos(HWND,int);
int SetScrollPos(HWND,int,int,BOOL);
BOOL GetScrollRange(HWND,int,LPINT,LPINT);
BOOL SetScrollRange(HWND,int,int,int,BOOL);
DWORD GetListBoxInfo(HWND);
BOOL GetMenuInfo(HMENU,LPMENUINFO);
BOOL SetMenuInfo(HMENU,LPCMENUINFO);
BOOL GetMenuBarInfo(HWND,LONG,LONG,PMENUBARINFO);
HMENU GetSystemMenu(HWND,BOOL);
UINT GetMenuState(HMENU,UINT,UINT);
UINT GetMenuDefaultItem(HMENU,UINT,UINT);
BOOL SetMenuDefaultItem(HMENU,UINT,UINT);
BOOL GetMenuItemRect(HWND,HMENU,UINT,LPRECT);
BOOL SetMenuItemBitmaps(HMENU,UINT,UINT,HBITMAP,HBITMAP);
LONG GetMenuCheckMarkDimensions(void);
DWORD GetMenuContextHelpId(HMENU);
BOOL SetMenuContextHelpId(HMENU,DWORD);
BOOL CheckMenuRadioItem(HMENU,UINT,UINT,UINT,UINT);
BOOL EndMenu(void);
BOOL HiliteMenuItem(HWND,HMENU,UINT,UINT);
int MenuItemFromPoint(HWND,HMENU,POINT);
BOOL AddClipboardFormatListener(HWND);
BOOL RemoveClipboardFormatListener(HWND);
BOOL OpenClipboard(HWND);
BOOL CloseClipboard(void);
BOOL EmptyClipboard(void);
HANDLE GetClipboardData(UINT);
HANDLE SetClipboardData(UINT,HANDLE);
BOOL IsClipboardFormatAvailable(UINT);
int CountClipboardFormats(void);
UINT EnumClipboardFormats(UINT);
HWND GetClipboardOwner(void);
HWND GetOpenClipboardWindow(void);
HWND GetClipboardViewer(void);
HWND SetClipboardViewer(HWND);
BOOL ChangeClipboardChain(HWND,HWND);
DWORD GetClipboardSequenceNumber(void);
int GetPriorityClipboardFormat(UINT*,int);
BOOL GetUpdatedClipboardFormats(PUINT,UINT,PUINT);
UINT RegisterClipboardFormatA(LPCSTR);
UINT RegisterClipboardFormatW(LPCWSTR);
int GetClipboardFormatNameA(UINT,LPSTR,int);
int GetClipboardFormatNameW(UINT,LPWSTR,int);
UINT RegisterWindowMessageA(LPCSTR);
UINT RegisterWindowMessageW(LPCWSTR);
BOOL WinHelpA(HWND,LPCSTR,UINT,ULONG_PTR);
BOOL WinHelpW(HWND,LPCWSTR,UINT,ULONG_PTR);
DWORD GetGuiResources(HANDLE,DWORD);
BOOL GetProcessDefaultLayout(LPDWORD);
BOOL SetProcessDefaultLayout(DWORD);
BOOL SetSysColors(int,const int*,const COLORREF*);
#ifdef UNICODE
#define LoadKeyboardLayout LoadKeyboardLayoutW
#define GetKeyboardLayoutName GetKeyboardLayoutNameW
#define GetKeyNameText GetKeyNameTextW
#define MapVirtualKey MapVirtualKeyW
#define MapVirtualKeyEx MapVirtualKeyExW
#define CallMsgFilter CallMsgFilterW
#define RegisterClipboardFormat RegisterClipboardFormatW
#define GetClipboardFormatName GetClipboardFormatNameW
#define RegisterWindowMessage RegisterWindowMessageW
#define WinHelp WinHelpW
#else
#define LoadKeyboardLayout LoadKeyboardLayoutA
#define GetKeyboardLayoutName GetKeyboardLayoutNameA
#define GetKeyNameText GetKeyNameTextA
#define MapVirtualKey MapVirtualKeyA
#define MapVirtualKeyEx MapVirtualKeyExA
#define CallMsgFilter CallMsgFilterA
#define RegisterClipboardFormat RegisterClipboardFormatA
#define GetClipboardFormatName GetClipboardFormatNameA
#define RegisterWindowMessage RegisterWindowMessageA
#define WinHelp WinHelpA
#endif
#define CF_TEXT 1
#define CF_BITMAP 2
#define CF_METAFILEPICT 3
#define CF_SYLK 4
#define CF_DIF 5
#define CF_TIFF 6
#define CF_OEMTEXT 7
#define CF_DIB 8
#define CF_PALETTE 9
#define CF_PENDATA 10
#define CF_RIFF 11
#define CF_WAVE 12
#define CF_UNICODETEXT 13
#define CF_ENHMETAFILE 14
#define CF_HDROP 15
#define CF_LOCALE 16
#define CF_DIBV5 17
#define WM_CLIPBOARDUPDATE 0x031D
#define WM_HOTKEY 0x0312
#define MOD_ALT 1
#define MOD_CONTROL 2
#define MOD_SHIFT 4
#define MOD_WIN 8
#define MOD_NOREPEAT 0x4000
#define CURSOR_SHOWING 1
#define CURSOR_SUPPRESSED 2
#define KL_NAMELENGTH 9
#define MAPVK_VK_TO_VSC 0
#define MAPVK_VSC_TO_VK 1
#define MAPVK_VK_TO_CHAR 2
#define MAPVK_VSC_TO_VK_EX 3
#define MAPVK_VK_TO_VSC_EX 4
#define LWA_COLORKEY 1
#define LWA_ALPHA 2
#define WDA_NONE 0
#define WDA_MONITOR 1
#define WDA_EXCLUDEFROMCAPTURE 0x11
#define SB_HORZ 0
#define SB_VERT 1
#define SB_CTL 2
#define SB_BOTH 3
#define ESB_ENABLE_BOTH 0
#define ESB_DISABLE_BOTH 3
#define AW_HOR_POSITIVE 1
#define AW_HOR_NEGATIVE 2
#define AW_VER_POSITIVE 4
#define AW_VER_NEGATIVE 8
#define AW_CENTER 16
#define AW_HIDE 0x10000
#define AW_ACTIVATE 0x20000
#define AW_SLIDE 0x40000
#define AW_BLEND 0x80000
#define MIM_MAXHEIGHT 1
#define MIM_BACKGROUND 2
#define MIM_HELPID 4
#define MIM_MENUDATA 8
#define MIM_STYLE 16
#define LB_ADDSTRING 0x0180
#define LB_INSERTSTRING 0x0181
#define LB_DELETESTRING 0x0182
#define LB_SELITEMRANGEEX 0x0183
#define LB_RESETCONTENT 0x0184
#define LB_SETSEL 0x0185
#define LB_SETCURSEL 0x0186
#define LB_GETSEL 0x0187
#define LB_GETCURSEL 0x0188
#define LB_GETTEXT 0x0189
#define LB_GETTEXTLEN 0x018A
#define LB_GETCOUNT 0x018B
#define LB_SELECTSTRING 0x018C
#define LB_DIR 0x018D
#define LB_GETTOPINDEX 0x018E
#define LB_FINDSTRING 0x018F
#define LB_GETSELCOUNT 0x0190
#define LB_GETSELITEMS 0x0191
#define LB_SETTABSTOPS 0x0192
#define LB_GETHORIZONTALEXTENT 0x0193
#define LB_SETHORIZONTALEXTENT 0x0194
#define LB_SETCOLUMNWIDTH 0x0195
#define LB_ADDFILE 0x0196
#define LB_SETTOPINDEX 0x0197
#define LB_GETITEMRECT 0x0198
#define LB_GETITEMDATA 0x0199
#define LB_SETITEMDATA 0x019A
#define LB_SELITEMRANGE 0x019B
#define LB_SETANCHORINDEX 0x019C
#define LB_GETANCHORINDEX 0x019D
#define LB_SETCARETINDEX 0x019E
#define LB_GETCARETINDEX 0x019F
#define LB_SETITEMHEIGHT 0x01A0
#define LB_GETITEMHEIGHT 0x01A1
#define LB_FINDSTRINGEXACT 0x01A2
#define CB_GETEDITSEL 0x0140
#define CB_LIMITTEXT 0x0141
#define CB_SETEDITSEL 0x0142
#define CB_ADDSTRING 0x0143
#define CB_DELETESTRING 0x0144
#define CB_DIR 0x0145
#define CB_GETCOUNT 0x0146
#define CB_GETCURSEL 0x0147
#define CB_GETLBTEXT 0x0148
#define CB_GETLBTEXTLEN 0x0149
#define CB_INSERTSTRING 0x014A
#define CB_RESETCONTENT 0x014B
#define CB_FINDSTRING 0x014C
#define CB_SELECTSTRING 0x014D
#define CB_SETCURSEL 0x014E
#define CB_SHOWDROPDOWN 0x014F
#define CB_GETITEMDATA 0x0150
#define CB_SETITEMDATA 0x0151
#define CB_GETDROPPEDCONTROLRECT 0x0152
#define CB_SETITEMHEIGHT 0x0153
#define CB_GETITEMHEIGHT 0x0154
#define CB_SETEXTENDEDUI 0x0155
#define CB_GETEXTENDEDUI 0x0156
#define CB_GETDROPPEDSTATE 0x0157
#define CB_FINDSTRINGEXACT 0x0158
#define EM_GETSEL 0x00B0
#define EM_SETSEL 0x00B1
#define EM_GETRECT 0x00B2
#define EM_SETRECT 0x00B3
#define EM_SETRECTNP 0x00B4
#define EM_SCROLL 0x00B5
#define EM_LINESCROLL 0x00B6
#define EM_SCROLLCARET 0x00B7
#define EM_GETMODIFY 0x00B8
#define EM_SETMODIFY 0x00B9
#define EM_GETLINECOUNT 0x00BA
#define EM_LINEINDEX 0x00BB
#define EM_SETHANDLE 0x00BC
#define EM_GETHANDLE 0x00BD
#define EM_GETTHUMB 0x00BE
#define EM_LINELENGTH 0x00C1
#define EM_REPLACESEL 0x00C2
#define EM_GETLINE 0x00C4
#define EM_LIMITTEXT 0x00C5
#define EM_CANUNDO 0x00C6
#define EM_UNDO 0x00C7
#define EM_FMTLINES 0x00C8
#define EM_LINEFROMCHAR 0x00C9
#define EM_SETTABSTOPS 0x00CB
#define EM_SETPASSWORDCHAR 0x00CC
#define EM_EMPTYUNDOBUFFER 0x00CD
#define EM_GETFIRSTVISIBLELINE 0x00CE
#define EM_SETREADONLY 0x00CF
#define EM_SETWORDBREAKPROC 0x00D0
#define EM_GETWORDBREAKPROC 0x00D1
#define EM_GETPASSWORDCHAR 0x00D2
#define STM_SETICON 0x0170
#define STM_GETICON 0x0171
#define LB_ERR (-1)
#define LB_ERRSPACE (-2)
#define LB_OKAY (0)
#define CB_ERR (-1)
#define CB_ERRSPACE (-2)
#define CB_OKAY (0)
typedef int (*EDITWORDBREAKPROCA)(LPSTR,int,int,int);
typedef int (*EDITWORDBREAKPROCW)(LPWSTR,int,int,int);
#ifdef UNICODE
typedef EDITWORDBREAKPROCW EDITWORDBREAKPROC;
#else
typedef EDITWORDBREAKPROCA EDITWORDBREAKPROC;
#endif


#include <wingdi.h>
typedef HANDLE HRAWINPUT,HTOUCHINPUT,DPI_AWARENESS_CONTEXT;
typedef struct tagFLASHWINFO { UINT cbSize; HWND hwnd; DWORD dwFlags; UINT uCount; DWORD dwTimeout; } FLASHWINFO,*PFLASHWINFO;
typedef struct tagDRAWTEXTPARAMS { UINT cbSize; int iTabLength,iLeftMargin,iRightMargin; UINT uiLengthDrawn; } DRAWTEXTPARAMS,*LPDRAWTEXTPARAMS;
typedef struct tagNCCALCSIZE_PARAMS { RECT rgrc[3]; LPWINDOWPOS lppos; } NCCALCSIZE_PARAMS,*LPNCCALCSIZE_PARAMS;
typedef struct tagSTYLESTRUCT { DWORD styleOld,styleNew; } STYLESTRUCT,*LPSTYLESTRUCT;
typedef struct tagDELETEITEMSTRUCT { UINT CtlType,CtlID,itemID; HWND hwndItem; ULONG_PTR itemData; } DELETEITEMSTRUCT,*LPDELETEITEMSTRUCT;
typedef struct tagCOMPAREITEMSTRUCT { UINT CtlType,CtlID; HWND hwndItem; UINT itemID1; ULONG_PTR itemData1; UINT itemID2; ULONG_PTR itemData2; DWORD dwLocaleId; } COMPAREITEMSTRUCT,*LPCOMPAREITEMSTRUCT;
typedef struct tagHELPINFO { UINT cbSize; int iContextType,iCtrlId; HANDLE hItemHandle; DWORD_PTR dwContextId; POINT MousePos; } HELPINFO,*LPHELPINFO;
typedef void (*MSGBOXCALLBACK)(LPHELPINFO);
typedef void (*SENDASYNCPROC)(HWND,UINT,ULONG_PTR,LRESULT);
typedef BOOL (*DRAWSTATEPROC)(HDC,LPARAM,WPARAM,int,int);
typedef BOOL (*GRAYSTRINGPROC)(HDC,LPARAM,int);
typedef struct tagCHANGEFILTERSTRUCT { DWORD cbSize,ExtStatus; } CHANGEFILTERSTRUCT,*PCHANGEFILTERSTRUCT;
typedef struct tagCLIENTCREATESTRUCT { HANDLE hWindowMenu; UINT idFirstChild; } CLIENTCREATESTRUCT,*LPCLIENTCREATESTRUCT;
typedef struct tagMDINEXTMENU { HMENU hmenuIn,hmenuNext; HWND hwndNext; } MDINEXTMENU,*LPMDINEXTMENU;
typedef struct tagALTTABINFO { DWORD cbSize; int cItems,cColumns,cRows,iColFocus,iRowFocus,cxItem,cyItem; POINT ptStart; } ALTTABINFO,*PALTTABINFO,*LPALTTABINFO;
typedef struct tagTITLEBARINFOEX { DWORD cbSize; RECT rcTitleBar; DWORD rgstate[6]; RECT rgrect[6]; } TITLEBARINFOEX,*PTITLEBARINFOEX,*LPTITLEBARINFOEX;
typedef struct tagANIMATIONINFO { UINT cbSize; int iMinAnimate; } ANIMATIONINFO,*LPANIMATIONINFO;
typedef struct tagMINIMIZEDMETRICS { UINT cbSize; int iWidth,iHorzGap,iVertGap,iArrange; } MINIMIZEDMETRICS,*LPMINIMIZEDMETRICS;
typedef struct tagFILTERKEYS { UINT cbSize; DWORD dwFlags,iWaitMSec,iDelayMSec,iRepeatMSec,iBounceMSec; } FILTERKEYS,*LPFILTERKEYS;
typedef struct tagSTICKYKEYS { UINT cbSize; DWORD dwFlags; } STICKYKEYS,*LPSTICKYKEYS;
typedef struct tagTOGGLEKEYS { UINT cbSize; DWORD dwFlags; } TOGGLEKEYS,*LPTOGGLEKEYS;
typedef struct tagACCESSTIMEOUT { UINT cbSize; DWORD dwFlags,iTimeOutMSec; } ACCESSTIMEOUT,*LPACCESSTIMEOUT;
typedef struct tagMOUSEKEYS { UINT cbSize; DWORD dwFlags,iMaxSpeed,iTimeToMaxSpeed,iCtrlSpeed,dwReserved1,dwReserved2; } MOUSEKEYS,*LPMOUSEKEYS;
typedef struct tagAUDIODESCRIPTION { UINT cbSize; BOOL Enabled; LCID Locale; } AUDIODESCRIPTION,*LPAUDIODESCRIPTION;
typedef struct tagUPDATELAYEREDWINDOWINFO {
 DWORD cbSize; HDC hdcDst; const POINT *pptDst; const SIZE *psize; HDC hdcSrc;
 const POINT *pptSrc; COLORREF crKey; const BLENDFUNCTION *pblend; DWORD dwFlags; const RECT *prcDirty;
} UPDATELAYEREDWINDOWINFO,*PUPDATELAYEREDWINDOWINFO;
#pragma pack(push,2)
typedef struct { DWORD style,dwExtendedStyle; WORD cdit; short x,y,cx,cy; } DLGTEMPLATE,*LPDLGTEMPLATE;
typedef struct { DWORD style,dwExtendedStyle; short x,y,cx,cy; WORD id; } DLGITEMTEMPLATE,*LPDLGITEMTEMPLATE;
typedef const DLGTEMPLATE *LPCDLGTEMPLATE;
typedef struct { WORD versionNumber,offset; } MENUITEMTEMPLATEHEADER;
typedef struct { WORD mtOption,mtID; WCHAR mtString[1]; } MENUITEMTEMPLATE;
#pragma pack(pop)
typedef struct tagRAWINPUTDEVICE { USHORT usUsagePage,usUsage; DWORD dwFlags; HWND hwndTarget; } RAWINPUTDEVICE,*PRAWINPUTDEVICE,*LPRAWINPUTDEVICE;
typedef const RAWINPUTDEVICE *PCRAWINPUTDEVICE;
typedef struct tagRAWINPUTDEVICELIST { HANDLE hDevice; DWORD dwType; } RAWINPUTDEVICELIST,*PRAWINPUTDEVICELIST;
typedef struct tagRAWINPUTHEADER { DWORD dwType,dwSize; HANDLE hDevice; WPARAM wParam; } RAWINPUTHEADER,*PRAWINPUTHEADER;
typedef struct tagRAWKEYBOARD { USHORT MakeCode,Flags,Reserved,VKey; UINT Message; ULONG ExtraInformation; } RAWKEYBOARD,*PRAWKEYBOARD;
typedef struct tagRAWMOUSE {
 USHORT usFlags; union { ULONG ulButtons; struct { USHORT usButtonFlags,usButtonData; }; };
 ULONG ulRawButtons; LONG lLastX,lLastY; ULONG ulExtraInformation;
} RAWMOUSE,*PRAWMOUSE;
typedef struct tagRAWHID { DWORD dwSizeHid,dwCount; BYTE bRawData[1]; } RAWHID,*PRAWHID;
typedef struct tagRAWINPUT { RAWINPUTHEADER header; union { RAWMOUSE mouse; RAWKEYBOARD keyboard; RAWHID hid; } data; } RAWINPUT,*PRAWINPUT,*LPRAWINPUT;
typedef struct tagRID_DEVICE_INFO_MOUSE { DWORD dwId,dwNumberOfButtons,dwSampleRate; BOOL fHasHorizontalWheel; } RID_DEVICE_INFO_MOUSE,*PRID_DEVICE_INFO_MOUSE;
typedef struct tagRID_DEVICE_INFO_KEYBOARD { DWORD dwType,dwSubType,dwKeyboardMode,dwNumberOfFunctionKeys,dwNumberOfIndicators,dwNumberOfKeysTotal; } RID_DEVICE_INFO_KEYBOARD,*PRID_DEVICE_INFO_KEYBOARD;
typedef struct tagRID_DEVICE_INFO_HID { DWORD dwVendorId,dwProductId,dwVersionNumber; USHORT usUsagePage,usUsage; } RID_DEVICE_INFO_HID,*PRID_DEVICE_INFO_HID;
typedef struct tagRID_DEVICE_INFO { DWORD cbSize,dwType; union { RID_DEVICE_INFO_MOUSE mouse; RID_DEVICE_INFO_KEYBOARD keyboard; RID_DEVICE_INFO_HID hid; }; } RID_DEVICE_INFO,*PRID_DEVICE_INFO,*LPRID_DEVICE_INFO;
typedef struct tagTOUCHINPUT { LONG x,y; HANDLE hSource; DWORD dwID,dwFlags,dwMask,dwTime; ULONG_PTR dwExtraInfo; DWORD cxContact,cyContact; } TOUCHINPUT,*PTOUCHINPUT;
typedef struct tagMOUSEMOVEPOINT { int x,y; DWORD time; ULONG_PTR dwExtraInfo; } MOUSEMOVEPOINT,*PMOUSEMOVEPOINT,*LPMOUSEMOVEPOINT;
typedef struct tagMOUSEINPUT { LONG dx,dy; DWORD mouseData,dwFlags,time; ULONG_PTR dwExtraInfo; } MOUSEINPUT,*PMOUSEINPUT,*LPMOUSEINPUT;
typedef struct tagKEYBDINPUT { WORD wVk,wScan; DWORD dwFlags,time; ULONG_PTR dwExtraInfo; } KEYBDINPUT,*PKEYBDINPUT,*LPKEYBDINPUT;
typedef struct tagHARDWAREINPUT { DWORD uMsg; WORD wParamL,wParamH; } HARDWAREINPUT,*PHARDWAREINPUT,*LPHARDWAREINPUT;
typedef struct tagINPUT { DWORD type; union { MOUSEINPUT mi; KEYBDINPUT ki; HARDWAREINPUT hi; }; } INPUT,*PINPUT,*LPINPUT;

typedef struct tagMONITORINFOEXA { DWORD cbSize; RECT rcMonitor,rcWork; DWORD dwFlags; CHAR szDevice[CCHDEVICENAME]; } MONITORINFOEXA,*LPMONITORINFOEXA;
typedef struct tagNONCLIENTMETRICSA {
 UINT cbSize; int iBorderWidth,iScrollWidth,iScrollHeight,iCaptionWidth,iCaptionHeight;
 LOGFONTA lfCaptionFont; int iSmCaptionWidth,iSmCaptionHeight; LOGFONTA lfSmCaptionFont;
 int iMenuWidth,iMenuHeight; LOGFONTA lfMenuFont,lfStatusFont,lfMessageFont; int iPaddedBorderWidth;
} NONCLIENTMETRICSA,*LPNONCLIENTMETRICSA;
typedef struct tagICONMETRICSA { UINT cbSize; int iHorzSpacing,iVertSpacing,iTitleWrap; LOGFONTA lfFont; } ICONMETRICSA,*LPICONMETRICSA;
typedef struct tagICONINFOEXA { DWORD cbSize; BOOL fIcon; DWORD xHotspot,yHotspot; HBITMAP hbmMask,hbmColor; WORD wResID; CHAR szModName[MAX_PATH],szResName[MAX_PATH]; } ICONINFOEXA,*PICONINFOEXA;
typedef struct tagHIGHCONTRASTA { UINT cbSize; DWORD dwFlags; LPSTR lpszDefaultScheme; } HIGHCONTRASTA,*LPHIGHCONTRASTA;
typedef struct tagMSGBOXPARAMSA { UINT cbSize; HWND hwndOwner; HINSTANCE hInstance; LPCSTR lpszText,lpszCaption; DWORD dwStyle; LPCSTR lpszIcon; DWORD_PTR dwContextHelpId; MSGBOXCALLBACK lpfnMsgBoxCallback; DWORD dwLanguageId; } MSGBOXPARAMSA,*LPMSGBOXPARAMSA;
typedef struct tagMDICREATESTRUCTA { LPCSTR szClass,szTitle; HANDLE hOwner; int x,y,cx,cy; DWORD style; LPARAM lParam; } MDICREATESTRUCTA,*LPMDICREATESTRUCTA;
typedef BOOL (*PROPENUMPROCA)(HWND,LPCSTR,HANDLE);
typedef BOOL (*PROPENUMPROCEXA)(HWND,LPSTR,HANDLE,ULONG_PTR);


typedef struct tagMONITORINFOEXW { DWORD cbSize; RECT rcMonitor,rcWork; DWORD dwFlags; WCHAR szDevice[CCHDEVICENAME]; } MONITORINFOEXW,*LPMONITORINFOEXW;
typedef struct tagNONCLIENTMETRICSW {
 UINT cbSize; int iBorderWidth,iScrollWidth,iScrollHeight,iCaptionWidth,iCaptionHeight;
 LOGFONTW lfCaptionFont; int iSmCaptionWidth,iSmCaptionHeight; LOGFONTW lfSmCaptionFont;
 int iMenuWidth,iMenuHeight; LOGFONTW lfMenuFont,lfStatusFont,lfMessageFont; int iPaddedBorderWidth;
} NONCLIENTMETRICSW,*LPNONCLIENTMETRICSW;
typedef struct tagICONMETRICSW { UINT cbSize; int iHorzSpacing,iVertSpacing,iTitleWrap; LOGFONTW lfFont; } ICONMETRICSW,*LPICONMETRICSW;
typedef struct tagICONINFOEXW { DWORD cbSize; BOOL fIcon; DWORD xHotspot,yHotspot; HBITMAP hbmMask,hbmColor; WORD wResID; WCHAR szModName[MAX_PATH],szResName[MAX_PATH]; } ICONINFOEXW,*PICONINFOEXW;
typedef struct tagHIGHCONTRASTW { UINT cbSize; DWORD dwFlags; LPWSTR lpszDefaultScheme; } HIGHCONTRASTW,*LPHIGHCONTRASTW;
typedef struct tagMSGBOXPARAMSW { UINT cbSize; HWND hwndOwner; HINSTANCE hInstance; LPCWSTR lpszText,lpszCaption; DWORD dwStyle; LPCWSTR lpszIcon; DWORD_PTR dwContextHelpId; MSGBOXCALLBACK lpfnMsgBoxCallback; DWORD dwLanguageId; } MSGBOXPARAMSW,*LPMSGBOXPARAMSW;
typedef struct tagMDICREATESTRUCTW { LPCWSTR szClass,szTitle; HANDLE hOwner; int x,y,cx,cy; DWORD style; LPARAM lParam; } MDICREATESTRUCTW,*LPMDICREATESTRUCTW;
typedef BOOL (*PROPENUMPROCW)(HWND,LPCWSTR,HANDLE);
typedef BOOL (*PROPENUMPROCEXW)(HWND,LPWSTR,HANDLE,ULONG_PTR);

#ifdef UNICODE
typedef MONITORINFOEXW MONITORINFOEX;
typedef LPMONITORINFOEXW LPMONITORINFOEX;
typedef NONCLIENTMETRICSW NONCLIENTMETRICS;
typedef LPNONCLIENTMETRICSW LPNONCLIENTMETRICS;
typedef ICONMETRICSW ICONMETRICS;
typedef LPICONMETRICSW LPICONMETRICS;
typedef ICONINFOEXW ICONINFOEX;
typedef PICONINFOEXW PICONINFOEX;
typedef HIGHCONTRASTW HIGHCONTRAST;
typedef LPHIGHCONTRASTW LPHIGHCONTRAST;
typedef MSGBOXPARAMSW MSGBOXPARAMS;
typedef LPMSGBOXPARAMSW LPMSGBOXPARAMS;
typedef MDICREATESTRUCTW MDICREATESTRUCT;
typedef LPMDICREATESTRUCTW LPMDICREATESTRUCT;
typedef PROPENUMPROCW PROPENUMPROC;
typedef PROPENUMPROCEXW PROPENUMPROCEX;
#else
typedef MONITORINFOEXA MONITORINFOEX;
typedef LPMONITORINFOEXA LPMONITORINFOEX;
typedef NONCLIENTMETRICSA NONCLIENTMETRICS;
typedef LPNONCLIENTMETRICSA LPNONCLIENTMETRICS;
typedef ICONMETRICSA ICONMETRICS;
typedef LPICONMETRICSA LPICONMETRICS;
typedef ICONINFOEXA ICONINFOEX;
typedef PICONINFOEXA PICONINFOEX;
typedef HIGHCONTRASTA HIGHCONTRAST;
typedef LPHIGHCONTRASTA LPHIGHCONTRAST;
typedef MSGBOXPARAMSA MSGBOXPARAMS;
typedef LPMSGBOXPARAMSA LPMSGBOXPARAMS;
typedef MDICREATESTRUCTA MDICREATESTRUCT;
typedef LPMDICREATESTRUCTA LPMDICREATESTRUCT;
typedef PROPENUMPROCA PROPENUMPROC;
typedef PROPENUMPROCEXA PROPENUMPROCEX;
#endif

BOOL FlashWindow(HWND,BOOL);
BOOL FlashWindowEx(PFLASHWINFO);
BOOL SystemParametersInfoA(UINT,UINT,PVOID,UINT);
BOOL SystemParametersInfoW(UINT,UINT,PVOID,UINT);
BOOL SystemParametersInfoForDpi(UINT,UINT,PVOID,UINT,UINT);
BOOL EnumDisplayDevicesA(LPCSTR,DWORD,PDISPLAY_DEVICEA,DWORD);
BOOL EnumDisplayDevicesW(LPCWSTR,DWORD,PDISPLAY_DEVICEW,DWORD);
BOOL EnumDisplaySettingsA(LPCSTR,DWORD,DEVMODEA*);
BOOL EnumDisplaySettingsW(LPCWSTR,DWORD,DEVMODEW*);
BOOL EnumDisplaySettingsExA(LPCSTR,DWORD,DEVMODEA*,DWORD);
BOOL EnumDisplaySettingsExW(LPCWSTR,DWORD,DEVMODEW*,DWORD);
LONG ChangeDisplaySettingsA(DEVMODEA*,DWORD);
LONG ChangeDisplaySettingsW(DEVMODEW*,DWORD);
LONG ChangeDisplaySettingsExA(LPCSTR,DEVMODEA*,HWND,DWORD,LPVOID);
LONG ChangeDisplaySettingsExW(LPCWSTR,DEVMODEW*,HWND,DWORD,LPVOID);
BOOL LogicalToPhysicalPoint(HWND,LPPOINT);
BOOL PhysicalToLogicalPoint(HWND,LPPOINT);
BOOL LogicalToPhysicalPointForPerMonitorDPI(HWND,LPPOINT);
BOOL PhysicalToLogicalPointForPerMonitorDPI(HWND,LPPOINT);
BOOL EnableNonClientDpiScaling(HWND);
DPI_AWARENESS_CONTEXT GetWindowDpiAwarenessContext(HWND);
DPI_AWARENESS_CONTEXT GetThreadDpiAwarenessContext(void);
DPI_AWARENESS_CONTEXT SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
BOOL SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
BOOL AreDpiAwarenessContextsEqual(DPI_AWARENESS_CONTEXT,DPI_AWARENESS_CONTEXT);
BOOL IsValidDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
UINT GetDpiFromDpiAwarenessContext(DPI_AWARENESS_CONTEXT);
UINT GetSystemDpiForProcess(HANDLE);
HWND WindowFromDC(HDC);
HWND WindowFromPhysicalPoint(POINT);
HWND ChildWindowFromPoint(HWND,POINT);
HWND ChildWindowFromPointEx(HWND,POINT,UINT);
HWND RealChildWindowFromPoint(HWND,POINT);
UINT RealGetWindowClassA(HWND,LPSTR,UINT);
UINT RealGetWindowClassW(HWND,LPWSTR,UINT);
UINT GetWindowModuleFileNameA(HWND,LPSTR,UINT);
UINT GetWindowModuleFileNameW(HWND,LPWSTR,UINT);
BOOL GetAltTabInfoA(HWND,int,PALTTABINFO,LPSTR,UINT);
BOOL GetAltTabInfoW(HWND,int,PALTTABINFO,LPWSTR,UINT);
BOOL GetIconInfoExA(HICON,PICONINFOEXA);
BOOL GetIconInfoExW(HICON,PICONINFOEXW);
BOOL UpdateLayeredWindow(HWND,HDC,POINT*,SIZE*,HDC,POINT*,COLORREF,BLENDFUNCTION*,DWORD);
BOOL UpdateLayeredWindowIndirect(HWND,const UPDATELAYEREDWINDOWINFO*);
BOOL PrintWindow(HWND,HDC,UINT);
BOOL PaintDesktop(HDC);
int ExcludeUpdateRgn(HDC,HWND);
BOOL CalculatePopupWindowPosition(const POINT*,const SIZE*,UINT,RECT*,RECT*);
BOOL DragDetect(HWND,POINT);
BOOL SwapMouseButton(BOOL);
BOOL SetMenuItemInfoA(HMENU,UINT,BOOL,const MENUITEMINFOA*);
BOOL SetMenuItemInfoW(HMENU,UINT,BOOL,const MENUITEMINFOW*);
BOOL InsertMenuItemA(HMENU,UINT,BOOL,const MENUITEMINFOA*);
BOOL InsertMenuItemW(HMENU,UINT,BOOL,const MENUITEMINFOW*);
BOOL ModifyMenuA(HMENU,UINT,UINT,UINT_PTR,LPCSTR);
BOOL ModifyMenuW(HMENU,UINT,UINT,UINT_PTR,LPCWSTR);
int GetMenuStringA(HMENU,UINT,LPSTR,int,UINT);
int GetMenuStringW(HMENU,UINT,LPWSTR,int,UINT);
UINT CheckMenuItem(HMENU,UINT,UINT);
BOOL EnableMenuItem(HMENU,UINT,UINT);
BOOL CheckRadioButton(HWND,int,int,int);
int MessageBoxIndirectA(const MSGBOXPARAMSA*);
int MessageBoxIndirectW(const MSGBOXPARAMSW*);
INT_PTR DialogBoxIndirectParamA(HINSTANCE,LPCDLGTEMPLATE,HWND,DLGPROC,LPARAM);
INT_PTR DialogBoxIndirectParamW(HINSTANCE,LPCDLGTEMPLATE,HWND,DLGPROC,LPARAM);
HWND CreateDialogIndirectParamA(HINSTANCE,LPCDLGTEMPLATE,HWND,DLGPROC,LPARAM);
HWND CreateDialogIndirectParamW(HINSTANCE,LPCDLGTEMPLATE,HWND,DLGPROC,LPARAM);
LRESULT DefDlgProcA(HWND,UINT,WPARAM,LPARAM);
LRESULT DefDlgProcW(HWND,UINT,WPARAM,LPARAM);
int DlgDirListA(HWND,LPSTR,int,int,UINT);
int DlgDirListW(HWND,LPWSTR,int,int,UINT);
int DlgDirListComboBoxA(HWND,LPSTR,int,int,UINT);
int DlgDirListComboBoxW(HWND,LPWSTR,int,int,UINT);
BOOL DlgDirSelectExA(HWND,LPSTR,int,int);
BOOL DlgDirSelectExW(HWND,LPWSTR,int,int);
BOOL DlgDirSelectComboBoxExA(HWND,LPSTR,int,int);
BOOL DlgDirSelectComboBoxExW(HWND,LPWSTR,int,int);
HWND CreateMDIWindowA(LPCSTR,LPCSTR,DWORD,int,int,int,int,HWND,HINSTANCE,LPARAM);
HWND CreateMDIWindowW(LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HINSTANCE,LPARAM);
LRESULT DefFrameProcA(HWND,HWND,UINT,WPARAM,LPARAM);
LRESULT DefFrameProcW(HWND,HWND,UINT,WPARAM,LPARAM);
LRESULT DefMDIChildProcA(HWND,UINT,WPARAM,LPARAM);
LRESULT DefMDIChildProcW(HWND,UINT,WPARAM,LPARAM);
BOOL TranslateMDISysAccel(HWND,LPMSG);
WORD TileWindows(HWND,UINT,const RECT*,UINT,const HWND*);
WORD CascadeWindows(HWND,UINT,const RECT*,UINT,const HWND*);
BOOL SetPropA(HWND,LPCSTR,HANDLE);
BOOL SetPropW(HWND,LPCWSTR,HANDLE);
HANDLE GetPropA(HWND,LPCSTR);
HANDLE GetPropW(HWND,LPCWSTR);
HANDLE RemovePropA(HWND,LPCSTR);
HANDLE RemovePropW(HWND,LPCWSTR);
int EnumPropsA(HWND,PROPENUMPROCA);
int EnumPropsW(HWND,PROPENUMPROCW);
int EnumPropsExA(HWND,PROPENUMPROCEXA,LPARAM);
int EnumPropsExW(HWND,PROPENUMPROCEXW,LPARAM);
DWORD GetClassLongA(HWND,int);
DWORD GetClassLongW(HWND,int);
DWORD SetClassLongA(HWND,int,LONG);
DWORD SetClassLongW(HWND,int,LONG);
WORD GetClassWord(HWND,int);
WORD SetClassWord(HWND,int,WORD);
WORD GetWindowWord(HWND,int);
WORD SetWindowWord(HWND,int,WORD);
BOOL SendNotifyMessageA(HWND,UINT,WPARAM,LPARAM);
BOOL SendNotifyMessageW(HWND,UINT,WPARAM,LPARAM);
LRESULT SendMessageTimeoutA(HWND,UINT,WPARAM,LPARAM,UINT,UINT,PDWORD_PTR);
LRESULT SendMessageTimeoutW(HWND,UINT,WPARAM,LPARAM,UINT,UINT,PDWORD_PTR);
BOOL SendMessageCallbackA(HWND,UINT,WPARAM,LPARAM,SENDASYNCPROC,ULONG_PTR);
BOOL SendMessageCallbackW(HWND,UINT,WPARAM,LPARAM,SENDASYNCPROC,ULONG_PTR);
DWORD MsgWaitForMultipleObjects(DWORD,const HANDLE*,BOOL,DWORD,DWORD);
DWORD MsgWaitForMultipleObjectsEx(DWORD,const HANDLE*,DWORD,DWORD,DWORD);
DWORD WaitForInputIdle(HANDLE,DWORD);
UINT_PTR SetCoalescableTimer(HWND,UINT_PTR,UINT,TIMERPROC,ULONG);
HACCEL CreateAcceleratorTableA(LPACCEL,int);
HACCEL CreateAcceleratorTableW(LPACCEL,int);
int CopyAcceleratorTableA(HACCEL,LPACCEL,int);
int CopyAcceleratorTableW(HACCEL,LPACCEL,int);
BOOL DestroyAcceleratorTable(HACCEL);
HANDLE CopyImage(HANDLE,UINT,int,int,UINT);
HCURSOR LoadCursorFromFileA(LPCSTR);
HCURSOR LoadCursorFromFileW(LPCWSTR);
HCURSOR CreateCursor(HINSTANCE,int,int,int,int,const void*,const void*);
HICON CreateIcon(HINSTANCE,int,int,BYTE,BYTE,const BYTE*,const BYTE*);
HICON CreateIconFromResource(LPBYTE,DWORD,BOOL,DWORD);
HICON CreateIconFromResourceEx(LPBYTE,DWORD,BOOL,DWORD,int,int,UINT);
int LookupIconIdFromDirectory(LPBYTE,BOOL);
int LookupIconIdFromDirectoryEx(LPBYTE,BOOL,int,int,UINT);
int DrawTextExA(HDC,LPSTR,int,LPRECT,UINT,LPDRAWTEXTPARAMS);
int DrawTextExW(HDC,LPWSTR,int,LPRECT,UINT,LPDRAWTEXTPARAMS);
BOOL DrawStateA(HDC,HBRUSH,DRAWSTATEPROC,LPARAM,WPARAM,int,int,int,int,UINT);
BOOL DrawStateW(HDC,HBRUSH,DRAWSTATEPROC,LPARAM,WPARAM,int,int,int,int,UINT);
BOOL GrayStringA(HDC,HBRUSH,GRAYSTRINGPROC,LPARAM,int,int,int,int,int);
BOOL GrayStringW(HDC,HBRUSH,GRAYSTRINGPROC,LPARAM,int,int,int,int,int);
DWORD GetTabbedTextExtentA(HDC,LPCSTR,int,int,const INT*);
DWORD GetTabbedTextExtentW(HDC,LPCWSTR,int,int,const INT*);
LONG TabbedTextOutA(HDC,int,int,LPCSTR,int,int,const INT*,int);
LONG TabbedTextOutW(HDC,int,int,LPCWSTR,int,int,const INT*,int);
LPSTR CharLowerA(LPSTR);
LPWSTR CharLowerW(LPWSTR);
LPSTR CharUpperA(LPSTR);
LPWSTR CharUpperW(LPWSTR);
DWORD CharLowerBuffA(LPSTR,DWORD);
DWORD CharLowerBuffW(LPWSTR,DWORD);
DWORD CharUpperBuffA(LPSTR,DWORD);
DWORD CharUpperBuffW(LPWSTR,DWORD);
LPSTR CharNextA(LPCSTR);
LPWSTR CharNextW(LPCWSTR);
LPSTR CharPrevA(LPCSTR,LPCSTR);
LPWSTR CharPrevW(LPCWSTR,LPCWSTR);
BOOL RegisterRawInputDevices(PCRAWINPUTDEVICE,UINT,UINT);
UINT GetRawInputData(HRAWINPUT,UINT,LPVOID,PUINT,UINT);
UINT GetRawInputBuffer(PRAWINPUT,PUINT,UINT);
UINT GetRawInputDeviceList(PRAWINPUTDEVICELIST,PUINT,UINT);
UINT GetRawInputDeviceInfoA(HANDLE,UINT,LPVOID,PUINT);
UINT GetRawInputDeviceInfoW(HANDLE,UINT,LPVOID,PUINT);
UINT GetRegisteredRawInputDevices(PRAWINPUTDEVICE,PUINT,UINT);
LRESULT DefRawInputProc(PRAWINPUT*,INT,UINT);
BOOL RegisterTouchWindow(HWND,ULONG);
BOOL UnregisterTouchWindow(HWND);
BOOL IsTouchWindow(HWND,PULONG);
BOOL GetTouchInputInfo(HTOUCHINPUT,UINT,PTOUCHINPUT,int);
BOOL CloseTouchInputHandle(HTOUCHINPUT);
int GetMouseMovePointsEx(UINT,LPMOUSEMOVEPOINT,LPMOUSEMOVEPOINT,int,DWORD);
UINT SendInput(UINT,LPINPUT,int);
#ifdef UNICODE
#define SystemParametersInfo SystemParametersInfoW
#define EnumDisplayDevices EnumDisplayDevicesW
#define EnumDisplaySettings EnumDisplaySettingsW
#define EnumDisplaySettingsEx EnumDisplaySettingsExW
#define ChangeDisplaySettings ChangeDisplaySettingsW
#define ChangeDisplaySettingsEx ChangeDisplaySettingsExW
#define RealGetWindowClass RealGetWindowClassW
#define GetWindowModuleFileName GetWindowModuleFileNameW
#define GetAltTabInfo GetAltTabInfoW
#define GetIconInfoEx GetIconInfoExW
#define SetMenuItemInfo SetMenuItemInfoW
#define InsertMenuItem InsertMenuItemW
#define ModifyMenu ModifyMenuW
#define GetMenuString GetMenuStringW
#define MessageBoxIndirect MessageBoxIndirectW
#define DialogBoxIndirectParam DialogBoxIndirectParamW
#define CreateDialogIndirectParam CreateDialogIndirectParamW
#define DefDlgProc DefDlgProcW
#define DlgDirList DlgDirListW
#define DlgDirListComboBox DlgDirListComboBoxW
#define DlgDirSelectEx DlgDirSelectExW
#define DlgDirSelectComboBoxEx DlgDirSelectComboBoxExW
#define CreateMDIWindow CreateMDIWindowW
#define DefFrameProc DefFrameProcW
#define DefMDIChildProc DefMDIChildProcW
#define SetProp SetPropW
#define GetProp GetPropW
#define RemoveProp RemovePropW
#define EnumProps EnumPropsW
#define EnumPropsEx EnumPropsExW
#define GetClassLong GetClassLongW
#define SetClassLong SetClassLongW
#define SendNotifyMessage SendNotifyMessageW
#define SendMessageTimeout SendMessageTimeoutW
#define SendMessageCallback SendMessageCallbackW
#define CreateAcceleratorTable CreateAcceleratorTableW
#define CopyAcceleratorTable CopyAcceleratorTableW
#define LoadCursorFromFile LoadCursorFromFileW
#define DrawTextEx DrawTextExW
#define DrawState DrawStateW
#define GrayString GrayStringW
#define GetTabbedTextExtent GetTabbedTextExtentW
#define TabbedTextOut TabbedTextOutW
#define CharLower CharLowerW
#define CharUpper CharUpperW
#define CharLowerBuff CharLowerBuffW
#define CharUpperBuff CharUpperBuffW
#define CharNext CharNextW
#define CharPrev CharPrevW
#define GetRawInputDeviceInfo GetRawInputDeviceInfoW
#else
#define SystemParametersInfo SystemParametersInfoA
#define EnumDisplayDevices EnumDisplayDevicesA
#define EnumDisplaySettings EnumDisplaySettingsA
#define EnumDisplaySettingsEx EnumDisplaySettingsExA
#define ChangeDisplaySettings ChangeDisplaySettingsA
#define ChangeDisplaySettingsEx ChangeDisplaySettingsExA
#define RealGetWindowClass RealGetWindowClassA
#define GetWindowModuleFileName GetWindowModuleFileNameA
#define GetAltTabInfo GetAltTabInfoA
#define GetIconInfoEx GetIconInfoExA
#define SetMenuItemInfo SetMenuItemInfoA
#define InsertMenuItem InsertMenuItemA
#define ModifyMenu ModifyMenuA
#define GetMenuString GetMenuStringA
#define MessageBoxIndirect MessageBoxIndirectA
#define DialogBoxIndirectParam DialogBoxIndirectParamA
#define CreateDialogIndirectParam CreateDialogIndirectParamA
#define DefDlgProc DefDlgProcA
#define DlgDirList DlgDirListA
#define DlgDirListComboBox DlgDirListComboBoxA
#define DlgDirSelectEx DlgDirSelectExA
#define DlgDirSelectComboBoxEx DlgDirSelectComboBoxExA
#define CreateMDIWindow CreateMDIWindowA
#define DefFrameProc DefFrameProcA
#define DefMDIChildProc DefMDIChildProcA
#define SetProp SetPropA
#define GetProp GetPropA
#define RemoveProp RemovePropA
#define EnumProps EnumPropsA
#define EnumPropsEx EnumPropsExA
#define GetClassLong GetClassLongA
#define SetClassLong SetClassLongA
#define SendNotifyMessage SendNotifyMessageA
#define SendMessageTimeout SendMessageTimeoutA
#define SendMessageCallback SendMessageCallbackA
#define CreateAcceleratorTable CreateAcceleratorTableA
#define CopyAcceleratorTable CopyAcceleratorTableA
#define LoadCursorFromFile LoadCursorFromFileA
#define DrawTextEx DrawTextExA
#define DrawState DrawStateA
#define GrayString GrayStringA
#define GetTabbedTextExtent GetTabbedTextExtentA
#define TabbedTextOut TabbedTextOutA
#define CharLower CharLowerA
#define CharUpper CharUpperA
#define CharLowerBuff CharLowerBuffA
#define CharUpperBuff CharUpperBuffA
#define CharNext CharNextA
#define CharPrev CharPrevA
#define GetRawInputDeviceInfo GetRawInputDeviceInfoA
#endif
#define FLASHW_STOP 0
#define FLASHW_CAPTION 1
#define FLASHW_TRAY 2
#define FLASHW_ALL 3
#define FLASHW_TIMER 4
#define FLASHW_TIMERNOFG 12
#define SPI_GETWORKAREA 48
#define SPI_SETWORKAREA 47
#define SPI_GETNONCLIENTMETRICS 41
#define SPI_GETICONMETRICS 45
#define SPI_GETMINIMIZEDMETRICS 43
#define SPI_GETHIGHCONTRAST 66
#define SPI_GETANIMATION 72
#define SPI_GETMOUSE 3
#define SPI_GETKEYBOARDSPEED 10
#define SPI_GETMOUSESPEED 112
#define SPIF_UPDATEINIFILE 1
#define SPIF_SENDCHANGE 2
#define EDD_GET_DEVICE_INTERFACE_NAME 1
#define EDS_RAWMODE 2
#define EDS_ROTATEDMODE 4
#define CDS_UPDATEREGISTRY 1
#define CDS_TEST 2
#define CDS_FULLSCREEN 4
#define DISP_CHANGE_SUCCESSFUL 0
#define DISP_CHANGE_RESTART 1
#define DISP_CHANGE_FAILED (-1)
#define DISP_CHANGE_BADMODE (-2)
#define ULW_COLORKEY 1
#define ULW_ALPHA 2
#define ULW_OPAQUE 4
#define ULW_EX_NORESIZE 8
#define PW_CLIENTONLY 1
#define PW_RENDERFULLCONTENT 2
#define CWP_ALL 0
#define CWP_SKIPINVISIBLE 1
#define CWP_SKIPDISABLED 2
#define CWP_SKIPTRANSPARENT 4
#define MDITILE_VERTICAL 0
#define MDITILE_HORIZONTAL 1
#define MDITILE_SKIPDISABLED 2
#define SMTO_NORMAL 0
#define SMTO_BLOCK 1
#define SMTO_ABORTIFHUNG 2
#define SMTO_NOTIMEOUTIFNOTHUNG 8
#define SMTO_ERRORONEXIT 32
#define MWMO_WAITALL 1
#define MWMO_ALERTABLE 2
#define MWMO_INPUTAVAILABLE 4
#define RID_INPUT 0x10000003
#define RID_HEADER 0x10000005
#define RIM_TYPEMOUSE 0
#define RIM_TYPEKEYBOARD 1
#define RIM_TYPEHID 2
#define RIM_INPUT 0
#define RIM_INPUTSINK 1
#define RIDI_PREPARSEDDATA 0x20000005
#define RIDI_DEVICENAME 0x20000007
#define RIDI_DEVICEINFO 0x2000000b
#define RIDEV_REMOVE 1
#define RIDEV_EXCLUDE 16
#define RIDEV_PAGEONLY 32
#define RIDEV_NOLEGACY 48
#define RIDEV_INPUTSINK 256
#define RIDEV_CAPTUREMOUSE 512
#define RIDEV_NOHOTKEYS 512
#define RIDEV_APPKEYS 1024
#define RIDEV_EXINPUTSINK 4096
#define RIDEV_DEVNOTIFY 8192
#define WM_INPUT 255
#define WM_INPUT_DEVICE_CHANGE 254
#define WM_TOUCH 576
#define TWF_FINETOUCH 1
#define TWF_WANTPALM 2
#define TOUCHEVENTF_MOVE 1
#define TOUCHEVENTF_DOWN 2
#define TOUCHEVENTF_UP 4
#define TOUCHEVENTF_PRIMARY 16
#define INPUT_MOUSE 0
#define INPUT_KEYBOARD 1
#define INPUT_HARDWARE 2
#define KEYEVENTF_EXTENDEDKEY 1
#define KEYEVENTF_KEYUP 2
#define KEYEVENTF_UNICODE 4
#define KEYEVENTF_SCANCODE 8
#define MOUSEEVENTF_MOVE 1
#define MOUSEEVENTF_LEFTDOWN 2
#define MOUSEEVENTF_LEFTUP 4
#define MOUSEEVENTF_RIGHTDOWN 8
#define MOUSEEVENTF_RIGHTUP 16
#define MOUSEEVENTF_WHEEL 2048
#define MOUSEEVENTF_ABSOLUTE 32768

#define ENUM_CURRENT_SETTINGS ((DWORD)-1)
#define ENUM_REGISTRY_SETTINGS ((DWORD)-2)
#define DPI_AWARENESS_CONTEXT_UNAWARE ((DPI_AWARENESS_CONTEXT)-1)
#define DPI_AWARENESS_CONTEXT_SYSTEM_AWARE ((DPI_AWARENESS_CONTEXT)-2)
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE ((DPI_AWARENESS_CONTEXT)-3)
#define DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2 ((DPI_AWARENESS_CONTEXT)-4)
#define DPI_AWARENESS_CONTEXT_UNAWARE_GDISCALED ((DPI_AWARENESS_CONTEXT)-5)
#define GET_RAWINPUT_CODE_WPARAM(wp) ((wp)&0xff)
#define TOUCH_COORD_TO_PIXEL(l) ((l)/100)
#define QS_KEY 1
#define QS_MOUSEMOVE 2
#define QS_MOUSEBUTTON 4
#define QS_POSTMESSAGE 8
#define QS_TIMER 16
#define QS_PAINT 32
#define QS_SENDMESSAGE 64
#define QS_HOTKEY 128
#define QS_ALLPOSTMESSAGE 256
#define QS_RAWINPUT 1024
#define QS_TOUCH 2048
#define QS_POINTER 4096
#define QS_MOUSE (QS_MOUSEMOVE|QS_MOUSEBUTTON)
#define QS_INPUT (QS_MOUSE|QS_KEY|QS_RAWINPUT|QS_TOUCH|QS_POINTER)
#define QS_ALLEVENTS (QS_INPUT|QS_POSTMESSAGE|QS_TIMER|QS_PAINT|QS_HOTKEY)
#define QS_ALLINPUT (QS_ALLEVENTS|QS_SENDMESSAGE)
#define IMAGE_BITMAP 0
#define IMAGE_ICON 1
#define IMAGE_CURSOR 2
#define IMAGE_ENHMETAFILE 3
#define LR_DEFAULTCOLOR 0
#define LR_MONOCHROME 1
#define LR_COLOR 2
#define LR_COPYRETURNORG 4
#define LR_COPYDELETEORG 8
#define LR_LOADFROMFILE 16
#define LR_LOADTRANSPARENT 32
#define LR_DEFAULTSIZE 64
#define LR_CREATEDIBSECTION 8192
#define LR_SHARED 32768
#define MIIM_STATE 1
#define MIIM_ID 2
#define MIIM_SUBMENU 4
#define MIIM_CHECKMARKS 8
#define MIIM_TYPE 16
#define MIIM_DATA 32
#define MIIM_STRING 64
#define MIIM_BITMAP 128
#define MIIM_FTYPE 256
#define MFT_STRING 0
#define MFT_BITMAP 4
#define MFT_MENUBARBREAK 32
#define MFT_MENUBREAK 64
#define MFT_OWNERDRAW 256
#define MFT_RADIOCHECK 512
#define MFT_SEPARATOR 2048
#define MFT_RIGHTORDER 8192
#define MFT_RIGHTJUSTIFY 16384
#define MFS_GRAYED 3
#define MFS_DISABLED 3
#define MFS_CHECKED 8
#define MFS_HILITE 128
#define MFS_ENABLED 0
#define MFS_UNCHECKED 0
#define MFS_UNHILITE 0
#define MFS_DEFAULT 4096


typedef HANDLE HGESTUREINFO;
typedef struct tagGESTURECONFIG { DWORD dwID,dwWant,dwBlock; } GESTURECONFIG,*PGESTURECONFIG;
typedef struct tagGESTUREINFO { UINT cbSize; DWORD dwFlags,dwID; HWND hwndTarget; POINTS ptsLocation; DWORD dwInstanceID,dwSequenceID; ULONGLONG ullArguments; UINT cbExtraArgs; } GESTUREINFO,*PGESTUREINFO;
typedef struct tagGESTURENOTIFYSTRUCT { UINT cbSize; DWORD dwFlags; HWND hwndTarget; POINTS ptsLocation; DWORD dwInstanceID; } GESTURENOTIFYSTRUCT,*PGESTURENOTIFYSTRUCT;
typedef struct tagUSEROBJECTFLAGS { BOOL fInherit,fReserved; DWORD dwFlags; } USEROBJECTFLAGS,*PUSEROBJECTFLAGS;
typedef struct tagCWPSTRUCT { LPARAM lParam; WPARAM wParam; UINT message; HWND hwnd; } CWPSTRUCT,*LPCWPSTRUCT;
typedef struct tagCWPRETSTRUCT { LRESULT lResult; LPARAM lParam; WPARAM wParam; UINT message; HWND hwnd; } CWPRETSTRUCT,*LPCWPRETSTRUCT;
typedef struct tagMOUSEHOOKSTRUCT { POINT pt; HWND hwnd; UINT wHitTestCode; ULONG_PTR dwExtraInfo; } MOUSEHOOKSTRUCT,*LPMOUSEHOOKSTRUCT;
typedef struct tagCBTACTIVATESTRUCT { BOOL fMouse; HWND hWndActive; } CBTACTIVATESTRUCT,*LPCBTACTIVATESTRUCT;
typedef struct tagEVENTMSG { UINT message,paramL,paramH; DWORD time; HWND hwnd; } EVENTMSG,*LPEVENTMSG;
typedef struct tagWTSSESSION_NOTIFICATION { DWORD cbSize,dwSessionId; } WTSSESSION_NOTIFICATION,*PWTSSESSION_NOTIFICATION;
typedef struct tagPOWERBROADCAST_SETTING { GUID PowerSetting; DWORD DataLength; UCHAR Data[1]; } POWERBROADCAST_SETTING,*PPOWERBROADCAST_SETTING;
#pragma wcc_lib user32
BOOL GetGestureInfo(HGESTUREINFO,PGESTUREINFO);
BOOL GetGestureExtraArgs(HGESTUREINFO,UINT,PBYTE);
BOOL CloseGestureInfoHandle(HGESTUREINFO);
BOOL GetGestureConfig(HWND,DWORD,DWORD,PUINT,PGESTURECONFIG,UINT);
BOOL SetGestureConfig(HWND,DWORD,UINT,PGESTURECONFIG,UINT);
BOOL EnableMouseInPointer(BOOL);
BOOL IsMouseInPointerEnabled(void);
BOOL IsWindowArranged(HWND);
BOOL IsWow64Message(void);
BOOL IsImmersiveProcess(HANDLE);
HDESK GetThreadDesktop(DWORD);
HWINSTA GetProcessWindowStation(void);
BOOL GetUserObjectInformationA(HANDLE,int,PVOID,DWORD,LPDWORD);
BOOL GetUserObjectInformationW(HANDLE,int,PVOID,DWORD,LPDWORD);
BOOL CharToOemA(LPCSTR,LPSTR);
BOOL CharToOemW(LPCWSTR,LPSTR);
BOOL CharToOemBuffA(LPCSTR,LPSTR,DWORD);
BOOL CharToOemBuffW(LPCWSTR,LPSTR,DWORD);
BOOL OemToCharA(LPCSTR,LPSTR);
BOOL OemToCharW(LPCSTR,LPWSTR);
BOOL OemToCharBuffA(LPCSTR,LPSTR,DWORD);
BOOL OemToCharBuffW(LPCSTR,LPWSTR,DWORD);
LPSTR CharNextExA(WORD,LPCSTR,DWORD);
LPSTR CharPrevExA(WORD,LPCSTR,LPCSTR,DWORD);
DWORD OemKeyScan(WORD);
SHORT VkKeyScanA(CHAR);
SHORT VkKeyScanW(WCHAR);
SHORT VkKeyScanExA(CHAR,HKL);
SHORT VkKeyScanExW(WCHAR,HKL);
BOOL IsCharAlphaA(CHAR);
BOOL IsCharAlphaW(WCHAR);
BOOL IsCharAlphaNumericA(CHAR);
BOOL IsCharAlphaNumericW(WCHAR);
BOOL IsCharLowerA(CHAR);
BOOL IsCharLowerW(WCHAR);
BOOL IsCharUpperA(CHAR);
BOOL IsCharUpperW(WCHAR);
int ToAscii(UINT,UINT,const BYTE*,LPWORD,UINT);
int ToAsciiEx(UINT,UINT,const BYTE*,LPWORD,UINT,HKL);
int ToUnicode(UINT,UINT,const BYTE*,LPWSTR,int,UINT);
int ToUnicodeEx(UINT,UINT,const BYTE*,LPWSTR,int,UINT,HKL);
#ifdef UNICODE
#define GetUserObjectInformation GetUserObjectInformationW
#define CharToOem CharToOemW
#define CharToOemBuff CharToOemBuffW
#define OemToChar OemToCharW
#define OemToCharBuff OemToCharBuffW
#define VkKeyScan VkKeyScanW
#define VkKeyScanEx VkKeyScanExW
#define IsCharAlpha IsCharAlphaW
#define IsCharAlphaNumeric IsCharAlphaNumericW
#define IsCharLower IsCharLowerW
#define IsCharUpper IsCharUpperW
#else
#define GetUserObjectInformation GetUserObjectInformationA
#define CharToOem CharToOemA
#define CharToOemBuff CharToOemBuffA
#define OemToChar OemToCharA
#define OemToCharBuff OemToCharBuffA
#define VkKeyScan VkKeyScanA
#define VkKeyScanEx VkKeyScanExA
#define IsCharAlpha IsCharAlphaA
#define IsCharAlphaNumeric IsCharAlphaNumericA
#define IsCharLower IsCharLowerA
#define IsCharUpper IsCharUpperA
#endif
#define WM_GESTURE 281
#define WM_GESTURENOTIFY 282
#define GID_BEGIN 1
#define GID_END 2
#define GID_ZOOM 3
#define GID_PAN 4
#define GID_ROTATE 5
#define GID_TWOFINGERTAP 6
#define GID_PRESSANDTAP 7
#define GF_BEGIN 1
#define GF_INERTIA 2
#define GF_END 4
#define GC_ALLGESTURES 1
#define GC_ZOOM 1
#define GC_PAN 1
#define GC_ROTATE 1
#define GC_TWOFINGERTAP 1
#define GC_PRESSANDTAP 1
#define UOI_FLAGS 1
#define UOI_NAME 2
#define UOI_TYPE 3
#define UOI_USER_SID 4
