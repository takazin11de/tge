// Collapse identity copies without renumbering IR or changing branch labels.
static void forwardCopies(void){
 int*map=mem((count+1)*sizeof(int));
 for(int i=1;i<=count;i++){
  Node*t=ir+i;map[i]=i;
  if(t->op==K)continue;
  t->a=map[t->a];t->b=map[t->b];
  if(t->op==ACAS)t->v=map[t->v];
  if(t->op==CALL)for(int j=0;j<(int)t->v;j++)t->args[j]=map[t->args[j]];
  if(t->op==CAST&&!t->live&&t->t==ir[t->a].t){
   map[i]=t->a;eraseIR(i);
  }
 }
 free(map);
}
static void pruneBlocks(CFG*g){
 int*edge=mem((count+1)*sizeof(int));
 for(int i=1;i<=count;i++){
  Node*t=ir+i;
  if(!g->b[g->at[i]].seen&&t->op!=ADDR){eraseIR(i);continue;}
  if(t->op==EDGE){
   if(ir[t->v].op!=PHI){eraseIR(i);continue;}
   edge[t->v]=edge[t->v]?-1:i;
  }
  if(t->op==PHI&&edge[i]>0){
   int k=edge[i];*t=(Node){.op=CAST,.t=t->t,.a=ir[k].a};eraseIR(k);
  }
 }
 free(edge);forwardCopies();
}
static void sweepIR(void){
 B*keep=mem(count+1);
 for(int i=count;i;i--){
  Node*t=ir+i;int op=t->op;
  if(t->live||op==STORE||op==COPY||op==CALL||op==AXCHG||op==ACAS||
     op==FENCE||op==SAVE_CONTEXT||op==RESTORE_CONTEXT||op==JMP||
     op==JZ||op==RET||op==LAB||(op==EDGE&&keep[t->v]))keep[i]=1;
  if(!keep[i]){eraseIR(i);continue;}
  if(op==K)continue;
  keep[t->a]=keep[t->b]=1;
  if(op==ACAS)keep[t->v]=1;
  if(op==CALL)for(int j=0;j<(int)t->v;j++)keep[t->args[j]]=1;
 }
 free(keep);
}
// Control dependence: collapse a conditional when both successors must
// reach the same live block via empty forward paths. Never bypass a cycle.
static int pruneControl(CFG*g){
 int*sink=mem((g->n+1)*sizeof(int)),changed=0;
 for(int j=g->n;j;j--){
  BasicBlock*b=g->b+j;
  int x=b->succ[0],y=b->succ[1],pure=1;
  for(int i=b->first;i<=b->end;i++){
   int op=ir[i].op;
   if(op!=LAB&&op!=JMP&&op!=JZ&&!(op==K&&ir[i].t==VOID)){pure=0;break;}
  }
  sink[j]=j;
  if(x&&y){
   if(x<=j||y<=j||sink[x]!=sink[y])continue;
   eraseIR(b->end);changed=1;
  }
  int s=x?x:y;
  if(pure&&s>j)sink[j]=sink[s];
 }
 free(sink);return changed;
}
// Compact only after convergence. EDGE targets point forward, so assign
// all indices before moving any nodes.
static void compactIR(void){
 int *map=mem((count+1)*sizeof(int));int next=0;
 for(int i=count;i;i--){
  Node*t=ir+i;
  if(t->op==K&&t->t==VOID)continue;
  if(t->op==JMP&&next&&ir[next].op==LAB&&ir[next].v==t->v){eraseIR(i);continue;}
  next=i;
 }
 int n=0;
 for(int i=1;i<=count;i++)if(ir[i].op!=K||ir[i].t!=VOID)map[i]=++n;
 for(int i=1;i<=count;i++)if(map[i]){
  Node*t=ir+i;
  if(t->op!=K){
   t->a=map[t->a];t->b=map[t->b];
   if(t->op==EDGE||t->op==ACAS)t->v=map[t->v];
   if(t->op==CALL)for(int j=0;j<(int)t->v;j++)t->args[j]=map[t->args[j]];
  }
  ir[map[i]]=*t;
 }
 count=n;free(map);
}
