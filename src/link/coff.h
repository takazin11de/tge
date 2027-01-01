// AMD64 COFF. All offsets in the object are section-relative.
// .wcc is discarded by external linkers. It carries the C entry arity,
// library requests and header-defined function flags for TGE's PE linker.
enum { CTEXT=1,CDATA,CPDATA,CXDATA,CMETA,CBSS,COFF_HEADER=220 };
static char *sectionNames[]={"",".text",".data",".pdata",".xdata",".wcc",".bss"};
static U sectionFlags[]={0,0x60500020,0xc0500040,0x40300040,0x40300040,0x00100840,0xc0500080};
typedef struct {char*name;int section,value,function,local,arity,lib;} CSymbol;
static CSymbol *cs;
static int nc,ccap;
static int addCS(char*name,int section,int value,int fn,int local,int arity){
 cs=growTable(cs,nc,&ccap,sizeof *cs);
 cs[nc]=(CSymbol){name,section,value,fn,local,arity,0};
 return nc++;
}
static int functionCS(char*s){
 for(int i=3;i<nc;i++)if(EQ(cs[i].name,s)){
  if(!cs[i].function)fail("COFF symbol kind conflict");
  return i;
 }
 if(*s=='$')fail("undefined static function");
 return addCS(s,0,0,1,0,0);
}
static int dataCS(int off){
 if(off<0&&late[-off]->at>=0)off=dataOffset(off);
 for(Storage*m=storage;m;m=m->next)if(m->at==off){
  for(int i=3;i<nc;i++)if(EQ(cs[i].name,m->s))return i;
  return addCS(m->s,0,0,0,0,0);
 }
 int sec=blockAt(off)->zero?CBSS:CDATA,v=mapped(off);
 for(int i=3;i<nc;i++)if(cs[i].local&&cs[i].section==sec&&cs[i].value==v)return i;
 return addCS("$local",sec,v,0,1,0);
}
static void reloc(B*r,int offset,int symbol,int kind){
 put(r,offset);put(r+4,symbol);r[8]=kind;r[9]=0;
}
static void writeObject(char*out){
 pinTLS();packBlocks(0);
 int codeSize=pos-512,nd=0;
 for(DataFix*m=addresses;m;m=m->next)nd++;
 int ntxt=nfix+nr+nTlsRefs;
 if(ntxt>=65535||nd>=65535||nRuntime>=21845)fail("COFF relocation limit");
 B*rt=mem(10*ntxt+1),*rd=mem(10*nd+1),*rp=mem(30*nRuntime+1);
 addCS(".text",CTEXT,0,0,1,0);addCS(".data",CDATA,0,0,1,0);addCS(".xdata",CXDATA,0,0,1,0);
 for(int i=0;i<nf;i++){
  Symbol f=funcs[i];int k=addCS(f.s,CTEXT,f.at-512,1,*f.s=='$',f.arity);
  for(LibraryBody*b=libraryBodies;b;b=b->next)if(EQ(b->symbol,f.s))cs[k].lib=1;
 }
 for(Storage*m=storage;m;m=m->next)if(m->defined)addCS(m->s,blockAt(m->at)->zero?CBSS:CDATA,mapped(m->at),0,0,0);
 for(int i=0;i<nfix;i++)reloc(rt+10*i,fix[i].at-512,functionCS(fix[i].s),4);
 for(int i=0;i<nr;i++){
  int k=dataCS(refs[i].offset);put(image+refs[i].at,0);
  reloc(rt+10*(i+nfix),refs[i].at-512,k,4);
 }
 int j=0;
 for(DataFix*m=addresses;m;m=m->next){
  W d=m->delta;int k=m->func?functionCS(m->func):dataCS(m->globalOffset);
  m->at=mapped(m->at);put(data+m->at,d);put(data+m->at+4,d>>32);reloc(rd+10*j++,m->at,k,1);
 }
 // Reuse the PE unwind encoder and replace its RVAs with ADDR32NB relocations.
 B optional[160]={0};int x=align(pos,4);
 exceptionDirectory(optional);int pd=pos-12*nRuntime;
 for(int i=0;i<nRuntime;i++){
  RuntimeEntry r=runtimeEntries[i];B*q=image+pd+12*i;
  put(q,r.begin-512);put(q+4,r.end-512);put(q+8,r.info-x);
  for(int h=0;h<3;h++)reloc(rp+30*i+10*h,12*i+4*h,h==2?2:0,3);
 }
 for(int i=0;i<nTlsRefs;i++){
  int k=dataCS(tlsRefs[i].offset);put(image+tlsRefs[i].at,0);
  reloc(rt+10*(nfix+nr+i),tlsRefs[i].at-512,k,11); // AMD64 SECREL
 }
 if(tlsIndex>=0)tlsIndex=mapped(tlsIndex);
 for(TlsSlot*s=tlsSlots;s;s=s->next)s->at=mapped(s->at);
 int metaSize=24+12*blockCount+8*nc+4*nfix,strings=4;
 if(tlsIndex>=0){
  metaSize+=8;
  for(TlsSlot*s=tlsSlots;s;s=s->next)metaSize+=8;
 }
 for(int i=0;i<requestCount;i++)metaSize+=strlen(requests[i])+1;
 for(int i=0;i<nc;i++)if(strlen(cs[i].name)>8)strings+=strlen(cs[i].name)+1;
 B*meta=mem(metaSize);memcpy(meta,"WCC1",4);put(meta+4,hosted);put(meta+8,nfix);put(meta+12,requestCount);
 B*cursor=meta+16;
 for(int i=0;i<nc;i++,cursor+=8){put(cursor,cs[i].arity);put(cursor+4,cs[i].lib);}
 for(int i=0;i<nfix;i++,cursor+=4)put(cursor,fix[i].arity);
 for(int i=0;i<requestCount;i++){int len=strlen(requests[i])+1;memcpy(cursor,requests[i],len);cursor+=len;}
 memcpy(cursor,"MAP1",4);put(cursor+4,blockCount);cursor+=8;
 for(int pass=0;pass<2;pass++)for(int i=0;i<blockCount;i++){
  Block*b=blocks+i;if(b->zero!=pass)continue;
  put(cursor,pass);put(cursor+4,b->dest);put(cursor+8,b->size);cursor+=12;
 }
 if(tlsIndex>=0){
  memcpy(cursor,"TLS1",4);put(cursor+4,tlsIndex);cursor+=8;
  for(TlsSlot*s=tlsSlots;s;s=s->next,cursor+=8){put(cursor,s->at);put(cursor+4,s->size);}
 }
 int sizes[]={0,codeSize,used,12*nRuntime,pd-x,metaSize};
 B*raw[]={0,image+512,data,image+pd,image+x,meta},*rels[]={0,rt,rd,rp,0,0};
 int counts[]={0,ntxt,nd,3*nRuntime,0,0};
 int header=COFF_HEADER+(bssSize?40:0);
 int total=header+18*nc+strings;
 for(int i=1;i<=5;i++)total+=sizes[i]+10*counts[i];
 if(total>DATA_LIMIT+4000000)fail("COFF file too large");
 B*obj=mem(total);put(obj,bssSize?0x68664:0x58664);put(obj+12,nc);
 int at=header;
 if(bssSize){
  B*h=obj+COFF_HEADER;memcpy(h,".bss",4);put(h+16,bssSize);put(h+36,sectionFlags[CBSS]);
 }
 for(int i=1;i<=5;i++){
  B*h=obj+20+40*(i-1);memcpy(h,sectionNames[i],strlen(sectionNames[i]));
  put(h+16,sizes[i]);put(h+36,sectionFlags[i]);
  if(sizes[i]){put(h+20,at);memcpy(obj+at,raw[i],sizes[i]);at+=sizes[i];}
  if(counts[i]){put(h+24,at);put(h+32,counts[i]);memcpy(obj+at,rels[i],counts[i]*10);at+=counts[i]*10;}
 }
 put(obj+8,at);B*str=obj+at+18*nc;put(str,strings);int next=4;
 for(int i=0;i<nc;i++){
  CSymbol s=cs[i];B*q=obj+at+18*i;int len=strlen(s.name);
  if(len<=8)memcpy(q,s.name,len);
  else{put(q+4,next);memcpy(str+next,s.name,len+1);next+=len+1;}
  put(q+8,s.value);put(q+12,s.section|(s.function?0x200000:0));q[16]=s.local?3:2;
 }
 save(out,obj,total);
}

