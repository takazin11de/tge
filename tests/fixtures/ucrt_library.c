#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <wchar.h>
#include <math.h>
#include <fenv.h>
#include <tgmath.h>
int main(void){
 char b[5];
 void*p=aligned_alloc(16,32);if(!p||memalignment(p)<16)return 9;free_aligned_sized(p,16,32);
 if(snprintf(b,sizeof b,"%d-%s",42,"ABC")!=6||strcmp(b,"42-A"))return 1;
 if(!stdin||!stdout||!stderr)return 2;
 char*s=strndup("test",2);
 if(!s||strcmp(s,"te"))return 3;
 free(s);
 wchar_t w[6]=L"hello";
 wmemmove(w+1,w,4);
 if(wmemcmp(w,L"hhell",5))return 4;
 div_t d=div(-43,2);
 if(d.quot!=-21||d.rem!=-1)return 5;
 imaxdiv_t v=imaxdiv(127,3);
 if(v.quot!=42||v.rem!=1)return 6;
 if(!signbit(-0.0)||!isnormal(2.0f)||!isinf(INFINITY)||!isnan(NAN)||!issubnormal(0x1p-149f))return 8;
 if(cbrt(8.0)<1.99)return 7;
 return 42;
}
