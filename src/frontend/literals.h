// Exact conversion of decimal and hexadecimal literals. Digits beyond
// 1100 significant places can only affect a binary64 midpoint by stickiness.
typedef struct {int n; U v[224];} Big;
static void scale(Big*x,U factor,U carry){
 for(int i=0;i<x->n;i++){
  W a=(W)x->v[i]*factor+carry;
  x->v[i]=a;carry=a>>32;
 }
 if(carry){
  if(x->n>=224)fail("literal workspace");
  x->v[x->n++]=carry;
 }
}
static int compareBig(Big*x,Big*y){
 if(x->n!=y->n)return x->n-y->n;
 for(int i=x->n-1;i>=0;i--)if(x->v[i]!=y->v[i])return x->v[i]>y->v[i]?1:-1;
 return 0;
}
static void subtractBig(Big*x,Big*y){
 W borrow=0;
 for(int i=0;i<x->n;i++){
  W a=x->v[i]-borrow-(i<y->n?y->v[i]:0);
  x->v[i]=a;borrow=a>>63;
 }
 while(x->n&&!x->v[x->n-1])x->n--;
}
static W literalBits(int t,char*start,char*stop,int base,int e){
 static Big n,d;
 n.n=0;d.n=1;d.v[0]=1;
 int fraction=0,count=0,sticky=0,step=base==16?4:1;
 for(char*q=start;q<stop;q++){
  if(*q==39)continue;
  if(*q=='.'){fraction=1;continue;}
  int z=hex(*q);
  if(fraction)e-=step;
  if(!z&&!count)continue;
  if(count==1100){e+=step;sticky|=z!=0;continue;}
  scale(&n,base,z);count++;
 }
 if(!n.n)return 0;
 if(base==10){
  if(count+e>310)return infinity(t);
  if(count+e< -325)return 0;
  while(e>0){scale(&n,10,0);e--;}
  while(e<0){scale(&d,10,0);e++;}
 }else{
  if(4*count+e>1030)return infinity(t);
  if(4*count+e< -1076)return 0;
 }
 while(compareBig(&n,&d)>=0){scale(&d,2,0);e++;}
 while(compareBig(&n,&d)<0){scale(&n,2,0);e--;}
 W prefix=0;
 for(int i=0;i<57;i++){
  prefix<<=1;
  if(compareBig(&n,&d)>=0){subtractBig(&n,&d);prefix++;}
  scale(&n,2,0);
 }
 return pack(t,prefix|!!(sticky||n.n),1,e-56,0);
}
static int number(void){
 int base=take("0b")||take("0B")?2:take("0x")||take("0X")?16:10;
 char*start=p;
 int dot=0,any=0,ex=0,e=0;
 while(*p){
  if(*p=='.'&&base!=2&&!dot){dot=1;p++;continue;}
  if(hex(*p)>=base)break;
  any=1;p++;
  if(*p==39&&hex(p[1])<base)p++;
 }
 if(!any)fail("numeric literal");
 char*stop=p;
 if((base==10&&(*p|32)=='e')||(base==16&&(*p|32)=='p')){
  ex=1;p++;int minus=*p=='-';if(minus||*p=='+')p++;
  if(!digit(*p))fail("exponent digits");
  while(digit(*p)){
   if(e<100000000)e=e*10+*p-'0';
   p++;if(*p==39&&digit(p[1]))p++;
  }
  if(minus)e=-e;
 }
 if(dot||ex){
  if(base==16&&!ex)fail("hex float requires a binary exponent");
  int t=F64;
  if((*p|32)=='f'){t=F32;p++;}else if((*p|32)=='l'){t=LD;p++;}
  if(id(*p)||*p==39)fail("floating suffix");
  return cn(t,literalBits(t,start,stop,base,e));
 }
 if(base==10&&*start=='0')base=8;
 Wide x=0;
 for(char*q=start;q<stop;q++)if(*q!=39){
  int v=hex(*q);if(v>=base)fail("integer digit");
  x=x*base+v;if(x>>64)fail("integer range");
 }
 int u=0,l=0,wb=0;
 if((*p|32)=='u'){u=1;p++;}
 if(!strncmp(p,"wb",2)||!strncmp(p,"WB",2)){wb=1;p+=2;}
 else if((*p|32)=='l'){int c=*p++;l=1;if(*p==c){p++;l++;}}
 if(!u&&(*p|32)=='u'){u=1;p++;}
 if(id(*p)||*p==39)fail("integer suffix");
 if(wb){
  int w=1;for(W y=x;y>1;y>>=1)w++;
  return cn(bitType(w+!u,u),x);
 }
 if(!u&&base==10&&x>>63)fail("signed literal range");
 if(ppMode||l==2||x>0xffffffffULL||(!u&&base==10&&x>2147483647))return cn(u||x>>63?U64:I64,x);
 return cn((l?LONG:INT)+(u||x>2147483647?1:0),x);
}