// Resolve external data after all object definitions have been collected.
// A negative IR offset still denotes an incomplete C array at this point.
typedef struct ObjData {char*name;int at;struct ObjData*next;} ObjData;
static ObjData *objData;
typedef struct PendingData {char*name;int index,tls;DataFix*address;struct PendingData*next;} PendingData;
static PendingData*pendingData;
static int lookupData(char*name){
 for(ObjData*m=objData;m;m=m->next)if(EQ(name,m->name))return m->at;
 for(Storage*m=storage;m;m=m->next)if(m->defined&&EQ(name,m->s))return m->at;
 return -1;
}
static void resolveData(void){
 for(PendingData*m=pendingData;m;m=m->next){
  int at=lookupData(m->name);if(at<0)fail(m->name);
  if(m->tls!=!!tlsFind(at))fail("thread_local linkage mismatch");
  if(m->address)m->address->globalOffset=at;
  else if(m->tls)tlsRefs[m->index].offset=at;
  else refs[m->index].offset=at;
 }
 for(Storage*m=storage;m;m=m->next)if(!m->defined&&m->referenced){
  int at=lookupData(m->s);if(at<0)fail(m->s);
  for(int i=0;i<nTlsRefs;i++)if(tlsRefs[i].offset==m->at)tlsRefs[i].offset=at;
  for(int i=0;i<nr;i++)if(refs[i].offset==m->at)refs[i].offset=at;
  for(DataFix*d=addresses;d;d=d->next)if(!d->func&&d->globalOffset==m->at)d->globalOffset=at;
  m->at=at;m->defined=1;
 }
}
static void requireCOFF(int ok){if(!ok)fail("invalid or unsupported TGE AMD64 COFF object");}
static char*coffString(B*p,B*end){
 B*q=p;while(q<end&&*q)q++;
 requireCOFF(q<end&&q>p);return (char*)p;
}
static void linkObject(B*b,int n,int explicitMode){
 requireCOFF(n>=COFF_HEADER&&(get(b)==0x58664||get(b)==0x68664)&&!get(b+16));
 U ns=get(b+12),tab=get(b+8);
 requireCOFF(ns>=3&&ns<=262144&&tab<=(U)n-4&&ns*18<=(U)n-tab-4);
 B*str=b+tab+ns*18;
 requireCOFF(get(str)==(U)(b+n-str));
 int hasBss=get(b)==0x68664;
 B*raw[6],*rel[6];U sz[7]={0},rc[6],cursor=COFF_HEADER+40*hasBss;
 requireCOFF(cursor<=tab);
 if(hasBss){
  B*h=b+COFF_HEADER;
  requireCOFF(!strncmp((char*)h,".bss",8)&&!get(h+20)&&!get(h+24)&&!get(h+32)&&get(h+36)==sectionFlags[CBSS]);
  sz[CBSS]=get(h+16);requireCOFF(sz[CBSS]&&sz[CBSS]<=DATA_LIMIT);
 }
 for(int i=1;i<=5;i++){
  B*h=b+20+40*(i-1);
  requireCOFF(!strncmp((char*)h,sectionNames[i],8));
  sz[i]=get(h+16);rc[i]=get(h+32)&65535;
  requireCOFF((!sz[i]||get(h+20)==cursor)&&sz[i]<=tab&&cursor<=tab-sz[i]);
  raw[i]=b+cursor;cursor+=sz[i];
  requireCOFF((!rc[i]||get(h+24)==cursor)&&10*rc[i]<=tab-cursor);
  rel[i]=b+cursor;cursor+=10*rc[i];
 }
 requireCOFF(cursor==tab&&sz[3]==4*rc[3]&&rc[3]%3==0&&!rc[4]&&!rc[5]);
 B*meta=raw[5],*end=meta+sz[5];
 requireCOFF(sz[5]>=16+8*ns&&!strncmp((char*)meta,"WCC1",4));
 U calls=get(meta+8),libs=get(meta+12);
 requireCOFF(calls<=rc[1]&&libs<=65536&&sz[5]>=16+8*ns+4*calls);
 if(!explicitMode&&get(meta+4))hosted=1;
 B*pnames=meta+16+8*ns+4*calls;
 for(U i=0;i<libs;i++){
  char*lib=coffString(pnames,end);requestLibrary(lib);pnames+=strlen(lib)+1;
 }
 int moduleIndex=-1;
 int base=pos;
 requireCOFF(sz[1]<=(U)(CODE_LIMIT-pos)&&sz[2]<=DATA_LIMIT);
 ensureCode(pos+sz[1]);memcpy(image+base,raw[1],sz[1]);pos+=sz[1];
 used=align(used,16);int db=used;
 int zb=align(db+sz[2],16);
 used=sz[CBSS]?zb+sz[CBSS]:db+sz[2];ensureData(used);
 if(sz[2])memcpy(data+db,raw[2],sz[2]);
 if(end-pnames>=8&&!strncmp((char*)pnames,"MAP1",4)){
  U count=get(pnames+4);pnames+=8;requireCOFF(count<=(U)(end-pnames)/12);
  int limit=db;
  for(U j=0;j<count;j++,pnames+=12){
   U z=get(pnames),v=get(pnames+4),len=get(pnames+8),cap=sz[z?CBSS:CDATA];
   requireCOFF(z<=1&&len&&len<=cap&&v<=cap-len);
   int start=(z?zb:db)+v;requireCOFF(start>=limit);
   recordBlock(start,len);limit=start+len;
  }
 }else{
  requireCOFF(!hasBss);recordBlock(db,sz[2]);
 }
 if(pnames!=end){
  requireCOFF(end-pnames>=8&&(end-pnames)%8==0&&!strncmp((char*)pnames,"TLS1",4));
  moduleIndex=get(pnames+4);
  requireCOFF(moduleIndex>=0&&moduleIndex+4LL<=sz[2]);tlsReserve();
  for(pnames+=8;pnames<end;pnames+=8){
   U at=get(pnames),size=get(pnames+4);
   requireCOFF(size&&size<=sz[2]&&at<=sz[2]-size);
   tlsRegister(db+at,size);
  }
 }
 CSymbol*symbols=mem(ns*sizeof *symbols);unitId++;
 for(U i=0;i<ns;i++){
  B*q=b+tab+18*i;CSymbol*s=symbols+i;
  if(get(q)){s->name=copy((char*)q,8);}
  else{U off=get(q+4);requireCOFF(off>=4&&off<get(str));s->name=coffString(str+off,b+n);}
  U sec=get(q+12)&65535,v=get(q+8);
  requireCOFF(!q[17]&&(q[16]==2||q[16]==3)&&(sec<=4||sec==CBSS)&&(!sec||v<=sz[sec]));
  s->section=sec;s->local=q[16]==3;s->function=q[14]==32;
  s->arity=(int)get(meta+16+8*i);s->lib=get(meta+20+8*i);
  if(i<3){requireCOFF(sec==(i==2?4:i+1)&&s->local&&!v);continue;}
  if((sec==CDATA||sec==CBSS)&&s->local){
   requireCOFF(!s->function&&v<sz[sec]);
   s->value=(sec==CBSS?zb:db)+v;continue;
  }
  requireCOFF(!sec||(s->function?sec==1:sec==CDATA||sec==CBSS));
  if(!sec)continue;
  requireCOFF(v<sz[sec]);
  if(s->local)s->name=internal(s->name);
  int duplicate=0;
  for(int j=0;j<nf;j++)if(EQ(funcs[j].s,s->name))duplicate=1;
  if(lookupData(s->name)>=0)fail("duplicate COFF definition");
  if(sec==CDATA||sec==CBSS){
   if(duplicate)fail("COFF function/data conflict");
   ObjData*d=mem(sizeof *d);*d=(ObjData){s->name,(sec==CBSS?zb:db)+(int)v,objData};objData=d;
  }else{
   if(s->lib&&!firstLibraryBody(s->name))continue;
   if(duplicate)fail("duplicate COFF function");
   requireCOFF(s->arity>=-129&&s->arity<=128);
   if(EQ(s->name,"main")||EQ(s->name,"wmain"))requireCOFF(!s->arity||s->arity==2);
   if(EQ(s->name,"WinMain")||EQ(s->name,"wWinMain"))requireCOFF(s->arity==4);
   funcs=growTable(funcs,nf,&funcCap,sizeof *funcs);
   funcs[nf++]=(Symbol){s->name,base+(int)v,s->arity};
  }
 }
 for(int sec=1;sec<=2;sec++)for(U i=0;i<rc[sec];i++){
  B*r=rel[sec]+10*i;U off=get(r),id=get(r+4),width=sec==1?4:8;
  int tls=sec==1&&i>=calls&&r[8]==11&&moduleIndex>=0;
  requireCOFF(id<ns&&sz[sec]>=width&&off<=sz[sec]-width&&r[8]==(tls?11:sec==1?4:1)&&!r[9]);
  CSymbol*s=symbols+id;
  requireCOFF(id==1||id>=3);
  DataFix*d=0;
  if(sec==2){
   B*q=data+db+off;d=mem(sizeof *d);d->at=db+off;
   d->delta=get(q)|((W)get(q+4)<<32);d->next=addresses;addresses=d;
   if(s->function){d->func=s->name;continue;}
  }else if(i<calls){
   requireCOFF(s->function);
   fix=growTable(fix,nfix,&fixCap,sizeof *fix);
   fix[nfix++]=(Symbol){s->name,base+(int)off,(int)get(meta+16+8*ns+4*i)};continue;
  }else{
   requireCOFF(!s->function);
   if(tls){
    tlsRefs=growTable(tlsRefs,nTlsRefs,&tlsCap,sizeof *tlsRefs);
    tlsRefs[nTlsRefs++]=(Rel){base+(int)off,0};
   }else{
    refs=growTable(refs,nr,&refCap,sizeof *refs);
    refs[nr++]=(Rel){base+(int)off,0};
   }
  }
  if(id>=3&&s->local&&!s->function){
   if(d)d->globalOffset=s->value;
   else if(tls)tlsRefs[nTlsRefs-1].offset=s->value;
   else refs[nr-1].offset=s->value==db+moduleIndex&&moduleIndex>=0?tlsIndex:s->value;
  }else if(id==1){
   if(d)d->globalOffset=db;
   else{
    U value=get(image+base+off);requireCOFF(value<sz[2]);
    if(tls)tlsRefs[nTlsRefs-1].offset=db+value;
    else refs[nr-1].offset=(int)value==moduleIndex?tlsIndex:db+(int)value;
   }
  }else{
   PendingData*m=mem(sizeof *m);
   *m=(PendingData){s->name,tls?nTlsRefs-1:nr-1,tls,d,pendingData};pendingData=m;
  }
 }
 // Rebuild PE exception records from the canonical TGE unwind encodings.
 U last=0;
 for(U i=0;i<sz[3];i+=12){
  for(U h=0;h<3;h++){
   B*r=rel[3]+10*(i/4+h);
   requireCOFF(get(r)==i+4*h&&get(r+4)==(h==2?2u:0u)&&r[8]==3&&!r[9]);
  }
  B*q=raw[3]+i;U start=get(q),stop=get(q+4),u=get(q+8);
  requireCOFF(start>=last&&start<stop&&stop<=sz[1]&&sz[4]>=8&&u<=sz[4]-8);
  last=stop;B*x=raw[4]+u;
  requireCOFF(x[0]==1&&x[1]<stop-start&&(!x[1]==!x[2])&&!x[3]);
  U size=unwindSize(x[2]);requireCOFF(size<=sz[4]-u);
  U bytes=0,pushBytes=0,previous=x[1],saveEnd=0,gp=0,fp=0;
  for(int k=0;k<x[2];){
   B*c=x+4+2*k;int op=c[1]&15,reg=c[1]>>4;
   requireCOFF(c[0]&&c[0]<=previous&&(op==0||(!bytes&&!pushBytes)));
   previous=c[0];k++;
   if(op==0){
    requireCOFF((reg==3||reg==5||reg==6||reg==7||reg>=12)&&!(gp&(1U<<reg)));
    gp|=1U<<reg;pushBytes+=8;
   }else if(op==2)bytes=8*(1+reg);
   else if(op==1){
    requireCOFF(reg<=1&&k+(reg?2:1)<=x[2]);
    bytes=reg?get(c+2):8*(c[2]+256U*c[3]);k+=reg?2:1;
   }else{
    requireCOFF(op==4||op==5||op==8||op==9);
    int simd=op>=8,far=op&1,scale=simd?16:8;
    requireCOFF(k+(far?2:1)<=x[2]);
    U off=far?get(c+2):scale*(c[2]+256U*c[3]);k+=far?2:1;
    requireCOFF(off<=960000&&off%scale==0);
    if(simd){requireCOFF(reg>=6&&!(fp&(1U<<reg)));fp|=1U<<reg;}
    else{requireCOFF((reg==3||reg==5||reg==6||reg==7||reg>=12)&&!(gp&(1U<<reg)));gp|=1U<<reg;}
    if(off+scale>saveEnd)saveEnd=off+scale;
   }
  }
  requireCOFF(bytes<=960000&&saveEnd<=bytes);
  bytes+=pushBytes;
  requireCOFF(bytes<=960000&&(x[2]?bytes%16==8:!bytes));
  B*unwind=mem(size);memcpy(unwind,x,size);
  runtimeEntries=growTable(runtimeEntries,nRuntime,&runtimeCap,sizeof *runtimeEntries);
  runtimeEntries[nRuntime++]=(RuntimeEntry){base+(int)start,base+(int)stop,x[1],(int)bytes,0,(int)size,unwind};
 }
}
static int objectFile(char*s){
 s=depKey(s);int n=strlen(s);
 return (n>2&&EQ(s+n-2,".o"))||(n>4&&EQ(s+n-4,".obj"));
}
