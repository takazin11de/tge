#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_MATH_H__ 202311L
#define MATH_ERRNO 1
#define MATH_ERREXCEPT 2
#define math_errhandling MATH_ERRNO
static inline unsigned long long __wcc_bits64(double x){union{double d;unsigned long long i;}u;u.d=x;return u.i;}
static inline unsigned __wcc_bits32(float x){union{float f;unsigned i;}u;u.f=x;return u.i;}
static inline int __wcc_cls64(double x){unsigned long long b=__wcc_bits64(x)&0x7fffffffffffffffULL;if(!b)return 2;if(b<0x10000000000000ULL)return 3;if(b<0x7ff0000000000000ULL)return 4;return b==0x7ff0000000000000ULL;}
static inline int __wcc_cls32(float x){unsigned b=__wcc_bits32(x)&0x7fffffffU;if(!b)return 2;if(b<0x800000U)return 3;if(b<0x7f800000U)return 4;return b==0x7f800000U;}
static inline int isunordered(double x,double y){return !__wcc_cls64(x)||!__wcc_cls64(y);}
static inline int isgreater(double x,double y){return !isunordered(x,y)&&x>y;}
static inline int isgreaterequal(double x,double y){return !isunordered(x,y)&&x>=y;}
static inline int isless(double x,double y){return !isunordered(x,y)&&x<y;}
static inline int islessequal(double x,double y){return !isunordered(x,y)&&x<=y;}
static inline int islessgreater(double x,double y){return !isunordered(x,y)&&x!=y;}
typedef float float_t;typedef double double_t;
double acosh(double);
double asinh(double);
double atanh(double);
double cbrt(double);
double erf(double);
double erfc(double);
double exp2(double);
double expm1(double);
double lgamma(double);
double log1p(double);
double log2(double);
double logb(double);
double nearbyint(double);
double rint(double);
double round(double);
double tgamma(double);
double trunc(double);
double copysign(double,double);
double fdim(double,double);
double fmax(double,double);
double fmin(double,double);
double hypot(double,double);
double nextafter(double,double);
double remainder(double,double);
double fma(double,double,double);
double frexp(double,int*);
double ldexp(double,int);
double modf(double,double*);
double scalbn(double,int);
double scalbln(double,long);
double remquo(double,double,int*);
int ilogb(double);
long lrint(double);
long lround(double);
long long llrint(double);
long long llround(double);
double nan(const char*);
float sinf(float);
float cosf(float);
float tanf(float);
float asinf(float);
float acosf(float);
float atanf(float);
float sinhf(float);
float coshf(float);
float tanhf(float);
float expf(float);
float logf(float);
float log10f(float);
float sqrtf(float);
float floorf(float);
float ceilf(float);
float fabsf(float);
float exp2f(float);
float log2f(float);
float roundf(float);
float truncf(float);
float cbrtf(float);
float powf(float,float);
float atan2f(float,float);
float fmodf(float,float);
float hypotf(float,float);
float fmaxf(float,float);
float fminf(float,float);
float fmaf(float,float,float);
float acoshf(float);
float asinhf(float);
float atanhf(float);
float erff(float);
float erfcf(float);
float expm1f(float);
float lgammaf(float);
float log1pf(float);
float logbf(float);
float nearbyintf(float);
float rintf(float);
float tgammaf(float);
float copysignf(float,float);
float fdimf(float,float);
float nextafterf(float,float);
float remainderf(float,float);
float frexpf(float,int*);
float ldexpf(float,int);
float modff(float,float*);
float scalbnf(float,int);
float scalblnf(float,long);
float remquof(float,float,int*);
int ilogbf(float);
long lrintf(float);
long lroundf(float);
long long llrintf(float);
long long llroundf(float);
float nanf(const char*);
double sqrt(double);
double fabs(double);
double pow(double,double);
double floor(double);
double ceil(double);
double sin(double);
double cos(double);
double log(double);
double exp(double);
double log10(double);
double tan(double);
double acos(double);
double asin(double);
double atan(double);
double atan2(double,double);
double fmod(double,double);
double sinh(double);
double cosh(double);
double tanh(double);

