#include <stdatomic.h>
int main(void){int x=0;return atomic_load(&x);}
