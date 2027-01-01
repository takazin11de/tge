#include <stdint.h>
enum { WIDTH=3 };
typedef struct {
    unsigned a:WIDTH, :2, b:4;
    signed c:7;
    unsigned :0;
    unsigned d:32;
} Flags;
static Flags defaults={5,9,-5,0x87654321U};
static Flags named={.c=-3,.a=7,.b=4};
static int calls;
static Flags *once(Flags *p){calls++;return p;}

typedef union {
    struct {unsigned char low:2; bool active:1; unsigned char high:5;} b;
    unsigned char raw;
} Byte;
static Byte state={.b={3,7,20}};

typedef struct {unsigned long long lo:60; signed long long hi:4;} Large;
static Large wide={0xabcdef012345678ULL,-8};
typedef struct {unsigned _BitInt(9) x:8; signed _BitInt(12) y:8;} Precise;
static Precise packed={255,-128};

int main(void){
    static_assert(sizeof(Flags)==8);
    static_assert(alignof(Flags)==4);
    static_assert(sizeof(Byte)==1);
    static_assert(sizeof(Large)==8);
    static_assert(sizeof(Precise)==2);
    if(defaults.a!=5||defaults.b!=9||defaults.c!=-5||defaults.d!=0x87654321U)return 1;
    if(named.a!=7||named.b!=4||named.c!=-3||named.d!=0)return 2;
    Flags x={.d=7,.b=15,.c=-64,.a=0};
    if(x.b-16!=-1||x.c!=-64||~x.a!=-1)return 3;
    if(x.b++!=15||x.b!=0||++x.b!=1)return 4;
    if((x.a=10)!=2 || (x.c=127)!=-1)return 5;
    if(x.d!=7||x.b!=1)return 6;
    once(&x)->b+=5;
    if(calls!=1||x.b!=6||x.a!=2||x.c!=-1)return 7;
    x.c>>=1;x.b^=3;
    if(x.c!=-1||x.b!=5)return 8;
    if(state.raw!=167||!state.b.active)return 9;
    state.b.active=0;
    if(state.raw!=163||state.b.active)return 10;
    state.b.active=2;
    if(state.raw!=167)return 11;
    if(wide.lo!=0xabcdef012345678ULL||wide.hi!=-8)return 12;
    wide.hi=-1;
    if(wide.lo!=0xabcdef012345678ULL||wide.hi!=-1)return 13;
    if(packed.x!=255||packed.y!=-128)return 14;
    packed.x=0;
    if(packed.y!=-128)return 15;
    struct Full { unsigned long long all:64; } full={UINT64_MAX};
    if(full.all!=UINT64_MAX||++full.all!=0)return 16;
    Flags arr[2]={{1,2,3,4},{5,6,7,8}};
    int i=0;
    arr[i++].a+=2;
    if(i!=1||arr[0].a!=3||arr[1].a!=5)return 17;
    return 42;
}
