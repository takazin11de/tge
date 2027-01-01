// Pruned SSA for direct, nonescaping scalar objects. Names are old
// instruction indices or synthetic IDs above the original count.
typedef struct {int next,block,type,arity;} JoinDef;
typedef struct {int next,dst,src,temp;} JoinMove;
typedef struct {
 CFG g;int *head,*moves,*alias,*kill,*need,*out,*join,*work,*last;
 JoinDef*phi;JoinMove*copy;int np,nc,limit,budget,promoted;
} Promotion;
static int definingBlock(Promotion*p,int r){
 return r<=count?p->g.at[r]:p->phi[r-count].block;
}
// Solve the reaching-name equations in RPO. A conflict creates a permanent
// phi. Backedges can introduce new conflicts on later iterations.
static int promoteObject(Promotion*p,SlotInfo*q,int*next,int addr){
 CFG*g=&p->g;BasicBlock*b=g->b;
 int n=g->n,top=0,base=p->np,nc=p->nc;
 if((p->budget-=n)<0)return 0;
 for(int j=1;j<=n;j++)p->need[j]=p->last[j]=p->out[j]=p->join[j]=0;
 for(int k=q->head;k;k=next[k]){
  int j=g->at[k];
  if(ir[k].op==STORE)p->last[j]=ir[k].b;
  else if(!p->last[j]&&!p->need[j]){p->need[j]=1;p->work[top++]=j;}
 }
 while(top){
  int j=p->work[--top];
  if(j==1)return 0; // A path reads before initialization.
  for(int h=b[j].pred;h;h=b[h/2].link[h%2]){
   int x=h/2;
   if(b[x].seen&&!p->last[x]&&!p->need[x]){p->need[x]=1;p->work[top++]=x;}
  }
 }
 int change=1;
 while(change){
  change=0;
  if((p->budget-=n)<0)goto reject;
  for(int k=1;k<=g->reachable;k++){
   int j=g->rpo[k],r=p->join[j];
   if(p->need[j]&&!r){
    int conflict=0;
    for(int h=b[j].pred;h;h=b[h/2].link[h%2]){
     int a=p->out[h/2];if(!a)continue;
     if(r&&r!=a)conflict=1;
     r=a;
    }
    // A dominating definition can occur later in source order (goto).
    // Use an edge transfer to keep ordinary IR operands backward-only.
    if(conflict||(r&&definingBlock(p,r)>j)){
     if(p->np>=p->limit)goto reject;
     r=count+(++p->np);p->join[j]=r;
     p->phi[p->np]=(JoinDef){0,j,ty[ir[addr].t].base,0};
     change=1;
    }
   }
   if(p->last[j])r=p->last[j];
   if(r!=p->out[j]){p->out[j]=r;change=1;}
  }
 }
 for(int j=1;j<=n;j++)if(p->join[j]){
  JoinDef*d=p->phi+(p->join[j]-count);
  for(int h=b[j].pred;h;h=b[h/2].link[h%2]){
   if(!b[h/2].seen)continue;
   if(!p->out[h/2]||p->nc>=p->limit)goto reject;
   p->copy[++p->nc]=(JoinMove){h,p->join[j],p->out[h/2],0};d->arity++;
  }
  if(!d->arity)goto reject;
 }
 // Record entry values separately from the last store in each block.
 for(int j=1;j<=n;j++)if(p->need[j]){
  int r=p->join[j];
  for(int h=b[j].pred;h&&!r;h=b[h/2].link[h%2])r=p->out[h/2];
  if(!r)goto reject;
  p->last[j]=r;
 }
 for(int k=base+1;k<=p->np;k++){
  int j=p->phi[k].block;p->phi[k].next=p->head[j];p->head[j]=k;
 }
 for(int k=nc+1;k<=p->nc;k++){
  int h=p->copy[k].next;p->copy[k].next=p->moves[h];p->moves[h]=k;
 }
 p->kill[addr]=1;
 for(int k=q->head;k;k=next[k]){
  int j=g->at[k];p->kill[k]=1;
  if(ir[k].op==STORE)p->last[j]=ir[k].b;
  else p->alias[k]=p->last[j];
 }
 p->promoted++;return 1;
reject:
 p->np=base;p->nc=nc;return 0;
}
static int resolveName(Promotion*p,int r){
 int a=r;
 while(a<=count&&p->alias[a])a=p->alias[a];
 while(r<=count&&p->alias[r]){int x=p->alias[r];p->alias[r]=a;r=x;}
 return a;
}
// Snapshot phi sources from the destination block before writing any of
// its incoming values. This handles cycles (including swaps) in parallel
// copies. Other sources remain protected by normal interference edges.
static int emitTransfers(Promotion*p,Node*buf,int n,int h){
 int j=p->g.b[h/2].succ[h%2];
 for(int k=p->moves[h];k;k=p->copy[k].next){
  JoinMove*m=p->copy+k;int a=resolveName(p,m->src);
  if(a>count&&p->phi[a-count].block==j&&a!=m->dst){
   m->temp=++n;buf[n]=(Node){.op=CAST,.t=p->phi[a-count].type,.a=a};
  }
 }
 for(int k=p->moves[h];k;k=p->copy[k].next){
  JoinMove*m=p->copy+k;
  buf[++n]=(Node){.op=EDGE,.t=VOID,.a=m->temp?0:m->src,.v=m->dst,.literal=m->temp};
 }
 return n;
}
static Label*ssaLabel(void){Label*l=label();l->defined=1;return l;}
static void rewritePromotion(Promotion*p){
 CFG*g=&p->g;
 int extra=p->np+2*p->nc;
 for(int j=1;j<=g->n;j++)if(ir[g->b[j].end].op==JZ&&p->moves[2*j+1])extra+=4;
 if(count+extra>262143)return;
 int *map=mem((count+p->np+1)*sizeof(int)),n=0;
 Node*buf=mem((count+extra+1)*sizeof *buf);
 for(int j=1;j<=g->n;j++){
  BasicBlock*b=g->b+j;int start=b->first,end=b->end,op=ir[end].op;
  if(ir[start].op==LAB){map[start]=++n;buf[n]=ir[start];start++;}
  for(int k=p->head[j];k;k=p->phi[k].next){
   map[count+k]=++n;
   buf[n]=(Node){.op=PHI,.t=p->phi[k].type,.v=p->phi[k].arity};
  }
  for(int i=start;i<=end;i++)if(!p->kill[i]){
   if(i==end&&op==JMP)n=emitTransfers(p,buf,n,2*j+1);
   map[i]=++n;buf[n]=ir[i];
  }
  if(op==JZ&&p->moves[2*j+1]){
   // Split the taken edge locally, jumping over it on fallthrough.
   Label*taken=ssaLabel(),*fall=ssaLabel();W target=buf[n].v;
   buf[n].v=(W)taken;
   buf[++n]=(Node){.op=JMP,.t=VOID,.v=(W)fall};
   buf[++n]=(Node){.op=LAB,.t=VOID,.v=(W)taken};
   n=emitTransfers(p,buf,n,2*j+1);
   buf[++n]=(Node){.op=JMP,.t=VOID,.v=target};
   buf[++n]=(Node){.op=LAB,.t=VOID,.v=(W)fall};
  }
  n=emitTransfers(p,buf,n,2*j);
 }
 for(int i=1;i<=n;i++){
  Node*t=buf+i;
  if(t->op==K)continue;
  if(t->op==EDGE&&t->literal){t->a=t->literal;t->literal=0;}
  else t->a=map[resolveName(p,t->a)];
  t->b=map[resolveName(p,t->b)];
  if(t->op==EDGE)t->v=map[t->v];
  if(t->op==ACAS)t->v=map[resolveName(p,t->v)];
  if(t->op==CALL)for(int k=0;k<(int)t->v;k++)t->args[k]=map[resolveName(p,t->args[k])];
 }
 if(n>=cap){cap=n+1;ir=mem(cap*sizeof *ir);}
 memcpy(ir+1,buf+1,n*sizeof *buf);count=n;
 free(buf);free(map);
}
static void promoteSSA(void){
 Promotion p={0};p.g=buildCFG();int n=p.g.n+1;
 int *next=mem((count+1)*sizeof(int));SlotInfo*s=findSlots(next);
 p.limit=4*count+16;if(p.limit>262143)p.limit=262143;
 p.budget=16000000;
 p.head=mem(n*sizeof(int));p.moves=mem(2*n*sizeof(int));
 p.alias=mem((count+1)*sizeof(int));p.kill=mem((count+1)*sizeof(int));
 p.need=mem(n*sizeof(int));p.last=mem(n*sizeof(int));p.out=mem(n*sizeof(int));
 p.join=mem(n*sizeof(int));p.work=mem(n*sizeof(int));
 p.phi=mem((p.limit+1)*sizeof(JoinDef));p.copy=mem((p.limit+1)*sizeof(JoinMove));
 for(int a=1;a<=count&&p.budget>0;a++)if(s[a].ok&&s[a].writes&&s[a].reads)
  promoteObject(&p,s+a,next,a);
 if(p.promoted)rewritePromotion(&p);
 free(p.phi);free(p.copy);free(p.need);free(p.last);free(p.out);free(p.join);free(p.work);
 free(p.head);free(p.moves);free(p.alias);free(p.kill);free(next);free(s);dropCFG(&p.g);
}
