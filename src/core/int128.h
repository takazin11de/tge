// Portable two-limb arithmetic shared by constant evaluation and libtgecrt.
// Only unsigned 64-bit operations are required, including for signed division.
typedef unsigned long long TgeWord;
typedef struct {TgeWord lo,hi;} TgePair;
enum { TGE_MUL128=1,TGE_DIV128,TGE_REM128,TGE_LSL128,TGE_RSH128,
       TGE_TO32,TGE_TO64,TGE_FROM32,TGE_FROM64,TGE_SIGNED128=16 };
static TgePair tgeNeg128(TgePair a){
 a.lo=0-a.lo;a.hi=~a.hi+(a.lo==0);return a;
}
static TgePair tgeShift128(TgePair x,unsigned n,int right,int sign){
 TgePair r={0,0};
 TgeWord fill=sign&&x.hi>>63?~0ULL:0;
 n&=127;
 if(!n)return x;
 if(!right){
  if(n>=64)r.hi=x.lo<<(n-64);
  else{r.lo=x.lo<<n;r.hi=(x.hi<<n)|(x.lo>>(64-n));}
 }else{
  if(n>=64){
   r.hi=fill;r.lo=x.hi>>(n-64);
   if(n>64)r.lo|=fill<<(128-n);
  }else{r.lo=(x.lo>>n)|(x.hi<<(64-n));r.hi=(x.hi>>n)|(fill<<(64-n));}
 }
 return r;
}
static TgePair tgeProduct128(TgePair x,TgePair y){
 TgeWord a=(unsigned)x.lo,b=x.lo>>32,c=(unsigned)y.lo,d=y.lo>>32;
 TgeWord low=a*c,m=b*c+(low>>32),k=a*d+(unsigned)m;
 TgePair r={x.lo*y.lo,x.hi*y.lo+y.hi*x.lo+b*d+(m>>32)+(k>>32)};
 return r;
}
static TgePair tgeDivide128(TgePair x,TgePair y,int rem,int sign){
 int sx=sign&&x.hi>>63,sy=sign&&y.hi>>63;
 if(sx)x=tgeNeg128(x);
 if(sy)y=tgeNeg128(y);
 TgePair q={0,0},r={0,0};
 for(int i=0;i<128;i++){
  r.hi=(r.hi<<1)|(r.lo>>63);r.lo=(r.lo<<1)|(x.hi>>63);
  x.hi=(x.hi<<1)|(x.lo>>63);x.lo<<=1;
  q.hi=(q.hi<<1)|(q.lo>>63);q.lo<<=1;
  if(r.hi>y.hi||(r.hi==y.hi&&r.lo>=y.lo)){
   r.hi-=y.hi+(r.lo<y.lo);r.lo-=y.lo;q.lo|=1;
  }
 }
 if(rem)return sx?tgeNeg128(r):r;
 return sx!=sy?tgeNeg128(q):q;
}
// Binary32/64 conversion. Keep guard and sticky bits for ties-to-even.
static TgePair tgeFloat128(TgePair x,int f,int sign,int toFloat){
 int bias=f==23?127:1023,top=f==23?31:63;
 TgePair r={0,0};
 if(!toFloat){
  int e=(int)((x.lo>>f)&(2*bias+1))-bias;
  if(e<0||e>127)return r;
  r.lo=(1ULL<<f)|(x.lo&((1ULL<<f)-1));
  r=tgeShift128(r,e<f?f-e:e-f,e<f,0);
  if((x.lo>>top)&1)r=tgeNeg128(r);
  return r;
 }
 if(!(x.lo|x.hi))return r;
 int negative=sign&&x.hi>>63;
 if(negative)x=tgeNeg128(x);
 int e=0,sticky=0,guard=0;
 while(x.hi||x.lo>=(2ULL<<f)){
  sticky|=guard;guard=(int)(x.lo&1);
  x.lo=(x.lo>>1)|(x.hi<<63);x.hi>>=1;e++;
 }
 e+=f;
 while(x.lo<(1ULL<<f)){x.lo<<=1;e--;}
 if(guard&&(sticky||(x.lo&1)))x.lo++;
 r.lo=((TgeWord)negative<<top)|(((TgeWord)(e+bias-1)<<f)+x.lo);
 return r;
}
static TgePair tgeEval128(TgePair x,TgePair y,int code){
 int op=code&15,s=code&TGE_SIGNED128;
 if(op==TGE_MUL128)return tgeProduct128(x,y);
 if(op==TGE_DIV128||op==TGE_REM128)return tgeDivide128(x,y,op==TGE_REM128,s);
 if(op==TGE_LSL128||op==TGE_RSH128)return tgeShift128(x,(unsigned)y.lo,op==TGE_RSH128,s);
 return tgeFloat128(x,(op==TGE_TO32||op==TGE_FROM32)?23:52,s,op<=TGE_TO64);
}
