// Standalone PE commands. All input is read as data, never loaded as a module.
#if defined(BOOT) || defined(TGE_SELF)
extern void qsort(void*,size_t,size_t,int(*)(const void*,const void*));
extern void free(void*);
#endif

typedef struct {B*bytes;U size,cap;} PeBuffer;
static PeBuffer peOut;
static B*peAppend(U n){
 if(n>DATA_LIMIT-peOut.size)fail("PE tool output exceeds size limit");
 U end=peOut.size+n;
 if(end>peOut.cap){
  U cap=peOut.cap?peOut.cap:4096;
  while(cap<end)cap*=2;
  B*next=mem(cap);
  if(peOut.bytes){memcpy(next,peOut.bytes,peOut.size);free(peOut.bytes);}
  peOut.bytes=next;peOut.cap=cap;
 }
 B*result=peOut.bytes+peOut.size;peOut.size=end;return result;
}
static void peBytes(const void*s,U n){if(n)memcpy(peAppend(n),s,n);}
static void peText(char*s){peBytes(s,strlen(s));}
static void peChar(B c){*peAppend(1)=c;}
static char*peDecimal(char*s,U n){
 if(n>=10)s=peDecimal(s,n/10);
 *s++='0'+n%10;*s=0;return s;
}
static void peNumber(U n){char digits[12];peDecimal(digits,n);peText(digits);}
static int peEqual(char*a,char*b){
 while(*a&&*b){
  int x=(B)*a++,y=(B)*b++;
  if(x>='A'&&x<='Z')x+=32;
  if(y>='A'&&y<='Z')y+=32;
  if(x!=y)return 0;
 }
 return *a==*b;
}
static char*peJoin(char*a,char*b){
 U n=strlen(a);char*s=mem(n+strlen(b)+1);
 memcpy(s,a,n);memcpy(s+n,b,strlen(b));return s;
}
static char*peLeaf(char*s){
 char*r=s;for(;*s;s++)if(*s=='/'||*s=='\\')r=s+1;
 return r;
}
static char*peDefault(char*path,int lib){
 char*leaf=peLeaf(path),*dot=0;
 for(char*s=leaf;*s;s++)if(*s=='.'&&s!=leaf)dot=s;
 char*stem=dot?copy(leaf,dot-leaf):leaf;
 return peJoin(copy(path,leaf-path),peJoin(lib?"lib":"",peJoin(stem,lib?".a":".def")));
}
static U pe16(B*s){return s[0]+256u*s[1];}
static W pe64(B*s){return get(s)|((W)get(s+4)<<32);}
static void pePut16(B*s,U v){s[0]=v;s[1]=v>>8;}
typedef struct {U va,off,raw,virt,flags;} PeSection;
typedef struct {
 B*file,*dirs;U length,headers,ndirs,nsec,width,flags;
 W base;PeSection sec[96];
} PeImage;
static PeImage pe;
static B*peAt(W off,W size){
 if(off>pe.length||size>pe.length-off)fail("truncated PE image");
 return pe.file+off;
}
static void peOpen(B*data,U n){
 pe.file=data;pe.length=n;
 if(pe16(peAt(0,64))!=0x5a4d)fail("missing MZ header");
 W pos=get(data+60);B*h=peAt(pos,24);
 if(get(h)!=0x4550)fail("missing PE signature");
 pe.nsec=pe16(h+6);pe.flags=pe16(h+22);
 U size=pe16(h+20);B*opt=peAt(pos+24,size);
 if(size<96||pe.nsec>96)fail("invalid optional header or section count");
 U magic=pe16(opt);
 if(magic!=0x10b&&magic!=0x20b)fail("expected PE32 or PE32+");
 pe.width=magic==0x20b?8:4;
 U start=pe.width==8?112:96;
 if(size<start)fail("short optional header");
 pe.base=pe.width==8?pe64(opt+24):get(opt+28);
 pe.headers=get(opt+60);pe.ndirs=get(opt+start-4);
 if(pe.ndirs>(size-start)/8||pe.headers>n)fail("invalid directory or header size");
 pe.dirs=opt+start;
 for(U i=0;i<pe.nsec;i++){
  B*s=peAt(pos+24+size+40*i,40);
  PeSection*t=pe.sec+i;
  t->virt=get(s+8);t->va=get(s+12);t->raw=get(s+16);
  t->off=get(s+20);t->flags=get(s+36);
  if(t->raw)peAt(t->off,t->raw);
 }
}
static U peDirectory(U index,U*size){
 *size=0;if(index>=pe.ndirs)return 0;
 B*entry=pe.dirs+8*index;*size=get(entry+4);return get(entry);
}
// Bound reads to the mapped raw bytes. Uninitialized virtual tails have no data.
static B*peSpan(W rva,U*available){
 if(!rva||rva>0xffffffffULL)fail("invalid PE RVA");
 if(rva<pe.headers){*available=pe.headers-rva;return pe.file+rva;}
 for(U i=0;i<pe.nsec;i++){
  PeSection*s=pe.sec+i;
  if(rva>=s->va&&rva-s->va<s->raw){
   U delta=(U)rva-s->va;*available=s->raw-delta;
   return pe.file+s->off+delta;
  }
 }
 fail("unmapped PE RVA");return 0;
}
static B*peRva(W rva,U n){
 U available;B*b=peSpan(rva,&available);
 if(n>available)fail("truncated PE table");
 return b;
}
static char*peString(W rva){
 U available;B*b=peSpan(rva,&available);
 for(U i=0;i<available&&i<65536;i++){
  if(i&&!b[i])return (char*)b;
  if(b[i]<32||b[i]>126)fail("invalid PE name");
 }
 fail("unterminated PE string");return 0;
}
static void peJsonString(char*s){
 peChar('"');
 for(;*s;s++){
  if(*s=='"'||*s=='\\')peChar('\\');
  peChar(*s);
 }
 peChar('"');
}
static void peImportRow(char*kind,char*dll,char*sym,U ordinal,int json,int first){
 if(json){
  if(!first)peChar(',');
  peText("\n  {\n    \"kind\": ");peJsonString(kind);
  peText(",\n    \"dll\": ");peJsonString(dll);
  peText(",\n    \"name\": ");if(sym)peJsonString(sym);else peText("null");
  peText(",\n    \"ordinal\": ");if(sym)peText("null");else peNumber(ordinal);
  peText("\n  }");
 }else{
  peText(kind);peChar('\t');peText(dll);peChar('\t');
  if(sym)peText(sym);else{peChar('#');peNumber(ordinal);}
  peChar('\n');
 }
}
static void peImports(int json){
 int first=1;U budget=1000000;
 if(json)peChar('[');
 for(int delay=0;delay<2;delay++){
  U length,step=delay?32:20;
  W start=peDirectory(delay?13:1,&length);
  if(!start)continue;
  int terminated=0;
  for(W off=0;off+step<=length;off+=step){
   B*d=peRva(start+off,step);U bits=0;
   for(U j=0;j<step;j+=4)bits|=get(d+j);
   if(!bits){terminated=1;break;}
   W bias=delay&&!(get(d)&1)?pe.base:0;
   W name=get(d+(delay?4:12)),table=get(d+(delay?16:0));
   if(!table)table=get(d+(delay?12:16));
   if(name<=bias||table<=bias)fail("invalid import descriptor");
   char*dll=peString(name-bias);table-=bias;
   for(;;table+=pe.width){
    if(!budget--)fail("excessive import table");
    B*b=peRva(table,pe.width);
    W v=pe.width==8?pe64(b):get(b);
    if(!v)break;
    int byOrdinal=!!(v&((W)1<<(pe.width*8-1)));
    if(!byOrdinal&&(v<=bias||v-bias>0xfffffffdULL))fail("invalid import name RVA");
    char*sym=byOrdinal?0:peString(v-bias+2);
    peImportRow(delay?"delay":"normal",dll,sym,v&65535,json,first);
    first=0;
   }
  }
  if(!terminated)fail("unterminated import directory");
 }
 if(json)peText(first?"]\n":"\n]\n");
}
static void peName(char*s){
 if(!*s)fail("empty DEF name");
 for(;*s;s++)if((B)*s<32||(B)*s>126||*s=='"')fail("invalid DEF name");
}
static void peToken(char*s){
 peName(s);
 int quote=peEqual(s,"LIBRARY")||peEqual(s,"EXPORTS")||strchr(s,' ')||strchr(s,'=')||strchr(s,';');
 if(quote)peChar('"');
 peText(s);
 if(quote)peChar('"');
}
static int peIsData(U addr){
 for(U i=0;i<pe.nsec;i++){
  PeSection*s=pe.sec+i;
  if(addr>=s->va&&(addr-s->va<s->virt||addr-s->va<s->raw))return !(s->flags&0x20000000);
 }
 return 0;
}
static void peDllDef(char*dll){
 if(!(pe.flags&0x2000))fail("expected a DLL");
 U size;W start=peDirectory(0,&size);
 if(!start||size<40)fail("no export directory");
 B*dir=peRva(start,40);
 U base=get(dir+16),count=get(dir+20),named=get(dir+24);
 if(!count||count>1000000||named>1000000)fail("invalid export count");
 B*funcs=peRva(get(dir+28),count*4);
 // Preserve multiple names for a single address-table slot.
 U*head=mem(count*sizeof(U)),*next=mem((named+1)*sizeof(U));
 B*names=0;
 if(named){
  names=peRva(get(dir+32),named*4);
  B*slots=peRva(get(dir+36),named*2);
  for(U i=named;i;i--){
   U slot=pe16(slots+2*(i-1));
   if(slot>=count)fail("invalid export ordinal index");
   next[i]=head[slot];head[slot]=i;
  }
 }
 peText("LIBRARY ");peToken(dll);peText("\nEXPORTS\n");
 int emitted=0;
 for(U slot=0;slot<count;slot++){
  U addr=get(funcs+slot*4);if(!addr)continue;
  if(base>0xffffffffU-slot)fail("export ordinal overflow");
  U ordinal=base+slot;
  char*forward=addr>=start&&addr<start+size?peString(addr):0;
  int data=!forward&&peIsData(addr);
  U i=head[slot];
  do{
   peText("    ");
   if(i)peToken(peString(get(names+4*(i-1))));
   else{peText("ordinal_");peNumber(ordinal);}
   peText(" @");peNumber(ordinal);
   if(!i)peText(" NONAME");
   if(data)peText(" DATA");
   if(forward){peText(" ; forwarded to ");peText(forward);}
   peChar('\n');emitted=1;i=next[i];
  }while(i);
 }
 if(!emitted)fail("no exports");
}

