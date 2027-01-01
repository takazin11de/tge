// Translate C expressions using the selected ABI.
static int returnAddress;
enum { TEMPORARY=2 };

static int recordType(int t){return ty[t].k==REC;}

static int carrier(int t){return recordType(t)?abi->recordCarrier(t):t;}
static int indirectRecord(int t){return recordType(t)&&ty[carrier(t)].k==PTR;}

static void checkRecord(int t,Expr x){
 if(!recordType(t)||x.t!=t||!x.a)fail("incompatible aggregate value");
 if(!ty[t].size)fail("incomplete aggregate");
}

static int temporaryRecord(int t){
 locals=align(locals,abi->copyAlign);
 return local(t);
}

// Emit an ordinary four-argument call so IR and COFF keep the dependency
// even when no public standard library header was included.
static int blockAtomic(int t,int address,int out,int in,int compare){
 if(target)target->library("tgecrt");
 int *args=mem(4*sizeof(int));
 args[0]=address;
 args[1]=out?out:cn(ptr(VOID),0);
 args[2]=in?in:cn(ptr(VOID),0);
 args[3]=cn(model->sizeType,ty[t].size);
 int bytes=argumentBytes(4);if(bytes>outgoing)outgoing=bytes;
 int r=emit(CALL,compare?INT:VOID,0,0,4);
 ir[r].args=args;ir[r].s=compare?"__tge_atomic_compare":"__tge_atomic_block";
 return r;
}

static void copyRecord(int t,int dst,Expr source){
 checkRecord(t,source);
 int qa=pointeeQual[ir[dst].t]&Q_ATOMIC,qb=pointeeQual[ir[source.a].t]&Q_ATOMIC;
 if(qa||qb){
  if(indirectRecord(t)){
   int src=source.a;
   if(qb){
    int tmp=qa?temporaryRecord(t):dst;
    blockAtomic(t,src,tmp,0,0);src=tmp;
   }
   if(qa)blockAtomic(t,dst,0,src,0);
   return;
  }
  int k=carrier(t),r=load(cast(source.a,ptrq(k,qb)));
  store(cast(dst,ptrq(k,qa)),r);return;
 }
 emit(COPY,VOID,dst,source.a,ty[t].size);
}

// An atomic lvalue must be read as one object, even if its components
// will be used by separate scalar IR operations.
static Expr atomicSnapshot(Expr x){
 if(recordType(x.t)&&x.a&&(pointeeQual[ir[x.a].t]&Q_ATOMIC)){
  int dst=temporaryRecord(x.t);
  copyRecord(x.t,dst,x);return obj(dst,TEMPORARY);
 }
 return x;
}

#include "wide_expr.h"
#include "complex_expr.h"

static int packRecord(int t,Expr x){
 checkRecord(t,x);
 return load(cast(x.a,ptrq(carrier(t),pointeeQual[ir[x.a].t]&Q_ATOMIC)));
}

static void unpackRecord(int dst,int t,int r){
 store(cast(dst,ptr(carrier(t))),r);
}

// Each indirect argument gets its own snapshot, even for f(x,x).
static int argumentValue(int t,Expr x,int extra){
 if(wideType(t)||wideType(x.t))x=wideConvert(t,x);
 else if(cxBase[t]||cxBase[x.t])x=cxConvert(t,x);
 if(recordType(t)){
  checkRecord(t,x);
  if(!indirectRecord(t))return packRecord(t,x);
  int tmp=temporaryRecord(t);
  copyRecord(t,tmp,x);
  return tmp;
 }
 if(recordType(x.t))fail("aggregate passed to scalar parameter");
 int r=extra?promoted(x):value(x);
 if(!extra)return implicit(r,t);
 if(ir[r].t==F32)return cast(r,F64);
 if(ir[r].t<INT)return cast(r,INT);
 return r;
}

static Expr call(char*s,Fn*f,int target){
 if(!f)fail("not callable");
 int*args=mem(128*sizeof(int)),k=0;
 int vectorResult=wideType(f->t),hidden=!vectorResult&&indirectRecord(f->t);
 int dst=recordType(f->t)?temporaryRecord(f->t):0;
 if(hidden)args[0]=dst;
 if(!take(")")){
  do{
   if(k>=127)fail("argument limit");
   Expr actual=expr(2);
   int extra=k>=f->n;
   if(extra&&!f->varargs)fail("argument count");
   args[k+hidden]=argumentValue(extra?actual.t:f->params[k],actual,extra);
   k++;
  }while(take(","));
  need(")");
 }
 if(k<f->n)fail("argument count");
 if(!target&&f->varargs&&!hidden)checkFormat(s,args,k);
 int slots=k+hidden;
 int bytes=argumentBytes(slots);if(outgoing<bytes)outgoing=bytes;
 int r=emit(CALL,vectorResult?VOID:carrier(f->t),target,vectorResult?dst:0,slots);
 ir[r].s=s;ir[r].args=args;
 if(!dst)return val(r);
 if(!hidden&&!vectorResult)unpackRecord(dst,f->t,r);
 return obj(dst,TEMPORARY);
}

static int returnValue(int t,Expr x){
 if(wideType(t)||wideType(x.t))x=wideConvert(t,x);
 else if(cxBase[t]||cxBase[x.t])x=cxConvert(t,x);
 if(!recordType(t)){
  if(recordType(x.t))fail("aggregate returned from scalar function");
  return implicit(value(x),t);
 }
 if(wideType(t))return x.a;
 if(!returnAddress)return packRecord(t,x);
 copyRecord(t,returnAddress,x);
 return returnAddress; // Echo the hidden destination pointer in RAX.
}

// The indirect parameter already points to the caller's private copy.
static void receiveParameter(Var*v,int slot){
 int t=v->t;
 int r=emit(ARG,carrier(t),0,0,slot);
 if(indirectRecord(t))v->addr=r;
 else{
  v->addr=local(t);
  if(recordType(t))unpackRecord(v->addr,t,r);
  else store(v->addr,r);
 }
}

static Expr variadicValue(int t,int slot){
 if(!recordType(t))return val(load(cast(slot,ptr(t))));
 int address=indirectRecord(t)?load(cast(slot,ptr(ptr(t)))):cast(slot,ptr(t));
 return obj(address,TEMPORARY);
}

// A mismatched prototype in another translation unit could turn an integer
// into a destination pointer. Check aggregate ABI shapes before linking.
typedef struct AbiUse { Fn *fn; struct AbiUse *next; } AbiUse;
static AbiUse *uses;
static void checkAggregateABI(Fn *f){
 for(AbiUse*u=uses;u;u=u->next){
  Fn*g=u->fn;
  if(!EQ(f->link,g->link))continue;
  if(!matchingTypes(f->t,g->t,0))fail("incompatible function return type");
  if(f->n!=g->n||f->varargs!=g->varargs)fail("incompatible function prototypes");
  for(int i=0;i<f->n;i++)
   if(!matchingTypes(f->params[i],g->params[i],0))fail("incompatible function parameter type");
 }
 AbiUse*u=mem(sizeof *u);u->fn=mem(sizeof *f);*u->fn=*f;u->next=uses;uses=u;
}
