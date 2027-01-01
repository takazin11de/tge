#include <threads.h>
#include <threads.h>
#ifdef __STDC_NO_THREADS__
#error unexpected __STDC_NO_THREADS__
#endif

static mtx_t mutex;
static cnd_t ready,go;
static once_flag once=ONCE_FLAG_INIT;
static int initialized,waiting,released,total,cleaned,bad,detached;
static tss_t key;
static thrd_t parent;
static thrd_t ids[6];
static int indices[6];
static void init(void){initialized++;}
static void cleanup(void*value){
 int*n=value;
 mtx_lock(&mutex);
 if(tss_get(key))bad=1;
 cleaned++;
 if(*n<10){*n+=10;if(tss_set(key,n))bad=1;}
 mtx_unlock(&mutex);
}
static int worker(void*arg){
 int*n=arg;
 int i=*n;
 call_once(&once,init);
 if(thrd_equal(thrd_current(),parent)||!thrd_equal(thrd_current(),ids[i]))return -1;
 if(tss_get(key)||tss_set(key,n)||tss_get(key)!=n)return -2;
 mtx_lock(&mutex);
 waiting++;cnd_signal(&ready);
 while(!released)if(cnd_wait(&go,&mutex))return -3;
 mtx_unlock(&mutex);
 for(int j=0;j<500;j++){
  if(mtx_lock(&mutex))return -4;
  total++;
  if(mtx_unlock(&mutex))return -5;
 }
 if(i==2)thrd_exit(-42);
 return i+10;
}
static int restored;
static void restore(void*arg){
 restored++;
 tss_set(key,arg);
}
static int useKey(void*arg){return tss_set(key,arg);}
static int contender(void*arg){
 if(mtx_trylock(&mutex)!=thrd_busy)return 1;
 struct timespec until;
 timespec_get(&until,TIME_UTC);
 until.tv_nsec+=20000000L;
 if(until.tv_nsec>=1000000000L){until.tv_sec++;until.tv_nsec-=1000000000L;}
 return mtx_timedlock(&mutex,&until)==thrd_timedout?42:2;
}
static int detachedWorker(void*arg){
 mtx_lock(&mutex);
 detached=1;cnd_signal(&ready);
 mtx_unlock(&mutex);
 return 0;
}
int main(void){
 parent=thrd_current();
 if(!thrd_equal(parent,thrd_current()))return 1;
 if(mtx_init(&mutex,mtx_timed)||cnd_init(&ready)||cnd_init(&go))return 2;
 if(tss_create(&key,cleanup))return 3;
 if(mtx_lock(&mutex))return 4;
 for(int i=0;i<6;i++){
  indices[i]=i;
  if(thrd_create(&ids[i],worker,&indices[i]))return 5;
 }
 struct timespec limit;
 timespec_get(&limit,TIME_UTC);limit.tv_sec+=10;
 while(waiting<6)if(cnd_timedwait(&ready,&mutex,&limit))return 6;
 released=1;
 if(cnd_broadcast(&go)||mtx_unlock(&mutex))return 7;
 int result;
 for(int i=0;i<6;i++){
  if(thrd_join(ids[i],&result)||result!=(i==2?-42:i+10))return 8;
 }
 call_once(&once,init);
 if(initialized!=1||total!=3000||cleaned!=12||bad||tss_get(key))return 9;
 tss_delete(key);
 if(mtx_lock(&mutex))return 10;
 thrd_t t;
 if(thrd_create(&t,contender,0)||thrd_join(t,&result)||result!=42)return 11;
 struct timespec past={0};
 if(cnd_timedwait(&ready,&mutex,&past)!=thrd_timedout||mtx_unlock(&mutex))return 12;
 if(mtx_timedlock(&mutex,&past)||mtx_unlock(&mutex))return 13;
 if(mtx_lock(&mutex)||thrd_create(&t,detachedWorker,0)||thrd_detach(t))return 14;
 timespec_get(&limit,TIME_UTC);limit.tv_sec+=10;
 while(!detached)if(cnd_timedwait(&ready,&mutex,&limit))return 15;
 mtx_unlock(&mutex);
 cnd_destroy(&ready);cnd_destroy(&go);mtx_destroy(&mutex);
 mtx_t recursive;
 if(mtx_init(&recursive,mtx_recursive|mtx_timed))return 16;
 if(mtx_lock(&recursive)||mtx_trylock(&recursive)||mtx_unlock(&recursive)||mtx_unlock(&recursive))return 17;
 mtx_destroy(&recursive);
 struct timespec delay={0,1000000};
 if(thrd_sleep(&delay,0))return 18;
 if(tss_create(&key,restore))return 19;
 if(thrd_create(&t,useKey,&restored)||thrd_join(t,&result))return 20;
 if(result||restored!=TSS_DTOR_ITERATIONS)return 21;
 tss_delete(key);
 if(tss_create(&key,0))return 22;
 if(thrd_create(&t,useKey,0)||thrd_join(t,0))return 23;
 tss_delete(key);
 thrd_yield();
 return 42;
}
