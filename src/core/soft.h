// Integer target operations, independent of host signed overflow.
typedef unsigned __int128 Wide;
static W add(W a,W b){while(b){W c=(a&b)<<1;a^=b;b=c;}return a;}
static W neg(W a){return add(~a,1);}
static W mul(W a,W b){W r=0;for(;b;b>>=1,a<<=1)if(b&1)r=add(r,a);return r;}
static W divide(W a,W b,int mod,int u){
 int x=!u&&(a>>63),y=!u&&(b>>63);W q=0;Wide r=0;
 if(!b)fail("division by zero");
 if(x)a=neg(a);
 if(y)b=neg(b);
 for(int i=63;i>=0;i--){
  r=r*2+((a>>i)&1);
  if(r>=b){r-=b;q|=1ULL<<i;}
 }
 return mod?(x?neg(r):r):((x^y)?neg(q):q);
}
// Binary32/64. Keep exact rational numerator and denominator
// through normalization and round once, ties to even.
static int frac(int t){return t==F32?23:52;}
static W signbitof(int t){return t==F32?1ULL<<31:1ULL<<63;}
static int bias(int t){return t==F32?127:1023;}
static W infinity(int t){return signbitof(t)-(1ULL<<frac(t));}
static W quietNan(int t){return infinity(t)|(1ULL<<(frac(t)-1));}
static int nanBits(int t,W a){return (a&~signbitof(t))>infinity(t);}
// n and d are at most 112 significant bits. Never form a host FP value.
static W pack(int t,Wide n,Wide d,int e,int sign){
 W s=sign?signbitof(t):0;
 if(!d)return n?s|infinity(t):quietNan(t);
 if(!n)return s;
 while(n<d){n<<=1;e--;}
 while(n>=2*d){d<<=1;e++;}
 int f=frac(t),b=bias(t),keep=f;
 if(e>b)return s|infinity(t);
 if(e<1-b)keep-=1-b-e;
 if(keep<0)return s|(keep==-1&&n>d);
 W m=1;n-=d;
 for(int i=0;i<keep;i++){n*=2;m*=2;if(n>=d){n-=d;m++;}}
 if(n*2>d||(n*2==d&&(m&1)))m++;
 if(keep<f)return s|m; // Can round up into the smallest normal.
 if(m==2ULL<<f){m>>=1;e++;}
 if(e>b)return s|infinity(t);
 return s|((W)(e+b)<<f)|(m&((1ULL<<f)-1));
}
static W mant(int t,W a){
 W h=1ULL<<frac(t),v=a&~signbitof(t);
 return v<h?v:(v&(h-1))|h;
}
static int exponent(int t,W a){
 int be=(int)((a&~signbitof(t))>>frac(t));
 return (be?be:1)-bias(t)-frac(t);
}
static W fp(int op,int t,W a,W b){
 W bit=signbitof(t),inf=infinity(t),ax=a&~bit,ay=b&~bit;
 int s=!!((a^b)&bit);
 W sign=s?bit:0;
 if(nanBits(t,a)||nanBits(t,b))return quietNan(t);
 if(op=='*'){
  if((ax==inf&&!ay)||(ay==inf&&!ax))return quietNan(t);
  if(ax==inf||ay==inf)return sign|inf;
 }else if(op=='/'){
  if((ax==inf&&ay==inf)||(!ax&&!ay))return quietNan(t);
  if(ax==inf||!ay)return sign|inf;
  if(ay==inf)return sign;
 }else{
  if(op=='-')b^=bit;
  if(ax==inf&&ay==inf&&((a^b)&bit))return quietNan(t);
  if(ax==inf)return a;
  if(ay==inf)return b;
 }
 Wide x=mant(t,a),y=mant(t,b);int i=exponent(t,a),j=exponent(t,b);
 if(op=='*')return pack(t,x*y,1,i+j,s);
 if(op=='/')return pack(t,x,y,i-j,s);
 if(i<j)return fp('+',t,b,a);
 if(!x&&!y)return a&b&bit;
 if(!y||i-j>frac(t)+3)return a;
 x<<=i-j;
 if(!((a^b)&bit))return pack(t,x+y,1,j,!!(a&bit));
 return x==y?0:x>y?pack(t,x-y,1,j,!!(a&bit)):pack(t,y-x,1,j,!!(b&bit));
}
static W tryConvert(W v,int a,int t,int *ok){
 *ok=1;
 if(real(a)){
  W x=mant(a,v);int e=exponent(a,v),s=!!(v&signbitof(a));
  if(t==BOOL)return !!(v&~signbitof(a));
  if(real(t)){
   if(nanBits(a,v))return quietNan(t);
   if((v&~signbitof(a))==infinity(a))return (s?signbitof(t):0)|infinity(t);
   return pack(t,x,1,e,s);
  }
  if(e>=64-frac(a)){*ok=0;return 0;}
  W y=e<=-64?0:e<0?x>>-e:x<<e;
  int bits=widths[t]?widths[t]:8*ty[t].size;
  Wide limit=(Wide)1<<(bits-!uns(t));
  if((s&&uns(t)&&y)||(s?y>limit:y>=limit)){*ok=0;return 0;}
  return s?neg(y):y;
 }
 if(real(t)){
  int s=!uns(a)&&(v>>63);return pack(t,s?neg(v):v,1,0,s);
 }
 return v;
}
static W convert(W v,int a,int t){
 int ok;W result=tryConvert(v,a,t,&ok);
 if(!ok)fail("float conversion range");
 return result;
}
static W calculate(int op,int t,W x,W y){
 int u=uns(t);
 if(real(t)){
  if(op=='+'||op=='-'||op=='*'||op=='/')return fp(op,t,x,y);
  if(nanBits(t,x)||nanBits(t,y))return op==NE;
  W s=signbitof(t);
  x=x&s?s-(x^s):s+x;y=y&s?s-(y^s):s+y;u=1;
 }
 int less=u?x<y:(long long)x<(long long)y;
 switch(op){
 case '+':return add(x,y);case '-':return add(x,neg(y));case '*':return mul(x,y);
 case '%':case '/':return divide(x,y,op=='%',u);
 case '&':return x&y;case '|':return x|y;case '^':return x^y;
 case SHL:return x<<(y&63);case SHR:return u?x>>(y&63):(W)((long long)x>>(y&63));
 case EE:return x==y;case NE:return x!=y;case LE:return less||x==y;
 case GE:return !less;case '<':return less;case '>':return !less&&x!=y;
 default:fail("operator");return 0;
 }
}
