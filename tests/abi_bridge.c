// Input to WCC. This file is compiled before records.c in the ABI test.
#include "fixtures/records.h"
Triple bridge(Triple (*fn)(Triple,int,double,Pair,int),Triple t,Pair p){
    return fn(t,4,2.5,p,10);
}
Pair bridge8(Pair (*fn)(Pair,int),Pair p){
    return fn(p,5);
}
Three bridge3(Three (*fn)(Three),Three t){
    return fn(t);
}
int main(void){return 0;}
int flagarg(bool v){return v?1:0;}
int flagret(bool (*fn)(void)){return fn()?1:0;}
struct Aligned{int x;alignas(16) int y;};
struct Aligned alignret(struct Aligned v,int a){
 v.x+=a;
 v.y+=v.x;
 return v;
}
