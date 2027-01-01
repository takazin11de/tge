#define main compiler_main
#include "../../src/driver/tge.c"
#undef main
#include <stdint.h>
typedef union {float f;U u;} F;
typedef union {double f;W u;} D;
int main(void){
 types();
 U z=37;
 for(int i=0;i<100000;i++){
  U a=z=z*1664525+1013904223,b=z=z*1664525+1013904223;
  if((U)add(a,b)!=a+b||(U)mul(a,b)!=a*b||(U)divide((int)a,(int)b,0,0)!=(U)((int)a/(int)b)||(U)divide((int)a,(int)b,1,0)!=(U)((int)a%(int)b))return 1;
  F x={.u=(a&0x807fffff)|((100+a%50)<<23)},y={.u=(b&0x807fffff)|((100+b%50)<<23)};
  F res[]={ {x.f+y.f},{x.f-y.f},{x.f*y.f},{x.f/y.f} };
  for(int k=0;k<4;k++)if(fp("+-*/"[k],F32,x.u,y.u)!=res[k].u)return 2;
  W c=((W)a<<32)|b,d=((W)b<<32)|a;
  if(add(c,d)!=c+d||mul(c,d)!=c*d||divide(c,d,0,1)!=c/d||divide(c,d,1,1)!=c%d)return 3;
  D m={.u=(c&0x800fffffffffffffULL)|((W)(800+a%450)<<52)};
  D n={.u=(d&0x800fffffffffffffULL)|((W)(800+b%450)<<52)};
  D v[]={{m.f+n.f},{m.f-n.f},{m.f*n.f},{m.f/n.f}};
  for(int k=0;k<4;k++)if(fp("+-*/"[k],F64,m.u,n.u)!=v[k].u)return 4;
 }
 puts("OK");
}
