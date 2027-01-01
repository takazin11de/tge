#include <stdatomic.h>
typedef struct Pair { unsigned long long x,y; } Pair;
_Atomic(Pair) shared;
Pair swap_pair(Pair);
typedef struct { unsigned char a,b,c; } Triple;
typedef union { unsigned long long x[5]; int y; } Big;
int main(void){
 Pair a={1,2}, b={3,4};
 atomic_init(&shared,a);
 if(atomic_is_lock_free(&shared))return 1;
 Pair v=swap_pair(b);
 if(v.x!=1||v.y!=2)return 2;
 if(atomic_compare_exchange_strong(&shared,&v,a)||v.x!=3||v.y!=4)return 3;
 if(!atomic_compare_exchange_weak_explicit(&shared,&v,a,memory_order_release,memory_order_relaxed))return 4;
 volatile _Atomic(Pair) slots[2];
 slots[1]=shared;
 shared=b;
 v=slots[1];
 if(v.x!=1||v.y!=2)return 5;
 struct Box { int n; _Atomic(Triple) item; } box;
 Triple t={4,5,6};
 atomic_store(&box.item,t);
 Triple u=atomic_load(&box.item);
 if(u.a!=4||u.c!=6)return 6;
 _Atomic(Big) large;
 Big z={{1,2,3,4,5}};
 large=z;
 z.x[4]=10;
 Big old=atomic_exchange(&large,z);
 if(old.x[4]!=5)return 7;
 _Atomic(double _Complex) c;
 c=2.0;
 c+=3.0;
 if(atomic_load(&c)!=5.0)return 8;
 return 42;
}
