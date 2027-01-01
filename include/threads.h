#pragma once
#include <time.h>
#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif

typedef unsigned long long thrd_t;
typedef int (*thrd_start_t)(void*);
typedef unsigned long tss_t;
typedef void (*tss_dtor_t)(void*);
typedef struct {void*__once;} once_flag;
typedef struct {void*__event;} cnd_t;
typedef struct {
 void*__gate;
 void*__available;
 unsigned long __owner;
 unsigned __depth;
 int __type;
} mtx_t;

#define ONCE_FLAG_INIT {0}
#define TSS_DTOR_ITERATIONS 4
enum {thrd_success=0,thrd_busy,thrd_error,thrd_nomem,thrd_timedout};
enum {mtx_plain=0,mtx_recursive=1,mtx_timed=2};

void call_once(once_flag*,void (*)(void));
int thrd_create(thrd_t*,thrd_start_t,void*);
thrd_t thrd_current(void);
int thrd_equal(thrd_t,thrd_t);
int thrd_detach(thrd_t);
int thrd_join(thrd_t,int*);
[[noreturn]] void thrd_exit(int);
int thrd_sleep(const struct timespec*,struct timespec*);
void thrd_yield(void);

int mtx_init(mtx_t*,int);
void mtx_destroy(mtx_t*);
int mtx_lock(mtx_t*);
int mtx_trylock(mtx_t*);
int mtx_timedlock(mtx_t*,const struct timespec*);
int mtx_unlock(mtx_t*);
int cnd_init(cnd_t*);
void cnd_destroy(cnd_t*);
int cnd_signal(cnd_t*);
int cnd_broadcast(cnd_t*);
int cnd_wait(cnd_t*,mtx_t*);
int cnd_timedwait(cnd_t*,mtx_t*,const struct timespec*);

int tss_create(tss_t*,tss_dtor_t);
void tss_delete(tss_t);
void*tss_get(tss_t);
int tss_set(tss_t,void*);
