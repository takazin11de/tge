#include <assert.h>
#include <locale.h>
#include <float.h>
#include <fenv.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <time.h>
#include <uchar.h>
#include <stdatomic.h>
#include <tgmath.h>

static_assert(WCHAR_WIDTH==16);
static_assert(_PRINTF_NAN_LEN_MAX>0&&_PRINTF_NAN_LEN_MAX<64);
static_assert(math_errhandling & (MATH_ERRNO|MATH_ERREXCEPT));
static_assert(_Generic(pow(I,2),double complex:1,default:0));
static_assert(_Generic(pow(I,2.f),float complex:1,default:0));
static_assert(__STDC_VERSION_ASSERT_H__==202311L);
static_assert(__STDC_VERSION_MATH_H__==202311L);
static_assert(__STDC_VERSION_STDATOMIC_H__==202311L);
static_assert(__STDC_VERSION_STDIO_H__==202311L);
static_assert(__STDC_VERSION_TGMATH_H__==202311L);
static_assert(__STDC_VERSION_TIME_H__==202311L);
static_assert(__STDC_VERSION_UCHAR_H__==202311L);
static_assert(__STDC_VERSION_WCHAR_H__==202311L);

#define LD_RESULT(x) static_assert(_Generic((x),long double:1,default:0))
LD_RESULT(sinl(1.L));
LD_RESULT(sin(1.L));
LD_RESULT(strtold("1",0));
LD_RESULT(wcstold(L"1",0));
LD_RESULT(pow(2,3.L));
LD_RESULT(fma(1.f,2.L,3));
LD_RESULT(fmax(1.L,2.f));
LD_RESULT(scalbn(1.L,2));
LD_RESULT(fminimum_mag(1.f,2.L));
LD_RESULT(fabs(CMPLXL(1,2)));
static_assert(_Generic(sqrt(1.f),float:1,default:0));
static_assert(_Generic(pow(1.f,2),double:1,default:0));
static_assert(_Generic(llroundl(1.L),long long:1,default:0));
static_assert(_Generic(ilogbl(1.L),int:1,default:0));

typedef long double (*Unary)(long double);
Unary peer_function(void);

int main(void){
 char buf[50],*end;
 wchar_t *wend;
 long double whole=0;
 Unary f=sinl;
 if(f!=peer_function()||f(0.L)!=0.L)return 1;
 if(modfl(-2.25L,&whole)!=-0.25L||whole!=-2.L)return 2;
 if(strtold("3.25end",&end)!=3.25L||*end!='e')return 3;
 if(wcstold(L"-2.5x",&wend)!=-2.5L||*wend!='x')return 4;
 if(strfromf(buf,sizeof buf,"%.2f",1.25f)!=4||strcmp(buf,"1.25"))return 5;
 if(strfromd(buf,4,"%.3f",3.125)!=5||strcmp(buf,"3.1"))return 6;
 if(strfroml(0,0,"%.2f",-1.25L)!=5)return 7;
 if(strfroml(buf,sizeof buf,"%g",2.5L)!=3||strcmp(buf,"2.5"))return 8;
 if(strfromd(buf,1,"%f",1.0)!=8||buf[0]!=0)return 9;
 if(!setlocale(LC_ALL,"C"))return 10;
 struct lconv *p=localeconv();
 if(!p||strcmp(p->decimal_point,"."))return 11;
 if(p->int_p_cs_precedes!=CHAR_MAX||p->int_p_sep_by_space!=CHAR_MAX||
    p->int_n_cs_precedes!=CHAR_MAX||p->int_n_sep_by_space!=CHAR_MAX||
    p->int_p_sign_posn!=CHAR_MAX||p->int_n_sign_posn!=CHAR_MAX)return 12;
 int i=0;
 assert(++i==1);
 if(i!=1)return 13;
 if(fmax(++i,4.L)!=4.L||i!=2)return 14;
 int saved=fegetround();
 if(fesetround(FE_DOWNWARD)||FLT_ROUNDS!=3)return 15;
 if(fesetround(FE_UPWARD)||FLT_ROUNDS!=2)return 16;
 if(fesetround(FE_TOWARDZERO)||FLT_ROUNDS!=0)return 17;
 if(fesetround(FE_TONEAREST)||FLT_ROUNDS!=1||fesetround(saved))return 18;
 return 42;
}
