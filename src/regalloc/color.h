// Sparse interference graph. Each bank has its own set of abstract colors.
// Intervals end at the last read, before that instruction writes its result.
typedef struct {
 int last,bank,degree,head,removed,color,slot,preferred;
 W allowed,cost;
} ColorNode;
typedef struct {int peer,next;} ColorEdge;
static void connectColor(ColorNode*v,ColorEdge*e,int k,int i,int j){
 e[k]=(ColorEdge){j,v[i].head};v[i].head=k;v[i].degree++;
}
extern void free(void*);
static void colorGraph(ColorNode*v,int n,int*palette){
 // Bound worst-case memory on high-pressure expressions. Excess values spill.
 enum { MAX_ACTIVE=12 };
 int active[MAX_ACTIVE],len=0,edges=0;
 ColorEdge*e=mem((2*MAX_ACTIVE*n+1)*sizeof *e);
 int*ready=mem((n+1)*sizeof(int)),*order=mem((n+1)*sizeof(int));
 int top=0,total=0;
 for(int i=1;i<=n;i++)if(v[i].bank){
  int keep=0;
  for(int j=0;j<len;j++)if(v[active[j]].last>i)active[keep++]=active[j];
  len=keep;
  if(len==MAX_ACTIVE){v[i].bank=0;continue;}
  for(int j=0;j<len;j++)if(v[i].bank==v[active[j]].bank){
   connectColor(v,e,++edges,i,active[j]);
   connectColor(v,e,++edges,active[j],i);
  }
  active[len++]=i;total++;
 }
 for(int i=1;i<=n;i++)if(v[i].bank&&v[i].degree<palette[v[i].bank])ready[top++]=i;
 // Simplify low-degree vertices. In a dense core optimistically remove a
 // vertex and defer the spill decision until its neighbors have colors.
 int next=1;
 for(int k=0;k<total;k++){
  if(!top){
   while(!v[next].bank||v[next].removed)next++;
   ready[top++]=next;
  }
  int i=ready[--top];order[k]=i;v[i].removed=1;
  for(int h=v[i].head;h;h=e[h].next){
   int j=e[h].peer;
   if(!v[j].removed&&--v[j].degree==palette[v[j].bank]-1)ready[top++]=j;
  }
 }
 while(total){
  int i=order[--total];W mask=0;
  for(int h=v[i].head;h;h=e[h].next)mask|=1ULL<<v[e[h].peer].color;
  for(int c=1;c<=palette[v[i].bank];c++)if(!(mask&(1ULL<<c))){v[i].color=c;break;}
 }
 free(order);free(ready);free(e);
}
