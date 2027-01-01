// Scoped value numbering. The hash table contains only expressions in
// the current block and its dominators. Undo insertions on subtree exit.
typedef struct {
 int op,type,left,right,epoch,link,bucket,undo;
 W bits;
} ValueKey;
typedef struct {
 int *head,*number,*replace,mask,top,local,global,loads,budget;
 ValueKey*key;
} Numbering;
static void numberOperands(Node*t,int*r){
 if(t->op==K)return;
 t->a=r[t->a];t->b=r[t->b];
 if(t->op==ACAS)t->v=r[t->v];
 if(t->op==CALL)for(int k=0;k<(int)t->v;k++)t->args[k]=r[t->args[k]];
}
static int numberable(Node*t){
 if(t->live||t->t==VOID||real(t->t))return 0;
 int op=t->op;
 if(op==K||op==GLOBAL||op==LOAD)return 1;
 if(!t->a||real(ir[t->a].t))return 0;
 // Same-type casts may be snapshots for cyclic parallel copies.
 if(op==CAST)return t->t!=ir[t->a].t;
 if(!t->b||real(ir[t->b].t))return 0;
 return comparison(op)||op==SHL||op==SHR||op==MULHI||
  (op>0&&op<128&&strchr("+-*/%&|^",(char)op));
}
static int valueBucket(ValueKey*k,int mask){
 U h=(U)k->op*16777619u+(U)k->type;
 h=h*16777619u+(U)k->left;h=h*16777619u+(U)k->right;
 h=h*16777619u+(U)k->epoch;
 h=h*16777619u+(U)k->bits;h=h*16777619u+(U)(k->bits>>32);
 return (h^(h>>16))&mask;
}
static void numberBlock(Numbering*s,CFG*g,int block){
 BasicBlock*b=g->b+block;int epoch=b->first;
 for(int i=b->first;i<=b->end;i++){
  Node*t=ir+i;int op=t->op;
  // Do not reuse reads across any possible clobber, synchronization
  // point, observable access or control-flow boundary.
  if(t->live||op==CALL||op==STORE||op==COPY||op==AXCHG||op==ACAS||op==FENCE)
   epoch=i;
  if(!numberable(t)||s->budget<=0)continue;
  int x=s->number[t->a],y=op==K?0:s->number[t->b];
  if((op=='+'||op=='*'||op=='&'||op=='|'||op=='^'||op==EE||op==NE)&&x>y){
   int tmp=x;x=y;y=tmp;
  }
  ValueKey*k=s->key+i;
  k->op=op;k->type=t->t;k->left=x;k->right=y;k->bits=t->v;
  if(op==LOAD)k->epoch=epoch;
  int slot=valueBucket(k,s->mask),match=0;
  for(int h=s->head[slot];h;h=s->key[h].link){
   if(--s->budget<0)break;
   ValueKey*q=s->key+h;
   if(q->op!=op||q->type!=k->type||q->left!=x||q->right!=y||
      q->bits!=k->bits||q->epoch!=k->epoch)continue;
   int same=g->at[h]==block;
   if(op==K||op==GLOBAL){s->number[i]=s->number[h];match=h;break;}
   // A dominating block may be later in the serialized order (goto).
   if(h>=i||(same?!useCSE:!useGVN))continue;
   match=h;s->number[i]=s->number[h];s->replace[i]=h;
   if(same)s->local++;else s->global++;
   if(op==LOAD)s->loads++;
   break;
  }
  // Keep literal and address definitions at their original use sites
  // for immediate and RIP-relative instruction selection.
  if(match)continue;
  k->bucket=slot;k->link=s->head[slot];s->head[slot]=i;
  k->undo=s->top;s->top=i;
 }
}
static void valueNumbering(void){
 if(!count||(!useCSE&&!useGVN))return;
 CFG g=buildCFG();Numbering s={0};int size=1;
 while(size<count*2)size*=2;
 s.head=mem(size*sizeof(int));s.mask=size-1;s.budget=4000000;
 s.key=mem((count+1)*sizeof(ValueKey));
 s.number=mem((count+1)*sizeof(int));s.replace=mem((count+1)*sizeof(int));
 for(int i=1;i<=count;i++)s.number[i]=s.replace[i]=i;
 int n=g.n+1;
 int*child=mem(n*sizeof(int)),*next=mem(n*sizeof(int)),*mark=mem(n*sizeof(int));
 for(int k=2;k<=g.reachable;k++){
  int j=g.rpo[k],p=g.b[j].idom;next[j]=child[p];child[p]=j;
 }
 int j=1;
 for(;;){
  mark[j]=s.top;numberBlock(&s,&g,j);
  while(!child[j]){
   while(s.top!=mark[j]){
    ValueKey*k=s.key+s.top;s.head[k->bucket]=k->link;s.top=k->undo;
   }
   if(j==1)goto finished;
   j=g.b[j].idom;
  }
  int x=child[j];child[j]=next[x];j=x;
 }
finished:
 if(s.local||s.global){
  for(int i=1;i<=count;i++){
   if(s.replace[i]!=i)eraseIR(i);
   else numberOperands(ir+i,s.replace);
  }
  compactIR();
 }
 if(reportGVN)printf("gvn local=%d global=%d loads=%d\n",s.local,s.global,s.loads);
 free(child);free(next);free(mark);free(s.head);free(s.key);free(s.number);free(s.replace);dropCFG(&g);
}
