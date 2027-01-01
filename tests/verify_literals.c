#define main compiler_main
#include "../src/driver/tge.c"
#undef main
#include <stdint.h>

typedef union {double d; W u;} D;
typedef union {float f; U u;} F;
static U z=0x714235U;
static U random32(void){z=z*1664525+1013904223;return z;}
int main(void){
 types();
 char input[1400];
 for(int i=0;i<10000;i++){
  int n=i%100==0?1250:1+random32()%90;
  input[0]='1'+random32()%9;
  input[1]='.';
  for(int j=0;j<n;j++)input[j+2]='0'+random32()%10;
  sprintf(input+n+2,"e%d",(int)(random32()%680)-350);
  D d={.d=strtod(input,0)};
  F f={.f=strtof(input,0)};
  count=0;p=input;
  int r=number();
  if(*p||ir[r].v!=d.u){printf("binary64: %s\n",input);return 1;}
  strcat(input,"f");p=input;r=number();
  if(*p||ir[r].v!=f.u){printf("binary32: %s\n",input);return 2;}
 }
 puts("10000 literals x 2 formats OK");
}
