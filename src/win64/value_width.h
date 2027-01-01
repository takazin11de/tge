// Final SSA rewrites before machine liveness. Keep node numbers and PHI
// descriptors stable. Incoming EDGE instructions carry the actual uses.
static B *fitsCast;
static int oppositeInt(int op){
 return op==NE?EE:op==EE?NE:op=='>'?LE:op==LE?'>':op=='<'?GE:'<';
}
static int bitLength(W x){
 int n=0;while(x){n++;x>>=1;}return n?n:1;
}
static void simplifyValues(void){
 int *map=mem((count+1)*sizeof(int));
 // Number of bits sufficient to represent a nonnegative value. 64
 // includes unknown/negative inputs. Do not assume facts on back edges.
 B *bits=mem(count+1);bits[0]=64;fitsCast=mem(count+1);
 for(int i=1;i<=count;i++){
  Node*t=ir+i;int op=t->op;
  map[i]=i;bits[i]=64;
  if(op==K){if(integral(t->t))bits[i]=bitLength(norm(t->v,t->t));continue;}
  if(op!=PHI||!t->v){
   t->a=map[t->a];t->b=map[t->b];
   if(op==ACAS)t->v=map[t->v];
   if(op==CALL)for(int j=0;j<(int)t->v;j++)t->args[j]=map[t->args[j]];
  }
  int a=t->a,b=t->b,type=underlying(t->t);
  Node*p=ir+a;
  // Same-type CASTs include parallel-copy snapshots for cyclic PHIs.
  // Distinct pointer casts can serve the same role on a back edge.
  int snapshot=p->op==PHI&&p->v;
  if(op==CAST&&!snapshot&&useCopyCoalescing&&!t->live&&
     pointer(t->t)&&pointer(p->t)&&t->t!=p->t){
   map[i]=a;continue;
  }
  if((op==EE||op==NE)&&a&&b&&ir[b].op==K&&!ir[b].v&&
     integral(p->t)&&bits[a]==1&&!t->live){
   if(op==NE&&!snapshot&&p->t==t->t){map[i]=a;continue;}
   // Invert the predicate, never a floating relation (unordered NaNs).
   if(op==EE&&comparison(p->op)&&!real(ir[p->a].t)&&!p->live){
    t->op=op=oppositeInt(p->op);t->a=a=p->a;t->b=b=p->b;
   }
  }
  if(!integral(type))continue;
  int width=precision(type);
  if(type==BOOL||comparison(op)){bits[i]=1;}
  else if(uns(type)&&width>0&&width<=64)bits[i]=width;
  if(op==CAST&&integral(ir[a].t)){
   int src=underlying(ir[a].t);
   if((type==BOOL&&bits[a]==1)||(type!=BOOL&&
      (bits[a]<=width-!uns(type)||(uns(src)==uns(type)&&precision(src)<=width)))){
    fitsCast[i]=1;bits[i]=bits[a];
   }
  }else if(op=='&'&&a&&b){
   int n=bits[a]<bits[b]?bits[a]:bits[b];
   if(n<=width-!uns(type))bits[i]=n;
  }else if((op=='|'||op=='^')&&a&&b){
   int n=bits[a]>bits[b]?bits[a]:bits[b];
   if(n<=width-!uns(type))bits[i]=n;
  }else if(op==PHI&&!t->v&&a&&b&&a<i&&b<i){
   bits[i]=bits[a]>bits[b]?bits[a]:bits[b];
  }
 }
 free(map);free(bits);
}