typedef struct {char*name;U ordinal,data,offset;} DefEntry;
typedef struct {char*name;U index;} DefSymbol;
static int peEntryCmp(const void*a,const void*b){
 return strcmp(((const DefEntry*)a)->name,((const DefEntry*)b)->name);
}
static int peSymbolCmp(const void*a,const void*b){
 return strcmp(((const DefSymbol*)a)->name,((const DefSymbol*)b)->name);
}
static void peBig(U n){
 B*q=peAppend(4);q[0]=n>>24;q[1]=n>>16;q[2]=n>>8;q[3]=n;
}
static void peMember(char*name,U size){
 B*h=peAppend(60);
 for(int i=0;i<58;i++)h[i]=' ';
 char field[12];peDecimal(field,size);
 memcpy(h,name,strlen(name));h[16]=h[28]=h[34]='0';
 memcpy(h+40,"644",3);memcpy(h+48,field,strlen(field));h[58]=96;h[59]=10;
}
static void peArchive(char*dll,DefEntry*entries,U count){
 qsort(entries,count,sizeof *entries,peEntryCmp);
 DefSymbol*index=mem(2*count*sizeof *index);
 U ns=0,body=0,dllLen=strlen(dll)+1;
 for(U i=0;i<count;i++){
  DefEntry*e=entries+i;
  if(i&&EQ(e->name,entries[i-1].name))fail("duplicate DEF name");
  e->offset=body;
  W length=60+20+(W)strlen(e->name)+1+dllLen;
  if(length>DATA_LIMIT-body)fail("archive too large");
  body+=(U)(length+(length&1));
  if(!e->data)index[ns++]=(DefSymbol){e->name,i};
  index[ns++]=(DefSymbol){peJoin("__imp_",e->name),i};
 }
 qsort(index,ns,sizeof *index,peSymbolCmp);
 W length=4+4*ns;
 for(U i=0;i<ns;i++){
  if(i&&EQ(index[i-1].name,index[i].name))fail("duplicate archive symbol");
  length+=strlen(index[i].name)+1;
 }
 W start=8+60+length+(length&1);
 if(start+body>DATA_LIMIT)fail("archive too large");
 peText("!<arch>\n");peMember("/",(U)length);peBig(ns);
 for(U i=0;i<ns;i++)peBig((U)start+entries[index[i].index].offset);
 for(U i=0;i<ns;i++)peBytes(index[i].name,strlen(index[i].name)+1);
 if(length&1)peChar('\n');
 for(U i=0;i<count;i++){
  DefEntry*e=entries+i;
  U symLen=strlen(e->name)+1,payload=symLen+dllLen;
  char label[17]="i";char*tail=peDecimal(label+1,i);memcpy(tail,".obj/",6);
  peMember(label,20+payload);
  B*h=peAppend(20);
  put(h,0xffff0000U);put(h+4,0x86640000U);put(h+8,0);
  put(h+12,payload);pePut16(h+16,e->ordinal);
  pePut16(h+18,(e->ordinal?0:4)|e->data);
  peBytes(e->name,symLen);peBytes(dll,dllLen);
  if(payload&1)peChar('\n');
 }
}
static void peDefError(U line,char*message){
 printf("DEF line %u: ",line);fail(message);
}
static void peDefArchive(char*src,U size,char*override){
 for(U i=0;i<size;i++)if(!src[i])fail("NUL in DEF input");
 if(!strncmp(src,"\xef\xbb\xbf",3))src+=3;
 char*dll=0;int exports=0;
 U line=0,count=0,cap=64;DefEntry*entries=mem(cap*sizeof *entries);
 while(*src){
  char*s=src;line++;
  while(*src&&*src!='\n'&&*src!='\r')src++;
  if(*src){char c=*src;*src++=0;if(c=='\r'&&*src=='\n')src++;}
  char*word[16];int quoted[16],n=0;
  for(;;){
   s=space(s);if(!*s||*s==';')break;
   if(n>=16)peDefError(line,"too many fields");
   quoted[n]=*s=='"';
   if(*s=='"'){
    char*begin=++s;while(*s&&*s!='"')s++;
    if(!*s)peDefError(line,"unterminated quoted name");
    word[n++]=copy(begin,s-begin);s++;
   }else if(*s=='='){word[n++]="=";s++;}
   else{
    char*begin=s;
    while((B)*s>32&&*s!=';'&&*s!='='&&*s!='"')s++;
    word[n++]=copy(begin,s-begin);
   }
  }
  if(!n)continue;
  if(!quoted[0]&&peEqual(word[0],"LIBRARY")){
   if(dll||exports||n!=2)peDefError(line,"invalid LIBRARY");
   dll=word[1];continue;
  }
  int j=0;
  if(!quoted[0]&&peEqual(word[0],"EXPORTS")){exports=1;if(++j==n)continue;}
  if(!exports)peDefError(line,"expected EXPORTS");
  char*name=word[j++];peName(name);
  if(j<n&&!quoted[j]&&EQ(word[j],"=")){
   if(++j==n||!*word[j])peDefError(line,"missing internal name");
   j++;
  }
  U ordinal=0,data=0;int priv=0,noname=0;
  for(;j<n;j++){
   char*w=word[j];
   if(*w=='@'){
    if(ordinal||!w[1])peDefError(line,"invalid ordinal");
    while(*++w){
     if(!digit(*w))peDefError(line,"invalid ordinal");
     ordinal=ordinal*10+*w-'0';
     if(ordinal>65535)peDefError(line,"ordinal out of range");
    }
    if(!ordinal)peDefError(line,"zero ordinal");
   }else if(peEqual(w,"NONAME"))noname=1;
   else if(peEqual(w,"PRIVATE"))priv=1;
   else if(peEqual(w,"DATA"))data=1;
   else peDefError(line,"unsupported export option");
  }
  if(priv)continue;
  if(noname&&!ordinal)peDefError(line,"NONAME requires an ordinal");
  if(count==cap){
   if(cap>=1048576)fail("too many DEF entries");
   cap*=2;DefEntry*more=mem(cap*sizeof *entries);
   memcpy(more,entries,count*sizeof *entries);free(entries);entries=more;
  }
  entries[count++]=(DefEntry){name,noname?ordinal:0,data,0};
 }
 if(override)dll=override;
 if(!dll||!*dll||!count)fail("expected LIBRARY or --dll and public exports");
 peName(dll);
 if(peLeaf(dll)!=dll||strchr(dll,':'))fail("use a DLL file name without a path");
 if(!strchr(dll,'.'))dll=peJoin(dll,".dll");
 peArchive(dll,entries,count);
}
static void peUsage(void){
 printf("tge gendef input.dll [-o result.def] [--dll name.dll]\n"
        "tge def2lib input.def [-o libname.a] [--dll name.dll]\n"
        "tge imports input.exe|input.dll [--json] [-o result.txt]\n");
}
static int peCommand(int argc,char**argv){
 int lib=EQ(argv[1],"def2lib"),list=EQ(argv[1],"imports"),json=0;
 char*path=0,*out=0,*dll=0;
 for(int i=2;i<argc;i++){
  char*s=argv[i];
  if(EQ(s,"--help")||EQ(s,"-h")){peUsage();return 0;}
  if(EQ(s,"-o")||EQ(s,"--output")){
   if(out||++i>=argc)fail("expected one output file");
   out=argv[i];
  }else if(!list&&EQ(s,"--dll")){
   if(dll||++i>=argc)fail("expected one DLL name");
   dll=argv[i];
  }else if(list&&EQ(s,"--json"))json=1;
  else if(*s=='-'||path)fail("invalid PE command arguments");
  else path=s;
 }
 if(!path){peUsage();return 1;}
 if(!out&&!list)out=peDefault(path,lib);
 if(dll&&(!*dll||peLeaf(dll)!=dll||strchr(dll,':')))fail("invalid DLL name");
 int n;B*bytes=readfile(path,&n);
 if(out){
  if(peEqual(path,out))fail("refusing to overwrite input");
  // Also catch alternate spellings and hard links before editing the input buffer.
  FILE*f=fopen(out,"rb");
  if(f){
   B*block=mem(4096);int same=1;
   for(int j=0;j<n;){
    int k=n-j>4096?4096:n-j;
    if(fread(block,1,k,f)!=(size_t)k){same=0;break;}
    for(int a=0;a<k;a++)if(block[a]!=bytes[j+a]){same=0;break;}
    if(!same)break;
    j+=k;
   }
   if(same&&!fread(block,1,1,f))fail("output is identical to input");
   fclose(f);
  }
 }
 if(lib)peDefArchive((char*)bytes,n,dll);
 else{
  peOpen(bytes,n);
  if(list)peImports(json);else peDllDef(dll?dll:peLeaf(path));
 }
 if(out)save(out,peOut.bytes,peOut.size);
 else if(peOut.size){peChar(0);printf("%s",(char*)peOut.bytes);}
 return 0;
}
