// All return paths in one function restore the same Win64 frame. Keep
// result setup on each path and share only the restore/add/ret sequence.
static Label returnSite;
static void emitReturn(void){
 if(compactCode()&&returnSite.at){
  localBranch(-1,&returnSite);
 }else{
  returnSite.at=pos;returnSite.defined=1;
  restoreSaved();byte(0xc3);
 }
 cached=0;
}

// Only ordinary 32-bit integer producers may leave their high half
// unspecified. A single full-width consumer vetoes the optimization.
static B*lowOnly;
static void analyzeWidths(void){
 lowOnly=mem(count+1);
 for(int i=1;i<=count;i++){
  int t=underlying(ir[i].t);
  if(t==INT||t==LONG||t==UINT||t==ULONG)lowOnly[i]=1;
 }
 int args[132];
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;int op=t->op,n=rangeUses(t,args);
  for(int j=0;j<n;j++){
   int a=args[j];
   if(op==STORE&&j==1)continue;
   if(comparison(op)&&shortInteger(ir[t->a].t))continue;
   if((op=='+'||op=='-'||op=='*'||op=='&'||op=='|'||op=='^')&&
      shortInteger(ir[t->a].t)&&shortInteger(t->t))continue;
   lowOnly[a]=0;
  }
 }
}
// One-use RIP-relative address followed by a pointer reinterpretation.
// Materialize the address in the cast's register, keeping the relocation.
static int foldAddress(int i){
 if(!locations||!useDirectRegisters||i>=count)return 0;
 int next=i+1;
 while(next<=count&&!ir[next].live)next++;
 if(next>count)return 0;
 Node*t=ir+i,*c=ir+next;
 if((t->op!=GLOBAL&&t->op!=FADDR)||c->op!=CAST||c->a!=i||
    !c->live||!pointer(c->t)||!pointer(t->t))return 0;
 int rd=gpLocation(next);if(rd<0)return 0;
 rex(1,rd,0);pair(0x8d,5+8*(rd&7));
 if(t->op==GLOBAL)reference(t->v);
 else{
  fix=growTable(fix,nfix,&fixCap,sizeof *fix);
  fix[nfix++]=(Symbol){t->s,pos,-1};word(0);
 }
 cached=0;return next;
}

// Walk the entry prefix before any branch or arbitrary instruction.
// Preserve a home slot if a preceding assignment destroys its source.
static void registerArgs(int*direct){
 if(!compactCode()||!useDirectRegisters||variadic||!locations)return;
 int uses[4]={0};W written=0;
 for(int i=1;i<=count;i++)if(ir[i].live&&ir[i].op==ARG&&ir[i].v<4)uses[ir[i].v]++;
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;if(t->op!=ARG)break;
  int r=gpLocation(i),fp=fpLocation(i);
  if(t->v<4&&uses[t->v]==1){
   if((r>=0&&!(written>>abi->registers[t->v]&1))||
      (fp>=0&&optLevel>=2&&abiColors))direct[t->v]=i;
  }
  if(r>=0)written|=1ULL<<r;
  if(optLevel<2||!abiColors)break;
 }
}
