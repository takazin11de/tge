#define __TGE_BUILD_CRT 1
#include <math.h>
#include <fenv.h>
#include <errno.h>

static double invalidMath(void){errno=EDOM;feraiseexcept(FE_INVALID);return NAN;}
static double poleMath(double sign){errno=ERANGE;feraiseexcept(FE_DIVBYZERO);return copysign(INFINITY,sign);}
static double piTimes(double x){return x*3.14159265358979323846;}

// Reduce in half-turns before multiplying by pi. Reflect the final
// quadrant to keep the argument of the UCRT kernel within pi/4.
double sinpi(double x){
 if(isnan(x))return x;
 if(isinf(x))return invalidMath();
 double r=fmod(fabs(x),2.0);
 if(r==0.0||r==1.0)return copysign(0.0,x);
 int neg=(x<0.0)!=(r>1.0);
 if(r>1.0)r-=1.0;
 if(r>0.5)r=1.0-r;
 double v=r>0.25?cos(piTimes(0.5-r)):sin(piTimes(r));
 return neg?-v:v;
}
double cospi(double x){
 if(isnan(x))return x;
 if(isinf(x))return invalidMath();
 double r=fmod(fabs(x),2.0);
 if(r>1.0)r=2.0-r;
 if(r==0.5)return 0.0;
 int neg=r>0.5;
 if(neg)r=1.0-r;
 double v=r>0.25?sin(piTimes(0.5-r)):cos(piTimes(r));
 return neg?-v:v;
}
double tanpi(double x){
 if(isnan(x))return x;
 if(isinf(x))return invalidMath();
 double r=fmod(fabs(x),2.0);
 if(r==0.0||r==1.0)return copysign(0.0,r==1.0?-x:x);
 if(r==0.5||r==1.5)return poleMath(r==1.5?-x:x);
 if(r>1.0)r-=1.0;
 int neg=(x<0.0)!=(r>0.5);
 if(r>0.5)r=1.0-r;
 double v=1.0;
 if(r<0.25)v=tan(piTimes(r));
 if(r>0.25)v=1.0/tan(piTimes(0.5-r));
 return neg?-v:v;
}
double asinpi(double x){return asin(x)/3.14159265358979323846;}
double acospi(double x){return acos(x)/3.14159265358979323846;}
double atanpi(double x){return atan(x)/3.14159265358979323846;}
double atan2pi(double y,double x){return atan2(y,x)/3.14159265358979323846;}

double pown(double x,long long n){
 if(!n)return 1.0;
 if(isnan(x))return x;
 if(x==0.0||isinf(x)){
  double v=x==0.0?0.0:INFINITY;
  if(n<0)v=x==0.0?poleMath(1.0):0.0;
  return (n&1)?copysign(v,x):v;
 }
 // Preserve exponent parity beyond 2^53, including LLONG_MIN.
 unsigned long long k=(unsigned long long)n;
 if(n<0){k=0ULL-k;x=1.0/x;}
 double y=1.0;
 while(k){
  if(k&1)y*=x;
  k>>=1;
  if(k)x*=x;
 }
 if(!isfinite(y)||y==0.0)errno=ERANGE;
 return y;
}
double rootn(double x,long long n){
 if(!n)return invalidMath();
 if(isnan(x))return x;
 if(x<0.0&&!(n&1))return invalidMath();
 if(x==0.0){
  double z=(n&1)?x:0.0;
  if(n<0)return poleMath(z);
  return z;
 }
 double a=fabs(x);
 double v;
 if(n==1||n==-1)v=a;
 else if(n==2||n==-2)v=sqrt(a);
 else if(n==3||n==-3)v=cbrt(a);
 else v=pow(a,1.0/fabs((double)n));
 if(n<0)v=1.0/v;
 return copysign(v,x);
}
double compoundn(double x,long long n){
 if(x< -1.0)return invalidMath();
 if(!n||x==0.0)return 1.0;
 if(x== -1.0)return n<0?poleMath(1.0):0.0;
 if(n==1)return 1.0+x;
 // Avoid dropping a small increment in 1+x.
 if(fabs(x)<0.5)return exp((double)n*log1p(x));
 return pown(1.0+x,n);
}
double powr(double x,double y){
 if(isnan(x)||isnan(y))return x+y;
 if(x<0.0||(y==0.0&&(x==0.0||isinf(x)))||(x==1.0&&isinf(y)))return invalidMath();
 if(x==0.0&&y<0.0)return poleMath(1.0);
 return pow(fabs(x),y);
}
long llogb(double x){
 if(x==0.0)return FP_LLOGB0;
 if(isnan(x))return FP_LLOGBNAN;
 if(isinf(x))return 2147483647L;
 return ilogb(x);
}
float nexttowardf(float x,long double y){
 if(isnan(x)||isnan(y))return (float)(x+y);
 if(x==y)return (float)y;
 return nextafterf(x,x<y?INFINITY:-INFINITY);
}
float sinpif(float x){return (float)sinpi(x);}
long double sinpil(long double x){return (long double)sinpi(x);}
float cospif(float x){return (float)cospi(x);}
long double cospil(long double x){return (long double)cospi(x);}
float tanpif(float x){return (float)tanpi(x);}
long double tanpil(long double x){return (long double)tanpi(x);}
float asinpif(float x){return (float)asinpi(x);}
long double asinpil(long double x){return (long double)asinpi(x);}
float acospif(float x){return (float)acospi(x);}
long double acospil(long double x){return (long double)acospi(x);}
float atanpif(float x){return (float)atanpi(x);}
long double atanpil(long double x){return (long double)atanpi(x);}
long llogbf(float x){return (long)llogb(x);}
long llogbl(long double x){return (long)llogb(x);}
float atan2pif(float x,float y){return (float)atan2pi(x,y);}
long double atan2pil(long double x,long double y){return (long double)atan2pi(x,y);}
float powrf(float x,float y){return (float)powr(x,y);}
long double powrl(long double x,long double y){return (long double)powr(x,y);}
float pownf(float x,long long n){return (float)pown(x,n);}
long double pownl(long double x,long long n){return (long double)pown(x,n);}
float rootnf(float x,long long n){return (float)rootn(x,n);}
long double rootnl(long double x,long long n){return (long double)rootn(x,n);}
float compoundnf(float x,long long n){return (float)compoundn(x,n);}
long double compoundnl(long double x,long long n){return (long double)compoundn(x,n);}
double nexttoward(double x,long double y){return nextafter(x,(double)y);}
long double nexttowardl(long double x,long double y){return (long double)nextafter((double)x,(double)y);}
