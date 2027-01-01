#include <stdatomic.h>
atomic_int shared;
thread_local int own=42;
static thread_local atomic_int local_count=0;
int work(void){
 if(own!=42||local_count!=0)return -1;
 for(int i=0;i<50000;i++){
  shared++;
  atomic_fetch_add(&shared,1);
  own++;
  local_count++;
 }
 return own+local_count;
}
int total(void){return shared;}
int main(void){return 0;}
