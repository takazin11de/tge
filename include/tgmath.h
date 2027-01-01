#pragma once
#define __STDC_VERSION_TGMATH_H__ 202311L
#include <math.h>
#include <complex.h>

// Imaginary arguments have their own result domains.
static inline float imaginary __tge_im_atanhf(float imaginary z){return I*(float)atanf(__tge_imag(z));}
static inline double imaginary __tge_im_atanh(double imaginary z){return I*(double)atan(__tge_imag(z));}
static inline long double imaginary __tge_im_atanhl(long double imaginary z){return I*(long double)atanl(__tge_imag(z));}
static inline float imaginary __tge_im_asinhf(float imaginary z){return I*(float)asinf(__tge_imag(z));}
static inline double imaginary __tge_im_asinh(double imaginary z){return I*(double)asin(__tge_imag(z));}
static inline long double imaginary __tge_im_asinhl(long double imaginary z){return I*(long double)asinl(__tge_imag(z));}
static inline float imaginary __tge_im_tanhf(float imaginary z){return I*(float)tanf(__tge_imag(z));}
static inline double imaginary __tge_im_tanh(double imaginary z){return I*(double)tan(__tge_imag(z));}
static inline long double imaginary __tge_im_tanhl(long double imaginary z){return I*(long double)tanl(__tge_imag(z));}
static inline float imaginary __tge_im_sinhf(float imaginary z){return I*(float)sinf(__tge_imag(z));}
static inline double imaginary __tge_im_sinh(double imaginary z){return I*(double)sin(__tge_imag(z));}
static inline long double imaginary __tge_im_sinhl(long double imaginary z){return I*(long double)sinl(__tge_imag(z));}
static inline float __tge_im_coshf(float imaginary z){return cosf(__tge_imag(z));}
static inline double __tge_im_cosh(double imaginary z){return cos(__tge_imag(z));}
static inline long double __tge_im_coshl(long double imaginary z){return cosl(__tge_imag(z));}
static inline float imaginary __tge_im_atanf(float imaginary z){return I*(float)atanhf(__tge_imag(z));}
static inline double imaginary __tge_im_atan(double imaginary z){return I*(double)atanh(__tge_imag(z));}
static inline long double imaginary __tge_im_atanl(long double imaginary z){return I*(long double)atanhl(__tge_imag(z));}
static inline float imaginary __tge_im_asinf(float imaginary z){return I*(float)asinhf(__tge_imag(z));}
static inline double imaginary __tge_im_asin(double imaginary z){return I*(double)asinh(__tge_imag(z));}
static inline long double imaginary __tge_im_asinl(long double imaginary z){return I*(long double)asinhl(__tge_imag(z));}
static inline float imaginary __tge_im_tanf(float imaginary z){return I*(float)tanhf(__tge_imag(z));}
static inline double imaginary __tge_im_tan(double imaginary z){return I*(double)tanh(__tge_imag(z));}
static inline long double imaginary __tge_im_tanl(long double imaginary z){return I*(long double)tanhl(__tge_imag(z));}
static inline float __tge_im_cosf(float imaginary z){return coshf(__tge_imag(z));}
static inline double __tge_im_cos(double imaginary z){return cosh(__tge_imag(z));}
static inline long double __tge_im_cosl(long double imaginary z){return coshl(__tge_imag(z));}
static inline float imaginary __tge_im_sinf(float imaginary z){return I*(float)sinhf(__tge_imag(z));}
static inline double imaginary __tge_im_sin(double imaginary z){return I*(double)sinh(__tge_imag(z));}
static inline long double imaginary __tge_im_sinl(long double imaginary z){return I*(long double)sinhl(__tge_imag(z));}

