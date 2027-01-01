#include <windows.h>
#include <stddef.h>

static_assert(sizeof(STARTUPINFOEX)==112);
static_assert(sizeof(WIN32_FIND_STREAM_DATA)==600);
static_assert(sizeof(FILE_BASIC_INFO)==40);
static_assert(sizeof(FILE_STANDARD_INFO)==24);
static_assert(sizeof(SYNCHRONIZATION_BARRIER)==32);
static_assert(sizeof(OVERLAPPED_ENTRY)==32);
static_assert(offsetof(FILE_STANDARD_INFO,Directory)==21);
static_assert(offsetof(OVERLAPPED_ENTRY,dwNumberOfBytesTransferred)==24);
static_assert(FileIdInfo==18 && FileEndOfFileInfo==6);
static_assert(FindExInfoBasic==1 && CREATE_NO_WINDOW==0x08000000);

static BOOL CALLBACK initialize(PINIT_ONCE once, PVOID param, PVOID *context) {
    int *count = param;
    *count += 1;
    return TRUE;
}
int main(void) {
    DWORD count=0;
    IO_COUNTERS io;
    if (!GetProcessHandleCount(GetCurrentProcess(),&count) || !count) return 1;
    if (!GetProcessIoCounters(GetCurrentProcess(),&io)) return 2;
    TCHAR path[1024];
    DWORD size=1024;
    if (!QueryFullProcessImageName(GetCurrentProcess(),0,path,&size) || !size) return 3;
    LPTSTR env=GetEnvironmentStrings();
    if (!env || !FreeEnvironmentStrings(env)) return 4;
    SIZE_T low=0, high=0;
    if (!GetProcessWorkingSetSize(GetCurrentProcess(),&low,&high)) return 5;
    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQueryEx(GetCurrentProcess(),&count,&mbi,sizeof(mbi))) return 6;
    INIT_ONCE once=INIT_ONCE_STATIC_INIT;
    int calls=0;
    if (!InitOnceExecuteOnce(&once,initialize,&calls,0)) return 7;
    if (!InitOnceExecuteOnce(&once,initialize,&calls,0) || calls!=1) return 8;
    HANDLE event=CreateEventEx(0,0,CREATE_EVENT_INITIAL_SET,EVENT_ALL_ACCESS);
    if (!event || WaitForSingleObject(event,0)!=WAIT_OBJECT_0) return 9;
    if (WaitForSingleObject(event,0)!=WAIT_TIMEOUT || !CloseHandle(event)) return 10;
    HANDLE reader,writer;
    if (!CreatePipe(&reader,&writer,0,0)) return 11;
    DWORD sent=0x76543210, received=0;
    if (!WriteFile(writer,&sent,4,&count,0) || count!=4) return 12;
    if (!CloseHandle(writer)) return 13;
    if (!ReadFile(reader,&received,4,&count,0) || count!=4 || received!=sent) return 14;
    if (!CloseHandle(reader)) return 15;
    HANDLE port=CreateIoCompletionPort(INVALID_HANDLE_VALUE,0,0,1);
    ULONG_PTR key=0;
    OVERLAPPED item={0};
    LPOVERLAPPED ptr=0;
    if (!port || !PostQueuedCompletionStatus(port,19,0x123456789ULL,&item)) return 16;
    if (!GetQueuedCompletionStatus(port,&count,&key,&ptr,2000)) return 17;
    if (count!=19 || key!=0x123456789ULL || ptr!=&item) return 18;
    if (!CloseHandle(port)) return 19;
    return 0;
}
