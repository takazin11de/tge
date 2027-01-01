// Compare full exponent ranges with host hardware in the default rounding mode.
#define main wcc_main
#include "../src/driver/tge.c"
#undef main
typedef union{U u;float v;} F;
typedef union{W u;double v;} D;
static W seed=89723;
static W draw(void){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return seed;}
static int same(int t,W a,W b){return a==b||(nanBits(t,a)&&nanBits(t,b));}
static void test(W a,W b){
 F x={.u=a},y={.u=b};
 D m={.u=a},n={.u=b};
 F small[]={{.v=x.v+y.v},{.v=x.v-y.v},{.v=x.v*y.v},{.v=x.v/y.v}};
 D large[]={{.v=m.v+n.v},{.v=m.v-n.v},{.v=m.v*n.v},{.v=m.v/n.v}};
 for(int j=0;j<4;j++){
  char op="+-*/"[j];
  if(!same(F32,fp(op,F32,x.u,y.u),small[j].u)||!same(F64,fp(op,F64,a,b),large[j].u)){
   printf("mismatch %llx %c %llx\n",a,op,b);exit(1);
  }
 }
 if(!same(F32,convert(a,F64,F32),(F){.v=(float)m.v}.u))exit(2);
 if(!same(F64,convert(x.u,F32,F64),(D){.v=x.v}.u))exit(3);
 if(convert(a,U64,F64)!=(D){.v=(double)a}.u)exit(4);
}
int main(void){
 types();
 W edge[]={0,1,2,0x7fffff,0x800000,0x7f7fffff,0x7f800000,0x7fc00001,
  0xfffffffffffffULL,0x10000000000000ULL,0x7fefffffffffffffULL,
  0x7ff0000000000000ULL,0x7ff8000000000001ULL,0x8000000000000000ULL,~0ULL};
 for(int i=0;i<15;i++)for(int j=0;j<15;j++)test(edge[i],edge[j]);
 for(int i=0;i<200000;i++){W x=draw();test(x,draw());}
 puts("200225 pairs OK");
}
