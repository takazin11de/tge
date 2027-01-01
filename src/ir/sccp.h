// Sparse conditional constant propagation. Only executable EDGE copies
// contribute to a join. States increase from unknown to constant to varying.
typedef struct {int state,users,queued;W value;} Fact;
typedef struct {int use,next;} UseLink;
typedef struct {CFG*g;Fact*f;UseLink*u;int*work,top,links;B*active;} Sparse;
static void schedule(Sparse*s,int i){
 if(i&&s->active[s->g->at[i]]&&!s->f[i].queued){
  s->f[i].queued=1;s->work[s->top++]=i;
 }
}
static void activate(Sparse*s,int j){
 if(!j||s->active[j])return;
 s->active[j]=1;BasicBlock*b=s->g->b+j;
 for(int i=b->end;i>=b->first;i--)schedule(s,i);
}
static void dependency(Sparse*s,int r,int i){
 if(!r)return;
 int h=++s->links;s->u[h]=(UseLink){i,s->f[r].users};s->f[r].users=h;
}
static void mergeFact(Sparse*s,int i,int state,W v){
 Fact*f=s->f+i;
 if(!state||f->state==2)return;
 if(f->state==1&&state==1){if(f->value==v)return;state=2;}
 f->state=state;f->value=v;
 for(int h=f->users;h;h=s->u[h].next)schedule(s,s->u[h].use);
}
static void propagate(CFG*g){
 Sparse s={0};s.g=g;int n=count+1;
 s.f=mem(n*sizeof(Fact));s.u=mem(2*n*sizeof(UseLink));
 s.work=mem(n*sizeof(int));s.active=mem(g->n+1);
 for(int i=1;i<=count;i++){
  Node*t=ir+i;
  if(t->op!=K&&t->op!=PHI){dependency(&s,t->a,i);dependency(&s,t->b,i);}
 }
 activate(&s,1);
 while(s.top){
  int i=s.work[--s.top];s.f[i].queued=0;
  Node*t=ir+i;int op=t->op;BasicBlock*b=g->b+g->at[i];
  Fact*a=s.f+t->a,*d=op==K?s.f:s.f+t->b;
  if(op==JZ){
   if(a->state){
    if(a->state==2||a->value)activate(&s,b->succ[0]);
    if(a->state==2||!a->value)activate(&s,b->succ[1]);
   }
   continue;
  }
  if(i==b->end){activate(&s,b->succ[0]);activate(&s,b->succ[1]);}
  if(op==EDGE){mergeFact(&s,t->v,a->state,a->value);continue;}
  if(op==PHI||t->t==VOID)continue;
  if(op==K&&integral(t->t))mergeFact(&s,i,1,t->v);
  else if(!t->live&&integral(t->t)&&t->a&&integral(ir[t->a].t)&&op==CAST){
   if(a->state)mergeFact(&s,i,a->state,norm(a->value,t->t));
  }else if(!t->live&&integral(t->t)&&t->a&&t->b&&integral(ir[t->a].t)&&
    integral(ir[t->b].t)&&(comparison(op)||op==SHL||op==SHR||
    (op>0&&op<128&&strchr("+-*/%&|^",(char)op)))){
   int type=ir[t->a].t;
   if(a->state==2||d->state==2)mergeFact(&s,i,2,0);
   else if(a->state&&d->state){
    if(canFold(op,type,a->value,d->value))
     mergeFact(&s,i,1,norm(calculate(op,type,a->value,d->value),t->t));
    else mergeFact(&s,i,2,0);
   }
  }else mergeFact(&s,i,2,0);
 }
 // Leave the original graph intact for an unresolved control input.
 int ok=1;
 for(int i=1;i<=count;i++)if(s.active[g->at[i]]&&ir[i].op==JZ&&!s.f[ir[i].a].state)ok=0;
 if(ok)for(int i=1;i<=count;i++){
  Node*t=ir+i;if(!s.active[g->at[i]])continue;
  if(t->op==JZ&&s.f[t->a].state==1){
   if(s.f[t->a].value)eraseIR(i);
   else{t->op=JMP;t->a=0;}
  }else if(t->op!=K&&s.f[i].state==1&&integral(t->t))setConstant(t,s.f[i].value);
 }
 free(s.f);free(s.u);free(s.work);free(s.active);
}
