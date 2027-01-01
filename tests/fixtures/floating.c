#include <float.h>
#include <math.h>
#include <stdint.h>
int check(uint64_t v,double d){
    if ((double)v!=d || (uint64_t)d!=v)return 1;
    if ((float)v!=0x1.8p63f || (uint64_t)(float)v!=v)return 2;
    return 0;
}
int main(void){
    union Bits {double f;uint64_t bits;};
    union Bits x={.f=4.9406564584124654e-324};
    if(x.bits!=1)return 3;
    x.f=0x1p-1022 * 0.5;
    if(x.bits!=0x8000000000000ULL)return 4;
    x.f=1.7976931348623157e308;
    if(x.bits!=0x7fefffffffffffffULL)return 5;
    x.f=1.00000000000000011102230246251565404236316680908203125;
    if(x.bits!=0x3ff0000000000000ULL)return 6;
    x.f=1.00000000000000011102230246251565404236316680908203126;
    if(x.bits!=0x3ff0000000000001ULL)return 7;
    x.bits=0x7ff8000000000001ULL;
    if(x.f==x.f||x.f<0.0||x.f<=0.0||!(x.f!=x.f))return 8;
    if (FLT_TRUE_MIN * 2.0f != 0x1p-148f || DBL_MIN * 0.5 != 0x1p-1023)return 10;
    if (NAN == NAN || !(INFINITY > DBL_MAX))return 11;
    if(check(0xc000000000000000ULL,0x1.8p63))return 9;
    return 42;
}
