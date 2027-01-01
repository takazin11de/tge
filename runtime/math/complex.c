#define __TGE_BUILD_CRT 1
#include <math.h>
#include <complex.h>
#include <fenv.h>
#pragma STDC FENV_ACCESS ON

// Classify without comparing an sNaN. Quiet only computational inputs.
static double quietInput(double x){
 union {double d; unsigned long long u;} v;
 v.d=x;
 if((v.u&0x7ff8000000000000ULL)==0x7ff0000000000000ULL &&
     (v.u&0x0007ffffffffffffULL)){
  feraiseexcept(FE_INVALID);v.u|=0x0008000000000000ULL;
 }
 return v.d;
}
static double complex nanPair(void){return CMPLX(NAN,NAN);}
static double signedProduct(double mag,double a,double b){
 return copysign(mag,signbit(a)==signbit(b)?1.0:-1.0);
}
static const double halfPi=1.57079632679489661923;
static const double pi=3.14159265358979323846;
// The nearest binary64 values for pi and pi/2 lie below the exact
// magnitudes. Add a signed residual under the caller's rounding mode.
static double axisAngle(double magnitude,double sign){
 volatile double remainder=magnitude==pi?0x1.1a62633145c07p-53:0x1.1a62633145c07p-54;
 return copysign(magnitude,sign)+copysign(remainder,sign);
}


