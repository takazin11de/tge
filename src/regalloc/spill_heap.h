// A minimum heap of hard-to-color vertices. The priority is the
// estimated memory-access cost divided by the current interference
// degree. Compare ratios exactly, without floating-point arithmetic.
typedef struct {ColorNode*v;int *heap,*at,n;} SpillHeap;
static int cheaper(ColorNode*v,int a,int b){
 W x=v[a].cost*(W)(v[b].degree?v[b].degree:1);
 W y=v[b].cost*(W)(v[a].degree?v[a].degree:1);
 return x<y||(x==y&&a<b);
}
static void spillSwap(SpillHeap*h,int a,int b){
 int x=h->heap[a],y=h->heap[b];
 h->heap[a]=y;h->at[y]=a;
 h->heap[b]=x;h->at[x]=b;
}
static void spillDown(SpillHeap*h,int i){
 while(i*2<=h->n){
  int j=i*2;
  if(j<h->n&&cheaper(h->v,h->heap[j+1],h->heap[j]))j++;
  if(!cheaper(h->v,h->heap[j],h->heap[i]))break;
  spillSwap(h,i,j);i=j;
 }
}
static void spillUp(SpillHeap*h,int i){
 while(i>1&&cheaper(h->v,h->heap[i],h->heap[i/2])){
  spillSwap(h,i,i/2);i/=2;
 }
}
static void spillRemove(SpillHeap*h,int i){
 int x=h->heap[i];
 h->at[x]=0;
 if(i==h->n){h->n--;return;}
 int y=h->heap[h->n--];h->heap[i]=y;h->at[y]=i;
 if(i>1&&cheaper(h->v,y,h->heap[i/2]))spillUp(h,i);
 else spillDown(h,i);
}
