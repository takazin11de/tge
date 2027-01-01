static Expr wideModify(Expr,int,Expr,int);
static int atomicAddress(int a){return a&&(pointeeQual[ir[a].t]&Q_ATOMIC);}
static int atomicType(int a){
 int k=ir[a].t,t=ty[k].base;
 if(!pointer(k)||!atomicAddress(a)||!ty[t].size||ty[t].k==ARR)
  fail("pointer to atomic object required");
 return t;
}
static int atomicBits(int r){
 int t=ir[r].t;
 if(!real(t))return r;
 int a=local(t);store(a,r);
 return load(cast(a,ptr(t==F32?UINT:U64)));
}
static int atomicModify(int a,int op,int operand,int post){
 int t=atomicType(a);
 Label*again=label();here(again);
 int old=load(a);
 int next=implicit(bin(op,old,operand),t);
 int seen=emit(ACAS,t,a,next,old);
 int x=atomicBits(old),y=atomicBits(seen);
 branch(JZ,bin(EE,x,y),again);
 return post?old:next;
}
// Evaluate the right operand once. Retry from the observed representation
// on contention; a component-by-component update would lose writes.
static Expr atomicComplexModify(Expr x,int op,Expr rhs){
 int t=x.t;
 if(cxBase[rhs.t]){
  int saved=temporaryRecord(rhs.t);copyRecord(rhs.t,saved,rhs);
  rhs=obj(saved,TEMPORARY);
 }else rhs=val(value(rhs));
 int old=temporaryRecord(t);copyRecord(t,old,x);
 Label*retry=label();here(retry);
 Expr next=cxConvert(t,cxBinary(op,obj(old,TEMPORARY),rhs));
 if(indirectRecord(t)){
  int ok=blockAtomic(t,x.a,old,next.a,1);branch(JZ,ok,retry);
 }else{
  int k=carrier(t),prior=load(cast(old,ptr(k)));
  int seen=emit(ACAS,k,cast(x.a,ptrq(k,Q_ATOMIC)),packRecord(t,next),prior);
  unpackRecord(old,t,seen);branch(JZ,bin(EE,prior,seen),retry);
 }
 return next;
}
static int orderArg(void){
 int r=assign();
 if(!integral(ir[r].t)||(ir[r].op==K&&ir[r].v>5))fail("memory order");
 return ir[r].op==K?(int)ir[r].v:-1;
}
static Expr atomicResult(int t,int r){
 if(!recordType(t))return val(r);
 int a=temporaryRecord(t);unpackRecord(a,t,r);return obj(a,TEMPORARY);
}
static Expr atomicBuiltin(char*op){
 need("(");
 if(EQ(op,"thread_fence")||EQ(op,"signal_fence")){
  int order=orderArg();need(")");
  if(EQ(op,"thread_fence")&&(order==5||order<0))emit(FENCE,VOID,0,0,0);
  return val(num(0));
 }
 if(EQ(op,"kill_dependency")){Expr x=expr(2);need(")");return x;}
 int a=assign(),t=atomicType(a);
 if(EQ(op,"is_lock_free")){need(")");return val(cn(BOOL,!indirectRecord(t)));}
 char*suffix=strstr(op,"_explicit");if(suffix)*suffix=0;
 int get=EQ(op,"load"),set=EQ(op,"store")||EQ(op,"init");
 int clear=EQ(op,"flag_clear"),flag=EQ(op,"flag_test_and_set");
 int cas=!strncmp(op,"compare_exchange_",17);
 if(!get&&(pointeeQual[ir[a].t]&1))fail("const atomic write");
 int original=t,expected=0,r=0,block=indirectRecord(t);
 if(cas){
  need(",");expected=assign();
  if(!pointer(ir[expected].t)||!compatible(ty[ir[expected].t].base,t)||
     (pointeeQual[ir[expected].t]&(1|Q_ATOMIC)))fail("expected pointer type");
 }
 if(clear||flag)r=num(flag);
 else if(!get){
  need(",");
  Expr desired=expr(2);
  if(wideType(t)||wideType(desired.t))desired=wideConvert(t,desired);
  else if(cxBase[t]||cxBase[desired.t])desired=cxConvert(t,desired);
  if(block){
   checkRecord(t,desired);
   r=temporaryRecord(t);copyRecord(t,r,desired);
  }else r=recordType(t)?packRecord(t,desired):value(desired);
 }
 int fetch=EQ(op,"fetch_add")?'+':EQ(op,"fetch_sub")?'-':EQ(op,"fetch_or")?'|':
           EQ(op,"fetch_and")?'&':EQ(op,"fetch_xor")?'^':0;
 if(recordType(t)){
  if(!(wideType(t)&&fetch)&&!(get||set||cas||EQ(op,"exchange")))fail("atomic aggregate operation");
  if(!block){
   t=carrier(t);a=cast(a,ptrq(t,Q_ATOMIC));
   if(expected)expected=cast(expected,ptr(t));
  }
 }
 int order=5;
 if(suffix){
  need(",");order=orderArg();
  if(get&&(order==3||order==4))fail("release order on atomic load");
  if((set||clear)&&(order==1||order==2||order==4))fail("acquire order on atomic store");
  if(cas){
   need(",");int failure=orderArg();
   if(failure==3||failure==4)fail("release order on compare-exchange failure");
   int permitted[]={0,1,2,0,2,5};
   if(order>=0&&failure>permitted[order])fail("failure order stronger than success");
  }
 }
 need(")");
 if(block){
  if(fetch)return wideModify(obj(a,0),fetch,obj(r,TEMPORARY),1);
  if(cas)return val(cast(blockAtomic(t,a,expected,r,1),BOOL));
  int result=set?0:temporaryRecord(t);
  int call=blockAtomic(t,a,result,r,0);
  return set?val(call):obj(result,TEMPORARY);
 }
 if(get)return atomicResult(original,load(a));
 if(set||clear){
  // TSO supplies release ordering for naturally aligned scalar stores.
  if(order==0||order==3||EQ(op,"init"))emit(STORE,VOID,a,implicit(r,t),0);
  else store(a,r);
  return val(num(0));
 }
 if(flag||EQ(op,"exchange"))return atomicResult(original,emit(AXCHG,t,a,implicit(r,t),0));
 if(cas){
  int old=load(expected),desired=implicit(r,t);
  int seen=emit(ACAS,t,a,desired,old);
  int x=atomicBits(old),y=atomicBits(seen);
  int equal=bin(EE,x,y);
  Label*done=label();branch(JZ,bin(EE,equal,num(0)),done);
  store(expected,seen);here(done);return val(cast(equal,BOOL));
 }
 if(!fetch)fail("unknown atomic operation");
 return val(atomicModify(a,fetch,r,1));
}
