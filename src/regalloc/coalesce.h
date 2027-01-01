// Conservative copy coalescing by recoloring already-colored vertices.
// An affinity is a preference, not an interference edge. Retain virtual
// registers and spills; only change colors when all hard constraints hold.
typedef struct {int from,to,next,weight;} Affinity;
typedef struct {Affinity*edge;int*head,n;} Affinities;
static void preferColor(Affinities*a,ColorNode*v,int x,int y,int weight){
 if(!x||!y||x==y||!v[x].color||!v[y].color||v[x].bank!=v[y].bank)return;
 a->edge[++a->n]=(Affinity){x,y,a->head[x],weight};a->head[x]=a->n;
 a->edge[++a->n]=(Affinity){y,x,a->head[y],weight};a->head[y]=a->n;
}
static int recolorGain(Affinities*a,ColorNode*v,ColorEdge*e,int i,int c,int*budget){
 if(!(v[i].allowed&(1ULL<<c)))return 0;
 for(int h=v[i].head;h;h=e[h].next){
  if(--*budget<0||v[e[h].peer].color==c)return 0;
 }
 int gain=0,old=v[i].color;
 for(int h=a->head[i];h;h=a->edge[h].next){
  if(--*budget<0)return 0;
  int color=v[a->edge[h].to].color,w=a->edge[h].weight;
  if(color==c)gain+=w;
  if(color==old)gain-=w;
 }
 return gain;
}
static void coalesceColors(Affinities*a,ColorNode*v,ColorEdge*e,W*volatileColors){
 int budget=4000000;
 for(int pass=0;pass<4;pass++){
  int change=0;
  for(int h=1;h<=a->n;h+=2){
   if(--budget<0)return;
   int x=a->edge[h].from,y=a->edge[h].to;
   int cx=v[x].color,cy=v[y].color;
   if(cx==cy)continue;
   int gx=recolorGain(a,v,e,x,cy,&budget),gy=recolorGain(a,v,e,y,cx,&budget);
   if(gx>0&&gx>=gy){v[x].color=cy;change=1;}
   else if(gy>0){v[y].color=cx;change=1;}
   else if(compactValues&&optLevel>=2&&a->edge[h].weight==4){
    // Both current colors may be blocked. A common third color is
    // safe only for noninterfering copies. Never open a new save.
    W mask=v[x].allowed&v[y].allowed&volatileColors[v[x].bank];
    mask&=~((1ULL<<cx)|(1ULL<<cy));
    for(int k=v[x].head;k&&mask;k=e[k].next){
     if(--budget<0)return;
     if(e[k].peer==y)mask=0;
     mask&=~(1ULL<<v[e[k].peer].color);
    }
    for(int k=v[y].head;k&&mask;k=e[k].next){
     if(--budget<0)return;
     mask&=~(1ULL<<v[e[k].peer].color);
    }
    for(;mask;mask&=mask-1){
     int c=lowBit(mask);
     int one=recolorGain(a,v,e,x,c,&budget);
     int two=recolorGain(a,v,e,y,c,&budget);
     if(budget<0)return;
     if(one<0||two<0)continue;
     v[x].color=v[y].color=c;change=1;break;
    }
   }
  }
  if(!change)return;
 }
}
