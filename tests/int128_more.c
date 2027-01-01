#include <stdatomic.h>
#include <stdarg.h>
typedef __int128 I;
typedef unsigned __int128 U;
U wideMix(U,int,U,unsigned,U);
I wideNeg(I);
static U vararg(int n,...){
 va_list args;va_start(args,n);U x=va_arg(args,U);va_end(args);return x;
}
static int dispatch(U x){
 switch(x){
 case 1:return 1;
 case ((U)1<<97)+1:return 2;
 case -1:return 3;
 default:return 4;
 }
}
struct Packet {char before;I a;char after;};
static_assert(sizeof(struct Packet)==48);
static_assert(sizeof(U)==__SIZEOF_INT128__);
static_assert(_Generic((I)1<<((U)2),I:1,default:0));
constexpr U bit=(U)1<<100;
static_assert(bit>>99==2);
int main(void){
 U x=bit+7,y=bit+9,z=13;
 U (*fn)(U,int,U,unsigned,U)=wideMix;
 if(fn(x,2,y,64,z)!=((bit*3+25)^((U)13<<64)))return 1;
 if(wideNeg(-17)!=17||vararg(1,x)!=x)return 2;
 if(dispatch(((U)1<<97)+1)!=2||dispatch(1)!=1||dispatch(-1)!=3)return 3;
 U a[2]={bit,bit+1};I sub=1;
 if(a[sub]!=bit+1 || *(a+sub)!=bit+1)return 4;
 _Atomic(U) counter;
 atomic_init(&counter,x);
 if(atomic_fetch_add(&counter,5)!=x)return 5;
 if(counter++!=x+5||atomic_load(&counter)!=x+6)return 6;
 U expected=x+6;
 if(!atomic_compare_exchange_strong(&counter,&expected,bit)||counter!=bit)return 7;
 volatile int yes=1;
 U q=yes?x:2;
 if(q!=x||(!yes?y:x)!=x)return 8;
 I s=-1;
 if((s<1ULL)==0||(s<(U)0)||!((U)s>0))return 9;
 if((bool)bit!=1||!(bit&&1)||!(!((I)0)))return 10;
 return 42;
}