#define NAN __wcc_qnan_f
#define INFINITY __wcc_inf_f
#define HUGE_VALL (1e9999L)
#define HUGE_VALF __wcc_inf_f
#define HUGE_VAL (1e9999)
#define iszero(x) (fpclassify(x)==2)
#define issubnormal(x) (fpclassify(x)==3)
#define isnan(x) (fpclassify(x)==0)
#define isinf(x) (fpclassify(x)==1)
#define isnormal(x) (fpclassify(x)==4)
#define isfinite(x) (fpclassify(x)>=2)
#define signbit(x) ((int)_Generic((x),float:(__wcc_bits32(x)>>31),default:(__wcc_bits64(x)>>63)))
#define fpclassify(x) _Generic((x),float:__wcc_cls32,default:__wcc_cls64)(x)
#define FP_NORMAL 4
#define FP_SUBNORMAL 3
#define FP_ZERO 2
#define FP_INFINITE 1
#define FP_NAN 0

#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
double roundeven(double x);
float roundevenf(float x);
double fminimum(double x,double y);
float fminimumf(float x,float y);
double fminimum_num(double x,double y);
float fminimum_numf(float x,float y);
double fminimum_mag(double x,double y);
float fminimum_magf(float x,float y);
double fminimum_mag_num(double x,double y);
float fminimum_mag_numf(float x,float y);
double fmaximum(double x,double y);
float fmaximumf(float x,float y);
double fmaximum_num(double x,double y);
float fmaximum_numf(float x,float y);
double fmaximum_mag(double x,double y);
float fmaximum_magf(float x,float y);
double fmaximum_mag_num(double x,double y);
float fmaximum_mag_numf(float x,float y);
double exp10(double x);
float exp10f(float x);
double exp10m1(double x);
float exp10m1f(float x);
double exp2m1(double x);
float exp2m1f(float x);
double logp1(double x);
float logp1f(float x);
double log2p1(double x);
float log2p1f(float x);
double log10p1(double x);
float log10p1f(float x);
double rsqrt(double x);
float rsqrtf(float x);
double nextup(double x);
float nextupf(float x);
double nextdown(double x);
float nextdownf(float x);

// C23 rounding directions and classification for the Win64 data model.
#define FP_INT_UPWARD 0
#define FP_INT_DOWNWARD 1
#define FP_INT_TOWARDZERO 2
#define FP_INT_TONEARESTFROMZERO 3
#define FP_INT_TONEAREST 4
#define FP_ILOGB0 (-2147483647-1)
#define FP_ILOGBNAN (-2147483647-1)
#define FP_LLOGB0 (-2147483647L-1L)
#define FP_LLOGBNAN (-2147483647L-1L)
#define iscanonical(x) ((void)(x),1)
#define issignaling(x) _Generic((x),float:__tge_signal32,default:__tge_signal64)(x)
static inline int __tge_signal32(float x){
 unsigned b=__wcc_bits32(x)&0x7fffffffU;
 return b>0x7f800000U&&b<0x7fc00000U;
}
static inline int __tge_signal64(double x){
 unsigned long long b=__wcc_bits64(x)&0x7fffffffffffffffULL;
 return b>0x7ff0000000000000ULL&&b<0x7ff8000000000000ULL;
}
static inline int __tge_eqsig(double x,double y){
 if(isunordered(x,y)){
  volatile double zero=0.0;
  volatile double invalid=zero/zero;
  (void)invalid;
  return 0;
 }
 return x==y;
}
#define iseqsig(x,y) __tge_eqsig((x),(y))
float nexttowardf(float,long double);
double sinpi(double x);
float sinpif(float x);
long double sinpil(long double x);
double cospi(double x);
float cospif(float x);
long double cospil(long double x);
double tanpi(double x);
float tanpif(float x);
long double tanpil(long double x);
double asinpi(double x);
float asinpif(float x);
long double asinpil(long double x);
double acospi(double x);
float acospif(float x);
long double acospil(long double x);
double atanpi(double x);
float atanpif(float x);
long double atanpil(long double x);
long llogb(double x);
long llogbf(float x);
long llogbl(long double x);
double atan2pi(double x,double y);
float atan2pif(float x,float y);
long double atan2pil(long double x,long double y);
double powr(double x,double y);
float powrf(float x,float y);
long double powrl(long double x,long double y);
double pown(double x,long long n);
float pownf(float x,long long n);
long double pownl(long double x,long long n);
double rootn(double x,long long n);
float rootnf(float x,long long n);
long double rootnl(long double x,long long n);
double compoundn(double x,long long n);
float compoundnf(float x,long long n);
long double compoundnl(long double x,long long n);
double fromfp(double x,int r,unsigned w);
float fromfpf(float x,int r,unsigned w);
long double fromfpl(long double x,int r,unsigned w);
double ufromfp(double x,int r,unsigned w);
float ufromfpf(float x,int r,unsigned w);
long double ufromfpl(long double x,int r,unsigned w);
double fromfpx(double x,int r,unsigned w);
float fromfpxf(float x,int r,unsigned w);
long double fromfpxl(long double x,int r,unsigned w);
double ufromfpx(double x,int r,unsigned w);
float ufromfpxf(float x,int r,unsigned w);
long double ufromfpxl(long double x,int r,unsigned w);
int totalorderf(const float*x,const float*y);
int totalordermagf(const float*x,const float*y);
int canonicalizef(float*out,const float*x);
float getpayloadf(const float*x);
int setpayloadf(float*out,float value);
int setpayloadsigf(float*out,float value);
int totalorder(const double*x,const double*y);
int totalordermag(const double*x,const double*y);
int canonicalize(double*out,const double*x);
double getpayload(const double*x);
int setpayload(double*out,double value);
int setpayloadsig(double*out,double value);
int totalorderl(const long double*x,const long double*y);
int totalordermagl(const long double*x,const long double*y);
int canonicalizel(long double*out,const long double*x);
long double getpayloadl(const long double*x);
int setpayloadl(long double*out,long double value);
int setpayloadsigl(long double*out,long double value);
double nexttoward(double,long double);
long double nexttowardl(long double,long double);
float fadd(double x,double y);
float faddl(long double x,long double y);
double daddl(long double x,long double y);
float fsub(double x,double y);
float fsubl(long double x,long double y);
double dsubl(long double x,long double y);
float fmul(double x,double y);
float fmull(long double x,long double y);
double dmull(long double x,long double y);
float fdiv(double x,double y);
float fdivl(long double x,long double y);
double ddivl(long double x,long double y);
float ffma(double x,double y,double z);
float ffmal(long double x,long double y,long double z);
double dfmal(long double x,long double y,long double z);
float fsqrt(double x);
float fsqrtl(long double x);
double dsqrtl(long double x);

