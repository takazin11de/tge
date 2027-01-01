#define __TGE_BUILD_CRT 1
#include <math.h>

// Win64 uses binary64 for both double and long double.
double roundeven(double x){
 if(!isfinite(x)||fabs(x)>=4503599627370496.0)return x;
 double a=trunc(x);
 double r=fabs(x-a);
 if(r>0.5||(r==0.5&&fmod(a,2.0)!=0.0))return a+copysign(1.0,x);
 return copysign(fabs(a),x);
}
float roundevenf(float x){return (float)roundeven(x);}
static inline double __tge_extreme(double x,double y,int upper,int mag,int numeric){
 if(isnan(x))return numeric?y:x;
 if(isnan(y))return numeric?x:y;
 if(mag&&fabs(x)!=fabs(y))return (fabs(x)>fabs(y))==upper?x:y;
 if(x==y)return signbit(x)==upper?y:x;
 return (x>y)==upper?x:y;
}
double fminimum(double x,double y){return __tge_extreme(x,y,0,0,0);}
float fminimumf(float x,float y){return (float)fminimum(x,y);}
double fminimum_num(double x,double y){return __tge_extreme(x,y,0,0,1);}
float fminimum_numf(float x,float y){return (float)fminimum_num(x,y);}
double fminimum_mag(double x,double y){return __tge_extreme(x,y,0,1,0);}
float fminimum_magf(float x,float y){return (float)fminimum_mag(x,y);}
double fminimum_mag_num(double x,double y){return __tge_extreme(x,y,0,1,1);}
float fminimum_mag_numf(float x,float y){return (float)fminimum_mag_num(x,y);}
double fmaximum(double x,double y){return __tge_extreme(x,y,1,0,0);}
float fmaximumf(float x,float y){return (float)fmaximum(x,y);}
double fmaximum_num(double x,double y){return __tge_extreme(x,y,1,0,1);}
float fmaximum_numf(float x,float y){return (float)fmaximum_num(x,y);}
double fmaximum_mag(double x,double y){return __tge_extreme(x,y,1,1,0);}
float fmaximum_magf(float x,float y){return (float)fmaximum_mag(x,y);}
double fmaximum_mag_num(double x,double y){return __tge_extreme(x,y,1,1,1);}
float fmaximum_mag_numf(float x,float y){return (float)fmaximum_mag_num(x,y);}
double exp10(double x){return pow(10.0,x);}
float exp10f(float x){return (float)exp10(x);}
double exp10m1(double x){return fabs(x)<0.5?expm1(x*2.302585092994045684):pow(10.0,x)-1.0;}
float exp10m1f(float x){return (float)exp10m1(x);}
double exp2m1(double x){return fabs(x)<0.5?expm1(x*0.693147180559945309):exp2(x)-1.0;}
float exp2m1f(float x){return (float)exp2m1(x);}
double logp1(double x){return log1p(x);}
float logp1f(float x){return (float)logp1(x);}
double log2p1(double x){return log1p(x)*1.442695040888963407;}
float log2p1f(float x){return (float)log2p1(x);}
double log10p1(double x){return log1p(x)*0.434294481903251828;}
float log10p1f(float x){return (float)log10p1(x);}
double rsqrt(double x){return 1.0/sqrt(x);}
float rsqrtf(float x){return (float)rsqrt(x);}
double nextup(double x){return nextafter(x,INFINITY);}
float nextupf(float x){return nextafterf(x,INFINITY);}
double nextdown(double x){return nextafter(x,-INFINITY);}
float nextdownf(float x){return nextafterf(x,-INFINITY);}
