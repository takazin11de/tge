#define __TGE_BUILD_CRT 1
#include <math.h>
#include <fenv.h>
#include <errno.h>

// Represent the exact magnitude in units of 2^-4352. Complex root trials
// include fourth powers of midpoints from 2^-4300 up to 2^4096.
// Each stored digit is 32 bits, including on non-LLP64 test hosts.
typedef unsigned long long U;
typedef union {double d;U u;} DWord;
typedef union {float f;unsigned u;} FWord;
typedef struct {unsigned a[272];} Big;
typedef struct {U m;int e;} Dyad;
#define INF64 0x7ff0000000000000ULL
#define QUIET64 0x8000000000000ULL
#define MAG64 0x7fffffffffffffffULL

static void clearBig(Big*b){for(int i=0;i<272;i++)b->a[i]=0;}
static int compareBig(const Big*x,const Big*y){
 for(int i=271;i>=0;i--){
  if(x->a[i]<y->a[i])return -1;
  if(x->a[i]>y->a[i])return 1;
 }
 return 0;
}
static void combineBig(Big*x,const Big*y,int subtract){
 U carry=0;
 for(int i=0;i<272;i++){
  U a=x->a[i],b=y->a[i];
  if(subtract){
   x->a[i]=(unsigned)(a-b-carry);carry=a<b+carry;
  }else{
   U t=a+b+carry;x->a[i]=(unsigned)t;carry=t>>32;
  }
 }
}
static void addChunk(Big*x,U v,int exponent){
 int at=exponent+4352;
 int i=at>>5;
 int shift=at&31;
 U t=(U)x->a[i]+(unsigned)(v<<shift);
 x->a[i]=(unsigned)t;
 U carry=(v>>(32-shift))+(t>>32);
 while(carry){
  i++;t=(U)x->a[i]+(unsigned)carry;x->a[i]=(unsigned)t;
  carry=(carry>>32)+(t>>32);
 }
}
static void product(Big*x,U a,U b,int e){
 U al=(unsigned)a,bl=(unsigned)b;
 addChunk(x,al*bl,e);
 addChunk(x,(a>>32)*bl,e+32);
 addChunk(x,al*(b>>32),e+32);
 addChunk(x,(a>>32)*(b>>32),e+64);
}
static void decode(Dyad*x,U v,int bits){
 int bias=bits==23?127:1023;
 int exponent=(int)(v>>bits);
 U leading=1ULL<<bits;
 x->m=v&(leading-1);
 if(exponent)x->m|=leading;
 x->e=(exponent?exponent:1)-bias-bits;
}
// Multiply a short base-2^32 significand by a 54-bit factor.
static void shortMul(unsigned *a,int n,U factor){
 unsigned tmp[10]={0};
 for(int i=0;i<n;i++){
  U carry=0;
  for(int j=0;j<2;j++){
   U v=(U)a[i]*(unsigned)(factor>>(32*j))+tmp[i+j]+carry;
   tmp[i+j]=(unsigned)v;carry=v>>32;
  }
  tmp[i+2]=(unsigned)carry;
 }
 for(int i=0;i<n+2;i++)a[i]=tmp[i];
}
// For nonzero y, sqrt((hypot(x,y)+x)/2) exceeds t precisely
// when y^2 + 4*x*t^2 > 4*t^4. No loss of the smaller component.
static int rootTrial(const Big*yy,const Dyad*x,int op,U m,int e){
 Big lhs,rhs;clearBig(&rhs);
 for(int i=0;i<272;i++)lhs.a[i]=yy->a[i];
 unsigned square[10]={1},fourth[10]={0};
 shortMul(square,1,m);shortMul(square,3,m);
 for(int i=0;i<5;i++)fourth[i]=square[i];
 shortMul(fourth,5,m);shortMul(fourth,7,m);
 shortMul(square,5,x->m);
 for(int i=0;i<9;i++)if(fourth[i])addChunk(&rhs,fourth[i],4*e+2+32*i);
 for(int i=0;i<7;i++)if(square[i])addChunk(op=='P'?&lhs:&rhs,square[i],2*e+x->e+2+32*i);
 return compareBig(&lhs,&rhs);
}
// Compare the exact result with m*2^e. Division and square root
// use multiplication comparisons, never an approximate quotient/root.
static int trial(const Big*x,const Dyad*y,int op,U m,int e){
 if(op=='P'||op=='N')return rootTrial(x,y,op,m,e);
 Big b;clearBig(&b);
 if(op=='/')product(&b,m,y->m,e+y->e);
 else if(op=='s')product(&b,m,m,2*e);
 else addChunk(&b,m,e);
 return compareBig(x,&b);
}
static U rounded(const Big*x,const Dyad*y,int op,int bits,int neg){
 U inf=bits==23?0x7f800000ULL:INF64;
 U sign=neg?(bits==23?0x80000000ULL:1ULL<<63):0;
 int mode=fegetround();
 int away=(mode==FE_UPWARD&&!neg)||(mode==FE_DOWNWARD&&neg);
 U lo=0,hi=inf;
 Dyad t;
 while(hi-lo>1){
  U mid=lo+((hi-lo)>>1);
  decode(&t,mid,bits);
  if(trial(x,y,op,t.m,t.e)>=0)lo=mid;
  else hi=mid;
 }
 decode(&t,lo,bits);
 if(!trial(x,y,op,t.m,t.e))return sign|lo;
 int up=away;
 if(mode==FE_TONEAREST){
  int cmp=trial(x,y,op,2*t.m+1,t.e-1);
  up=cmp>0||(cmp==0&&(lo&1));
 }
 U v=lo+up;
 int flags=FE_INEXACT;
 // Overflow is determined after rounding with unbounded exponent.
 if(v==inf||(hi==inf&&trial(x,y,op,t.m+1,t.e)>=0)){
  flags|=FE_OVERFLOW;errno=ERANGE;
 }else if(v<(1ULL<<bits)){
  flags|=FE_UNDERFLOW;errno=ERANGE;
 }
 feraiseexcept(flags);
 return sign|v;
}
static U specialNaN(U value,int bits,int invalid){
 if(invalid){errno=EDOM;feraiseexcept(FE_INVALID);}
 if(bits==52)return value|INF64|QUIET64;
 return ((value>>32)&0x80000000ULL)|0x7fc00000ULL|((value>>29)&0x3fffffULL);
}
static U exactOp(double a,double b,double c,int op,int bits){
 DWord x,y,z;x.d=a;y.d=b;z.d=c;
 U ax=x.u&MAG64,ay=y.u&MAG64,az=z.u&MAG64;
 int sx=x.u>>63,sy=y.u>>63,sz=z.u>>63;
 U sign=bits==23?0x80000000ULL:1ULL<<63;
 U inf=bits==23?0x7f800000ULL:INF64;
 int mul=op=='*'||op=='f';
 int invalid=mul&&((!ax&&ay==INF64)||(!ay&&ax==INF64));
 if(ax>INF64||ay>INF64||az>INF64){
  if((ax>INF64&&!(ax&QUIET64))||(ay>INF64&&!(ay&QUIET64))||
     (az>INF64&&!(az&QUIET64)))invalid=1;
  return specialNaN(ax>INF64?x.u:(ay>INF64?y.u:z.u),bits,invalid);
 }
 if(invalid)return specialNaN(0,bits,1);
 int neg=sx^sy;
 if(op=='/'){
  if((!ax&&!ay)||(ax==INF64&&ay==INF64))return specialNaN(0,bits,1);
  if(ax==INF64)return inf|(neg?sign:0);
  if(!ay){errno=ERANGE;feraiseexcept(FE_DIVBYZERO);return inf|(neg?sign:0);}
  if(!ax||ay==INF64)return neg?sign:0;
 }else if(op=='s'){
  if(!ax)return sx?sign:0;
  if(sx)return specialNaN(0,bits,1);
  if(ax==INF64)return inf;
  neg=0;
 }else{
  if(!mul){az=ay;sz=sy^(op=='-');neg=sx;}
  if(ax==INF64||(mul&&ay==INF64)){
   if(az==INF64&&neg!=sz)return specialNaN(0,bits,1);
   return inf|(neg?sign:0);
  }
  if(az==INF64)return inf|(sz?sign:0);
 }
 Dyad u,v,w;
 decode(&u,ax,52);decode(&v,ay,52);decode(&w,az,52);
 Big left,right;clearBig(&left);
 if(mul)product(&left,u.m,v.m,u.e+v.e);
 else addChunk(&left,u.m,u.e);
 if(op=='+'||op=='-'||op=='f'){
  clearBig(&right);addChunk(&right,w.m,w.e);
  if(neg==sz)combineBig(&left,&right,0);
  else{
   int cmp=compareBig(&left,&right);
   if(!cmp)return fegetround()==FE_DOWNWARD?sign:0;
   if(cmp<0){
    combineBig(&right,&left,1);
    return rounded(&right,&v,op,bits,sz);
   }
   combineBig(&left,&right,1);
  }
 }
 return rounded(&left,&v,op,bits,neg);
}
static float narrow32(double x,double y,double z,int op){
 FWord out;out.u=(unsigned)exactOp(x,y,z,op,23);return out.f;
}
static double narrow64(double x,double y,double z,int op){
 DWord out;out.u=exactOp(x,y,z,op,52);return out.d;
}
float fadd(double x,double y){return narrow32(x,y,0.0,'+');}
float faddl(long double x,long double y){return narrow32(x,y,0.0,'+');}
double daddl(long double x,long double y){return narrow64(x,y,0.0,'+');}
float fsub(double x,double y){return narrow32(x,y,0.0,'-');}
float fsubl(long double x,long double y){return narrow32(x,y,0.0,'-');}
double dsubl(long double x,long double y){return narrow64(x,y,0.0,'-');}
float fmul(double x,double y){return narrow32(x,y,0.0,'*');}
float fmull(long double x,long double y){return narrow32(x,y,0.0,'*');}
double dmull(long double x,long double y){return narrow64(x,y,0.0,'*');}
float fdiv(double x,double y){return narrow32(x,y,0.0,'/');}
float fdivl(long double x,long double y){return narrow32(x,y,0.0,'/');}
double ddivl(long double x,long double y){return narrow64(x,y,0.0,'/');}
float ffma(double x,double y,double z){return narrow32(x,y,z,'f');}
float ffmal(long double x,long double y,long double z){return narrow32(x,y,z,'f');}
double dfmal(long double x,long double y,long double z){return narrow64(x,y,z,'f');}
float fsqrt(double x){return narrow32(x,0.0,0.0,'s');}
float fsqrtl(long double x){return narrow32(x,0.0,0.0,'s');}
double dsqrtl(long double x){return narrow64(x,0.0,0.0,'s');}

