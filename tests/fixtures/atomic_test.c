#include <stdatomic.h>
atomic_int n=1;
atomic_flag lock=ATOMIC_FLAG_INIT;
int main(void){
 if(atomic_flag_test_and_set(&lock))return 1;
 if(!atomic_flag_test_and_set(&lock))return 2;
 atomic_flag_clear(&lock);
 if(n++!=1)return 3;
 n+=8;
 if(atomic_fetch_add_explicit(&n,5,memory_order_relaxed)!=10)return 4;
 int e=2;
 if(atomic_compare_exchange_weak(&n,&e,9)||e!=15)return 5;
 if(!atomic_compare_exchange_strong(&n,&e,20))return 6;
 if(atomic_exchange(&n,40)!=20)return 7;
 atomic_thread_fence(memory_order_seq_cst);
 return atomic_load(&n)+2;
}
