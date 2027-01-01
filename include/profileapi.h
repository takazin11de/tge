#pragma once
#include <_wcc_win.h>

#pragma wcc_lib kernel32

BOOL QueryPerformanceCounter(PLARGE_INTEGER);
BOOL QueryPerformanceFrequency(PLARGE_INTEGER);
