// AMD64 exception directory. Keep the canonical UNWIND_INFO for every
// function so object files and section collection preserve its save codes.
typedef struct {int begin,end,prolog,bytes,info,unwindSize;B*unwind;} RuntimeEntry;
static RuntimeEntry*runtimeEntries;static int runtimeCap;
static int nRuntime;
static int codeRva(int offset){return offset+4096-512;}
static int unwindSize(int slots){return slots?4+align(2*slots,4):8;}
static RuntimeEntry*prologue(int bytes){
 runtimeEntries=growTable(runtimeEntries,nRuntime,&runtimeCap,sizeof *runtimeEntries);
 RuntimeEntry*r=runtimeEntries+nRuntime++;
 r->begin=pos;r->bytes=bytes;
 for(int i=0;i<pushed;i++){
  pushPop(savedRegs[i].reg,0);
  savedRegs[i].codeOffset=pos-r->begin;
 }
 bytes-=8*pushed;
 // Probe downwards without modifying RSP until the single allocation.
 if(bytes>=4096){
  byte(0x49);pair(0x89,0xe3);
  byte(0xb8);word(bytes/4096);
  int loop=pos;
  byte(0x49);pair(0x81,0xeb);word(4096);
  byte(0x41);pair(0x85,0x03);
  pair(0xff,0xc8);pair(0x75,loop-pos-2);
 }
 if(bytes)stackAdjust(1,bytes);
 int allocation=pos-r->begin;
 for(int i=pushed;i<nSaved;i++){
  savedRegOp(savedRegs+i,0);
  savedRegs[i].codeOffset=pos-r->begin;
 }
 r->prolog=pos-r->begin;
 if(r->prolog>255)fail("unwind prologue too long");
 int allocSlots=!bytes?0:bytes<=128?1:bytes<=524280?2:3;
 int slots=pushed+allocSlots;
 for(int i=pushed;i<nSaved;i++)slots+=savedRegs[i].offset/(savedRegs[i].simd?16:8)<=65535?2:3;
 B*x=mem(unwindSize(slots));r->unwind=x;r->unwindSize=unwindSize(slots);
 x[0]=1;x[1]=r->prolog;x[2]=slots;
 B*q=x+4;
 for(int i=nSaved;i>pushed;i--){
  SavedReg*s=savedRegs+i-1;int scale=s->simd?16:8,far=s->offset/scale>65535;
  q[0]=s->codeOffset;q[1]=16*s->reg+(s->simd?8:4)+far;
  if(far){put(q+2,s->offset);q+=6;}
  else{int off=s->offset/scale;q[2]=off;q[3]=off>>8;q+=4;}
 }
 if(bytes){
  q[0]=allocation;
  if(bytes<=128)q[1]=((bytes/8-1)<<4)|2;
  else if(bytes<=524280){q[1]=1;q[2]=bytes/8;q[3]=bytes/2048;}
  else{q[1]=17;put(q+2,bytes);}
  q+=2*allocSlots;
 }
 // Unwind operations run in reverse prologue order (UWOP_PUSH_NONVOL).
 for(int i=pushed;i;i--){
  SavedReg*s=savedRegs+i-1;
  q[0]=s->codeOffset;q[1]=16*s->reg;q+=2;
 }
 return r;
}
static int exceptionSize(void){
 int n=4+12*nRuntime;
 for(int i=0;i<nRuntime;i++)n+=runtimeEntries[i].unwindSize;
 return n;
}
static void exceptionDirectory(B*optional){
 while(pos%4)byte(0);
 for(int i=0;i<nRuntime;i++){
  RuntimeEntry*r=runtimeEntries+i;r->info=pos;
  for(int j=0;j<r->unwindSize;j++)byte(r->unwind[j]);
 }
 put(optional+136,codeRva(pos));put(optional+140,12*nRuntime);
 for(int i=0;i<nRuntime;i++){
  RuntimeEntry*r=runtimeEntries+i;
  word(codeRva(r->begin));word(codeRva(r->end));word(codeRva(r->info));
 }
}
