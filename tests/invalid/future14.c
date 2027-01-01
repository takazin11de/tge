#include <stdatomic.h>
int main(void){atomic_int n=0;short e=0;return atomic_compare_exchange_strong(&n,&e,1);}
