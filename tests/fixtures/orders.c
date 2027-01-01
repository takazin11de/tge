#include <stdatomic.h>
atomic_int a;
int main(void){
 atomic_store_explicit(&a,40,memory_order_release);
 int n=atomic_load_explicit(&a,memory_order_acquire);
 atomic_signal_fence(memory_order_seq_cst);
 atomic_store_explicit(&a,n+2,memory_order_relaxed);
 return atomic_load_explicit(&a,memory_order_relaxed);
}
