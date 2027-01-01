#include <stddef.h>
typedef struct {char a; unsigned :0; char b;} Ignored;
typedef struct {unsigned char a:1; unsigned :0; char b;} Barrier;
typedef struct {unsigned a:31; signed b:2; unsigned c:30;} Split;
typedef struct {unsigned a:1; signed b:31; unsigned short c:2; unsigned char d:3;} Mixed;
typedef union {unsigned a:1;unsigned char raw[4];} Overlay;
typedef union {unsigned short a:1; unsigned long long b:3; short c;} All;
static_assert(sizeof(Ignored)==2);
static_assert(offsetof(Barrier,b)==4 && offsetof(Ignored,b)==1);
static_assert(sizeof(Barrier)==8 && alignof(Barrier)==4);
static_assert(sizeof(Split)==8);
static_assert(sizeof(Mixed)==8);
static_assert(sizeof(Overlay)==4 && alignof(Overlay)==1);
static_assert(sizeof(All)==8 && alignof(All)==2);
typedef struct {unsigned a:3,b:5; unsigned :4; signed c:4;} N;
typedef union {N fields; unsigned raw;} Image;
static Image image={.fields.a=3,.fields.b=4,.fields.c=-2};
int main(void){
    if(image.raw!=0xe023U)return 1;
    image.raw=0xffffffffU;
    image.fields.b=0;
    if(image.raw!=0xffffff07U)return 2;
    if(-image.fields.a!=-7||(-image.fields.a>=0))return 3;
    if(image.fields.a-10>=0)return 4;
    Image values[2]={[1].fields.b=9,[0].fields.c=-1};
    if(values[0].raw!=0xf000U||values[1].raw!=72)return 5;
    Split s={0x12345678,-1,9};
    if(s.a!=0x12345678||s.b!=-1||s.c!=9)return 6;
    if((s.b+=2)!=1||s.c!=9)return 7;
    struct {volatile unsigned v:3; unsigned adj:4;} reg={7,5};
    reg.v;
    reg.v++;
    if(reg.v!=0||reg.adj!=5)return 8;
    struct {unsigned long long a:3, b:32;} bits={1,2};
    static_assert(_Generic(+bits.a,int:1,default:0));
    static_assert(_Generic(+bits.b,unsigned int:1,default:0));
    return 42;
}
