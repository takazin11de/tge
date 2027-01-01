extern void free(void*);
// Validate virtual register references and the incoming edge copies
// used by each phi, before liveness and machine-code generation.
static void checkUse(int i,int r){
 if(r<1||r>=i||ir[r].t==VOID)fail("invalid SSA operand");
}
static void verifyIR(void){
 int*incoming=mem((count+1)*sizeof(int));
 for(int i=1;i<=count;i++){
  Node*n=ir+i;
  if(n->t<1||n->t>=nt)fail("invalid SSA type");
  if(n->op==K)continue;
  if(n->a)checkUse(i,n->a);
  if(n->b)checkUse(i,n->b);
  if(n->op==SAVE_CONTEXT||n->op==RESTORE_CONTEXT){
   if(!n->a||!pointer(ir[n->a].t)||n->v)fail("invalid jump environment");
   if(n->op==SAVE_CONTEXT){
    if(n->t!=INT||n->b)fail("invalid setjmp IR");
   }else if(n->t!=VOID||!n->b||ir[n->b].t!=INT)fail("invalid longjmp IR");
  }
  if(n->op==RET&&n->v&&
     (n->v!=16||!n->a||!pointer(ir[n->a].t)))fail("invalid wide return");
  if(n->op==CALL){
   if(n->b&&(n->t!=VOID||ir[n->b].op!=ADDR||ty[ty[ir[n->b].t].base].size!=16))
    fail("invalid wide result slot");
   if(n->v>128)fail("invalid call arity");
   for(int j=0;j<(int)n->v;j++)checkUse(i,n->args[j]);
  }
  if(n->op==ACAS)checkUse(i,n->v);
  if(n->op==EDGE){
   if(!n->v||n->v>(W)count||ir[n->v].op!=PHI||!n->a)fail("invalid SSA edge");
   Node*phi=&ir[n->v];
   if(phi->v){
    if(ir[n->a].t!=phi->t)fail("SSA incoming type");
    incoming[n->v]++;
   }else if(n->v<=(W)i||n->a!=(incoming[n->v]++?phi->b:phi->a))fail("misdirected SSA edge");
  }
  if(n->op==PHI&&!n->v&&(incoming[i]!=2||ir[n->a].t!=n->t||ir[n->b].t!=n->t))
   fail("inconsistent SSA join");
  if((n->op==JMP||n->op==JZ)&&(!n->v||!((Label*)n->v)->defined))fail("undefined branch target");
 }
 for(int i=1;i<=count;i++)if(ir[i].op==PHI&&ir[i].v){
  if(ir[i].a||ir[i].b||ir[i].v!=(W)incoming[i])fail("invalid SSA incoming count");
 }
 free(incoming);
}