double __tge_cx_exact(double,double,int,int);
double creal(double complex z){return __tge_real(z);}
double cimag(double complex z){return __tge_imag(z);}
double cabs(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isinf(x)||isinf(y))return INFINITY;
 if(isnan(x)||isnan(y))return NAN;
 if(x==0)return fabs(y);
 if(y==0)return fabs(x);
 return __tge_cx_exact(x,y,0,52);
}
double carg(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isnan(x)||isnan(y))return NAN;
 if(y==0)return signbit(x)?axisAngle(pi,y):y;
 if(x==0)return axisAngle(halfPi,y);
 return atan2(y,x);
}
double complex conj(double complex z){return CMPLX(creal(z),-cimag(z));}
double complex cproj(double complex z){
 double x=creal(z),y=cimag(z);
 if(isinf(x)||isinf(y))return CMPLX(INFINITY,copysign(0.0,y));
 return z;
}
double complex csqrt(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isinf(y))return CMPLX(INFINITY,y);
 if(isinf(x)){
  if(x>0)return CMPLX(x,isnan(y)?y:copysign(0.0,y));
  return CMPLX(isnan(y)?y:0.0,copysign(INFINITY,y));
 }
 if(isnan(x)||isnan(y))return nanPair();
 return CMPLX(__tge_cx_exact(x,y,1,52),__tge_cx_exact(x,y,2,52));
}
static double realExponential(double x){
 // Hardware rounding selects infinity versus DBL_MAX, or zero versus
 // the smallest subnormal. The multiply also raises both sticky flags.
 if(isfinite(x)&&x>710.0){
  volatile double huge=0x1p1023;
  return huge*huge;
 }
 if(isfinite(x)&&x< -746.0){
  volatile double tiny=0x1p-1022;
  return tiny*tiny;
 }
 return exp(x);
}
// Keep the exponential finite until each component has been scaled.
// 512*log(2) split into high and low parts.
static double expComponent(double x,double factor,int half){
 if(factor==0)return factor;
 int k=0;
 while(x>350&&k<2048){
  x=(x-354.89135634899139404)-9.770060437865409e-08;
  k+=512;
 }
 return scalbn(exp(x)*factor,k-half);
}
double complex cexp(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isfinite(y)&&y==0)return CMPLX(isnan(x)?x:realExponential(x),y);
 if(!isfinite(y)){
  if(isinf(x)&&signbit(x))return CMPLX(0.0,copysign(0.0,y));
  if(isinf(y)&&!isnan(x))feraiseexcept(FE_INVALID);
  if(isinf(x))return CMPLX(INFINITY,NAN);
  return nanPair();
 }
 if(isnan(x))return nanPair();
 if(isinf(x)){
  double m=signbit(x)?0.0:INFINITY;
  return CMPLX(copysign(m,cos(y)),copysign(m,sin(y)));
 }
 if(x>700)return CMPLX(expComponent(x,cos(y),0),expComponent(x,sin(y),0));
 double r=realExponential(x);
 return CMPLX(r*cos(y),r*sin(y));
}
double complex clog(double complex z){
 double a=fabs(quietInput(creal(z))),b=fabs(quietInput(cimag(z)));
 if(isinf(a)||isinf(b))return CMPLX(INFINITY,carg(z));
 if(isnan(a)||isnan(b))return nanPair();
 double m=fmax(a,b);
 if(m==0){feraiseexcept(FE_DIVBYZERO);return CMPLX(-INFINITY,carg(z));}
 if(fmin(a,b)==0)return CMPLX(log(m),carg(z));
 if(m>=0.6875&&m<=1.125){
  if(m==1&&fmin(a,b)<0x1p-500){
   double t=fmin(a,b);
   return CMPLX((0.5*t)*t,carg(z));
  }
  return CMPLX(0.5*log1p(__tge_cx_exact(a,b,5,52)),carg(z));
 }
 if(m!=1&&m>1e-280&&fmin(a,b)<m*1e-18)return CMPLX(log(m),carg(z));
 double q=fmin(a,b)/m;
 return CMPLX(log(m)+0.5*log1p(q*q),carg(z));
}
double complex cpow(double complex z,double complex w){
 double a=quietInput(creal(z)),b=quietInput(cimag(z));
 double c=quietInput(creal(w)),d=quietInput(cimag(w));
 if(c==0&&d==0)return CMPLX(1,0);
 if(c==1&&d==0)return CMPLX(a,b);
 if(c==0.5&&d==0)return csqrt(z);
 if(c==2&&d==0&&isfinite(a)&&isfinite(b))
  return CMPLX(__tge_cx_exact(a,b,3,52),__tge_cx_exact(a,b,4,52));
 if(a==0&&b==0&&d==0&&!isnan(c)){
  if(c<0)feraiseexcept(FE_DIVBYZERO);
  return CMPLX(c<0?INFINITY:0.0,signedProduct(0.0,b,c));
 }
 if(isnan(a)||isnan(b)||isnan(c)||isnan(d))return nanPair();
 // Reduce integer exponents on the axes before taking logarithms.
 // Exact multiples of pi/2 must not acquire a spurious second component.
 if(d==0&&isfinite(c)&&trunc(c)==c&&(a==0||b==0)){
  int q=(int)fmod(c,4.0);
  if(q<0)q+=4;
  if(b==0){
   double r=pow(a,c);
   double zero=signedProduct(0.0,b,c);
   if(signbit(a)&&!(q&1))zero=-zero;
   return CMPLX(r,zero);
  }
  if(signbit(b))q=(4-q)&3;
  double r=pow(fabs(b),c);
  if(q==0)return CMPLX(r,0.0);
  if(q==1)return CMPLX(0.0,r);
  if(q==2)return CMPLX(-r,0.0);
  return CMPLX(0.0,-r);
 }
 if(d==0&&b==0&&a>=0)return CMPLX(pow(a,c),signedProduct(0.0,b,c));
 if(d==0&&isfinite(c))return cexp(c*clog(z));
 return cexp(w*clog(z));
}
double complex csinh(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(!isfinite(y)){
  if(isinf(y)&&!isnan(x))feraiseexcept(FE_INVALID);
  if(isinf(x)||(!isnan(x)&&x==0))return CMPLX(x,NAN);
  return nanPair();
 }
 if(y==0)return CMPLX(isnan(x)?x:sinh(x),y);
 if(isnan(x))return nanPair();
 if(isinf(x))return CMPLX(signedProduct(INFINITY,x,cos(y)),copysign(INFINITY,sin(y)));
 if(fabs(x)>700)return CMPLX(expComponent(fabs(x),copysign(1.0,x)*cos(y),1),
                              expComponent(fabs(x),sin(y),1));
 return CMPLX(sinh(x)*cos(y),cosh(x)*sin(y));
}
double complex ccosh(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(!isfinite(y)){
  if(isinf(y)&&!isnan(x))feraiseexcept(FE_INVALID);
  if(isinf(x))return CMPLX(INFINITY,NAN);
  if(!isnan(x)&&x==0)return CMPLX(NAN,0.0);
  return nanPair();
 }
 if(y==0)return CMPLX(isnan(x)?x:cosh(x),signedProduct(0.0,x,y));
 if(isnan(x))return nanPair();
 if(isinf(x))return CMPLX(copysign(INFINITY,cos(y)),signedProduct(INFINITY,x,sin(y)));
 if(fabs(x)>700)return CMPLX(expComponent(fabs(x),cos(y),1),
                              expComponent(fabs(x),copysign(1.0,x)*sin(y),1));
 return CMPLX(cosh(x)*cos(y),sinh(x)*sin(y));
}
double complex ctanh(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isinf(x)){
  double im=isfinite(y)?signedProduct(0.0,sin(y),cos(y)):copysign(0.0,y);
  return CMPLX(copysign(1.0,x),im);
 }
 if(!isfinite(y)){
  if(isinf(y)&&!isnan(x))feraiseexcept(FE_INVALID);
  if(!isnan(x)&&x==0)return CMPLX(x,NAN);
  return nanPair();
 }
 if(y==0)return CMPLX(isnan(x)?x:tanh(x),y);
 if(isnan(x))return nanPair();
 if(x==0)return CMPLX(x,tan(y));
 if(fabs(x)>350){
  double f=4*sin(y)*cos(y);
  double tail=exp(-fmin(fabs(x),800.0));
  return CMPLX(copysign(1.0,x),(tail*f)*tail);
 }
 double a=sinh(x),b=cos(y),d=a*a+b*b;
 return CMPLX(a*cosh(x)/d,sin(y)*b/d);
}
static double complex rotate(double complex z){return CMPLX(-cimag(z),creal(z));}
double complex csin(double complex z){return -rotate(csinh(rotate(z)));}
double complex ccos(double complex z){return ccosh(rotate(z));}
double complex ctan(double complex z){return -rotate(ctanh(rotate(z)));}

