// A runtime record spans exactly one emitted function, including its prologue.
static int gcSections,bssSize;
static int *codeMap;
static int owner(int at){
 int a=0,b=nRuntime;
 while(a<b){
  int m=(a+b)/2;
  if(runtimeEntries[m].begin<=at)a=m+1;else b=m;
 }
 if(!a||at>=runtimeEntries[a-1].end)fail("invalid function range");
 return a-1;
}
static int markFunction(char*name){
 for(int i=0;i<nf;i++)if(EQ(name,funcs[i].s)){
  int k=owner(funcs[i].at);
  if(codeMap[k])return 0;
  codeMap[k]=1;return 1;
 }
 return 0; // import
}
static int markData(int at){
 Block*b=blockAt(dataOffset(at));
 if(b->live)return 0;
 b->live=1;return 1;
}
static int moveCode(int at){
 int k=owner(at);
 return codeMap[k]?codeMap[k]+at-runtimeEntries[k].begin:0;
}
static int moveRefs(Rel*r,int n){
 int j=0;
 for(int i=0;i<n;i++){
  int at=moveCode(r[i].at);
  if(at)r[j++]=(Rel){at,r[i].offset};
 }
 return j;
}
#include "icf.h"
static int collectSections(int entry){
 codeMap=mem(nRuntime*sizeof(int));if(entry)codeMap[owner(entry)]=1;
 for(int i=0;i<exportCount;i++){
  int at=lookupData(exportNames[i]);
  if(at>=0)markData(at);else if(!markFunction(exportNames[i]))fail(exportNames[i]);
 }
 if(!gcSections){
  for(int i=0;i<nRuntime;i++)codeMap[i]=1;
  for(int i=0;i<blockCount;i++)blocks[i].live=1;
 }
 int changed=gcSections;
 while(changed){
  changed=0;
  for(int i=0;i<nfix;i++)if(codeMap[owner(fix[i].at)])changed|=markFunction(fix[i].s);
  for(int i=0;i<nr;i++)if(codeMap[owner(refs[i].at)])changed|=markData(refs[i].offset);
  for(DataFix*m=addresses;m;m=m->next)if(blockAt(m->at)->live)
   changed|=m->func?markFunction(m->func):markData(m->globalOffset);
 }
 DataFix**p=&addresses;
 while(*p){
  if(!blockAt((*p)->at)->live)*p=(*p)->next;
  else p=&(*p)->next;
 }
 if(icfMode)foldIdentical(entry);
 int dest=512;
 for(int i=0;i<nRuntime;i++)if(codeMap[i]){
  codeMap[i]=dest;dest+=runtimeEntries[i].end-runtimeEntries[i].begin;
 }
 if(entry)entry=moveCode(entry);
 int j=0;
 for(int i=0;i<nf;i++){
  int at=moveCode(funcs[i].at);
  if(at){funcs[i].at=at;funcs[j++]=funcs[i];}
 }
 nf=j;j=0;
 for(int i=0;i<nfix;i++){
  int at=moveCode(fix[i].at);
  if(at){fix[i].at=at;fix[j++]=fix[i];}
 }
 nfix=j;nr=moveRefs(refs,nr);nTlsRefs=moveRefs(tlsRefs,nTlsRefs);
 j=0;
 for(int i=0;i<nRuntime;i++)if(codeMap[i]){
  RuntimeEntry r=runtimeEntries[i];int size=r.end-r.begin;
  if(codeMap[i]!=r.begin)for(int k=0;k<size;k++)image[codeMap[i]+k]=image[r.begin+k];
  r.begin=codeMap[i];r.end=r.begin+size;runtimeEntries[j++]=r;
 }
 for(int i=dest;i<align(dest,512);i++)image[i]=0;
 nRuntime=j;pos=dest;return entry;
}
static int mapped(int at){
 Block*b=blockAt(at);
 return b->dest+(at-b->at);
}
static void pinBlock(int at,int size){
 if(blockAt(at)!=blockAt(at+size-1))fail("relocation crosses data block");
 Block*b=blockAt(at);b->pinned=1;b->live=1;
}
static void pinTLS(void){
 if(tlsIndex>=0){pinBlock(tlsIndex,4);pinBlock(tlsDir,48);}
 for(TlsSlot*s=tlsSlots;s;s=s->next)pinBlock(s->at,s->size);
}
// Keep relocation sites and TLS templates file-backed. Zero-fill only whole objects.
static void packBlocks(int gc){
 int bytes=0;bssSize=0;
 for(DataFix*m=addresses;m;m=m->next)pinBlock(m->at,8);
 for(int i=0;i<blockCount;i++){
  Block*b=blocks+i;
  if(gc&&!b->live)continue;
  b->zero=!b->pinned;
  if(b->zero)for(int j=0;j<b->size;j++)if(data[b->at+j]){b->zero=0;break;}
  int al=b->at&-b->at;if(!al||al>4096)al=4096;
  int*cursor=b->zero?&bssSize:&bytes;
  b->dest=align(*cursor,al);*cursor=b->dest+b->size;
 }
 B*next=mem(bytes+1);
 for(int i=0;i<blockCount;i++){
  Block*b=blocks+i;
  if(!b->zero&&(!gc||b->live))memcpy(next+b->dest,data+b->at,b->size);
 }
 data=next;used=bytes;dataCap=bytes;
}
static int peOffset(int at){
 at=dataOffset(at);
 return mapped(at)-(blockAt(at)->zero?align(bssSize,4096):0);
}
static void placeTLS(void){
 if(tlsIndex>=0){tlsIndex=mapped(tlsIndex);tlsDir=mapped(tlsDir);}
 for(TlsSlot*s=tlsSlots;s;s=s->next)s->at=mapped(s->at);
 for(int i=0;i<nTlsRefs;i++)tlsRefs[i].offset=mapped(dataOffset(tlsRefs[i].offset));
}
