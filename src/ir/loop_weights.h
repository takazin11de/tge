// Natural loops: a backedge targets a dominator of its source. Merge all
// backedges to the same header before incrementing nesting depth. No
// recursion, and bounded work on very large or heavily cyclic CFGs.
static B*loopDepths(CFG*g){
 int n=g->n+1;
 B*depth=mem(n);
 int *child=mem(n*sizeof(int)),*next=mem(n*sizeof(int));
 int *first=mem(n*sizeof(int)),*last=mem(n*sizeof(int));
 int *stack=mem(n*sizeof(int)),*mark=mem(n*sizeof(int));
 for(int i=2;i<=g->reachable;i++){
  int x=g->rpo[i],p=g->b[x].idom;
  next[x]=child[p];child[p]=x;
 }
 int top=0,clock=1;stack[top++]=1;first[1]=clock;
 while(top){
  int x=stack[top-1],y=child[x];
  if(y){child[x]=next[y];first[y]=++clock;stack[top++]=y;}
  else{last[x]=clock;top--;}
 }
 int budget=4000000;
 for(int i=1;i<=g->reachable;i++){
  int h=g->rpo[i],found=0;mark[h]=h;
  for(int e=g->b[h].pred;e;e=g->b[e/2].link[e%2]){
   int p=e/2;
   if(--budget<0)goto unweighted;
   if(first[p]<first[h]||last[p]>last[h])continue;
   found=1;
   if(mark[p]!=h){mark[p]=h;stack[top++]=p;}
  }
  if(!found)continue;
  if(depth[h]<4)depth[h]++;
  while(top){
   int x=stack[--top];
   if(depth[x]<4)depth[x]++;
   for(int e=g->b[x].pred;e;e=g->b[e/2].link[e%2]){
    int p=e/2;
    if(--budget<0)goto unweighted;
    if(mark[p]!=h&&first[p]>=first[h]&&last[p]<=last[h]){
     mark[p]=h;stack[top++]=p;
    }
   }
  }
 }
 goto done;
unweighted:
 // Weight estimates only; losing them must never change liveness.
 for(int i=1;i<n;i++)depth[i]=0;
done:
 free(child);free(next);free(first);free(last);free(stack);free(mark);
 return depth;
}
