// Shared link stage. No source parsing or compiler subprocess is required.
static void driverPaths(char*program){
 driverPath=program;
#if defined(_WIN32) || defined(TGE_SELF)
 // Resolve the executable itself, independently of argv[0] and PATH.
 #ifdef TGE_SELF
 #pragma wcc_lib kernel32
 #endif
 extern unsigned long GetModuleFileNameA(void*,char*,unsigned long);
 char *fullPath=mem(32768);
 unsigned long length=GetModuleFileNameA(0,fullPath,32768);
 if(!length||length>=32768)fail("cannot resolve executable path");
 driverPath=fullPath;
#endif
 libDirs[libCount++]=relativeName(driverPath,"lib");
}
typedef struct ArchiveObject{
 B*bytes;int size,loaded;
 char**exports;int count;
 struct ArchiveObject*next;
} ArchiveObject;
static ArchiveObject *members,**memberTail=&members;

// Read public definitions from the actual COFF table. Works with unindexed
// ar files and ignores stale external indexes. Do not link unused members.
static void queueObject(B*b,int n){
 requireCOFF(n>=COFF_HEADER&&(get(b)==0x58664||get(b)==0x68664)&&!get(b+16));
 U tab=get(b+8),ns=get(b+12);
 requireCOFF(ns>=3&&ns<=262144&&tab>=COFF_HEADER&&tab<=(U)n-4&&ns*18<=(U)n-tab-4);
 B*str=b+tab+18*ns;
 requireCOFF(get(str)==(U)(b+n-str));
 B*h=b+20+4*40;U offset=get(h+20);
 requireCOFF(!strncmp((char*)h,".wcc",8)&&offset<=tab-4&&!strncmp((char*)b+offset,"WCC1",4));
 ArchiveObject*m=mem(sizeof *m);m->bytes=b;m->size=n;
 m->exports=mem(ns*sizeof(char*));
 for(U i=0;i<ns;i++){
  B*q=b+tab+18*i;
  requireCOFF(!q[17]);
  if(q[16]!=2||!(get(q+12)&65535))continue;
  char*s;
  if(get(q))s=copy((char*)q,8);
  else{U off=get(q+4);requireCOFF(off>=4&&off<get(str));s=coffString(str+off,b+n);}
  m->exports[m->count++]=s;
 }
 *memberTail=m;memberTail=&m->next;
}
static int wantedSymbol(char*s){
 for(int i=0;i<nf;i++)if(EQ(funcs[i].s,s))return 0;
 for(int i=0;i<exportCount;i++)if(EQ(exportNames[i],s))return 1;
 if(lookupData(s)>=0)return 0;
 for(int i=0;i<nfix;i++)if(EQ(fix[i].s,s))return 1;
 for(DataFix*d=addresses;d;d=d->next)if(d->func&&EQ(d->func,s))return 1;
 for(PendingData*d=pendingData;d;d=d->next)if(EQ(d->name,s))return 1;
 for(Storage*d=storage;d;d=d->next)if(d->referenced&&!d->defined&&EQ(d->s,s))return 1;
 return 0;
}
static void linkInputs(char**files,int countFiles,char*out,int explicitMode){
 if(!sharedOutput&&(implibPath||noImplib))fail("import library options require -shared");
 if(implibPath&&noImplib)fail("conflicting import library options");
 if(sharedOutput&&!noImplib){
  if(!implibPath){
   implibPath=peDefault(out,1);
   if(readable(implibPath)){
    int len;B*b=readfile(implibPath,&len);int seen=0;
    if(len<8||strncmp((char*)b,"!<arch>\n",8))fail("import archive name in use");
    for(int at=8;at<len;){
     if(len-at<60)fail("invalid existing archive");
     B*h=b+at;at+=60;U size=0;
     for(int j=48;j<58&&digit(h[j]);j++){
      if(size>DATA_LIMIT/10)fail("invalid existing archive");
      size=size*10+h[j]-48;
     }
     if(size>(U)(len-at))fail("invalid existing archive");
     if(h[0]!='/'){
      if(size<22||get(b+at)!=0xffff0000U)fail("static archive exists; specify --out-implib=FILE");
      seen=1;
     }
     at+=size+(size&1);
    }
    if(!seen)fail("import archive name in use");
   }
  }
  if(!archivePath(implibPath)||EQ(depKey(out),depKey(implibPath)))fail("invalid import library output");
  for(int i=0;i<countFiles;i++)if(EQ(depKey(files[i]),depKey(implibPath)))fail("import library overwrites input");
  for(int i=0;i<requestCount;i++)if(EQ(depKey(requests[i]),depKey(implibPath)))fail("import library overwrites archive");
 }
 linkOutput=out;
 for(int i=0;i<countFiles;i++)if(objectFile(files[i])){
  if(EQ(depKey(files[i]),depKey(out)))fail("output overwrites object");
  int n;B*b=readfile(files[i],&n);linkObject(b,n,explicitMode);
 }
 selectExports();
 // Members can add both undefined references and new library requests.
 int changed;
 do{
  loadLibraries();changed=0;
  for(ArchiveObject*m=members;m;m=m->next)if(!m->loaded){
   for(int i=0;i<m->count;i++)if(wantedSymbol(m->exports[i])){
    m->loaded=1;linkObject(m->bytes,m->size,explicitMode);changed=1;break;
   }
  }
 }while(changed);
 resolveData();
}

