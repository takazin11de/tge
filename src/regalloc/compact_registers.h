// Recolor a whole nonvolatile color class only when every member fits
// into a volatile or already occupied lower color. Members never interfere.
static void reduceSaves(ColorNode*v,ColorEdge*e,W*vol,char*name){
 int *proposal=mem((count+1)*sizeof(int)),removed=0;
 for(int bank=1;bank<=2;bank++){
  W occupied=0;
  for(int i=1;i<=count;i++)if(v[i].bank==bank&&v[i].color)occupied|=1ULL<<v[i].color;
  for(int c=62;c>0;c--)if((occupied>>c&1)&&!(vol[bank]>>c&1)){
   W palette=vol[bank]|(occupied&((1ULL<<c)-1));
   int ok=1;
   for(int i=1;i<=count;i++)if(v[i].bank==bank&&v[i].color==c){
    W available=v[i].allowed&palette;
    for(int h=v[i].head;h;h=e[h].next)available&=~(1ULL<<v[e[h].peer].color);
    if(!available){ok=0;break;}
    proposal[i]=lowBit(available);
   }
   if(ok){
    for(int i=1;i<=count;i++)if(v[i].bank==bank&&v[i].color==c)v[i].color=proposal[i];
    occupied&=~(1ULL<<c);removed++;
   }
  }
 }
 if(regallocReport)printf("save-colors %s removed=%d\n",name,removed);
 free(proposal);
}
// The graph has no cross-bank edges. Use disjoint pools for each bank.
// Positive slot IDs are converted to zero-based offsets after allocation.
static void shareSpills(ColorNode*v,ColorEdge*e,char*name){
 int *busy=mem((count+2)*sizeof(int)),base=0,spills=0;
 for(int bank=1;bank<=2;bank++){
  int last=base;
  for(int i=1;i<=count;i++)if(v[i].bank==bank&&!v[i].color){
   for(int h=v[i].head;h;h=e[h].next)busy[v[e[h].peer].slot]=i;
   int s=base+1;while(busy[s]==i)s++;
   v[i].slot=s;if(s>last)last=s;spills++;
  }
  base=last;
 }
 if(regallocReport)printf("spill-slots %s values=%d slots=%d\n",name,spills,base);
 free(busy);
}
