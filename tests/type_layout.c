// A hidden result pointer shifts the named arguments. The variadic
// arguments then cross the register/stack boundary.
#include <stdarg.h>
#include <stddef.h>
#if !defined(_WIN64) || !defined(_M_X64)
#error wrong target
#endif
static_assert(sizeof(long)==4 && sizeof(void*)==8 && sizeof(long double)==8);
static_assert(sizeof(L'A')==2 && alignof(void*)==8);
static_assert(_Generic(sizeof(int),unsigned long long:1,default:0));
static_assert(_Generic((int*)0-(int*)0,long long:1,default:0));
typedef struct { int x,y; } Pair;
typedef struct { int a,b,c; } Triple;
static_assert(sizeof(Triple)==12 && offsetof(Triple,c)==8);
static Triple combine(Pair p, double scale, ...){
    va_list ap;
    va_start(ap,scale);
    int x=va_arg(ap,int);
    double d=va_arg(ap,double);
    Triple q=va_arg(ap,Triple);
    va_end(ap);
    q.a+=p.x+x;
    q.b+=p.y;
    q.c+=(int)(scale*d);
    return q;
}
int main(void){
    Pair p={2,3};
    Triple q={4,5,6};
    Triple r=combine(p,2.0,7,3.0,q);
    return r.a==13 && r.b==8 && r.c==12 && q.a==4 ? 42:1;
}
