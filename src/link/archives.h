// Read ar archives containing AMD64 COFF short imports (named or ordinal functions).
// Symbol indexes are optional. Only referenced functions get PE import slots.
static char *driverPath,*libDirs[128],**requests;
static int requestCap;
static int libCount,requestCount,loadedCount;
static char*joinPath(char*dir,char*leaf){
 int n=strlen(dir);
 char*path=mem(n+strlen(leaf)+2);memcpy(path,dir,n);
 if(n&&dir[n-1]!='/'&&dir[n-1]!='\\')path[n++]='/';
 memcpy(path+n,leaf,strlen(leaf));return path;
}
static void requestLibrary(char*s){
 for(int i=0;i<requestCount;i++)if(EQ(requests[i],s))return;
 if(*s=='@'&&(s[1]=='I'||s[1]=='E'))dllDirective(s);
 requests=growTable(requests,requestCount,&requestCap,sizeof *requests);
 if(!*s||requestCount>=65536)fail("invalid library request");
 requests[requestCount++]=s;
}
static void queueObject(B*,int);
static int archivePath(char*s){
 s=depKey(s);int n=strlen(s);
 return (n>2&&EQ(s+n-2,".a"))||(n>4&&EQ(s+n-4,".lib"));
}
static char*linkOutput;
static void readArchive(char*path){
 if(linkOutput&&EQ(depKey(path),depKey(linkOutput)))fail("output overwrites archive");
 int n;B*data=readfile(path,&n);
 if(n<8||strncmp((char*)data,"!<arch>\n",8))fail("expected ar archive");
 int found=0;
 for(int off=8;off<n;){
  if(n-off<60)fail("short archive header");
  B*h=data+off;off+=60;
  if(h[58]!=96||h[59]!=10)fail("invalid archive header");
  int size=0,j=48;
  for(;j<58&&h[j]>='0'&&h[j]<='9';j++){
   if(size>DATA_LIMIT/10)fail("archive member too large");
   size=size*10+h[j]-'0';
  }
  if(j==48||size>n-off||(size&1&&size==n-off))fail("invalid archive size");
  B*b=data+off;off+=size+(size&1);
  if(h[0]=='/'&&(h[1]==' '||h[1]=='/'))continue;
  if(size>=20&&(get(b)==0x58664||get(b)==0x68664)){queueObject(b,size);found++;continue;}
  if(size<22||get(b)!=0xffff0000U||get(b+4)!=0x86640000U||
     get(b+12)!=(U)(size-20)||(b[18]&~5)||b[19])fail("expected x64 COFF short import");
  int k=20;
  while(k<size&&b[k])k++;
  if(k==20||k+1>=size||!b[k+1])fail("invalid import name");
  int d=++k;
  while(k<size&&b[k])k++;
  if(k!=size-1)fail("invalid import DLL");
  int ordinal=(b[18]&4)?0:b[16]+256*b[17];
  if(!(b[18]&4)&&!ordinal)fail("zero import ordinal");
  // A data symbol must never become an executable thunk.
  dllImport((char*)b+20,(char*)b+d,ordinal,b[18]&1);
  found++;
 }
 if(!found)fail("no supported archive members");
}
static void loadLibraries(void){
 while(loadedCount<requestCount){
  char*s=requests[loadedCount++];int n=strlen(s);
  if(*s=='@'&&(s[1]=='I'||s[1]=='E'))continue;
  if(archivePath(s)){readArchive(s);continue;}
  char*leaf=mem(n+6);memcpy(leaf,"lib",3);memcpy(leaf+3,s,n);memcpy(leaf+3+n,".a",3);
  char*ms=mem(n+5);memcpy(ms,s,n);memcpy(ms+n,".lib",5);
  int i=0;
  for(;i<libCount;i++){
   char*path=joinPath(libDirs[i],leaf);
   if(!readable(path))path=joinPath(libDirs[i],ms);
   if(readable(path)){readArchive(path);break;}
  }
  if(i==libCount)fail(leaf);
 }
}
static void runtimeImport(char*name,char*lib){
 if(lookupImport(name))return;
 requestLibrary(lib);loadLibraries();
 if(!lookupImport(name))fail(name);
}
