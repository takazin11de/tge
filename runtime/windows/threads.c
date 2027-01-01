#define __TGE_BUILD_CRT 1
#include <threads.h>
#include <fenv.h>
#include <synchapi.h>
#include <processthreadsapi.h>
#include <handleapi.h>
void*malloc(size_t);
void free(void*);
typedef unsigned (*Entry)(void*);
size_t _beginthreadex(void*,unsigned,Entry,void*,unsigned,unsigned*);
void _endthreadex(unsigned);

// Keep the join handle valid even after the OS has reused a thread ID.
// The high bit distinguishes threads created outside this runtime.
typedef struct Worker Worker;
struct Worker {
 Worker*next;
 thrd_t token;
 HANDLE handle;
 unsigned id;
 int done,claimed,detached;
 fenv_t environment;
 thrd_start_t start;
 void*arg;
};
static SRWLOCK workersLock;
static Worker*workers;
static thrd_t nextToken;
static Worker*findWorker(thrd_t token){
 Worker*p=workers;
 while(p&&p->token!=token)p=p->next;
 return p;
}
static Worker*runningWorker(void){
 DWORD id=GetCurrentThreadId();
 for(Worker*p=workers;p;p=p->next)if(!p->done&&p->id==id)return p;
 return 0;
}
static void removeWorker(Worker*w){
 Worker**link=&workers;
 while(*link!=w)link=&(*link)->next;
 *link=w->next;free(w);
}
thrd_t thrd_current(void){
 AcquireSRWLockShared(&workersLock);
 Worker*w=runningWorker();
 thrd_t token=w?w->token:(0x8000000000000000ULL|GetCurrentThreadId());
 ReleaseSRWLockShared(&workersLock);
 return token;
}
int thrd_equal(thrd_t a,thrd_t b){return a==b;}

// Keys are ordered by descending creation number. Never hold keysLock
// during a destructor: it can delete keys or restore its own value.
typedef struct Key Key;
struct Key {Key*next;unsigned long long serial;tss_t slot;tss_dtor_t destroy;};
static SRWLOCK keysLock;
static Key*keys;
static unsigned long long keySerial;
int tss_create(tss_t*out,tss_dtor_t destroy){
 if(!out)return thrd_error;
 Key*k=malloc(sizeof(Key));
 if(!k)return thrd_nomem;
 k->slot=TlsAlloc();
 if(k->slot==TLS_OUT_OF_INDEXES){free(k);return thrd_error;}
 k->destroy=destroy;
 AcquireSRWLockExclusive(&keysLock);
 k->serial=++keySerial;k->next=keys;keys=k;*out=k->slot;
 ReleaseSRWLockExclusive(&keysLock);
 return thrd_success;
}
void tss_delete(tss_t slot){
 AcquireSRWLockExclusive(&keysLock);
 Key**link=&keys;
 while(*link&&(*link)->slot!=slot)link=&(*link)->next;
 if(*link){Key*k=*link;*link=k->next;TlsFree(slot);free(k);}
 ReleaseSRWLockExclusive(&keysLock);
}
void*tss_get(tss_t slot){return TlsGetValue(slot);}
int tss_set(tss_t slot,void*value){return TlsSetValue(slot,value)?thrd_success:thrd_error;}
static void cleanKeys(void){
 for(int pass=0;pass<TSS_DTOR_ITERATIONS;pass++){
  int invoked=0;
  unsigned long long before=~0ULL;
  for(;;){
   AcquireSRWLockShared(&keysLock);
   Key*k=keys;
   while(k&&k->serial>=before)k=k->next;
   if(!k){ReleaseSRWLockShared(&keysLock);break;}
   before=k->serial;
   tss_dtor_t fn=k->destroy;
   void*v=TlsGetValue(k->slot);
   if(fn&&v)TlsSetValue(k->slot,0);
   ReleaseSRWLockShared(&keysLock);
   if(fn&&v){invoked=1;fn(v);}
  }
  if(!invoked)break;
 }
}
static void finishWorker(void){
 cleanKeys();
 AcquireSRWLockExclusive(&workersLock);
 Worker*w=runningWorker();
 if(w){w->done=1;if(w->detached)removeWorker(w);}
 ReleaseSRWLockExclusive(&workersLock);
}
void thrd_exit(int result){
 finishWorker();
 _endthreadex((unsigned)result);
 for(;;)Sleep(INFINITE);
}
static unsigned workerEntry(void*context){
 // Wait until thrd_create has published both the handle and the token.
 AcquireSRWLockShared(&workersLock);
 Worker*w=context;
 thrd_start_t fn=w->start;
 void*arg=w->arg;
 ReleaseSRWLockShared(&workersLock);
 fesetenv(&w->environment);
 int result=fn(arg);
 finishWorker();
 return (unsigned)result;
}
int thrd_create(thrd_t*out,thrd_start_t fn,void*arg){
 if(!out||!fn)return thrd_error;
 Worker*w=malloc(sizeof(Worker));
 if(!w)return thrd_nomem;
 fegetenv(&w->environment);
 w->start=fn;w->arg=arg;w->done=0;w->claimed=0;w->detached=0;
 AcquireSRWLockExclusive(&workersLock);
 w->handle=(HANDLE)_beginthreadex(0,0,workerEntry,w,0,&w->id);
 if(!w->handle){ReleaseSRWLockExclusive(&workersLock);free(w);return thrd_error;}
 w->token=++nextToken;w->next=workers;workers=w;*out=w->token;
 ReleaseSRWLockExclusive(&workersLock);
 return thrd_success;
}
int thrd_join(thrd_t token,int*out){
 AcquireSRWLockExclusive(&workersLock);
 Worker*w=findWorker(token);
 if(!w||w->claimed||w->detached||w==runningWorker()){
  ReleaseSRWLockExclusive(&workersLock);return thrd_error;
 }
 w->claimed=1;
 ReleaseSRWLockExclusive(&workersLock);
 DWORD result=0;
 int ok=WaitForSingleObject(w->handle,INFINITE)==WAIT_OBJECT_0;
 if(ok&&out)ok=GetExitCodeThread(w->handle,&result);
 AcquireSRWLockExclusive(&workersLock);
 if(ok){CloseHandle(w->handle);removeWorker(w);}
 else w->claimed=0;
 ReleaseSRWLockExclusive(&workersLock);
 if(ok&&out)*out=(int)result;
 return ok?thrd_success:thrd_error;
}
int thrd_detach(thrd_t token){
 AcquireSRWLockExclusive(&workersLock);
 Worker*w=findWorker(token);
 if(!w||w->claimed||w->detached||!CloseHandle(w->handle)){
  ReleaseSRWLockExclusive(&workersLock);return thrd_error;
 }
 w->detached=1;
 if(w->done)removeWorker(w);
 ReleaseSRWLockExclusive(&workersLock);
 return thrd_success;
}
void thrd_yield(void){if(!SwitchToThread())Sleep(0);}
