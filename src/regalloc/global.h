// Whole-function sparse interference graph, independent of machine register
// numbers. Each bank supplies an allowed-color mask; instruction clobbers
// reduce the masks for values that must survive them.
typedef struct {ColorEdge*e;int n,cap;} Interference;
static int graphEdge(Interference*g,ColorNode*v,int i,int j,int*budget){
 if(i==j||v[i].bank!=v[j].bank)return 1;
 // Avoid duplicate edges at the two definitions of a phi.
 for(int h=v[i].head;h;h=g->e[h].next){
  if(--*budget<0)return 0;
  if(g->e[h].peer==j)return 1;
 }
 if(g->n+2>=g->cap){
  if(g->cap>=2097152)return 0;
  int cap=g->cap?2*g->cap:256;
  ColorEdge*e=mem(cap*sizeof *e);
  if(g->e){memcpy(e,g->e,(g->n+1)*sizeof *e);free(g->e);}
  g->e=e;g->cap=cap;
 }
 connectColor(v,g->e,++g->n,i,j);connectColor(v,g->e,++g->n,j,i);
 return 1;
}
static int colorCount(W x){int n=0;while(x){x&=x-1;n++;}return n;}
static int lowBit(W x){
 int n=0;
 if(!(x&0xffffffffULL)){x>>=32;n+=32;}
 if(!(x&0xffff)){x>>=16;n+=16;}
 if(!(x&255)){x>>=8;n+=8;}
 if(!(x&15)){x>>=4;n+=4;}
 if(!(x&3)){x>>=2;n+=2;}
 return n+!(x&1);
}
#include "spill_heap.h"
static void selectColors(ColorNode*v,int n,ColorEdge*e,int weighted){
 SpillHeap heap={0};heap.v=v;
 if(weighted){heap.heap=mem((n+1)*sizeof(int));heap.at=mem((n+1)*sizeof(int));}
 int *ready=mem((n+1)*sizeof(int)),*order=mem((n+1)*sizeof(int));
 int top=0,total=0,next=1;
 for(int i=1;i<=n;i++)if(v[i].bank){
  total++;
  if(v[i].degree<colorCount(v[i].allowed))ready[top++]=i;
  else if(weighted){heap.heap[++heap.n]=i;heap.at[i]=heap.n;}
 }
 if(weighted)for(int i=heap.n/2;i;i--)spillDown(&heap,i);
 for(int k=0;k<total;k++){
  if(!top){
   if(weighted){ready[top++]=heap.heap[1];spillRemove(&heap,1);}
   else{while(!v[next].bank||v[next].removed)next++;ready[top++]=next;}
  }
  int i=ready[--top];order[k]=i;v[i].removed=1;
  for(int h=v[i].head;h;h=e[h].next){
   int j=e[h].peer;
   if(v[j].removed)continue;
   v[j].degree--;
   if(v[j].degree==colorCount(v[j].allowed)-1){
    if(weighted)spillRemove(&heap,heap.at[j]);
    ready[top++]=j;
   }else if(weighted&&heap.at[j])spillDown(&heap,heap.at[j]);
  }
 }
 while(total){
  int i=order[--total];W mask=v[i].allowed;
  for(int h=v[i].head;h;h=e[h].next)mask&=~(1ULL<<v[e[h].peer].color);
  if(mask)v[i].color=(mask>>v[i].preferred&1)?v[i].preferred:lowBit(mask);
 }
 free(ready);free(order);free(heap.heap);free(heap.at);
}

typedef struct {int spills;W cost;} SpillStats;
static SpillStats spillStats(ColorNode*v,int n){
 SpillStats s={0};
 for(int i=1;i<=n;i++)if(v[i].bank&&!v[i].color){s.spills++;s.cost+=v[i].cost;}
 return s;
}
// Preserve the old result when the retry does not lower the estimated
// traffic. Most functions color without spills and need no second pass.
static void retryColors(ColorNode*v,int n,ColorEdge*e){
 SpillStats first=spillStats(v,n);
 if(!first.spills)return;
 int *old=mem((n+1)*sizeof(int));
 for(int i=1;i<=n;i++)if(v[i].bank){
  old[i]=v[i].color;v[i].color=v[i].removed=v[i].degree=0;
  for(int h=v[i].head;h;h=e[h].next)v[i].degree++;
 }
 selectColors(v,n,e,1);
 SpillStats second=spillStats(v,n);
 if(second.cost>first.cost||(second.cost==first.cost&&second.spills>=first.spills))
  for(int i=1;i<=n;i++)v[i].color=old[i];
 free(old);
}
