#pragma wcc_lib winmm
#pragma once
#include <_wcc_win.h>
typedef UINT MMRESULT;
DWORD timeGetTime(void);
MMRESULT timeBeginPeriod(UINT);
MMRESULT timeEndPeriod(UINT);
UINT waveOutGetNumDevs(void);
