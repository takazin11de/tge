// Relax intra-function branches after emission. Other displacements are
// still relocations; translate their sites before COFF or PE layout.
typedef struct {int start,length,cc,shortForm,prefix;Label*target;} LocalBranch;
static LocalBranch *branches;
static int branchCount,branchCap;
static void localBranch(int cc,Label*target){
 branches=growTable(branches,branchCount,&branchCap,sizeof *branches);
 branches[branchCount++]=(LocalBranch){pos,cc<0?5:6,cc,0,0,target};
 if(cc<0)byte(0xe9);else pair(15,0x80+cc);
 word(0);
}
// Removed bytes from branches whose original encoding ends at/before pc.
static int shiftBefore(int pc){
 int lo=0,hi=branchCount;
 while(lo<hi){
  int m=(lo+hi)/2;
  if(branches[m].start+branches[m].length<=pc)lo=m+1;else hi=m;
 }
 return lo?branches[lo-1].prefix:0;
}
static void branchPrefixes(void){
 int total=0;
 for(int i=0;i<branchCount;i++){
  LocalBranch*b=branches+i;
  if(b->shortForm)total+=b->length-2;
  b->prefix=total;
 }
}
static void relaxBranches(int firstFix,int firstRef,int firstTLS){
 if(!branchCount)return;
 if(compactCode()){
  // Every accepted shortening can only decrease the distance of another
  // branch. Repeat to a fixed point using a snapshot of the prefix sums.
  int change=1;
  while(change){
   change=0;branchPrefixes();
   for(int i=0;i<branchCount;i++){
    LocalBranch*b=branches+i;
    if(b->shortForm)continue;
    int p=b->target->at;
    int delta=p-shiftBefore(p)-(b->start-shiftBefore(b->start));
    delta-=p>b->start?b->length:2;
    if(delta>=-128&&delta<=127){b->shortForm=1;change=1;}
   }
  }
 }
 branchPrefixes();
 int src=branches[0].start,dst=src;
 for(int i=0;i<branchCount;i++){
  LocalBranch*b=branches+i;
  if(!b->target->defined)fail("undefined label");
  while(src<b->start)image[dst++]=image[src++];
  int target=b->target->at-shiftBefore(b->target->at);
  if(b->shortForm){
   image[dst++]=b->cc<0?0xeb:0x70+b->cc;
   int d=target-dst-1;
   if(d< -128||d>127)fail("short branch range");
   image[dst++]=d;
  }else{
   if(b->cc<0)image[dst++]=0xe9;
   else{image[dst++]=15;image[dst++]=0x80+b->cc;}
   put(image+dst,target-dst-4);dst+=4;
  }
  src=b->start+b->length;
 }
 while(src<pos)image[dst++]=image[src++];
 for(int i=dst;i<pos;i++)image[i]=0;
 pos=dst;
 for(int i=firstFix;i<nfix;i++)fix[i].at-=shiftBefore(fix[i].at);
 for(int i=firstRef;i<nr;i++)refs[i].at-=shiftBefore(refs[i].at);
 for(int i=firstTLS;i<nTlsRefs;i++)tlsRefs[i].at-=shiftBefore(tlsRefs[i].at);
 branchCount=0;
}
