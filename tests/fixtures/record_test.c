#include "records.h"
#include <stdarg.h>
typedef Triple (*Transform)(Triple,int);
Triple invoke(Transform f, Triple x){return f(x,4);}
Triple choose(int test, Triple a, Triple b){return test?a:b;}
Triple extra(int n,...){
    va_list ap;
    va_start(ap);
    Pair p=va_arg(ap,Pair);
    Triple t=va_arg(ap,Triple);
    t.x+=p.x;
    t.y+=va_arg(ap,int);
    va_end(ap);
    return t;
}
int main(void){
    if(inc1((One){255}).x!=0||inc2((Two){-3}).x!=-2)return 1;
    Three t={1,2,3};
    Three u=rotate(rotate(t));
    if(u.a!=2||u.b!=3||u.c!=1||t.a!=1)return 2;
    if(half4((Four){3.0f}).x!=1.5f)return 3;
    Pair p={5,6};
    auto q=shift(p,3);
    if(q.x!=8||q.y!=3||p.x!=5||p.y!=6)return 4;
    Triple v={1,2,3};
    Triple w=move3(v,4,2.5,p,10);
    if(w.x!=5||w.y!=9||w.z!=19||v.x!=1)return 5;
    Vec s={1.5,2.5};
    Vec r=addvec(s,addvec(s,s));
    if(r.x!=4.5||r.y!=7.5||s.x!=1.5)return 6;
    Packet a={{7,8},{4,5,6},7,-2};
    Packet b=change(a,a);
    if(b.pair.x!=14||b.v[2]!=12||b.tag!=0||b.delta!=-3)return 7;
    if(a.v[2]!=6||a.pair.x!=7||a.tag!=7||a.delta!=-2)return 8;
    if(flip((Either){.p={3,4}}).p.x!=13)return 9;
    if(invoke(recurse,v).z!=7||v.z!=3)return 10;
    if(choose(0,v,w).z!=19||choose(1,v,w).z!=3)return 11;
    Triple z=extra(3,p,v,7);
    if(z.x!=6||z.y!=9||z.z!=3)return 12;
    v=move3(v,2,3.0,p,4);
    if(v.x!=3||v.y!=10||v.z!=13)return 13;
    return 42;
}