// Win64 long double has its own C type and the binary64 representation.
long double fmodl(long double x,long double y);
long double atan2l(long double x,long double y);
long double powl(long double x,long double y);
long double nanl(const char* x);
long long llroundl(long double x);
long long llrintl(long double x);
long lroundl(long double x);
long lrintl(long double x);
int ilogbl(long double x);
long double cbrtl(long double x);
long double truncl(long double x);
long double roundl(long double x);
long double log2l(long double x);
long double exp2l(long double x);
long double fabsl(long double x);
long double ceill(long double x);
long double floorl(long double x);
long double sqrtl(long double x);
long double log10l(long double x);
long double logl(long double x);
long double expl(long double x);
long double tanhl(long double x);
long double coshl(long double x);
long double sinhl(long double x);
long double atanl(long double x);
long double acosl(long double x);
long double asinl(long double x);
long double tanl(long double x);
long double cosl(long double x);
long double sinl(long double x);
long double remquol(long double x,long double y,int* z);
long double scalblnl(long double x,long y);
long double scalbnl(long double x,int y);
long double modfl(long double x,long double* y);
long double ldexpl(long double x,int y);
long double frexpl(long double x,int* y);
long double fmal(long double x,long double y,long double z);
long double remainderl(long double x,long double y);
long double nextafterl(long double x,long double y);
long double hypotl(long double x,long double y);
long double fminl(long double x,long double y);
long double fmaxl(long double x,long double y);
long double fdiml(long double x,long double y);
long double copysignl(long double x,long double y);
long double tgammal(long double x);
long double rintl(long double x);
long double nearbyintl(long double x);
long double logbl(long double x);
long double log1pl(long double x);
long double lgammal(long double x);
long double expm1l(long double x);
long double erfcl(long double x);
long double erfl(long double x);
long double atanhl(long double x);
long double asinhl(long double x);
long double acoshl(long double x);
long double roundevenl(long double x);
long double fminimuml(long double x,long double y);
long double fminimum_numl(long double x,long double y);
long double fminimum_magl(long double x,long double y);
long double fminimum_mag_numl(long double x,long double y);
long double fmaximuml(long double x,long double y);
long double fmaximum_numl(long double x,long double y);
long double fmaximum_magl(long double x,long double y);
long double fmaximum_mag_numl(long double x,long double y);
long double exp10l(long double x);
long double exp10m1l(long double x);
long double exp2m1l(long double x);
long double logp1l(long double x);
long double log2p1l(long double x);
long double log10p1l(long double x);
long double rsqrtl(long double x);
long double nextupl(long double x);
long double nextdownl(long double x);
