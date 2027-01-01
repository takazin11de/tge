#include <stdio.h>
#include <time.h>
#include <locale.h>
#include <assert.h>
#include <errno.h>
#include <signal.h>
#include <wctype.h>
#include <inttypes.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include <limits.h>
#include <stdbit.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <wchar.h>
static_assert(sizeof(uint_fast16_t)==2 && INT_LEAST32_WIDTH==32);
static_assert(UINTMAX_C(18446744073709551615)==UINTMAX_MAX);
static_assert(alignof(max_align_t)==16 && DBL_MAX_EXP==1024);
static_assert(sizeof(time_t)==8 && sizeof(sig_atomic_t)==4);
static int inc(int x){return x+1;}
static int call(int a,...){
 va_list ap;va_start(ap);
 int (*f)(int)=va_arg(ap,int(*)(int));
 va_end(ap);return f(a);
}
int main(void){
 int x=0;
#define NDEBUG
#include <assert.h>
 assert(++x);
#undef NDEBUG
#include <assert.h>
 assert(++x==1);
 if(x!=1)return 1;
 char b[4]={};
 memset_explicit(b,7,4);
 if(b[3]!=7||stdc_count_ones_uc(511)!=8)return 2;
 intmax_t y=imaxabs(-41);
 char fmt[]="%" PRIdMAX;
 if(fmt[1]!='I'||memalignment(&y)<8)return 3;
 return call((int)y,inc);
}
