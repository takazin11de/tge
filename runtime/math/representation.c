#define __TGE_BUILD_CRT 1
#include <math.h>
#include <fenv.h>

// Win64 long double has the binary64 representation.
// Compare integer encodings without doing arithmetic on a signaling NaN.
typedef union {float value;unsigned bits;} Rep32f;
int totalorderf(const float*x,const float*y){
 Rep32f a;
 Rep32f b;a.value=*x;b.value=*y;
 unsigned i=(a.bits&0x80000000U)?~a.bits:(a.bits|0x80000000U);
 unsigned j=(b.bits&0x80000000U)?~b.bits:(b.bits|0x80000000U);
 return i<=j;
}
int totalordermagf(const float*x,const float*y){
 Rep32f a;
 Rep32f b;a.value=*x;b.value=*y;
 return (a.bits&~0x80000000U)<=(b.bits&~0x80000000U);
}
int canonicalizef(float*out,const float*x){
 Rep32f a;
 a.value=*x;
 if((a.bits&~0x80000000U)>0x7f800000U){if(!(a.bits&0x400000U))feraiseexcept(FE_INVALID);a.bits|=0x400000U;}
 *out=a.value;return 0;
}
float getpayloadf(const float*x){
 Rep32f a;
 a.value=*x;
 if((a.bits&~0x80000000U)<=0x7f800000U)return -1.0;
 return (float)(a.bits&(0x400000U-1));
}
int setpayloadf(float*out,float value){
 Rep32f a;
 if(!isfinite(value)||value<0.0||value>=4194304.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7f800000U|0x400000U|(unsigned)value;
 *out=a.value;return 0;
}
int setpayloadsigf(float*out,float value){
 Rep32f a;
 if(!isfinite(value)||value<=0.0||value>=4194304.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7f800000U|(unsigned)value;
 *out=a.value;return 0;
}
typedef union {double value;unsigned long long bits;} Rep64;
int totalorder(const double*x,const double*y){
 Rep64 a;
 Rep64 b;a.value=*x;b.value=*y;
 unsigned long long i=(a.bits&0x8000000000000000ULL)?~a.bits:(a.bits|0x8000000000000000ULL);
 unsigned long long j=(b.bits&0x8000000000000000ULL)?~b.bits:(b.bits|0x8000000000000000ULL);
 return i<=j;
}
int totalordermag(const double*x,const double*y){
 Rep64 a;
 Rep64 b;a.value=*x;b.value=*y;
 return (a.bits&~0x8000000000000000ULL)<=(b.bits&~0x8000000000000000ULL);
}
int canonicalize(double*out,const double*x){
 Rep64 a;
 a.value=*x;
 if((a.bits&~0x8000000000000000ULL)>0x7ff0000000000000ULL){if(!(a.bits&0x8000000000000ULL))feraiseexcept(FE_INVALID);a.bits|=0x8000000000000ULL;}
 *out=a.value;return 0;
}
double getpayload(const double*x){
 Rep64 a;
 a.value=*x;
 if((a.bits&~0x8000000000000000ULL)<=0x7ff0000000000000ULL)return -1.0;
 return (double)(a.bits&(0x8000000000000ULL-1));
}
int setpayload(double*out,double value){
 Rep64 a;
 if(!isfinite(value)||value<0.0||value>=2251799813685248.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7ff0000000000000ULL|0x8000000000000ULL|(unsigned long long)value;
 *out=a.value;return 0;
}
int setpayloadsig(double*out,double value){
 Rep64 a;
 if(!isfinite(value)||value<=0.0||value>=2251799813685248.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7ff0000000000000ULL|(unsigned long long)value;
 *out=a.value;return 0;
}
typedef union {long double value;unsigned long long bits;} Rep64l;
int totalorderl(const long double*x,const long double*y){
 Rep64l a;
 Rep64l b;a.value=*x;b.value=*y;
 unsigned long long i=(a.bits&0x8000000000000000ULL)?~a.bits:(a.bits|0x8000000000000000ULL);
 unsigned long long j=(b.bits&0x8000000000000000ULL)?~b.bits:(b.bits|0x8000000000000000ULL);
 return i<=j;
}
int totalordermagl(const long double*x,const long double*y){
 Rep64l a;
 Rep64l b;a.value=*x;b.value=*y;
 return (a.bits&~0x8000000000000000ULL)<=(b.bits&~0x8000000000000000ULL);
}
int canonicalizel(long double*out,const long double*x){
 Rep64l a;
 a.value=*x;
 if((a.bits&~0x8000000000000000ULL)>0x7ff0000000000000ULL){if(!(a.bits&0x8000000000000ULL))feraiseexcept(FE_INVALID);a.bits|=0x8000000000000ULL;}
 *out=a.value;return 0;
}
long double getpayloadl(const long double*x){
 Rep64l a;
 a.value=*x;
 if((a.bits&~0x8000000000000000ULL)<=0x7ff0000000000000ULL)return -1.0;
 return (long double)(a.bits&(0x8000000000000ULL-1));
}
int setpayloadl(long double*out,long double value){
 Rep64l a;
 if(!isfinite(value)||value<0.0||value>=2251799813685248.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7ff0000000000000ULL|0x8000000000000ULL|(unsigned long long)value;
 *out=a.value;return 0;
}
int setpayloadsigl(long double*out,long double value){
 Rep64l a;
 if(!isfinite(value)||value<=0.0||value>=2251799813685248.0||trunc(value)!=value){
  *out=0.0;return 1;
 }
 a.bits=0x7ff0000000000000ULL|(unsigned long long)value;
 *out=a.value;return 0;
}