#define llround(x) _Generic((x),float:llroundf,long double:llroundl,default:llround)(x)
#define llrint(x) _Generic((x),float:llrintf,long double:llrintl,default:llrint)(x)
#define lround(x) _Generic((x),float:lroundf,long double:lroundl,default:lround)(x)
#define lrint(x) _Generic((x),float:lrintf,long double:lrintl,default:lrint)(x)
#define ilogb(x) _Generic((x),float:ilogbf,long double:ilogbl,default:ilogb)(x)
#define tgamma(x) _Generic((x),float:tgammaf,long double:tgammal,default:tgamma)(x)
#define rint(x) _Generic((x),float:rintf,long double:rintl,default:rint)(x)
#define nearbyint(x) _Generic((x),float:nearbyintf,long double:nearbyintl,default:nearbyint)(x)
#define logb(x) _Generic((x),float:logbf,long double:logbl,default:logb)(x)
#define log2(x) _Generic((x),float:log2f,long double:log2l,default:log2)(x)
#define log1p(x) _Generic((x),float:log1pf,long double:log1pl,default:log1p)(x)
#define log10(x) _Generic((x),float:log10f,long double:log10l,default:log10)(x)
#define lgamma(x) _Generic((x),float:lgammaf,long double:lgammal,default:lgamma)(x)
#define expm1(x) _Generic((x),float:expm1f,long double:expm1l,default:expm1)(x)
#define exp2(x) _Generic((x),float:exp2f,long double:exp2l,default:exp2)(x)
#define erfc(x) _Generic((x),float:erfcf,long double:erfcl,default:erfc)(x)
#define erf(x) _Generic((x),float:erff,long double:erfl,default:erf)(x)
#define cbrt(x) _Generic((x),float:cbrtf,long double:cbrtl,default:cbrt)(x)
#define atanh(x) _Generic((x),float imaginary:__tge_im_atanhf,float complex:catanhf,double imaginary:__tge_im_atanh,double complex:catanh,long double imaginary:__tge_im_atanhl,long double complex:catanhl,default:_Generic((x),float:atanhf,long double:atanhl,default:atanh))(x)
#define asinh(x) _Generic((x),float imaginary:__tge_im_asinhf,float complex:casinhf,double imaginary:__tge_im_asinh,double complex:casinh,long double imaginary:__tge_im_asinhl,long double complex:casinhl,default:_Generic((x),float:asinhf,long double:asinhl,default:asinh))(x)
#define acosh(x) _Generic((x),float imaginary:cacoshf,float complex:cacoshf,double imaginary:cacosh,double complex:cacosh,long double imaginary:cacoshl,long double complex:cacoshl,default:_Generic((x),float:acoshf,long double:acoshl,default:acosh))(x)
#define tanh(x) _Generic((x),float imaginary:__tge_im_tanhf,float complex:ctanhf,double imaginary:__tge_im_tanh,double complex:ctanh,long double imaginary:__tge_im_tanhl,long double complex:ctanhl,default:_Generic((x),float:tanhf,long double:tanhl,default:tanh))(x)
#define sinh(x) _Generic((x),float imaginary:__tge_im_sinhf,float complex:csinhf,double imaginary:__tge_im_sinh,double complex:csinh,long double imaginary:__tge_im_sinhl,long double complex:csinhl,default:_Generic((x),float:sinhf,long double:sinhl,default:sinh))(x)
#define cosh(x) _Generic((x),float imaginary:__tge_im_coshf,float complex:ccoshf,double imaginary:__tge_im_cosh,double complex:ccosh,long double imaginary:__tge_im_coshl,long double complex:ccoshl,default:_Generic((x),float:coshf,long double:coshl,default:cosh))(x)
#define atan(x) _Generic((x),float imaginary:__tge_im_atanf,float complex:catanf,double imaginary:__tge_im_atan,double complex:catan,long double imaginary:__tge_im_atanl,long double complex:catanl,default:_Generic((x),float:atanf,long double:atanl,default:atan))(x)
#define asin(x) _Generic((x),float imaginary:__tge_im_asinf,float complex:casinf,double imaginary:__tge_im_asin,double complex:casin,long double imaginary:__tge_im_asinl,long double complex:casinl,default:_Generic((x),float:asinf,long double:asinl,default:asin))(x)
#define acos(x) _Generic((x),float imaginary:cacosf,float complex:cacosf,double imaginary:cacos,double complex:cacos,long double imaginary:cacosl,long double complex:cacosl,default:_Generic((x),float:acosf,long double:acosl,default:acos))(x)
#define fabs(x) _Generic((x),float imaginary:cabsf,float complex:cabsf,double imaginary:cabs,double complex:cabs,long double imaginary:cabsl,long double complex:cabsl,default:_Generic((x),float:fabsf,long double:fabsl,default:fabs))(x)
#define floor(x) _Generic((x),float:floorf,long double:floorl,default:floor)(x)
#define ceil(x) _Generic((x),float:ceilf,long double:ceill,default:ceil)(x)
#define trunc(x) _Generic((x),float:truncf,long double:truncl,default:trunc)(x)
#define round(x) _Generic((x),float:roundf,long double:roundl,default:round)(x)
#define sqrt(x) _Generic((x),float imaginary:csqrtf,float complex:csqrtf,double imaginary:csqrt,double complex:csqrt,long double imaginary:csqrtl,long double complex:csqrtl,default:_Generic((x),float:sqrtf,long double:sqrtl,default:sqrt))(x)
#define log(x) _Generic((x),float imaginary:clogf,float complex:clogf,double imaginary:clog,double complex:clog,long double imaginary:clogl,long double complex:clogl,default:_Generic((x),float:logf,long double:logl,default:log))(x)
#define exp(x) _Generic((x),float imaginary:cexpf,float complex:cexpf,double imaginary:cexp,double complex:cexp,long double imaginary:cexpl,long double complex:cexpl,default:_Generic((x),float:expf,long double:expl,default:exp))(x)
#define tan(x) _Generic((x),float imaginary:__tge_im_tanf,float complex:ctanf,double imaginary:__tge_im_tan,double complex:ctan,long double imaginary:__tge_im_tanl,long double complex:ctanl,default:_Generic((x),float:tanf,long double:tanl,default:tan))(x)
#define cos(x) _Generic((x),float imaginary:__tge_im_cosf,float complex:ccosf,double imaginary:__tge_im_cos,double complex:ccos,long double imaginary:__tge_im_cosl,long double complex:ccosl,default:_Generic((x),float:cosf,long double:cosl,default:cos))(x)
#define sin(x) _Generic((x),float imaginary:__tge_im_sinf,float complex:csinf,double imaginary:__tge_im_sin,double complex:csin,long double imaginary:__tge_im_sinl,long double complex:csinl,default:_Generic((x),float:sinf,long double:sinl,default:sin))(x)

