#include <stddef.h>
int g;
extern int g;
int g=2;
int g;
static int priv;
static int priv=1;
static_assert(_Generic(1L,long:1,int:0));
static_assert(_Generic(1.0L,long double:1,double:0));
static_assert(_Generic(1UL+1LL,long long:1,default:0));
static_assert(_Generic(1U+1L,unsigned long:1,default:0));
static_assert(_Generic((signed char)1,signed char:1,char:0));
static_assert(_Generic(nullptr,nullptr_t:1,default:0));
static_assert(1ULL<<40);
static_assert(1||(1/0));
static_assert(1?1:1/0);
int main(void){
 int a[2][3]={1,2,3,4,5,6};
 struct P{int x,y;} z[2]={1,2,3,4};
 const int *p=&a[1][2];
 int *q=nullptr;
 constexpr int v=5;
 const int *pv=&v;
 unsigned long long x=1ULL<<40;
 switch(x){case 0:return 1;case 1ULL<<40:break;default:return 2;}
 if(q!=nullptr)return 3;
 return *p+*pv+g+priv+z[1].y+24;
}
