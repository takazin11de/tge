#pragma once
#include <_wcc_win.h>

#include <wincontypes.h>

#pragma wcc_lib kernel32

BOOL AllocConsole(void);
BOOL FreeConsole(void);
BOOL AttachConsole(DWORD);
HWND GetConsoleWindow(void);
BOOL GetConsoleMode(HANDLE,LPDWORD);
BOOL SetConsoleMode(HANDLE,DWORD);
UINT GetConsoleCP(void);
UINT GetConsoleOutputCP(void);
BOOL SetConsoleCP(UINT);
BOOL SetConsoleOutputCP(UINT);
BOOL SetConsoleTitleA(LPCSTR);
BOOL SetConsoleTitleW(LPCWSTR);
DWORD GetConsoleTitleA(LPSTR,DWORD);
DWORD GetConsoleTitleW(LPWSTR,DWORD);
BOOL GetConsoleScreenBufferInfo(HANDLE,PCONSOLE_SCREEN_BUFFER_INFO);
BOOL SetConsoleScreenBufferSize(HANDLE,COORD);
BOOL SetConsoleCursorPosition(HANDLE,COORD);
BOOL GetConsoleCursorInfo(HANDLE,PCONSOLE_CURSOR_INFO);
BOOL SetConsoleCursorInfo(HANDLE,const CONSOLE_CURSOR_INFO*);
BOOL SetConsoleTextAttribute(HANDLE,WORD);
BOOL FillConsoleOutputCharacterA(HANDLE,CHAR,DWORD,COORD,LPDWORD);
BOOL FillConsoleOutputCharacterW(HANDLE,WCHAR,DWORD,COORD,LPDWORD);
BOOL FillConsoleOutputAttribute(HANDLE,WORD,DWORD,COORD,LPDWORD);
BOOL WriteConsoleA(HANDLE,LPCVOID,DWORD,LPDWORD,LPVOID);
BOOL WriteConsoleW(HANDLE,LPCVOID,DWORD,LPDWORD,LPVOID);
typedef struct _CONSOLE_READCONSOLE_CONTROL {ULONG nLength,nInitialChars,dwCtrlWakeupMask,dwControlKeyState;} CONSOLE_READCONSOLE_CONTROL,*PCONSOLE_READCONSOLE_CONTROL;
BOOL ReadConsoleA(HANDLE,LPVOID,DWORD,LPDWORD,PCONSOLE_READCONSOLE_CONTROL);
BOOL ReadConsoleW(HANDLE,LPVOID,DWORD,LPDWORD,PCONSOLE_READCONSOLE_CONTROL);

#ifdef UNICODE
#define ReadConsole ReadConsoleW
#define WriteConsole WriteConsoleW
#define FillConsoleOutputCharacter FillConsoleOutputCharacterW
#define GetConsoleTitle GetConsoleTitleW
#define SetConsoleTitle SetConsoleTitleW
#else
#define ReadConsole ReadConsoleA
#define WriteConsole WriteConsoleA
#define FillConsoleOutputCharacter FillConsoleOutputCharacterA
#define GetConsoleTitle GetConsoleTitleA
#define SetConsoleTitle SetConsoleTitleA
#endif

#define FOREGROUND_BLUE 1
#define FOREGROUND_GREEN 2
#define FOREGROUND_RED 4
#define FOREGROUND_INTENSITY 8
#define BACKGROUND_BLUE 16
#define BACKGROUND_GREEN 32
#define BACKGROUND_RED 64
#define BACKGROUND_INTENSITY 128
#define ENABLE_PROCESSED_INPUT 1
#define ENABLE_LINE_INPUT 2
#define ENABLE_ECHO_INPUT 4
#define ENABLE_WINDOW_INPUT 8
#define ENABLE_MOUSE_INPUT 16
#define ENABLE_INSERT_MODE 32
#define ENABLE_QUICK_EDIT_MODE 64
#define ENABLE_EXTENDED_FLAGS 128
#define ENABLE_VIRTUAL_TERMINAL_INPUT 512
#define ENABLE_PROCESSED_OUTPUT 1
#define ENABLE_WRAP_AT_EOL_OUTPUT 2
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 4
#define DISABLE_NEWLINE_AUTO_RETURN 8
#define ATTACH_PARENT_PROCESS ((DWORD)-1)
