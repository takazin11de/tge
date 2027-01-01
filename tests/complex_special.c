#include <math.h>
#include <complex.h>
#include <fenv.h>
#pragma STDC FENV_ACCESS ON
static int flags(void){return fetestexcept(FE_INVALID|FE_DIVBYZERO|FE_OVERFLOW|FE_UNDERFLOW);}
int main(void){
 volatile double inf=INFINITY,nan=NAN,neg=-0.0;
 feclearexcept(FE_ALL_EXCEPT);
 double complex z=clog(CMPLX(neg,neg));
 if(flags()!=FE_DIVBYZERO||!isinf(creal(z))||creal(z)>0||cimag(z)>-3.14)return 1;
 z=cexp(CMPLX(1,inf));
 if(flags()!=(FE_DIVBYZERO|FE_INVALID)||!isnan(creal(z))||!isnan(cimag(z)))return 2;
 feclearexcept(FE_ALL_EXCEPT);
 z=cexp(CMPLX(-inf,inf));
 if(flags()||z!=0)return 3;
 z=csqrt(CMPLX(-inf,neg));
 if(flags()||creal(z)!=0||signbit(creal(z))||cimag(z)!=-inf)return 4;
 z=cproj(CMPLX(inf,neg));
 if(flags()||creal(z)!=inf||!signbit(cimag(z))||cimag(z)!=0)return 5;
 z=ctanh(CMPLX(-inf,nan));
 if(flags()||creal(z)!=-1||cimag(z)!=0)return 6;
 z=csinh(CMPLX(neg,inf));
 if(flags()!=FE_INVALID||!isnan(cimag(z))||creal(z)!=0)return 7;
 feclearexcept(FE_ALL_EXCEPT);
 z=catanh(CMPLX(-1,neg));
 if(flags()!=FE_DIVBYZERO||creal(z)!=-inf||!signbit(cimag(z)))return 8;
 feclearexcept(FE_ALL_EXCEPT);
 z=cacos(CMPLX(inf,inf));
 if(flags()||creal(z)<0.78||creal(z)>0.79||cimag(z)!=-inf)return 9;
 z=csqrt(CMPLX(nan,inf));
 if(flags()||creal(z)!=inf||cimag(z)!=inf)return 10;
 z=ctanh(CMPLX(neg,inf));
 if(flags()!=FE_INVALID||!signbit(creal(z))||!isnan(cimag(z)))return 11;
 feclearexcept(FE_ALL_EXCEPT);
 union {unsigned long long bits;double d;} u;
 u.bits=0x7ff0000000000001ULL;
 z=cexp(CMPLX(u.d,neg));
 if(flags()!=FE_INVALID||!isnan(creal(z))||!signbit(cimag(z)))return 12;
 feclearexcept(FE_ALL_EXCEPT);
 float complex f=clogf(CMPLXF(0,0));
 if(flags()!=FE_DIVBYZERO||!isinf(crealf(f)))return 13;
 feclearexcept(FE_ALL_EXCEPT);
 long double complex l=csqrtl(CMPLXL(-4,neg));
 if(flags()||cimagl(l)!=-2)return 14;
 int saved=fegetround();
 if(fesetround(FE_DOWNWARD))return 15;
 feclearexcept(FE_ALL_EXCEPT);
 z=cexp(CMPLX(1000.0,neg));
 if(fetestexcept(FE_ALL_EXCEPT)!=(FE_OVERFLOW|FE_INEXACT)||!isfinite(creal(z))||!signbit(cimag(z)))return 16;
 if(fesetround(FE_UPWARD))return 17;
 feclearexcept(FE_ALL_EXCEPT);
 z=cexp(CMPLX(-1000.0,neg));
 if(fetestexcept(FE_ALL_EXCEPT)!=(FE_UNDERFLOW|FE_INEXACT)||creal(z)!=0x1p-1074||!signbit(cimag(z)))return 18;
 if(fesetround(saved))return 19;
 feclearexcept(FE_ALL_EXCEPT);
 z=cexp(CMPLX(710.0,1e-300));
 if(!isinf(creal(z))||!isfinite(cimag(z))||cimag(z)<1e8)return 20;
 return 42;
}
