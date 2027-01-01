#include "records.h"
typedef struct { unsigned char bytes[13]; } Block;
typedef struct { unsigned char bytes[4097]; } Page;
typedef struct { int *ptr; int n; } Ref;
static int count;
static Block generate(int x){
    Block b;
    for(int i=0;i<13;i++)b.bytes[i]=x+i;
    count++;
    return b;
}
static Block edit(Block b,Block other){
    b.bytes[0]++;
    if(other.bytes[0]!=5)b.bytes[1]=0;
    return b;
}
static Page page(Page copy){
    copy.bytes[4096]++;
    return copy;
}
static Ref mutate(Ref x){
    (*x.ptr)++;
    x.n++;
    return x;
}
static int compare(Pair a,Pair b,Pair c,Pair d,Pair e,Triple f){
    return a.x+b.x+c.x+d.x+e.x+f.x;
}
int main(void){
    Block a=generate(5);
    Block b=edit(a,a);
    if(a.bytes[0]!=5||b.bytes[0]!=6||b.bytes[1]!=6||b.bytes[12]!=17)return 1;
    if(generate(8).bytes[12]!=20||count!=2)return 2;
    (void)generate(0);
    if(sizeof(generate(8))!=13||count!=3)return 3;
    int flag=0;
    b=flag?generate(1):generate(4);
    if(count!=4||b.bytes[0]!=4)return 4;
    Page p;
    for(int i=0;i<4097;i++)p.bytes[i]=i;
    Page q=page(p);
    if(p.bytes[4096]!=0||q.bytes[4096]!=1||q.bytes[4095]!=255)return 5;
    int n=5;
    Ref src={&n,10};
    Ref dst=mutate(src);
    if(n!=6||src.n!=10||dst.n!=11)return 6;
    Pair pair={8,0};
    Triple t={2,3,4};
    return compare(pair,pair,pair,pair,pair,t);
}