#define roundeven(x) _Generic((x),float:roundevenf,long double:roundevenl,default:roundeven)(x)
#define fminimum(x,y) _Generic((x)+(y),long double:fminimuml,default:_Generic((x),float:_Generic((y),float:fminimumf,default:fminimum),default:fminimum))(x,y)
#define fminimum_num(x,y) _Generic((x)+(y),long double:fminimum_numl,default:_Generic((x),float:_Generic((y),float:fminimum_numf,default:fminimum_num),default:fminimum_num))(x,y)
#define fminimum_mag(x,y) _Generic((x)+(y),long double:fminimum_magl,default:_Generic((x),float:_Generic((y),float:fminimum_magf,default:fminimum_mag),default:fminimum_mag))(x,y)
#define fminimum_mag_num(x,y) _Generic((x)+(y),long double:fminimum_mag_numl,default:_Generic((x),float:_Generic((y),float:fminimum_mag_numf,default:fminimum_mag_num),default:fminimum_mag_num))(x,y)
#define fmaximum(x,y) _Generic((x)+(y),long double:fmaximuml,default:_Generic((x),float:_Generic((y),float:fmaximumf,default:fmaximum),default:fmaximum))(x,y)
#define fmaximum_num(x,y) _Generic((x)+(y),long double:fmaximum_numl,default:_Generic((x),float:_Generic((y),float:fmaximum_numf,default:fmaximum_num),default:fmaximum_num))(x,y)
#define fmaximum_mag(x,y) _Generic((x)+(y),long double:fmaximum_magl,default:_Generic((x),float:_Generic((y),float:fmaximum_magf,default:fmaximum_mag),default:fmaximum_mag))(x,y)
#define fmaximum_mag_num(x,y) _Generic((x)+(y),long double:fmaximum_mag_numl,default:_Generic((x),float:_Generic((y),float:fmaximum_mag_numf,default:fmaximum_mag_num),default:fmaximum_mag_num))(x,y)
#define exp10(x) _Generic((x),float:exp10f,long double:exp10l,default:exp10)(x)
#define exp10m1(x) _Generic((x),float:exp10m1f,long double:exp10m1l,default:exp10m1)(x)
#define exp2m1(x) _Generic((x),float:exp2m1f,long double:exp2m1l,default:exp2m1)(x)
#define logp1(x) _Generic((x),float:logp1f,long double:logp1l,default:logp1)(x)
#define log2p1(x) _Generic((x),float:log2p1f,long double:log2p1l,default:log2p1)(x)
#define log10p1(x) _Generic((x),float:log10p1f,long double:log10p1l,default:log10p1)(x)
#define rsqrt(x) _Generic((x),float:rsqrtf,long double:rsqrtl,default:rsqrt)(x)
#define nextup(x) _Generic((x),float:nextupf,long double:nextupl,default:nextup)(x)
#define nextdown(x) _Generic((x),float:nextdownf,long double:nextdownl,default:nextdown)(x)

