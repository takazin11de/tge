#include <stdatomic.h>
typedef struct { unsigned long long count, twice; } Counter;
static _Atomic(Counter) counter;
int bump(void *unused){
 (void)unused;
 for(int i=0;i<10000;i++){
  Counter before=atomic_load(&counter);
  for(;;){
   if(before.twice!=before.count*2)return 1;
   Counter after={before.count+1,before.twice+2};
   if(atomic_compare_exchange_weak(&counter,&before,after))break;
  }
 }
 return 0;
}
#ifdef COMPONENT_TEST
int main(void){
#else
#include <threads.h>
int main(void){
 thrd_t workers[4];
 for(int i=0;i<4;i++)if(thrd_create(&workers[i],bump,0)!=thrd_success)return 2;
 for(int i=0;i<4;i++){
  int status;
  if(thrd_join(workers[i],&status)!=thrd_success||status)return 3;
 }
#endif
 Counter final=counter;
 return final.count==40000&&final.twice==80000?42:4;
}