// Factor 1-z*z before taking square roots. Recover the imaginary
// part with asinh to avoid subtracting nearly equal norms near [-1,1].
static double complex inverseTrig(double complex z,int cosine){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isinf(x)||isinf(y)){
  double angle;
  if(isnan(x)||isnan(y))angle=NAN;
  else if(isinf(x)&&isinf(y))angle=signbit(x)?2.35619449019234492885:0.78539816339744830962;
  else if(isinf(y))angle=halfPi;
  else angle=signbit(x)?pi:0.0;
  if(cosine)return CMPLX(angle,-copysign(INFINITY,y));
  if(!isnan(angle))angle=isinf(x)?copysign(isinf(y)?0.78539816339744830962:halfPi,x):copysign(0.0,x);
  return CMPLX(angle,copysign(INFINITY,y));
 }
 if(isnan(x))return nanPair();
 if(isnan(y)){
  if(x==0)return CMPLX(cosine?halfPi:x,NAN);
  return nanPair();
 }
 if(y==0&&fabs(x)<=1)return CMPLX(cosine?acos(x):asin(x),cosine?-y:y);
 if(x==0)return CMPLX(cosine?halfPi:x,cosine?-asinh(y):asinh(y));
 double complex a=csqrt(CMPLX(1-x,-y)),b=csqrt(CMPLX(1+x,y));
 double u=creal(a)*creal(b)-cimag(a)*cimag(b);
 double v=asinh(creal(a)*cimag(b)-cimag(a)*creal(b));
 if(cosine)return CMPLX(atan2(u,x),-v);
 return CMPLX(atan2(x,u),v);
}
double complex casin(double complex z){return inverseTrig(z,0);}
double complex cacos(double complex z){return inverseTrig(z,1);}
double complex cacosh(double complex z){
 double complex w=cacos(z);
 return CMPLX(fabs(cimag(w)),copysign(creal(w),cimag(z)));
}
double complex casinh(double complex z){return -rotate(casin(rotate(z)));}
double complex catanh(double complex z){
 double x=quietInput(creal(z)),y=quietInput(cimag(z));
 if(isinf(y)||isinf(x))return CMPLX(copysign(0.0,x),isnan(y)?NAN:axisAngle(halfPi,y));
 if(isnan(x))return nanPair();
 if(isnan(y)){
  if(x==0)return CMPLX(x,NAN);
  return nanPair();
 }
 if(x==0)return CMPLX(x,atan(y));
 if(y==0){
  if(fabs(x)==1){feraiseexcept(FE_DIVBYZERO);return CMPLX(copysign(INFINITY,x),y);}
  if(fabs(x)<1)return CMPLX(atanh(x),y);
  return CMPLX(atanh(1/x),axisAngle(halfPi,y));
 }
 if(fabs(x)>1e150||fabs(y)>1e150){
  double m=fmax(fabs(x),fabs(y)),u=x/m,v=y/m;
  return CMPLX((u/(u*u+v*v))/m,axisAngle(halfPi,y));
 }
 double a;
 if(fabs(x)<0.5)a=0.25*log1p(4*x/((1-x)*(1-x)+y*y));
 else a=0.5*(log(hypot(1+x,y))-log(hypot(1-x,y)));
 return CMPLX(a,0.5*atan2(2*y,(1-x)*(1+x)-y*y));
}
double complex catan(double complex z){return -rotate(catanh(rotate(z)));}
// Precision variants use the binary64 kernels on Win64.
float crealf(float complex z){return __tge_real(z);}
float cimagf(float complex z){return __tge_imag(z);}
float cabsf(float complex z){
 float x=crealf(z),y=cimagf(z);
 if(!isfinite(x)||!isfinite(y))return cabs(z);
 return __tge_cx_exact(x,y,0,23);
}
float cargf(float complex z){return carg(z);}
float complex conjf(float complex z){return CMPLXF(__tge_real(z),-__tge_imag(z));}
float complex cprojf(float complex z){return cproj(z);}
float complex cexpf(float complex z){return cexp(z);}
float complex clogf(float complex z){return clog(z);}
float complex cpowf(float complex z, float complex w){
 float x=crealf(z),y=cimagf(z);
 if(cimagf(w)==0&&crealf(w)==0.5f)return csqrtf(z);
 if(cimagf(w)==0&&crealf(w)==2&&isfinite(x)&&isfinite(y))
  return CMPLXF(__tge_cx_exact(x,y,3,23),__tge_cx_exact(x,y,4,23));
 return cpow(z,w);
}
float complex csqrtf(float complex z){
 float x=crealf(z),y=cimagf(z);
 if(!isfinite(x)||!isfinite(y))return csqrt(z);
 return CMPLXF(__tge_cx_exact(x,y,1,23),__tge_cx_exact(x,y,2,23));
}
float complex csinf(float complex z){return csin(z);}
float complex ccosf(float complex z){return ccos(z);}
float complex ctanf(float complex z){return ctan(z);}
float complex csinhf(float complex z){return csinh(z);}
float complex ccoshf(float complex z){return ccosh(z);}
float complex ctanhf(float complex z){return ctanh(z);}
float complex casinf(float complex z){return casin(z);}
float complex cacosf(float complex z){return cacos(z);}
float complex catanf(float complex z){return catan(z);}
float complex casinhf(float complex z){return casinh(z);}
float complex cacoshf(float complex z){return cacosh(z);}
float complex catanhf(float complex z){return catanh(z);}
long double creall(long double complex z){return __tge_real(z);}
long double cimagl(long double complex z){return __tge_imag(z);}
long double cabsl(long double complex z){return cabs(z);}
long double cargl(long double complex z){return carg(z);}
long double complex conjl(long double complex z){return CMPLXL(__tge_real(z),-__tge_imag(z));}
long double complex cprojl(long double complex z){return cproj(z);}
long double complex cexpl(long double complex z){return cexp(z);}
long double complex clogl(long double complex z){return clog(z);}
long double complex cpowl(long double complex z, long double complex w){return cpow(z,w);}
long double complex csqrtl(long double complex z){return csqrt(z);}
long double complex csinl(long double complex z){return csin(z);}
long double complex ccosl(long double complex z){return ccos(z);}
long double complex ctanl(long double complex z){return ctan(z);}
long double complex csinhl(long double complex z){return csinh(z);}
long double complex ccoshl(long double complex z){return ccosh(z);}
long double complex ctanhl(long double complex z){return ctanh(z);}
long double complex casinl(long double complex z){return casin(z);}
long double complex cacosl(long double complex z){return cacos(z);}
long double complex catanl(long double complex z){return catan(z);}
long double complex casinhl(long double complex z){return casinh(z);}
long double complex cacoshl(long double complex z){return cacosh(z);}
long double complex catanhl(long double complex z){return catanh(z);}