#define sinpi(x) _Generic((x),float:sinpif,long double:sinpil,default:sinpi)(x)
#define cospi(x) _Generic((x),float:cospif,long double:cospil,default:cospi)(x)
#define tanpi(x) _Generic((x),float:tanpif,long double:tanpil,default:tanpi)(x)
#define asinpi(x) _Generic((x),float:asinpif,long double:asinpil,default:asinpi)(x)
#define acospi(x) _Generic((x),float:acospif,long double:acospil,default:acospi)(x)
#define atanpi(x) _Generic((x),float:atanpif,long double:atanpil,default:atanpi)(x)
#define llogb(x) _Generic((x),float:llogbf,long double:llogbl,default:llogb)(x)
#define atan2pi(x,y) _Generic((x)+(y),long double:atan2pil,default:_Generic((x),float:_Generic((y),float:atan2pif,default:atan2pi),default:atan2pi))(x,y)
#define powr(x,y) _Generic((x)+(y),long double:powrl,default:_Generic((x),float:_Generic((y),float:powrf,default:powr),default:powr))(x,y)
#define pown(x,n) _Generic((x),float:pownf,long double:pownl,default:pown)(x,n)
#define rootn(x,n) _Generic((x),float:rootnf,long double:rootnl,default:rootn)(x,n)
#define compoundn(x,n) _Generic((x),float:compoundnf,long double:compoundnl,default:compoundn)(x,n)
#define fromfp(x,r,w) _Generic((x),float:fromfpf,long double:fromfpl,default:fromfp)(x,r,w)
#define ufromfp(x,r,w) _Generic((x),float:ufromfpf,long double:ufromfpl,default:ufromfp)(x,r,w)
#define fromfpx(x,r,w) _Generic((x),float:fromfpxf,long double:fromfpxl,default:fromfpx)(x,r,w)
#define ufromfpx(x,r,w) _Generic((x),float:ufromfpxf,long double:ufromfpxl,default:ufromfpx)(x,r,w)

