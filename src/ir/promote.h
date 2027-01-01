// Only exact, nonescaping accesses to unqualified automatic scalars qualify.
typedef struct {int ok,head,tail,writes,reads,first,second,read;} SlotInfo;
static void rejectSlot(SlotInfo*s,int i){if(i)s[i].ok=0;}
static SlotInfo*findSlots(int*next){
 SlotInfo*s=mem((count+1)*sizeof *s);
 for(int i=1;i<=count;i++){
  Node*t=ir+i;int a=t->a;
  if(t->op==ADDR){
   int type=ty[t->t].base;
   s[i].ok=t->s&&EQ(t->s,"scalar")&&(integral(type)||pointer(type)||real(type))&&ty[type].size<=8;
   continue;
  }
  if(t->op==K)continue;
  if(a&&s[a].ok&&(t->op==LOAD||t->op==STORE)&&!t->live&&
     ty[ir[a].t].base==(t->op==LOAD?t->t:ir[t->b].t)){
   SlotInfo*q=s+a;
   if(q->tail)next[q->tail]=i;else q->head=i;
   q->tail=i;
   if(t->op==LOAD){q->read=i;q->reads++;}
   else{if(!q->writes)q->first=i;else q->second=i;q->writes++;}
  }else rejectSlot(s,a);
  rejectSlot(s,t->b);
  if(t->op==CALL)for(int j=0;j<(int)t->v;j++)rejectSlot(s,t->args[j]);
  if(t->op==ACAS)rejectSlot(s,t->v);
 }
 return s;
}
// Use the two predecessor stores as parallel-copy sites. This avoids
// splitting critical edges or introducing forward references in TGE IR.
static int promoteJoin(CFG*g,SlotInfo*q){
 if(q->writes!=2||q->reads!=1||q->read<q->second)return 0;
 int x=g->at[q->first],y=g->at[q->second],z=g->at[q->read];
 BasicBlock*b=g->b;
 if(x==y||x==z||y==z||z==1||!b[z].seen)return 0;
 int mask=0;
 for(int h=b[z].pred;h;h=b[h/2].link[h%2]){
  int p=h/2;if(p!=x&&p!=y)return 0;
  if(b[p].succ[0]&&b[p].succ[1])return 0;
  mask|=p==x?1:2;
 }
 if(mask!=3)return 0;
 int l=ir[q->first].b,r=ir[q->second].b,t=ir[q->read].t;
 ir[q->first]=(Node){.op=EDGE,.t=VOID,.a=l,.v=q->read};
 ir[q->second]=(Node){.op=EDGE,.t=VOID,.a=r,.v=q->read};
 ir[q->read]=(Node){.op=PHI,.t=t,.a=l,.b=r};
 return 1;
}
static void promoteSlots(CFG*g){
 int*next=mem((count+1)*sizeof(int));SlotInfo*s=findSlots(next);
 for(int a=1;a<=count;a++)if(s[a].ok){
  SlotInfo*q=s+a;if(promoteJoin(g,q))continue;
  int def=0;
  for(int i=q->head;i;i=next[i]){
   if(ir[i].op==STORE){def=i;continue;}
   if(!def)continue;
   int x=g->at[def],y=g->at[i];
   if(x==y||(q->writes==1&&g->b[x].seen&&g->b[y].seen&&meetDom(g->b,x,y)==x)){
    int r=ir[def].b;
    ir[i]=(Node){.op=CAST,.t=ir[i].t,.a=r};
   }
  }
 }
 free(next);free(s);
}
// Backward may-read analysis. A store kills the incoming value, including
// on loop backedges. Bound work for functions with many distinct slots.
static int deadStores(CFG*g){
 int*next=mem((count+1)*sizeof(int));SlotInfo*s=findSlots(next);
 int n=g->n+1,removed=0,budget=4000000;
 int*last=mem(n*sizeof(int)),*prev=mem((count+1)*sizeof(int));
 int*stack=mem(n*sizeof(int));B*need=mem(n),*kill=mem(n);
 for(int a=1;a<=count;a++)if(s[a].ok&&s[a].writes){
  if(!s[a].reads){
   for(int i=s[a].head;i;i=next[i]){eraseIR(i);removed++;}
   continue;
  }
  if((budget-=n)<0)continue;
  for(int j=1;j<n;j++){need[j]=kill[j]=0;last[j]=0;}
  int top=0;
  for(int i=s[a].head;i;i=next[i]){
   int j=g->at[i];prev[i]=last[j];last[j]=i;
   if(ir[i].op==STORE)kill[j]=1;
   else if(!kill[j]&&!need[j]){need[j]=1;stack[top++]=j;}
  }
  while(top){
   int j=stack[--top];
   for(int h=g->b[j].pred;h;h=g->b[h/2].link[h%2]){
    int p=h/2;if(!kill[p]&&!need[p]){need[p]=1;stack[top++]=p;}
   }
  }
  for(int j=1;j<n;j++)if(last[j]){
   int live=need[g->b[j].succ[0]]||need[g->b[j].succ[1]];
   for(int i=last[j];i;i=prev[i]){
    if(ir[i].op==LOAD)live=1;
    else{if(!live){eraseIR(i);removed++;}live=0;}
   }
  }
 }
 free(next);free(s);free(last);free(prev);free(stack);free(need);free(kill);return removed;
}