// Deterministic GNU/SysV ar: big-endian symbol map, optional long-name
// table and unmodified AMD64 COFF members with even-byte padding.
typedef struct {char*label;int size;B*bytes;U offset;} LibItem;
static int libraryCommand(int argc,char**argv){
 char*out=0;LibItem*items=mem(argc*sizeof *items);int countItems=0,ns=0,capIndex=0;
 DefSymbol*index=0;W body=0,map=4,longSize=0;
 for(int i=2;i<argc;i++){
  char*s=argv[i];
  if(EQ(s,"-o")){if(out||++i==argc)fail("expected one archive output");out=argv[i];continue;}
  if(!objectFile(s))fail("expected TGE object");
  LibItem*t=items+countItems;
  t->bytes=readfile(s,&t->size);t->offset=body;
  ArchiveObject**where=memberTail;queueObject(t->bytes,t->size);
  ArchiveObject*m=*where;
  for(int j=0;j<m->count;j++){
   index=growTable(index,ns,&capIndex,sizeof *index);
   index[ns++]=(DefSymbol){m->exports[j],countItems};map+=5+strlen(m->exports[j]);
  }
  char*leaf=s;for(char*p=s;*p;p++)if(*p=='/'||*p=='\\')leaf=p+1;
  t->label=leaf;
  if(strlen(leaf)>15||strchr(leaf,' '))longSize+=strlen(leaf)+2;
  body+=60+t->size+(t->size&1);countItems++;
  if(body+map+longSize>DATA_LIMIT)fail("archive too large");
 }
 if(!countItems||!out||!archivePath(out))fail("archive -o name.a|name.lib file.o ...");
 for(int i=2;i<argc;i++)if(objectFile(argv[i])&&EQ(depKey(argv[i]),depKey(out)))fail("output overwrites object");
 W start=68+map+(map&1)+(longSize?60+longSize+(longSize&1):0);
 if(start+body>DATA_LIMIT)fail("archive too large");
 peText("!<arch>\n");peMember("/",map);peBig(ns);
 for(int i=0;i<ns;i++)peBig(start+items[index[i].index].offset);
 for(int i=0;i<ns;i++)peBytes(index[i].name,strlen(index[i].name)+1);
 if(map&1)peChar('\n');
 if(longSize)peMember("//",longSize);
 U offset=0;
 for(int i=0;i<countItems;i++){
  char*s=items[i].label;
  if(strlen(s)<=15&&!strchr(s,' ')){items[i].label=peJoin(s,"/");continue;}
  char*id=mem(16);id[0]='/';peDecimal(id+1,offset);items[i].label=id;
  peText(s);peText("/\n");offset+=strlen(s)+2;
 }
 if(longSize&1)peChar('\n');
 for(int i=0;i<countItems;i++){
  LibItem t=items[i];peMember(t.label,t.size);peBytes(t.bytes,t.size);
  if(t.size&1)peChar('\n');
 }
 save(out,peOut.bytes,peOut.size);return 0;
}
