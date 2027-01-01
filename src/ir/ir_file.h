// TGE IR v1, little endian, Windows x64. Serialize values and indices only.
// The trailer records final names (inline linkage can change at unit end).
static void ir32(U v){put(peAppend(4),v);}
static void irText(char*s){
 U n=s?strlen(s):0;ir32(n);if(n)peBytes(s,n);
}
static int irBranch(int op){return op==LAB||op==JMP||op==JZ;}
static void captureIR(Symbol*symbol){
 (void)symbol;
 ir32(count);ir32(locals);ir32(outgoing);ir32(variadic);ir32(namedArgs);
 for(int i=1;i<=count;i++)if(ir[i].op==LAB)((Label*)ir[i].v)->at=i;
 for(int i=1;i<=count;i++){
  Node*t=ir+i;W v=t->v;
  if(t->op==LOAD)v=t->live?1:2; // v1 originally wrote zero for every load
  if(irBranch(t->op))v=((Label*)v)->at;
  ir32(t->op);ir32(t->t);ir32(t->a);ir32(t->op==K?0:t->b);ir32(v);ir32(v>>32);
  irText(t->s);
  if(t->op==CALL)for(int j=0;j<(int)v;j++)ir32(t->args[j]);
 }
}
static const Backend captureTarget={captureIR,tlsReserve,tlsRegister,requestLibrary,0};
static void beginIR(void){
 peText("TGEIR001");ir32(0);target=&captureTarget;
}
static void finishIR(char*out){
 U trailer=peOut.size;put(peOut.bytes+8,trailer);
 ir32(hosted);ir32(nt);
 for(int i=1;i<nt;i++){
  ir32(ty[i].k);ir32(ty[i].size);ir32(ty[i].al);ir32(ty[i].base);
  ir32(widths[i]);ir32(unsignedBits[i]);ir32(enumBase[i]);
 }
 ir32(used);peBytes(data,used);ir32(requestCount);
 for(int i=0;i<requestCount;i++)irText(requests[i]);
 ir32(nf);
 for(int i=0;i<nf;i++){irText(funcs[i].s);ir32(funcs[i].arity);}
 for(LibraryBody*b=libraryBodies;b;b=b->next)irText(b->symbol);
 irText(0);
 // Preserve negative handles of incomplete extern arrays before resolution.
 ir32(lateCount);
 for(Storage*m=storage;m;m=m->next){
  irText(m->s);ir32(m->at);ir32(m->defined);
  int id=0;for(int i=1;i<=lateCount;i++)if(late[i]==m){id=i;break;}
  ir32(id);
 }
 irText(0);
 for(DataFix*d=addresses;d;d=d->next){
  ir32(1);ir32(d->at);ir32(d->globalOffset);ir32(d->delta);ir32(d->delta>>32);irText(d->func);
 }
 ir32(0);
 peText("MAP1");ir32(blockCount);
 for(int i=0;i<blockCount;i++){ir32(blocks[i].at);ir32(blocks[i].size);}
 if(tlsIndex>=0){
  peText("TLS1");ir32(tlsIndex);
  for(TlsSlot*s=tlsSlots;s;s=s->next){ir32(s->at);ir32(s->size);}
 }
 save(out,peOut.bytes,peOut.size);
}
typedef struct {B*cursor,*limit;} IRInput;
static void irCheck(int ok){if(!ok)fail("invalid or incompatible TGE IR");}
static B*irTake(IRInput*in,U n){
 irCheck(n<=(W)(in->limit-in->cursor));B*q=in->cursor;in->cursor+=n;return q;
}
static U irRead(IRInput*in){return get(irTake(in,4));}
static W irWide(IRInput*in){W lo=irRead(in);return lo|((W)irRead(in)<<32);}
static char*irName(IRInput*in){
 U n=irRead(in);if(!n)return 0;
 char*s=copy((char*)irTake(in,n),n);irCheck(strlen(s)==n);return s;
}
static int irOffset(int off){
 if(off>=0)return off<used;
 U id=0u-(U)off;return id<=(U)lateCount&&late[id];
}
static void readIRFunction(IRInput*in,Symbol*f){
 count=irRead(in);locals=irRead(in);outgoing=irRead(in);
 variadic=irRead(in);namedArgs=irRead(in);
 irCheck(count>0&&count<=262143&&locals>=0&&locals<=800000&&outgoing>=32&&outgoing<=1024);
 irCheck((U)namedArgs<=128&&(U)variadic<=1&&f->arity==(variadic?-namedArgs-1:namedArgs));
 if(count>=cap){cap=count+1;ir=mem(cap*sizeof *ir);}
 Label*marks=mem((count+1)*sizeof *marks);
 for(int i=1;i<=count;i++){
  Node*t=ir+i;*t=(Node){0};
  t->op=irRead(in);t->t=irRead(in);t->a=irRead(in);t->b=irRead(in);
  t->v=irWide(in);t->s=irName(in);
  int op=t->op;
  if(op==LOAD){t->live=t->v!=2;t->v=0;} // Keep unknown legacy reads conservatively.
  irCheck((op>=K&&op<=RESTORE_CONTEXT)||(op>0&&op<128&&strchr("+-*/%&|^<>",op)));
  if(op==K)t->b=0; // v1 may contain frontend FP literal markers
  irCheck(t->t>0&&t->t<nt&&t->a>=0&&t->a<i&&t->b>=0&&t->b<i);
  if(t->v==1&&t->a&&(op==CAST||comparison(op)||op=='+'||op=='-'||op=='*'||op=='/')&&(real(t->t)||real(ir[t->a].t)))t->live=1;
  if(irBranch(op)){
   irCheck(t->v>0&&t->v<=(W)count);Label*l=marks+t->v;
   if(op==LAB){irCheck(t->v==(W)i);l->defined=1;}
   t->v=(W)l;
  }
  if(op==CALL){
   irCheck((t->a||t->s)&&t->v<=128&&t->v*8<=(W)outgoing);
   t->args=mem((t->v+1)*sizeof(int));
   for(int j=0;j<(int)t->v;j++)t->args[j]=irRead(in);
  }
  if(op==FADDR)irCheck(t->s!=0);
  if(op==GLOBAL)irCheck(irOffset((int)t->v));
  if(op==ARG||op==VA_START)irCheck(t->v<=128);
  if(op==ADDR)irCheck(t->v<=(W)locals);
  if(op==TLSADDR)irCheck(tlsIndex>=0&&irOffset((int)t->v));
  if(op==ACAS)irCheck(t->v>0&&t->v<(W)i);
  if(op==PHI)irCheck(t->v?(!t->a&&!t->b&&t->v<=(W)count):(t->a&&t->b));
 }
 verifyIR();verifyFlow();optimizeIR();emitWin64(f);
}
static void generateIR(char*path,char*out){
 types();int n;B*b=readfile(path,&n);
 irCheck(n>=12&&!strncmp((char*)b,"TGEIR001",8));
 U split=get(b+8);irCheck(split>=12&&split<=(U)n);
 IRInput body={b+12,b+split},tail={b+split,b+n};IRInput*in=&tail;
 hosted=irRead(in);nt=irRead(in);
 irCheck((U)hosted<=1&&nt>NULLTYPE&&nt<=32000);
 for(int i=1;i<nt;i++){
  int k=irRead(in),size=irRead(in),al=irRead(in),base=irRead(in);
  irCheck(k>=VOID&&k<=REC&&(U)size<=DATA_LIMIT&&(U)al<=16);
  ty[i]=(Type){k,size,al,base,0};
  widths[i]=irRead(in);unsignedBits[i]=irRead(in);enumBase[i]=irRead(in);
  irCheck((U)widths[i]<=64&&(U)enumBase[i]<(U)nt);
 }
 used=irRead(in);irCheck((U)used<=DATA_LIMIT);
 if(used){ensureData(used);memcpy(data,irTake(in,used),used);}
 U libs=irRead(in);irCheck(libs<=65536);
 for(U i=0;i<libs;i++){char*s=irName(in);irCheck(s!=0);requestLibrary(s);}
 nf=irRead(in);irCheck((U)nf<=262144);funcs=mem((nf+1)*sizeof *funcs);
 for(int i=0;i<nf;i++){funcs[i].s=irName(in);irCheck(funcs[i].s!=0);funcs[i].arity=irRead(in);}
 char*s;while((s=irName(in)))firstLibraryBody(s);
 lateCount=irRead(in);irCheck((U)lateCount<=262144);late=mem((lateCount+1)*sizeof *late);
 Storage**last=&storage;
 while((s=irName(in))){
  Storage*m=mem(sizeof *m);*last=m;last=&m->next;
  m->s=s;m->at=irRead(in);m->defined=irRead(in);
  U id=irRead(in);irCheck(id<=(U)lateCount);if(id)late[id]=m;
  irCheck(irOffset(m->at)&&(!m->defined||m->at>=0));
 }
 DataFix**next=&addresses;
 while(irRead(in)){
  DataFix*d=mem(sizeof *d);*next=d;next=&d->next;
  d->at=irRead(in);d->globalOffset=irRead(in);d->delta=irWide(in);d->func=irName(in);
  irCheck(d->at>=0&&d->at<=used-8&&(d->func||irOffset(d->globalOffset)));
 }
 if(in->limit-in->cursor>=8&&!strncmp((char*)in->cursor,"MAP1",4)){
  in->cursor+=4;U nblocks=irRead(in);int last=0;
  irCheck(nblocks<=262144);
  for(U i=0;i<nblocks;i++){
   int at=irRead(in),size=irRead(in);
   irCheck(at>=last&&size>0&&size<=used&&at<=used-size);
   recordBlock(at,size);last=at+size;
  }
 }else recordBlock(0,used);
 if(in->cursor!=in->limit){
  irCheck(!strncmp((char*)irTake(in,4),"TLS1",4));
  tlsIndex=irRead(in);irCheck(tlsIndex>=0&&tlsIndex<=used-56);
  tlsDir=tlsIndex+8;
  while(in->cursor<in->limit){
   int at=irRead(in),size=irRead(in);
   irCheck(size>0&&at>=0&&at<=used-size);tlsRegister(at,size);
  }
 }
 for(int i=0;i<nf;i++)readIRFunction(&body,funcs+i);
 irCheck(body.cursor==body.limit);writeObject(out);
}
