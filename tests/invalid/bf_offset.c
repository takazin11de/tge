#include <stddef.h>
struct T {unsigned a:1;};
int main(void){return offsetof(struct T,a);}
