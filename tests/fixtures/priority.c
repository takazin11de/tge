#include <stdarg.h>
#define STR(x) #x
#define EMPTY
#define OPT(...) 40 __VA_OPT__(+ 1)
static_assert(sizeof(STR(a    b))==4);
static_assert(OPT(EMPTY)==40);
struct A{int v[3];int y;};
struct A s={.v[1]=10,11,12};
double mix(double x,int y,float z,int w,...){
 va_list ap;va_start(ap,w);
 double n=va_arg(ap,double);
 va_end(ap);return x+y+z+w+n;
}
int main(void){
 int a[2][3]={[0][1]=1,2,3,4,5};
 if(a[0][2]!=2||a[1][2]!=5)return 1;
 if(mix(1.5,2,3.5f,4,5.0f)!=16)return 2;
 return s.v[1]+s.v[2]+s.y+9;
}
