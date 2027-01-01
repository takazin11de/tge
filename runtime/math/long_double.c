#define __TGE_BUILD_CRT 1
#include <math.h>
// Native Win64 uses binary64 for both types. Keep public signatures distinct.
long double fmodl(long double x,long double y){return fmod(x,y);}
long double atan2l(long double x,long double y){return atan2(x,y);}
long double powl(long double x,long double y){return pow(x,y);}
long double nanl(const char* x){return nan(x);}
long long llroundl(long double x){return llround(x);}
long long llrintl(long double x){return llrint(x);}
long lroundl(long double x){return lround(x);}
long lrintl(long double x){return lrint(x);}
int ilogbl(long double x){return ilogb(x);}
long double cbrtl(long double x){return cbrt(x);}
long double truncl(long double x){return trunc(x);}
long double roundl(long double x){return round(x);}
long double log2l(long double x){return log2(x);}
long double exp2l(long double x){return exp2(x);}
long double fabsl(long double x){return fabs(x);}
long double ceill(long double x){return ceil(x);}
long double floorl(long double x){return floor(x);}
long double sqrtl(long double x){return sqrt(x);}
long double log10l(long double x){return log10(x);}
long double logl(long double x){return log(x);}
long double expl(long double x){return exp(x);}
long double tanhl(long double x){return tanh(x);}
long double coshl(long double x){return cosh(x);}
long double sinhl(long double x){return sinh(x);}
long double atanl(long double x){return atan(x);}
long double acosl(long double x){return acos(x);}
long double asinl(long double x){return asin(x);}
long double tanl(long double x){return tan(x);}
long double cosl(long double x){return cos(x);}
long double sinl(long double x){return sin(x);}
long double remquol(long double x,long double y,int* z){return remquo(x,y,z);}
long double scalblnl(long double x,long y){return scalbln(x,y);}
long double scalbnl(long double x,int y){return scalbn(x,y);}
long double modfl(long double x,long double* y){double whole;double part=modf(x,&whole);*y=whole;return part;}
long double ldexpl(long double x,int y){return ldexp(x,y);}
long double frexpl(long double x,int* y){return frexp(x,y);}
long double fmal(long double x,long double y,long double z){return fma(x,y,z);}
long double remainderl(long double x,long double y){return remainder(x,y);}
long double nextafterl(long double x,long double y){return nextafter(x,y);}
long double hypotl(long double x,long double y){return hypot(x,y);}
long double fminl(long double x,long double y){return fmin(x,y);}
long double fmaxl(long double x,long double y){return fmax(x,y);}
long double fdiml(long double x,long double y){return fdim(x,y);}
long double copysignl(long double x,long double y){return copysign(x,y);}
long double tgammal(long double x){return tgamma(x);}
long double rintl(long double x){return rint(x);}
long double nearbyintl(long double x){return nearbyint(x);}
long double logbl(long double x){return logb(x);}
long double log1pl(long double x){return log1p(x);}
long double lgammal(long double x){return lgamma(x);}
long double expm1l(long double x){return expm1(x);}
long double erfcl(long double x){return erfc(x);}
long double erfl(long double x){return erf(x);}
long double atanhl(long double x){return atanh(x);}
long double asinhl(long double x){return asinh(x);}
long double acoshl(long double x){return acosh(x);}
long double roundevenl(long double x){return roundeven(x);}
long double fminimuml(long double x,long double y){return fminimum(x,y);}
long double fminimum_numl(long double x,long double y){return fminimum_num(x,y);}
long double fminimum_magl(long double x,long double y){return fminimum_mag(x,y);}
long double fminimum_mag_numl(long double x,long double y){return fminimum_mag_num(x,y);}
long double fmaximuml(long double x,long double y){return fmaximum(x,y);}
long double fmaximum_numl(long double x,long double y){return fmaximum_num(x,y);}
long double fmaximum_magl(long double x,long double y){return fmaximum_mag(x,y);}
long double fmaximum_mag_numl(long double x,long double y){return fmaximum_mag_num(x,y);}
long double exp10l(long double x){return exp10(x);}
long double exp10m1l(long double x){return exp10m1(x);}
long double exp2m1l(long double x){return exp2m1(x);}
long double logp1l(long double x){return logp1(x);}
long double log2p1l(long double x){return log2p1(x);}
long double log10p1l(long double x){return log10p1(x);}
long double rsqrtl(long double x){return rsqrt(x);}
long double nextupl(long double x){return nextup(x);}
long double nextdownl(long double x){return nextdown(x);}
