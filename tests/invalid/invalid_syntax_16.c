#include <stdatomic.h>
atomic_int n;int f(void){int e=0;return atomic_compare_exchange_strong_explicit(&n,&e,1,memory_order_relaxed,memory_order_acquire);}
int main(void){return 0;}
