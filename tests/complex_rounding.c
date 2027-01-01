#include <complex.h>
#include <math.h>
#include <fenv.h>
#pragma STDC FENV_ACCESS ON
static int flags(void){return fetestexcept(FE_ALL_EXCEPT);}
static int check(int mode){
 if(fesetround(mode))return 1;
 feclearexcept(FE_ALL_EXCEPT);
 double complex z=csqrt(CMPLX(3,-4));
 if(creal(z)!=2||cimag(z)!=-1||flags())return 2;
 if(cabs(CMPLX(3,4))!=5||flags())return 3;
 double r=cabs(CMPLX(1,0x1p-1074));
 if(r!=(mode==FE_UPWARD?0x1.0000000000001p0:1.0)||flags()!=FE_INEXACT)return 4;
 feclearexcept(FE_ALL_EXCEPT);
 z=csqrt(CMPLX(1,-0x1p-1074));
 if(creal(z)!=(mode==FE_UPWARD?0x1.0000000000001p0:1.0))return 5;
 if(!signbit(cimag(z))||cimag(z)!=(mode==FE_DOWNWARD?-0x1p-1074:-0.0))return 6;
 if(flags()!=(FE_INEXACT|FE_UNDERFLOW))return 7;
 feclearexcept(FE_ALL_EXCEPT);
 float complex f=csqrtf(CMPLXF(1,-0x1p-149f));
 if(crealf(f)!=(mode==FE_UPWARD?0x1.000002p0f:1.0f))return 8;
 if(!signbit(cimagf(f))||cimagf(f)!=(mode==FE_DOWNWARD?-0x1p-149f:-0.0f))return 9;
 if(flags()!=(FE_INEXACT|FE_UNDERFLOW))return 10;
 feclearexcept(FE_ALL_EXCEPT);
 z=cpow(CMPLX(0x1p511,0x1p511),CMPLX(2,0));
 if(creal(z)!=0||signbit(creal(z))!=(mode==FE_DOWNWARD)||cimag(z)!=0x1p1023||flags())return 11;
 f=cpowf(CMPLXF(3,4),CMPLXF(2,0));
 if(crealf(f)!=-7||cimagf(f)!=24||flags())return 12;
 feclearexcept(FE_ALL_EXCEPT);
 r=carg(CMPLX(-1,-0.0));
 if(r!=(mode==FE_DOWNWARD?-0x1.921fb54442d19p1:-0x1.921fb54442d18p1)||flags()!=FE_INEXACT)return 13;
 feclearexcept(FE_ALL_EXCEPT);
 r=cabs(CMPLX(0x1.fffffffffffffp1023,0x1.fffffffffffffp1023));
 if(!!isinf(r)!=(mode==FE_UPWARD||mode==FE_TONEAREST))return 14;
 if(flags()!=(FE_OVERFLOW|FE_INEXACT))return 15;
 return 0;
}
int main(void){
 int modes[]={FE_TONEAREST,FE_DOWNWARD,FE_UPWARD,FE_TOWARDZERO};
 for(int i=0;i<4;i++){
  int code=check(modes[i]);
  if(code)return i*50+code;
 }
 fesetround(FE_TONEAREST);
 if(cpow(CMPLX(-2,0),3)!=-8||cpow(CMPLX(0,-2),3)!=CMPLX(0,8))return 201;
 double a=creal(clog(CMPLX(0.6,0.8)));
 if(a<0x1.9999999999998p-56||a>0x1.999999999999cp-56)return 202;
 return 42;
}
