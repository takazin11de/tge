#include <stdatomic.h>
atomic_int n;int f(void){return atomic_load_explicit(&n,memory_order_release);}
int main(void){return 0;}
