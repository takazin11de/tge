// Keep the compile-time image separate from the address of each local instance.

static void markImage(int a,int at,int size){
 int*m=mem(2*sizeof(int));m[0]=at;m[1]=size;ir[a].args=m;
}
static int imageOffset(int a,int size){
 long long delta=0;
 while(a){
  Node*n=ir+a;
  if((n->op==ADDR||n->op==GLOBAL)&&n->args){
   if(delta<0||delta>n->args[1]-size)fail("constexpr index outside object");
   return n->args[0]+(int)delta;
  }
  if(n->op==CAST){a=n->a;continue;}
  if(n->op=='+'&&ir[n->b].op==K){
   long long step=(long long)ir[n->b].v;
   if(step>DATA_LIMIT||step< -DATA_LIMIT)fail("constant offset too large");
   delta+=step;a=n->a;continue;
  }
  break;
 }
 return -1;
}
static void verifyConstType(int t){
 if(ty[t].k==ARR)verifyConstType(ty[t].base);
 if(ty[t].k==REC)for(Field*f=ty[t].fields;f;f=f->next){
  if(f->vol||f->atomic)fail("invalid constexpr member");
  verifyConstType(f->t);
 }
}
static void constantRange(int t,int r){
 int src=ir[r].t;
 if(ir[r].op!=K)fail("constant required");
 if(pointer(t)&&ir[r].v)fail("constexpr pointer must be null");
 if(real(src)&&integral(t)){
  W rounded=norm(convert(ir[r].v,src,t),t);
  if(convert(rounded,t,src)!=ir[r].v&&(ir[r].v&~signbitof(src)))fail("inexact constexpr integer conversion");
 }
 if(real(t)&&integral(src)){
  W magnitude=ir[r].v;
  if(!uns(src)&&(magnitude>>63))magnitude=neg(magnitude);
  while(magnitude&&!(magnitude&1))magnitude>>=1;
  if(magnitude>>(frac(t)+1))fail("inexact constexpr floating conversion");
 }
 if(t==F32&&real(src)&&src!=F32&&!nanBits(src,ir[r].v)){
  W narrow=convert(ir[r].v,src,t);
  if(convert(narrow,t,src)!=ir[r].v)fail("inexact constexpr floating conversion");
 }
 if(integral(t)&&integral(src)){
  __int128 x=uns(src)?(__int128)ir[r].v:(long long)ir[r].v;
  __int128 limit=(__int128)1<<(precision(t)-!uns(t));
  if(x<(uns(t)?0:-limit)||x>=limit||(t==BOOL&&x>1))fail("constexpr value not representable");
 }
}
