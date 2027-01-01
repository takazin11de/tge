#include <stdatomic.h>
struct P{int x,y;};
_Atomic(struct P) shared={1,2};
_Atomic int answer(void){return 42;}
int main(void){
 struct P expected={1,2},v={20,22};
 if(!atomic_compare_exchange_strong(&shared,&expected,v))return 1;
 struct P a=atomic_load(&shared);
 struct P b=atomic_exchange(&shared,expected);
 if(b.y!=22||answer()!=42)return 2;
 shared=v;
 return a.x+a.y;
}
