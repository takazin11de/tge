#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#define SCALE(x,n) ((x)*(n))
#define JOIN(a,b) a##b
#define STR(x) #x
#define USE 1
#if defined(USE) && __STDC_VERSION__ >= 202311L
int JOIN(an,swer)(void) {return SCALE(6,7);}
#else
#error inactive
#endif
int main(void){
 uint32_t x=answer();
 char a[]=STR(hello);
 if(strlen(a)!=5)return 1;
 printf("answer = %u\n",x);
 return x;
}
