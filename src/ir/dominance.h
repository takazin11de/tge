#include "cfg.h"
// Every reachable use must be dominated by the definition. Frame addresses
// are available at function entry even when a goto skips a declaration.
static void dominates(CFG*g,int i,int r){
 if(!r||ir[r].op==ADDR)return;
 int x=g->at[r],y=g->at[i];
 if(x==y||!g->b[y].seen)return;
 if(!g->b[x].seen||meetDom(g->b,x,y)!=x)fail("SSA definition does not dominate use");
}
// Every generalized phi must have one transfer per CFG predecessor.
// A transfer may execute only on the edge entering its own join.
static void verifyJoins(CFG*g){
 int*pred=mem((g->n+1)*sizeof(int)),*last=mem((count+1)*sizeof(int));
 for(int j=1;j<=g->n;j++){
  BasicBlock*b=g->b+j;
  for(int h=b->pred;h;h=g->b[h/2].link[h%2])pred[j]++;
 }
 for(int i=1;i<=count;i++){
  Node*t=ir+i;int j=g->at[i];
  if(t->op==PHI&&t->v){
   if(t->v!=(W)pred[j]||j==1)fail("SSA predecessor count");
   if(i!=g->b[j].first&&ir[i-1].op!=LAB&&ir[i-1].op!=PHI)fail("misplaced SSA join");
  }
  if(t->op!=EDGE||!ir[t->v].v)continue;
  BasicBlock*b=g->b+j;
  int target=g->at[t->v];
  if(last[t->v]==j||b->succ[0]+b->succ[1]!=target||
     (b->succ[0]&&b->succ[1]))fail("incorrect SSA predecessor");
  last[t->v]=j;
 }
 free(last);free(pred);
}
static void verifyFlow(void){
 if(!count)return;
 CFG g=buildCFG();
 for(int i=1;i<=count;i++)if(ir[i].op==PHI&&ir[i].v){verifyJoins(&g);break;}
 for(int i=1;i<=count;i++){
  Node*n=ir+i;
  if(n->op==PHI||n->op==K)continue;
  dominates(&g,i,n->a);dominates(&g,i,n->b);
  if(n->op==ACAS)dominates(&g,i,n->v);
  if(n->op==CALL)for(int j=0;j<(int)n->v;j++)dominates(&g,i,n->args[j]);
 }
 dropCFG(&g);
}
