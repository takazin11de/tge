// IR operand visitation, including implicit call and atomic operands.
// Incoming copies define the phi's location on the predecessor edge.
static int rangeUses(Node*t,int*out){
 int n=0;
 if(t->op==K||t->op==PHI)return 0;
 if(t->a)out[n++]=t->a;
 if(t->b)out[n++]=t->b;
 if(t->op==ACAS)out[n++]=(int)t->v;
 if(t->op==CALL)for(int j=0;j<(int)t->v;j++)out[n++]=t->args[j];
 return n;
}
static int rangeDef(int i){
 Node*t=ir+i;
 return t->op==EDGE?(int)t->v:t->op==PHI?0:i;
}
#include "loop_weights.h"
// Estimated spill traffic = weighted definitions (stores) and uses
// (reloads). Each extra natural-loop level multiplies the weight by 8,
// capped at depth four. Ignore operands folded into machine instructions.
static void addSpillCost(ColorNode*v,int i,W weight){
 if(!v[i].bank)return;
 W limit=1ULL<<40;
 if(v[i].cost<=limit-weight)v[i].cost+=weight;
 else v[i].cost=limit;
}
static int estimateSpillCosts(CFG*g,ColorNode*v,B*skip){
 B*depth=loopDepths(g);
 int deepest=0;
 for(int j=1;j<=g->n;j++){
  if(depth[j]>deepest)deepest=depth[j];
  W w=1ULL<<(3*depth[j]);
  for(int i=g->b[j].first;i<=g->b[j].end;i++)if(ir[i].live){
   Node*t=ir+i;
   addSpillCost(v,rangeDef(i),w);
   if(t->op==K||t->op==PHI)continue;
   if(t->a&&!(skip[i]&1))addSpillCost(v,t->a,w);
   if(t->b&&!(skip[i]&2))addSpillCost(v,t->b,w);
   if(t->op==ACAS)addSpillCost(v,t->v,w);
   if(t->op==CALL)for(int k=0;k<(int)t->v;k++)addSpillCost(v,t->args[k],w);
  }
 }
 free(depth);return deepest;
}
#include "../regalloc/coalesce.h"
static int twoAddress(int op){
 return op=='+'||op=='-'||op=='*'||op=='&'||op=='|'||op=='^'||op==SHL||op==SHR;
}
static int commutativeInt(int op){
 return op=='+'||op=='*'||op=='&'||op=='|'||op=='^';
}
static void coalesceRanges(ColorNode*v,ColorEdge*e,char*name,W*volatileColors){
 Affinities a={0};a.edge=mem((4*count+1)*sizeof *a.edge);a.head=mem((count+1)*sizeof(int));
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;
  if(t->op==EDGE)preferColor(&a,v,t->v,t->a,4);
  else if(t->op==CAST&&real(t->t)==real(ir[t->a].t)&&(!real(t->t)||t->t==ir[t->a].t))
   preferColor(&a,v,i,t->a,4);
  else if(useDirectRegisters&&(twoAddress(t->op)||(real(t->t)&&t->op=='/'))){
   preferColor(&a,v,i,t->a,1);
   if(!real(t->t)&&commutativeInt(t->op))preferColor(&a,v,i,t->b,1);
  }
 }
 int before=0,copies=0;
 if(regallocReport)for(int h=1;h<=a.n;h+=2)
  if(v[a.edge[h].from].color==v[a.edge[h].to].color){
   before++;if(a.edge[h].weight==4)copies++;
  }
 coalesceColors(&a,v,e,volatileColors);
 if(regallocReport){
  int after=0,afterCopies=0;
  for(int h=1;h<=a.n;h+=2)if(v[a.edge[h].from].color==v[a.edge[h].to].color){
   after++;if(a.edge[h].weight==4)afterCopies++;
  }
  printf("coalesce %s matched=%d->%d copies=%d->%d\n",name,before,after,copies,afterCopies);
 }
 free(a.edge);free(a.head);
}
static void setRange(W*p,int id){p[id/64]|=1ULL<<(id%64);}
static void clearRange(W*p,int id){p[id/64]&=~(1ULL<<(id%64));}
static int hasRange(W*p,int id){return (p[id/64]>>(id%64))&1;}
// Solve live-in = use | (live-out - def) to a fixed point over the CFG.
// Limit pathological graph sizes and iteration work; caller can spill or
// select its conservative local allocator when the budget is exceeded.
#include "../regalloc/compact_registers.h"
static int globalRanges(ColorNode*v,B*clobber,W*volatileColors,B*skip,char*name){
 int *ids=mem((count+1)*sizeof(int)),*values=mem((count+1)*sizeof(int));
 int n=0;
 for(int i=1;i<=count;i++)if(v[i].bank){ids[i]=++n;values[n]=i;}
 if(!n){
  if(regallocReport)printf("regalloc %s global candidates=0 spills=0 cost=0 depth=0\n",name);
  free(ids);free(values);return 1;
 }
 CFG g=buildCFG();
 int words=(n+64)/64,ok=0;
 W cells=(W)(g.n+1)*words;
 if(cells>2000000){dropCFG(&g);free(ids);free(values);return 0;}
 W *in=mem(cells*sizeof(W)),*use=mem(cells*sizeof(W)),*def=mem(cells*sizeof(W)),*live=mem(words*sizeof(W));
 int *queue=mem((g.n+1)*sizeof(int)),top=0,ops[132];
 B*queued=mem(g.n+1);
 Interference graph={0};
 for(int j=1;j<=g.n;j++){
  W*u=use+j*words,*d=def+j*words;
  for(int i=g.b[j].first;i<=g.b[j].end;i++)if(ir[i].live){
   int m=rangeUses(ir+i,ops);
   for(int k=0;k<m;k++){int r=ids[ops[k]];if(r&&!hasRange(d,r))setRange(u,r);}
   int r=ids[rangeDef(i)];if(r)setRange(d,r);
  }
  queue[top++]=j;queued[j]=1;
 }
 int budget=40000000;
 while(top){
  int j=queue[--top],change=0;queued[j]=0;
  if((budget-=words)<0)goto done;
  W*x=in+g.b[j].succ[0]*words,*y=in+g.b[j].succ[1]*words;
  W*p=in+j*words,*u=use+j*words,*d=def+j*words;
  for(int h=0;h<words;h++){
   W a=u[h]|((x[h]|y[h])&~d[h]);if(p[h]!=a){change=1;p[h]=a;}
  }
  if(change)for(int h=g.b[j].pred;h;h=g.b[h/2].link[h%2]){
   int p=h/2;if(!queued[p]){queued[p]=1;queue[top++]=p;}
  }
 }
 for(int j=1;j<=g.n;j++){
  W*x=in+g.b[j].succ[0]*words,*y=in+g.b[j].succ[1]*words;
  for(int h=0;h<words;h++)live[h]=x[h]|y[h];
  for(int i=g.b[j].end;i>=g.b[j].first;i--)if(ir[i].live){
   int r=rangeDef(i),d=ids[r],cl=clobber[i];
   if(d)clearRange(live,d);
   if(d||cl){
    if((budget-=words)<0)goto done;
    for(int h=0;h<words;h++)for(W b=live[h];b;b&=b-1){
     int k=values[64*h+lowBit(b)];
     if(--budget<0)goto done;
     if(d&&!graphEdge(&graph,v,r,k,&budget))goto done;
     if(cl&(1<<(v[k].bank-1)))v[k].allowed&=~volatileColors[v[k].bank];
    }
   }
   int m=rangeUses(ir+i,ops);
   for(int k=0;k<m;k++){
    int a=ops[k],id=ids[a];if(!id)continue;
    // Protect operands against registers overwritten during argument
    // setup, even when their last use is the call itself.
    if(cl&(4<<(v[a].bank-1)))v[a].allowed&=~volatileColors[v[a].bank];
    setRange(live,id);
   }
  }
 }
 selectColors(v,count,graph.e,0);
 SpillStats stats=spillStats(v,count);
 if(regallocReport||(useSpillCost&&stats.spills)){
  int depth=estimateSpillCosts(&g,v,skip);
  if(useSpillCost&&stats.spills)retryColors(v,count,graph.e);
  if(regallocReport){
   stats=spillStats(v,count);
   printf("regalloc %s global candidates=%d spills=%d cost=%llu depth=%d\n",
      name,n,stats.spills,stats.cost,depth);
  }
 }
 if(useCopyCoalescing)coalesceRanges(v,graph.e,name,volatileColors);
 if(optLevel>=2&&abiColors)reduceSaves(v,graph.e,volatileColors,name);
 if(optLevel>=2&&reuseSpills)shareSpills(v,graph.e,name);
 ok=1;
done:
 free(graph.e);free(queue);free(queued);free(in);free(use);free(def);free(live);
 dropCFG(&g);free(ids);free(values);return ok;
}