// In generic math, an integer argument has double rank even with float complex.
#define __tge_pow_float(x) _Generic((x),float:cpowf,float imaginary:cpowf,float complex:cpowf,default:cpow)
#define __tge_pow_pair(x,y) _Generic((x),float:__tge_pow_float(y),float imaginary:__tge_pow_float(y),float complex:__tge_pow_float(y),default:cpow)
#define pow(x,y) _Generic((x)+(y),float imaginary:__tge_pow_pair(x,y),double imaginary:cpow,long double imaginary:cpowl,float complex:__tge_pow_pair(x,y),double complex:cpow,long double complex:cpowl,long double:powl,default:_Generic((x),float:_Generic((y),float:powf,default:pow),default:pow))(x,y)
#define atan2(x,y) _Generic((x)+(y),long double:atan2l,default:_Generic((x),float:_Generic((y),float:atan2f,default:atan2),default:atan2))(x,y)
#define fdim(x,y) _Generic((x)+(y),long double:fdiml,default:_Generic((x),float:_Generic((y),float:fdimf,default:fdim),default:fdim))(x,y)
#define fmax(x,y) _Generic((x)+(y),long double:fmaxl,default:_Generic((x),float:_Generic((y),float:fmaxf,default:fmax),default:fmax))(x,y)
#define fmin(x,y) _Generic((x)+(y),long double:fminl,default:_Generic((x),float:_Generic((y),float:fminf,default:fmin),default:fmin))(x,y)
#define fmod(x,y) _Generic((x)+(y),long double:fmodl,default:_Generic((x),float:_Generic((y),float:fmodf,default:fmod),default:fmod))(x,y)
#define hypot(x,y) _Generic((x)+(y),long double:hypotl,default:_Generic((x),float:_Generic((y),float:hypotf,default:hypot),default:hypot))(x,y)
#define copysign(x,y) _Generic((x)+(y),long double:copysignl,default:_Generic((x),float:_Generic((y),float:copysignf,default:copysign),default:copysign))(x,y)
#define nextafter(x,y) _Generic((x)+(y),long double:nextafterl,default:_Generic((x),float:_Generic((y),float:nextafterf,default:nextafter),default:nextafter))(x,y)
#define remainder(x,y) _Generic((x)+(y),long double:remainderl,default:_Generic((x),float:_Generic((y),float:remainderf,default:remainder),default:remainder))(x,y)
#define remquo(x,y,q) _Generic((x)+(y),long double:remquol,default:_Generic((x),float:_Generic((y),float:remquof,default:remquo),default:remquo))(x,y,q)
#define fma(x,y,z) _Generic((x)+(y)+(z),long double:fmal,default:_Generic((x),float:_Generic((y),float:_Generic((z),float:fmaf,default:fma),default:fma),default:fma))(x,y,z)
#define frexp(x,y) _Generic((x),float:frexpf,long double:frexpl,default:frexp)(x,y)
#define ldexp(x,y) _Generic((x),float:ldexpf,long double:ldexpl,default:ldexp)(x,y)
#define scalbn(x,y) _Generic((x),float:scalbnf,long double:scalbnl,default:scalbn)(x,y)
#define scalbln(x,y) _Generic((x),float:scalblnf,long double:scalblnl,default:scalbln)(x,y)
#define nexttoward(x,y) _Generic((x),float:nexttowardf,long double:nexttowardl,default:nexttoward)(x,y)
#define fadd(x,y) _Generic((x) + (y),long double:faddl,default:fadd)(x,y)
#define dadd(x,y) daddl(x,y)
#define fsub(x,y) _Generic((x) + (y),long double:fsubl,default:fsub)(x,y)
#define dsub(x,y) dsubl(x,y)
#define fmul(x,y) _Generic((x) + (y),long double:fmull,default:fmul)(x,y)
#define dmul(x,y) dmull(x,y)
#define fdiv(x,y) _Generic((x) + (y),long double:fdivl,default:fdiv)(x,y)
#define ddiv(x,y) ddivl(x,y)
#define ffma(x,y,z) _Generic((x) + (y) + (z),long double:ffmal,default:ffma)(x,y,z)
#define dfma(x,y,z) dfmal(x,y,z)
#define fsqrt(x) _Generic((x),long double:fsqrtl,default:fsqrt)(x)
#define dsqrt(x) dsqrtl(x)
#define creal(x) _Generic((x),float imaginary:crealf,float complex:crealf,double imaginary:creal,double complex:creal,long double imaginary:creall,long double complex:creall,default:_Generic((x),float:crealf,long double:creall,default:creal))(x)
#define cimag(x) _Generic((x),float imaginary:cimagf,float complex:cimagf,double imaginary:cimag,double complex:cimag,long double imaginary:cimagl,long double complex:cimagl,default:_Generic((x),float:cimagf,long double:cimagl,default:cimag))(x)
#define carg(x) _Generic((x),float imaginary:cargf,float complex:cargf,double imaginary:carg,double complex:carg,long double imaginary:cargl,long double complex:cargl,default:_Generic((x),float:cargf,long double:cargl,default:carg))(x)
#define conj(x) _Generic((x),float imaginary:conjf,float complex:conjf,double imaginary:conj,double complex:conj,long double imaginary:conjl,long double complex:conjl,default:_Generic((x),float:conjf,long double:conjl,default:conj))(x)
#define cproj(x) _Generic((x),float imaginary:cprojf,float complex:cprojf,double imaginary:cproj,double complex:cproj,long double imaginary:cprojl,long double complex:cprojl,default:_Generic((x),float:cprojf,long double:cprojl,default:cproj))(x)