// Finite component kernels. Input floats are widened exactly. Only the
// final encoding is rounded, including the sign of the imaginary root.
double __tge_cx_exact(double a,double b,int part,int bits){
 DWord x,y,result;x.d=a;y.d=b;
 Dyad u,v;decode(&u,x.u&MAG64,52);decode(&v,y.u&MAG64,52);
 Big r,scratch;clearBig(&r);
 int neg=part==2&&(y.u>>63),op='s';
 if(part==0||part==5){
  product(&r,u.m,u.m,2*u.e);product(&r,v.m,v.m,2*v.e);
  if(part==5){
   // log1p argument near the unit circle. Subtract before rounding.
   clearBig(&scratch);addChunk(&scratch,1,0);
   if(compareBig(&r,&scratch)<0){
    combineBig(&scratch,&r,1);neg=1;
    for(int i=0;i<272;i++)r.a[i]=scratch.a[i];
   }else combineBig(&r,&scratch,1);
   op='+';
  }
 }else if(part==3||part==4){
  if(part==3){
   int swap=(x.u&MAG64)<(y.u&MAG64);
   clearBig(&scratch);
   product(swap?&scratch:&r,u.m,u.m,2*u.e);
   product(swap?&r:&scratch,v.m,v.m,2*v.e);
   combineBig(&r,&scratch,1);
   neg=swap||((x.u&MAG64)==(y.u&MAG64)&&fegetround()==FE_DOWNWARD);
  }else{
   product(&r,u.m,v.m,u.e+v.e+1);neg=(x.u^y.u)>>63;
  }
  op='+';
 }else{
  int plus=(part==1)!=(int)(x.u>>63);
  if(!v.m){
   if(plus)addChunk(&r,u.m,u.e);
  }else{
   product(&r,v.m,v.m,2*v.e);op=plus?'P':'N';
  }
 }
 U out=rounded(&r,&u,op,bits,neg);
 if(bits==23){FWord f;f.u=(unsigned)out;return f.f;}
 result.u=out;return result.d;
}
