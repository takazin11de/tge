#include <stdatomic.h>
atomic_int n;int f(void){atomic_store_explicit(&n,2,memory_order_acquire);return 0;}
int main(void){return 0;}
