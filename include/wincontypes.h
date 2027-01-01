#pragma once
#include <_wcc_win.h>

typedef struct _CHAR_INFO {union {WCHAR UnicodeChar; CHAR AsciiChar;} Char; WORD Attributes;} CHAR_INFO,*PCHAR_INFO;
typedef struct _CONSOLE_SCREEN_BUFFER_INFO {COORD dwSize,dwCursorPosition;WORD wAttributes;SMALL_RECT srWindow;COORD dwMaximumWindowSize;} CONSOLE_SCREEN_BUFFER_INFO,*PCONSOLE_SCREEN_BUFFER_INFO;
typedef struct _CONSOLE_CURSOR_INFO {DWORD dwSize;BOOL bVisible;} CONSOLE_CURSOR_INFO,*PCONSOLE_CURSOR_INFO;
