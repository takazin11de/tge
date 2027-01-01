// Block zero is the empty successor. Pred links use two slots per source.
extern void free(void*);
typedef struct {
 int first,end,succ[2],pred,link[2],rank,idom,seen;
} BasicBlock;
typedef struct {BasicBlock*b;int *at,*rpo,n,reachable;} CFG;
static int meetDom(BasicBlock*b,int x,int y){
 while(x!=y){
  if(b[x].rank>b[y].rank)x=b[x].idom;
  else y=b[y].idom;
 }
 return x;
}
static CFG buildCFG(void){
 CFG g={0};int size=count+3;
 g.at=mem(size*sizeof(int));g.rpo=mem(size*sizeof(int));
 int start=1;
 for(int i=1;i<=count;i++){
  int op=ir[i].op;
  if(start||op==LAB)g.n++;
  g.at[i]=g.n;
  if(op==LAB)((Label*)ir[i].v)->at=g.n;
  start=op==JZ||op==JMP||op==RET||op==RESTORE_CONTEXT||op==SAVE_CONTEXT;
 }
 BasicBlock*b=mem((g.n+2)*sizeof *b);g.b=b;
 for(int i=1;i<=count;i++){
  int x=g.at[i];Node*t=ir+i;
  if(i==1||x!=g.at[i-1])b[x].first=i;
  if(x==g.at[i+1])continue;
  b[x].end=i;
  if(t->op!=JMP&&t->op!=RET&&t->op!=RESTORE_CONTEXT)b[x].succ[0]=g.at[i+1];
  if(t->op==JZ||t->op==JMP)b[x].succ[1]=((Label*)t->v)->at;
  for(int j=0;j<2;j++){
   int y=b[x].succ[j];if(!y)continue;
   b[x].link[j]=b[y].pred;b[y].pred=2*x+j;
  }
 }
 // Iterative DFS and reverse postorder immediate dominators.
 int*stack=mem(size*sizeof(int));int top=1;stack[0]=1;b[1].seen=1;
 while(top){
  int x=stack[top-1],y=0;
  for(int j=0;j<2;j++)if(b[x].succ[j]&&!b[b[x].succ[j]].seen)y=b[x].succ[j];
  if(y){b[y].seen=1;stack[top++]=y;}
  else{top--;g.rpo[++g.reachable]=x;}
 }
 free(stack);
 for(int i=1;i<=g.reachable/2;i++){
  int j=g.reachable+1-i,x=g.rpo[i];g.rpo[i]=g.rpo[j];g.rpo[j]=x;
 }
 for(int i=1;i<=g.reachable;i++)b[g.rpo[i]].rank=i;
 b[1].idom=1;
 int change=1;
 while(change){
  change=0;
  for(int i=2;i<=g.reachable;i++){
   int x=g.rpo[i],d=0;
   for(int h=b[x].pred;h;h=b[h/2].link[h%2]){
    int p=h/2;if(!b[p].idom)continue;
    d=d?meetDom(b,p,d):p;
   }
   if(d!=b[x].idom){b[x].idom=d;change=1;}
  }
 }
 return g;
}
static void dropCFG(CFG*g){free(g->at);free(g->rpo);free(g->b);}
static void eraseIR(int i){ir[i]=(Node){.op=K,.t=VOID};}
