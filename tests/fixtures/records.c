#include "records.h"
One inc1(One x){x.x++;return x;}
Two inc2(Two x){x.x++;return x;}
Three rotate(Three x){return (Three){x.c,x.a,x.b};}
Four half4(Four x){x.x*=0.5f;return x;}
Pair shift(Pair p,int dx){p.x+=dx;p.y-=dx;return p;}
Triple move3(Triple a,int n,double b,Pair c,int d){
    a.x+=n;
    a.y+=(int)b+c.x;
    a.z+=c.y+d;
    return a;
}
Vec addvec(Vec a,Vec b){return (Vec){a.x+b.x,a.y+b.y};}
Packet change(Packet p,Packet q){
    p.pair.x+=q.pair.x;
    p.v[2]+=q.v[2];
    p.tag++;
    p.delta--;
    return p;
}
Either flip(Either u){u.p.x+=10;return u;}
Triple recurse(Triple x,int n){
    if(n==0)return x;
    x.z++;
    return recurse(x,n-1);
}
