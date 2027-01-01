// Win64 passes these values indirectly and returns them in XMM0. Both
// limbs are ordinary unsigned scalar SSA values throughout arithmetic.
#include "../core/int128.h"
static Expr wideMake(int t,int lo,int hi){
 lo=cast(lo,U64);hi=cast(hi,U64);
 if(ir[lo].op==K&&ir[hi].op==K){
  used=align(used,16);
  int at=reserve(16),a=global(t,at);
  for(int i=0;i<8;i++){
   data[at+i]=ir[lo].v>>(i*8);data[at+8+i]=ir[hi].v>>(i*8);
  }
  markImage(a,at,16);return obj(a,TEMPORARY);
 }
 int a=temporaryRecord(t);
 store(offset(a,U64,0),lo);store(offset(a,U64,8),hi);
 return obj(a,TEMPORARY);
}
static int widePart(Expr x,int high){
 int at=imageOffset(x.a,16);
 if(at>=0){
  W bits=0;
  for(int i=0;i<8;i++)bits|=(W)data[at+high*8+i]<<(i*8);
  return cn(U64,bits);
 }
 int r=load(offset(x.a,U64,high*8));if(x.vol)ir[r].live=1;
 return r;
}
static int wideTruth(Expr x){
 x=atomicSnapshot(x);return truth(bin('|',widePart(x,0),widePart(x,1)));
}
// The layout engine and enumerator table use 64-bit indices. Never silently
// wrap a larger compile-time bound or enumerator into this representation.
static int wideIndex(Expr x){
 x=atomicSnapshot(x);
 int lo=widePart(x,0),hi=widePart(x,1);
 if(ir[lo].op==K&&ir[hi].op==K){
  W fill=(!wideUnsigned(x.t)&&(ir[lo].v>>63))?~0ULL:0;
  if(ir[hi].v!=fill)fail("integer outside supported index range");
 }
 return wideUnsigned(x.t)?lo:cast(lo,I64);
}
static TgePair wideImage(Expr x){
 TgePair z;
 int a=widePart(x,0),b=widePart(x,1);z.lo=ir[a].v;z.hi=ir[b].v;
 return z;
}
static Expr wideHelper(int t,Expr x,Expr y,int op){
 int code=op|(wideUnsigned(t)?0:TGE_SIGNED128);
 if(imageOffset(x.a,16)>=0&&imageOffset(y.a,16)>=0){
  TgePair a=wideImage(x),b=wideImage(y);
  if(!skipped&&(op==TGE_DIV128||op==TGE_REM128)&&!(b.lo|b.hi))fail("division by zero");
  if(!skipped&&(op==TGE_LSL128||op==TGE_RSH128)&&(b.hi||b.lo>=128))fail("128-bit shift count");
  TgePair r=tgeEval128(a,b,code);
  return wideMake(t,cn(U64,r.lo),cn(U64,r.hi));
 }
 if(target)target->library("tgecrt");
 int dst=temporaryRecord(t),*args=mem(4*sizeof(int));
 args[0]=dst;args[1]=x.a;args[2]=y.a;args[3]=num(code);
 int bytes=argumentBytes(4);if(outgoing<bytes)outgoing=bytes;
 int call=emit(CALL,VOID,0,0,4);ir[call].args=args;ir[call].s="__tge_i128";
 return obj(dst,TEMPORARY);
}
static int wideReinterpret(int r,int t){
 if(ir[r].op==K)return cn(t,ir[r].v);
 int a=local(ir[r].t);store(a,r);return load(cast(a,ptr(t)));
}
static Expr wideConvert(int t,Expr x){
 x=atomicSnapshot(x);
 if(wideType(t)){
  if(wideType(x.t)){
   if(x.t==t)return x;
   return wideMake(t,widePart(x,0),widePart(x,1));
  }
  int r=value(x),b=ir[r].t;
  if(real(b)){
   if(ir[r].op==K&&ir[r].b==FP_LITERAL)ir[r].b=FP_CAST_OPERAND;
   Expr raw=wideMake(t,wideReinterpret(r,b==F32?UINT:U64),num(0));
   return wideHelper(t,raw,raw,b==F32?TGE_FROM32:TGE_FROM64);
  }
  if(!integral(b))fail("integer or real operand required for __int128");
  int lo=cast(r,U64),hi=uns(b)?num(0):bin(SHR,cast(lo,I64),num(63));
  return wideMake(t,lo,hi);
 }
 if(t==BOOL)return val(wideTruth(x));
 if(real(t)){
  Expr raw=wideHelper(x.t,x,x,t==F32?TGE_TO32:TGE_TO64);
  return val(wideReinterpret(cast(widePart(raw,0),t==F32?UINT:U64),t));
 }
 if(!integral(t))fail("invalid __int128 conversion");
 return val(cast(widePart(x,0),t));
}
static int wideCommon(int t,int u){
 if(real(t)||real(u))return real(t)?t:u;
 if((!wideType(t)&&!integral(t))||(!wideType(u)&&!integral(u)))fail("invalid __int128 operand");
 return wideKind(wideUnsigned(t)||wideUnsigned(u));
}
static Expr wideBinary(int op,Expr x,Expr y){
 if((op==SHL||op==SHR)&&!wideType(x.t))
  return val(bin(op,promoted(x),value(wideConvert(U64,y))));
 if(pointer(x.t)&&(op=='+'||op=='-'))return val(bin(op,value(x),value(wideConvert(I64,y))));
 if(pointer(y.t)&&op=='+')return val(bin(op,value(y),value(wideConvert(I64,x))));
 int t=wideCommon(x.t,y.t);
 if(real(t)){
  if(wideType(x.t))x=wideConvert(t,x);
  else y=wideConvert(t,y);
  return val(bin(op,value(x),value(y)));
 }
 if(op==SHL||op==SHR)t=x.t;
 x=wideConvert(t,x);y=wideConvert(t,y);
 if(op=='*'||op=='/'||op=='%'||op==SHL||op==SHR)
  return wideHelper(t,x,y,op=='*'?TGE_MUL128:op=='/'?TGE_DIV128:op=='%'?TGE_REM128:op==SHL?TGE_LSL128:TGE_RSH128);
 int a=widePart(x,0),b=widePart(x,1),c=widePart(y,0),d=widePart(y,1);
 if(comparison(op)){
  if(op==EE||op==NE)return val(bin(op==EE?'&':'|',bin(op,a,c),bin(op,b,d)));
  if(!wideUnsigned(t)){b=cast(b,I64);d=cast(d,I64);}
  int high=bin(op==LE?'<':op==GE?'>':op,b,d);
  return val(bin('|',high,bin('&',bin(EE,b,d),bin(op,a,c))));
 }
 if(op!='+'&&op!='-'&&op!='|'&&op!='&'&&op!='^')fail("invalid __int128 operation");
 int lo=bin(op,a,c),hi=bin(op,b,d);
 if(op=='+')hi=bin('+',hi,bin('<',lo,a));
 if(op=='-')hi=bin('-',hi,bin('<',a,c));
 return wideMake(t,lo,hi);
}
