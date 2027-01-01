#pragma once
#include <_wcc_win.h>

typedef struct _TIME_ZONE_INFORMATION {LONG Bias; WCHAR StandardName[32];SYSTEMTIME StandardDate;LONG StandardBias;WCHAR DaylightName[32];SYSTEMTIME DaylightDate;LONG DaylightBias;} TIME_ZONE_INFORMATION,*PTIME_ZONE_INFORMATION,*LPTIME_ZONE_INFORMATION;
typedef const TIME_ZONE_INFORMATION *WCC_PCTZI;typedef const SYSTEMTIME *WCC_PCST;

#pragma wcc_lib kernel32

DWORD GetTimeZoneInformation(LPTIME_ZONE_INFORMATION);
BOOL SystemTimeToTzSpecificLocalTime(WCC_PCTZI,WCC_PCST,LPSYSTEMTIME);
BOOL TzSpecificLocalTimeToSystemTime(WCC_PCTZI,WCC_PCST,LPSYSTEMTIME);

#define TIME_ZONE_ID_UNKNOWN 0
#define TIME_ZONE_ID_STANDARD 1
#define TIME_ZONE_ID_DAYLIGHT 2
#define TIME_ZONE_ID_INVALID 0xffffffffUL
