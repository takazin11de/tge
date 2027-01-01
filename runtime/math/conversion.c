#define __TGE_BUILD_CRT 1
#include <math.h>
#include <fenv.h>
#include <errno.h>

typedef unsigned long long Bits;
typedef union {double number;Bits bits;} Repr;

// Round by clearing fraction bits, so the ordinary conversions do not
// depend on the current rounding mode or cause a floating-point inexact.
static double convertInteger(double x,int rnd,unsigned width,int positive,int exact){
 Repr u;
 u.number=x;
 Bits sign=u.bits>>63;
 Bits mag=u.bits&0x7fffffffffffffffULL;
 int e=(int)(mag>>52)-1023;
 if(!width||e==1024){errno=EDOM;feraiseexcept(FE_INVALID);return NAN;}
 Bits result=mag;
 if(e<52&&mag){
  Bits step=0x3ff0000000000000ULL;
  Bits half=0x3fe0000000000000ULL;
  if(e<0)result=0;
  else{
   step=1ULL<<(52-e);
   half=step>>1;
   result=mag&~(step-1);
  }
  Bits rest=mag-result;
  int up=0;
  if(rnd==FP_INT_UPWARD)up=!sign;
  if(rnd==FP_INT_DOWNWARD)up=sign!=0;
  if(rnd==FP_INT_TONEARESTFROMZERO)up=rest>=half;
  if(rnd==FP_INT_TONEAREST)up=rest>half||(rest==half&&(result&step)!=0);
  if(rest&&up)result+=step;
 }
 unsigned power=positive?width:width-1;
 int bad=positive&&sign&&result;
 if(power<=1023){
  Bits bound=((Bits)power+1023)<<52;
  if(result>bound||(result==bound&&(positive||!sign)))bad=1;
 }
 if(bad){errno=EDOM;feraiseexcept(FE_INVALID);return NAN;}
 if(exact&&result!=mag)feraiseexcept(FE_INEXACT);
 u.bits=(sign<<63)|result;
 return u.number;
}
double fromfp(double x,int rnd,unsigned width){return convertInteger(x,rnd,width,0,0);}
double ufromfp(double x,int rnd,unsigned width){return convertInteger(x,rnd,width,1,0);}
double fromfpx(double x,int rnd,unsigned width){return convertInteger(x,rnd,width,0,1);}
double ufromfpx(double x,int rnd,unsigned width){return convertInteger(x,rnd,width,1,1);}
float fromfpf(float x,int r,unsigned w){return (float)fromfp(x,r,w);}
long double fromfpl(long double x,int r,unsigned w){return (long double)fromfp(x,r,w);}
float ufromfpf(float x,int r,unsigned w){return (float)ufromfp(x,r,w);}
long double ufromfpl(long double x,int r,unsigned w){return (long double)ufromfp(x,r,w);}
float fromfpxf(float x,int r,unsigned w){return (float)fromfpx(x,r,w);}
long double fromfpxl(long double x,int r,unsigned w){return (long double)fromfpx(x,r,w);}
float ufromfpxf(float x,int r,unsigned w){return (float)ufromfpx(x,r,w);}
long double ufromfpxl(long double x,int r,unsigned w){return (long double)ufromfpx(x,r,w);}
