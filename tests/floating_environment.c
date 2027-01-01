#include <math.h>
#include <fenv.h>
#pragma STDC FENV_ACCESS ON
static unsigned raw(float x){union {float f;unsigned u;}v;v.f=x;return v.u;}
static int flags(void){return fetestexcept(FE_ALL_EXCEPT);}
int main(void){
 fenv_t old,saved;
 femode_t mode;
 fexcept_t except;
 if(fegetenv(&old)||fesetenv(FE_DFL_ENV)||fegetround()!=FE_TONEAREST)return 1;
 if(fesetround(123)==0||fegetround()!=FE_TONEAREST)return 2;
 feclearexcept(FE_ALL_EXCEPT);
 (void)(1.0/0.0);
 if(flags()!=FE_DIVBYZERO)return 3;
 (void)(0.0/0.0);
 if(flags()!=(FE_DIVBYZERO|FE_INVALID))return 4;
 if(fegetexceptflag(&except,FE_ALL_EXCEPT)||fetestexceptflag(&except,FE_INVALID)!=FE_INVALID)return 5;
 if(feholdexcept(&saved)||flags())return 6;
 if(fesetround(FE_UPWARD)||fegetmode(&mode))return 7;
 if(1.0+0x1p-53!=0x1.0000000000001p0||flags()!=FE_INEXACT)return 8;
 if(feupdateenv(&saved)||flags()!=(FE_INEXACT|FE_INVALID|FE_DIVBYZERO)||fegetround()!=FE_TONEAREST)return 9;
 if(fesetmode(&mode)||fegetround()!=FE_UPWARD)return 10;
 if(raw((float)(1.0+0x1p-24))!=0x3f800001U)return 11;
 if(fesetmode(FE_DFL_MODE)||fesetexceptflag(&except,FE_ALL_EXCEPT)||flags()!=(FE_DIVBYZERO|FE_INVALID))return 12;
 feclearexcept(FE_ALL_EXCEPT);
 // Each value is just across a binary32 midpoint, even when an
 // intermediate binary64 operation would land exactly on the midpoint.
 if(raw(fadd(1.0,0x1.0000000000001p-24))!=0x3f800001U)return 13;
 if(raw(fsub(1.0,-0x1.0000000000001p-24))!=0x3f800001U)return 14;
 if(raw(fmul(0x1.0000010000001p0,0x1.fffffffffffffp-1))!=0x3f800001U)return 15;
 if(raw(fdiv(0x1.0000030000001p0,0x1.0000000000001p0))!=0x3f800001U)return 16;
 if(raw(ffma(1.0,0x1.000001p0,0x1p-100))!=0x3f800001U)return 17;
 if(raw(fsqrt(0x1.000006000008fp0))!=0x3f800001U)return 18;
 if(flags()!=FE_INEXACT)return 19;
 feclearexcept(FE_ALL_EXCEPT);
 if(raw(fmul(0x1p-100,0x1p-49))!=1||flags())return 20;
 if(raw(fmul(0x1p-100,0x1p-50))!=0||flags()!=(FE_UNDERFLOW|FE_INEXACT))return 21;
 feclearexcept(FE_ALL_EXCEPT);
 if(!isinf(fmul(0x1p100,0x1p100))||flags()!=(FE_OVERFLOW|FE_INEXACT))return 22;
 feclearexcept(FE_ALL_EXCEPT);
 if(!isnan(fsqrt(-1.0))||flags()!=FE_INVALID)return 23;
 if(!isinf(fdiv(1.0,0.0))||flags()!=(FE_INVALID|FE_DIVBYZERO))return 24;
 if(fesetround(FE_DOWNWARD)||raw(fadd(1.0,-1.0))!=0x80000000U)return 25;
 if(raw(fdiv(-1.0,3.0))!=0xbeaaaaabU)return 26;
 if(fesetround(FE_TOWARDZERO)||raw(fdiv(-1.0,3.0))!=0xbeaaaaaaU)return 27;
 if(fesetround(FE_UPWARD)||raw(fmul(0x1p-100,0x1p-50))!=1)return 28;
 if(fesetenv(FE_DFL_ENV))return 29;
 if(dfmal(0x1.0000000000001p0L,0x1.ffffffffffffep-1L,-1.0L)!=-0x1p-104)return 30;
 volatile double qnan=NAN;
 feclearexcept(FE_ALL_EXCEPT);
 if(qnan==1.0||flags())return 32;
 if(qnan<1.0||flags()!=FE_INVALID)return 33;
 feclearexcept(FE_ALL_EXCEPT);
 volatile double high=0x1p63;
 if((unsigned long long)high!=0x8000000000000000ULL||flags())return 34;
 if(fesetenv(&old))return 31;
 return 42;
}
