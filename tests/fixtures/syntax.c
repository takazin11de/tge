#include <stddef.h>
int f(int),g(int),v;
int f(register int a){return a+1;}
int g(int a){return a*2;}
int alignas(int[3]) x;
struct S{alignas(double[2]) int y;};
static_assert(alignof(struct S)==8);
int constexpr n={20};
int main(void){v=g(f(n));return v;}
