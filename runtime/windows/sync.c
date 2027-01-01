#define __TGE_BUILD_CRT 1
#include <threads.h>
#include <synchapi.h>
#include <processthreadsapi.h>
#include <errhandlingapi.h>

void call_once(once_flag*flag,void (*fn)(void)){
 BOOL pending=0;
 PINIT_ONCE once=(PINIT_ONCE)flag;
 if(InitOnceBeginInitialize(once,0,&pending,0)&&pending){
  fn();
  InitOnceComplete(once,0,0);
 }
}

static int validTime(const struct timespec*t){
 return t&&t->tv_nsec>=0&&t->tv_nsec<1000000000L;
}
// Convert UTC deadlines in bounded chunks. Round up to avoid early
// timeouts and recheck the absolute deadline after a Windows timeout.
static int remainingMs(const struct timespec*until,DWORD*ms){
 struct timespec now;
 if(timespec_get(&now,TIME_UTC)!=TIME_UTC)return thrd_error;
 if(until->tv_sec<now.tv_sec||
    (until->tv_sec==now.tv_sec&&until->tv_nsec<=now.tv_nsec))return thrd_timedout;
 long long seconds=until->tv_sec-now.tv_sec;
 if(seconds>60){*ms=60000;return thrd_success;}
 long ns=until->tv_nsec-now.tv_nsec;
 if(ns<0){seconds--;ns+=1000000000L;}
 *ms=(DWORD)(seconds*1000+(ns+999999L)/1000000L);
 return thrd_success;
}
int thrd_sleep(const struct timespec*duration,struct timespec*remaining){
 if(!validTime(duration)||duration->tv_sec<0)return -2;
 struct timespec until;
 if(timespec_get(&until,TIME_UTC)!=TIME_UTC)return -2;
 long ns=until.tv_nsec+duration->tv_nsec;
 int carry=ns>=1000000000L;
 if(duration->tv_sec>9223372036854775807LL-until.tv_sec-carry)return -2;
 until.tv_sec+=duration->tv_sec+carry;
 until.tv_nsec=ns-carry*1000000000L;
 for(;;){
  DWORD ms;
  int status=remainingMs(&until,&ms);
  if(status==thrd_timedout)return 0;
  if(status!=thrd_success)return -2;
  Sleep(ms);
 }
}

// The internal SRW lock protects the owner and recursion count only.
// This allows timed acquisition and atomic release in cnd_wait.
static PSRWLOCK gateOf(mtx_t*m){return (PSRWLOCK)&m->__gate;}
static PCONDITION_VARIABLE available(mtx_t*m){return (PCONDITION_VARIABLE)&m->__available;}
static int waitEvent(PCONDITION_VARIABLE event,mtx_t*m,const struct timespec*until){
 for(;;){
  DWORD ms=INFINITE;
  if(until){
   int status=remainingMs(until,&ms);
   if(status!=thrd_success)return status;
  }
  if(SleepConditionVariableSRW(event,gateOf(m),ms,0))return thrd_success;
  if(GetLastError()!=ERROR_TIMEOUT||!until)return thrd_error;
 }
}
int mtx_init(mtx_t*m,int kind){
 if(!m||(kind&~(mtx_recursive|mtx_timed)))return thrd_error;
 InitializeSRWLock(gateOf(m));
 InitializeConditionVariable(available(m));
 m->__owner=0;m->__depth=0;m->__type=kind;
 return thrd_success;
}
void mtx_destroy(mtx_t*m){(void)m;}
static int claim(mtx_t*m,int tryOnly,const struct timespec*until){
 DWORD id=GetCurrentThreadId();
 if(m->__owner==id){
  if(!(m->__type&mtx_recursive))return tryOnly?thrd_busy:thrd_error;
  if(m->__depth==0xffffffffU)return thrd_error;
  m->__depth++;return thrd_success;
 }
 while(m->__depth){
  if(tryOnly)return thrd_busy;
  int status=waitEvent(available(m),m,until);
  if(status!=thrd_success)return status;
 }
 m->__owner=id;m->__depth=1;
 return thrd_success;
}
static int acquireMutex(mtx_t*m,int tryOnly,const struct timespec*until){
 if(tryOnly){if(!TryAcquireSRWLockExclusive(gateOf(m)))return thrd_busy;}
 else AcquireSRWLockExclusive(gateOf(m));
 int result=claim(m,tryOnly,until);
 ReleaseSRWLockExclusive(gateOf(m));
 return result;
}
int mtx_lock(mtx_t*m){return acquireMutex(m,0,0);}
int mtx_trylock(mtx_t*m){return acquireMutex(m,1,0);}
int mtx_timedlock(mtx_t*m,const struct timespec*until){
 if(!validTime(until)||!(m->__type&mtx_timed))return thrd_error;
 return acquireMutex(m,0,until);
}
static void releaseOwner(mtx_t*m){
 m->__owner=0;m->__depth=0;
 WakeConditionVariable(available(m));
}
int mtx_unlock(mtx_t*m){
 AcquireSRWLockExclusive(gateOf(m));
 if(m->__owner!=GetCurrentThreadId()){
  ReleaseSRWLockExclusive(gateOf(m));return thrd_error;
 }
 m->__depth--;
 if(!m->__depth)releaseOwner(m);
 ReleaseSRWLockExclusive(gateOf(m));
 return thrd_success;
}
int cnd_init(cnd_t*c){
 if(!c)return thrd_error;
 InitializeConditionVariable((PCONDITION_VARIABLE)c);return thrd_success;
}
void cnd_destroy(cnd_t*c){(void)c;}
int cnd_signal(cnd_t*c){WakeConditionVariable((PCONDITION_VARIABLE)c);return thrd_success;}
int cnd_broadcast(cnd_t*c){WakeAllConditionVariable((PCONDITION_VARIABLE)c);return thrd_success;}
static int waitCondition(cnd_t*c,mtx_t*m,const struct timespec*until){
 AcquireSRWLockExclusive(gateOf(m));
 if(m->__owner!=GetCurrentThreadId()||m->__depth!=1){
  ReleaseSRWLockExclusive(gateOf(m));return thrd_error;
 }
 releaseOwner(m);
 int result=waitEvent((PCONDITION_VARIABLE)c,m,until);
 int lockStatus=claim(m,0,0);
 ReleaseSRWLockExclusive(gateOf(m));
 return lockStatus==thrd_success?result:thrd_error;
}
int cnd_wait(cnd_t*c,mtx_t*m){return waitCondition(c,m,0);}
int cnd_timedwait(cnd_t*c,mtx_t*m,const struct timespec*until){
 if(!validTime(until))return thrd_error;
 return waitCondition(c,m,until);
}
