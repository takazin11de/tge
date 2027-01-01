// Label and branch boundaries are handled by the caller. PHI operands
// are actually read at the predecessor EDGE, never at the join.
static void lastUses(ColorNode*v){
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;
  if(t->op==K||t->op==PHI)continue;
  if(t->a)v[t->a].last=i;
  if(t->b)v[t->b].last=i;
  if(t->op==CALL)for(int j=0;j<(int)t->v;j++)v[t->args[j]].last=i;
  if(t->op==ACAS)v[t->v].last=i;
 }
}
