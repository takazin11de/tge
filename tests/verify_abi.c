// GCC/Linux x86-64 interoperability probe. Run only on the matching,
// locally built WCC test image. It must be unstripped and import-free.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include "fixtures/records.h"
#define MS __attribute__((ms_abi,noinline))
#define FN(ret,...) ret (__attribute__((ms_abi)) *)(__VA_ARGS__)
static unsigned char file[2000000],*code;
static size_t length;
static uint32_t get32(size_t off){
    uint32_t n;
    assert(off+4<=length);
    memcpy(&n,file+off,4);
    return n;
}
static void *symbol(const char *name){
    uint32_t start=get32(140),count=get32(144);
    assert(strlen(name)<=8 && count<=4096 && start+18ULL*count<=length);
    for(unsigned i=0;i<count;i++){
        size_t p=start+18*i;
        if(!strncmp((char*)file+p,name,8)){
            uint32_t off=get32(p+8);
            assert(off<get32(400));
            return code+off;
        }
    }
    abort();
}
static MS Triple gcc3d(Triple t,int n,double f,Pair p,int z){
    assert(((uintptr_t)&t & 15)==0);
    assert(t.x==1&&t.y==2&&t.z==3&&n==4&&f==2.5&&p.x==5&&p.y==6&&z==10);
    t.x+=n;t.y+=(int)f+p.x;t.z+=z+p.y;
    return t;
}
static MS Pair gcc8(Pair p,int n){return (Pair){p.x+n,p.y-n};}
static MS Three gcc3(Three t){return (Three){t.c,t.a,t.b};}
static MS unsigned long long highbits(void){return 0x123400ULL;}
struct Aligned{int x;_Alignas(16) int y;};
int main(void){
    FILE*f=fopen("abi.exe","rb");assert(f);
    length=fread(file,1,sizeof file,f);fclose(f);
    assert(length>512&&get32(128)==0x4550&&get32(272)==0);
    size_t n=get32(400);assert(n>0&&n+512<=length&&get32(412)==512);
    code=mmap(NULL,n,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    assert(code!=MAP_FAILED);
    memcpy(code,file+512,n);
    int ok=mprotect(code,n,PROT_READ|PROT_EXEC);assert(ok==0);
#define W(name,ret,...) ((FN(ret,__VA_ARGS__))symbol(#name))
    assert(W(inc1,One,One)((One){254}).x==255);
    assert(W(inc2,Two,Two)((Two){-5}).x==-4);
    assert(W(half4,Four,Four)((Four){3.0f}).x==1.5f);
    Three a={1,2,3};
    Three b=W(rotate,Three,Three)(a);
    assert(b.a==3&&b.b==1&&b.c==2);
    Pair p={5,6};
    Pair q=W(shift,Pair,Pair,int)(p,4);
    assert(q.x==9&&q.y==2);
    Triple t={1,2,3};
    Triple u=W(move3,Triple,Triple,int,double,Pair,int)(t,4,2.5,p,10);
    assert(u.x==5&&u.y==9&&u.z==19&&t.x==1);
    Vec v=W(addvec,Vec,Vec,Vec)((Vec){1,2},(Vec){3,4});
    assert(v.x==4&&v.y==6);
    Packet x={{7,8},{4,5,6},7,-2};
    Packet y=W(change,Packet,Packet,Packet)(x,x);
    assert(y.pair.x==14&&y.v[2]==12&&y.tag==0&&y.delta==-3);
    u=W(bridge,Triple,__typeof__(&gcc3d),Triple,Pair)(&gcc3d,t,p);
    assert(u.x==5&&u.y==9&&u.z==19);
    q=W(bridge8,Pair,__typeof__(&gcc8),Pair)(&gcc8,p);
    assert(q.x==10&&q.y==1);
    b=W(bridge3,Three,__typeof__(&gcc3),Three)(&gcc3,a);
    assert(b.a==3&&b.b==1&&b.c==2);
    assert(W(flagarg,int,unsigned long long)(0x123400ULL)==0);
    assert(W(flagarg,int,unsigned long long)(0x123401ULL)==1);
    assert(W(flagret,int,__typeof__(&highbits))(&highbits)==0);
    struct Aligned first={7,10};
    struct Aligned last=W(alignret,struct Aligned,struct Aligned,int)(first,5);
    assert(last.x==12&&last.y==22&&first.x==7);
    puts("GCC to WCC and WCC to GCC: OK");
    munmap(code,n);
}
