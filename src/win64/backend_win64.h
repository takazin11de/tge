static int stackReserve=1048576;
enum { CODE_LIMIT=16*1024*1024 };
static B imageStart[65536],*image=imageStart;
static int imageCap=sizeof(imageStart);static int pos=512;
static void ensureCode(int need){
 if(need>CODE_LIMIT)fail("code size");
 if(need<=imageCap)return;
 int cap=imageCap;
 while(cap<need)cap*=2;
 B*next=mem(cap);memcpy(next,image,pos);image=next;imageCap=cap;
}
static void put(B*q,U v){for(int i=0;i<4;i++)q[i]=v>>(8*i);}
static U get(B*q){return q[0]|q[1]<<8|q[2]<<16|(U)q[3]<<24;}
static void byte(int v){if(pos>=imageCap)ensureCode(pos+1);image[pos++]=v;}
static void word(U v){for(int i=0;i<4;i++)byte(v>>(8*i));}
static void pair(int a,int b){byte(a);byte(b);}
static Symbol *fix;static int nfix,fixCap;
#include "x64.h"
#include "../link/archives.h"
static void emitWin64(Symbol*symbol){
 symbol->at=pos;
 code(symbol->s);
}
// Calls and static function pointers must share the same import thunk.
static int importTarget(char*s,int*ni){
 Import*m=lookupImport(s);
 if(!m)return 0;
 for(int j=0;j<nf;j++)if(EQ(funcs[j].s,s))return 0;
 if(m->isData)fail("data import requires __declspec(dllimport)");
 if(m->at<=0){if(!m->at)(*ni)++;m->at=pos;pair(0xff,0x25);word(0);}
 return m->at;
}
static int resolve(char*s,int arity){
 for(int i=0;i<nf;i++)if(EQ(funcs[i].s,s)){
  if(arity>=0&&(funcs[i].arity<0 ? arity< -funcs[i].arity-1 : funcs[i].arity!=arity))fail("argument count");
  return funcs[i].at;
 }
 fail(s);return 0;
}
static void section(B*h,char*s,int rva,int raw,int size,U flags){
 memcpy(h,s,strlen(s));put(h+8,size);put(h+12,rva);put(h+16,align(size,512));put(h+20,raw);put(h+36,flags);
}
#include "../resource/resources.h"
#include "startup.h"
#include "layout.h"
#include "dll.h"
static void linkpe(char*out,char*rc,int strip){
 int entry=sharedOutput?dllEntry():mainEntry();
 pinTLS();
 if(gcSections||icfMode==1)entry=collectSections(entry);
 packBlocks(gcSections);placeTLS();
 if(sharedOutput)mapExports();
 for(int i=0;i<nr;i++)refs[i].offset=peOffset(refs[i].offset);
 for(DataFix*m=addresses;m;m=m->next){
  m->at=mapped(m->at);
  if(!m->func)m->globalOffset=peOffset(m->globalOffset);
 }
 int ni=0;
 for(int i=0;i<nfix;i++){
  Symbol t=fix[i];
  int variable=!strncmp(t.s,"@D",2);
  if(variable||t.arity==-2||(t.arity==-1&&dllMode(t.s)==1)){
   Import*m=lookupImport(variable?t.s+2:t.s);
   if(!m||m->isData!=variable)fail(t.s);
   if(!m->at){m->at=-1;ni++;}
   if(t.arity==-1){
    if(t.at<515||image[t.at-2]!=0x8d)fail("invalid IAT address instruction");
    image[t.at-2]=0x8b;
   }
   fix[i].arity=-2;fix[i].s=m->s;continue;
  }
  int target=importTarget(t.s,&ni);
  if(!target)target=resolve(t.s,t.arity);
  put(image+t.at,target-t.at-4);
 }
 for(DataFix*m=addresses;m;m=m->next)if(m->func)importTarget(m->func,&ni);
 // Reserve unwind metadata before retaining pointers into the header.
 if(sharedOutput&&pos==512)byte(0xc3);
 ensureCode(pos+exceptionSize());
 image[0]='M';image[1]='Z';put(image+60,128);B*h=image+128,*o=h+24;
 exceptionDirectory(o);
 int size=pos-512,raw=align(pos,512),rva=4096+align(size,4096)+align(bssSize,4096);
 for(int i=0;i<nr;i++)put(image+refs[i].at,rva+refs[i].offset-(4096+refs[i].at-512+4));
 for(DataFix*m=addresses;m;m=m->next){
  Import*imp=m->func?lookupImport(m->func):0;
  W addr=0x140000000ULL+m->delta+m->globalOffset+(m->func?4096+(imp&&imp->at?imp->at:resolve(m->func,-1))-512:rva);
  put(data+m->at,addr);put(data+m->at+4,addr>>32);
 }
 tlsDirectory(o,rva);
 if(ni){
  char**names=mem(ni*sizeof(char*));int nd=0;
  for(Import*m=imports;m;m=m->next)if(m->at){
   int d=0;while(d<nd&&!EQ(names[d],m->dll))d++;
   if(d==nd)names[nd++]=m->dll;
  }
  int bytes=(ni+nd)*8,imp=reserve(20*(nd+1));
  int tbl=reserve(bytes),iat=reserve(bytes);
  put(o+120,rva+imp);put(o+124,20*(nd+1));put(o+208,rva+iat);put(o+212,bytes);
  for(int d=0;d<nd;d++){
   int len=strlen(names[d]),dll=reserve(len+1);memcpy(data+dll,names[d],len);
   put(data+imp,rva+tbl);put(data+imp+12,rva+dll);put(data+imp+16,rva+iat);
   for(Import*m=imports;m;m=m->next)if(m->at&&EQ(m->dll,names[d])){
    if(m->ordinal){
     put(data+tbl,m->ordinal);put(data+tbl+4,0x80000000U);
     put(data+iat,m->ordinal);put(data+iat+4,0x80000000U);
    }else{
     int k=reserve(strlen(m->s)+3);memcpy(data+k+2,m->s,strlen(m->s));
     put(data+tbl,rva+k);put(data+iat,rva+k);
    }
    m->iat=rva+iat;
    if(m->at>0)put(image+m->at+2,rva+iat-(4096+m->at-512+6));
    tbl+=8;iat+=8;
   }
   tbl+=8;iat+=8;imp+=20;
  }
 }
 for(int i=0;i<nfix;i++)if(fix[i].arity==-2){
  int at=fix[i].at;put(image+at,lookupImport(fix[i].s)->iat-(4096+at-512+4));
 }

 if(sharedOutput){dllExports(o,rva,out);dllRelocations(o,rva);}
 put(h,0x4550);put(h+4,0x18664+(!!used+!!rc+!!bssSize)*65536);put(h+20,sharedOutput?0x202200f0:0x002300f0);
 put(o,0x20b);put(o+4,raw-512);put(o+16,entry?4096+entry-512:0);put(o+20,4096);
 put(o+24,0x40000000);put(o+28,1);put(o+32,4096);put(o+36,512);
 // No Load Config directory yet. Use the PE 6.0 subsystem contract.
 put(o+40,10);put(o+48,6);put(o+60,512);put(o+68,guiSubsystem?0x01000002:0x01000003);
 if(sharedOutput)o[70]|=0x40;
 put(o+72,stackReserve);put(o+80,4096);put(o+88,1048576);put(o+96,4096);put(o+108,16);
 section(o+240,".text",4096,512,size,0x60000020);
 if(bssSize&&used&&rc){
  B*next=mem(raw+512);memcpy(next,image,512);memcpy(next+1024,image+512,raw-512);
  image=next;imageCap=raw+512;raw+=512;h=image+128;o=h+24;
  put(o+60,1024);put(o+260,1024);
 }
 int dh=280;
 if(bssSize){
  put(o+12,align(bssSize,512));
  section(o+dh,".bss",rva-align(bssSize,4096),0,bssSize,0xc0000080);
  put(o+dh+16,0);dh+=40;
 }
 if(used){
  if(raw+align(used,512)>imageCap-50000){
   imageCap=raw+align(used,512)+2000000;
   B*next=mem(imageCap);memcpy(next,image,raw);image=next;
   h=image+128;o=h+24;
  }
  memcpy(image+raw,data,used);section(o+dh,".data",rva,raw,used,0xc0000040);
  put(o+8,align(used,512));raw+=align(used,512);rva+=align(used,4096);
 }
 if(rc){
  int n=resource(rc,raw,rva);h=image+128;o=h+24;put(o+128,rva);put(o+132,n);put(o+8,align(used,512)+align(n,512));
  section(o+dh+40*!!used,".rsrc",rva,raw,n,0x40000040);raw+=align(n,512);rva+=align(n,4096);
 }
 put(o+56,rva);
 if(!strip){
  int need=raw+nf*18+5;
  for(int i=0;i<nf;i++)need+=strlen(funcs[i].s)+1;
  if(need>imageCap){
   B*next=mem(need);memcpy(next,image,raw);image=next;imageCap=need;h=image+128;
  }
  put(h+12,raw);put(h+16,nf);int strings=raw+nf*18,used=4;if(strings>imageCap-4)fail("symbols");
  for(int i=0;i<nf;i++){
   B*q=image+raw+i*18;char*s=funcs[i].s;int n=strlen(s);
   if(strings+used+n+1>=imageCap)fail("symbols");
   if(n<=8)memcpy(q,s,n);
   else {put(q+4,used);memcpy(image+strings+used,s,n+1);used+=n+1;}
   put(q+8,funcs[i].at-512);q[12]=1;q[14]=32;q[16]=2;
  }
  put(image+strings,used);raw=strings+used;
 }
 save(out,image,raw);
}
static void stripfile(char*in,char*out){
 int n;B*q=readfile(in,&n);
 if(n<512||get(q+60)!=128||get(q+128)!=0x4550||get(q+152)!=0x20b||(get(q+148)!=0x002300f0&&get(q+148)!=0x202200f0))fail("TGE PE expected");
 U a=get(q+140),k=get(q+144);
 if(a){
  if(a<512||a>(U)n||k>262144||a+18*k+4>(U)n||get(q+a+18*k)!=n-a-18*k)fail("symbols");
  put(q+140,0);put(q+144,0);n=a;
 }
 save(out,q,n);
}
#include "../link/pe_tools.h"

static void finishWin64(char*out,char*rc,int strip){
 loadLibraries();
 linkpe(out,rc,strip);
 if(sharedOutput&&!noImplib){
  DefEntry*entries=mem(exportCount*sizeof *entries);
  for(int i=0;i<exportCount;i++){
   char*s=exportNames[i];entries[i]=(DefEntry){s,0,lookupData(s)>=0,0};
  }
  peArchive(peLeaf(out),entries,exportCount);
  save(implibPath,peOut.bytes,peOut.size);
 }
}
static const Backend win64={emitWin64,tlsReserve,tlsRegister,requestLibrary,finishWin64};
