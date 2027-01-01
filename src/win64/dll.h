extern void qsort(void*,size_t,size_t,int(*)(const void*,const void*));
static int compareExports(const void*a,const void*b){
 return strcmp(*(char**)a,*(char**)b);
}
static int dllEntry(void){
 if(!exportCount)fail("no public symbols to export");
 if(exportCount>65535)fail("too many exports");
 qsort(exportNames,exportCount,sizeof(char*),compareExports);
 for(int i=1;i<exportCount;i++)if(EQ(exportNames[i-1],exportNames[i]))fail("duplicate export");
 for(int i=0;i<nf;i++)if(EQ(funcs[i].s,"DllMain"))return resolve("DllMain",3);
 return 0;
}
// Map original block offsets before PE directories reuse the packed space.
static int *exportOffsets;
static void mapExports(void){
 exportOffsets=mem(exportCount*sizeof(int));
 for(int i=0;i<exportCount;i++){
  int off=lookupData(exportNames[i]);
  if(off>=0&&tlsFind(off))fail("TLS export unsupported");
  exportOffsets[i]=off<0?0:peOffset(off);
 }
}
static void dllExports(B*o,int rva,char*out){
 char*leaf=out;
 for(char*p=out;*p;p++)if(*p=='/'||*p=='\\')leaf=p+1;
 int n=exportCount,base=reserve(40+n*10),eat=base+40,names=eat+4*n,ord=names+4*n;
 int name=reserve(strlen(leaf)+1);memcpy(data+name,leaf,strlen(leaf)+1);
 put(data+base+12,rva+name);put(data+base+16,1);
 put(data+base+20,n);put(data+base+24,n);
 put(data+base+28,rva+eat);put(data+base+32,rva+names);put(data+base+36,rva+ord);
 for(int i=0;i<n;i++){
  char*s=exportNames[i];int k=reserve(strlen(s)+1);
  memcpy(data+k,s,strlen(s)+1);
  int offset=lookupData(s);
  put(data+eat+4*i,offset>=0?rva+exportOffsets[i]:4096+resolve(s,-1)-512);
  put(data+names+4*i,rva+k);
  data[ord+2*i]=i;data[ord+2*i+1]=i>>8;
 }
 put(o+112,rva+base);put(o+116,used-base);
}
static int compareSites(const void*a,const void*b){
 return *(int*)a-*(int*)b;
}
// One block per 4 KiB page. An ABSOLUTE padding entry needs no fixup.
static void dllRelocations(B*o,int rva){
 int count=0;
 for(DataFix*m=addresses;m;m=m->next)count++;
 int *sites=mem((2*count+5)*sizeof(int)),n=0;
 for(DataFix*m=addresses;m;m=m->next){
  sites[n++]=rva+m->at;
  for(TlsSlot*t=tlsSlots;t;t=t->next)if(m->at>=t->at&&m->at<t->at+t->size)
   sites[n++]=rva+tlsTemplate+t->offset+m->at-t->at;
 }
 if(tlsEnd||nTlsRefs)for(int i=0;i<4;i++)sites[n++]=rva+tlsDir+8*i;
 qsort(sites,n,sizeof(int),compareSites);
 int base=reserve(n?12*n:12),at=base;
 if(!n){put(data+at,4096);put(data+at+4,12);at+=12;}
 for(int i=0;i<n;){
  int page=sites[i]&~4095,start=at;put(data+at,page);at+=8;
  while(i<n&&(sites[i]&~4095)==page){
   int v=sites[i++]-page;
   data[at++]=v;data[at++]=0xa0+(v>>8);
  }
  at=align(at,4);put(data+start+4,at-start);
 }
 used=at;put(o+152,rva+base);put(o+156,at-base);
}
