// Numeric PE resources. Keep a sorted (type, id, LANGID) list and plan
// all directory and data-entry offsets before copying payloads.
typedef struct { U key[3]; B *bytes; int size; } RcItem;
static RcItem rcItems[4096];
static int rcCount,rcBytes,rcNext;
static char *rcNames[1024];static U rcValues[1024];static int rcDefs;
static U rc16(B*q){return q[0]+256u*q[1];}
static void rcAdd(U kind,U id,U lang,B*bytes,int size){
 if(rcCount>=4096||size<0||size>DATA_LIMIT-rcBytes)fail("resource capacity");
 RcItem item={{kind,id,lang},bytes,size};
 int i=rcCount;
 while(i){
  RcItem*prev=&rcItems[i-1];int j=0;
  while(j<3&&item.key[j]==prev->key[j])j++;
  if(j==3)fail("duplicate resource type/id/language");
  if(item.key[j]>prev->key[j])break;
  rcItems[i]=*prev;i--;
 }
 rcItems[i]=item;rcCount++;rcBytes+=align(size,4);
}
static U rcNumber(U limit){
 p=space(p);U n=0;
 if(alpha(*p)){
  char*s=name();int i=0;
  while(i<rcDefs&&!EQ(s,rcNames[i]))i++;
  if(i==rcDefs)fail("unknown resource constant");
  n=rcValues[i];
 }else{
  int base=take("0x")||take("0X")?16:10;
  char*start=p;
  for(;;){
   int c=*p,d=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:16;
   if(d>=base)break;
   if(n>(0xffffffffU-(U)d)/(U)base)fail("resource number overflow");
   n=n*base+d;p++;
  }
  if(p==start)fail("resource number expected");
 }
 if(n>limit)fail("resource number out of range");
 return n;
}
static int rcTree(B*q,int lo,int hi,int level,int rva){
 int base=rcNext,n=0;
 for(int i=lo;i<hi;i++)if(i==lo||rcItems[i].key[level]!=rcItems[i-1].key[level])n++;
 rcNext+=16+8*n;
 if(q){q[base+14]=n;q[base+15]=n>>8;}
 int entry=base+16;
 for(int i=lo;i<hi;){
  RcItem*x=rcItems+i;int j=i+1;
  while(j<hi&&rcItems[j].key[level]==x->key[level])j++;
  int child;
  if(level<2)child=rcTree(q,i,j,level+1,rva);
  else{
   child=rcNext;rcNext+=16;
   if(q){put(q+child,rva+rcNext);put(q+child+4,x->size);memcpy(q+rcNext,x->bytes,x->size);}
   rcNext+=align(x->size,4);
  }
  if(q){put(q+entry,x->key[level]);put(q+entry+4,(U)child|(level<2?0x80000000u:0));}
  entry+=8;i=j;
 }
 return base;
}
static void rcIcon(U id,U lang,B*b,int n){
 if(n<6||get(b)!=65536)fail("invalid ICO");
 int count=rc16(b+4);
 if(!count||count>4095||6+16*count>n)fail("invalid ICO directory");
 B*g=mem(6+14*count);memcpy(g,b,6);
 for(int i=0;i<count;i++){
  B*e=b+6+16*i;U len=get(e+8),at=get(e+12);
  if(!len||at>(U)n||len>(U)n-at)fail("invalid ICO range");
  int key=rcCount+1;
  B*t=g+6+14*i;memcpy(t,e,12);t[12]=key;t[13]=key>>8;
  rcAdd(3,key,lang,b+at,len);
 }
 rcAdd(14,id,lang,g,6+14*count);
}
// Windows stores 16 counted UTF-16 strings per block. Separate
// STRINGTABLE declarations can supply different slots of the same block.
typedef struct RcStrings {
 U id,lang;B*slot[16];int length[16];struct RcStrings*next;
} RcStrings;
static RcStrings*rcGroups;
static void rcStringTable(U lang){
 int brace=take("{");if(!brace)need("BEGIN");
 while(!take(brace?"}":"END")){
  U id=rcNumber(65535),block=id/16+1,index=id%16;
  RcStrings*g=rcGroups;
  while(g&&(g->lang!=lang||g->id!=block))g=g->next;
  if(!g){
   g=mem(sizeof *g);g->id=block;g->lang=lang;g->next=rcGroups;rcGroups=g;
  }
  if(g->slot[index])fail("duplicate string ID");
  take(",");take("L");need("\"");
  int cap=32,n=0;B*buf=mem(cap);
  while(*p!='"'){
   if(!*p||*p=='\r'||*p=='\n'||n>=65535)fail("invalid resource string");
   U c=*p=='\\'?(U)escape():utf8read(&p);
   if(2*n+4>cap){cap*=2;B*next=mem(cap);memcpy(next,buf,2*n);buf=next;}
   if(c>65535){
    if(n==65534)fail("resource string too long");
    c-=65536;U lead=0xd800+(c>>10);buf[n*2]=lead;buf[n*2+1]=lead>>8;n++;
    c=0xdc00+(c&1023);
   }
   buf[n*2]=c;buf[n*2+1]=c>>8;n++;
  }
  p++;g->slot[index]=buf;g->length[index]=n;take(",");
 }
}
static void rcEmitStrings(void){
 for(RcStrings*g=rcGroups;g;g=g->next){
  int size=32;for(int i=0;i<16;i++)size+=2*g->length[i];
  B*b=mem(size);int at=0;
  for(int i=0;i<16;i++){
   int n=g->length[i];b[at++]=n;b[at++]=n>>8;
   if(n){memcpy(b+at,g->slot[i],2*n);at+=2*n;}
  }
  rcAdd(6,g->id,g->lang,b,size);
 }
}
static void parseScript(char*rc){
 int n;p=(char*)readfile(rc,&n);rcCount=rcBytes=rcDefs=0;
 if(!strncmp(p,"\xef\xbb\xbf",3))p+=3;
 char*last=rc;for(char*t=rc;*t;t++)if(*t=='/'||*t=='\\')last=t+1;
 char*dir=copy(rc,last-rc);
 U lang=0;rcGroups=0;
 while(*space(p)){
  if(take("//")||take(";")){while(*p&&*p!='\n')p++;continue;}
  if(take("/*")){p=strstr(p,"*/");if(!p)fail("unterminated RC comment");p+=2;continue;}
  if(take("#")){
   need("define");if(rcDefs==1024)fail("resource constants");
   rcNames[rcDefs]=name();rcValues[rcDefs]=rcNumber(0xffffffffU);rcDefs++;continue;
  }
  if(take("LANGUAGE")){U a=rcNumber(1023);need(",");lang=a+(rcNumber(63)<<10);continue;}
  if(take("STRINGTABLE")){rcStringTable(lang);continue;}
  U id=rcNumber(65535),kind=10;int ico=0,bmp=0;
  if(take("RT_MANIFEST")||take("MANIFEST"))kind=24;
  else if(take("ICON"))ico=1;
  else if(take("BITMAP")){kind=2;bmp=1;}
  else if(!take("RCDATA")&&!take("RT_RCDATA"))kind=rcNumber(65535);
  if(!ico&&!bmp&&(take("BEGIN")||take("{"))){
   int brace=p[-1]=='{',cap=64,size=0;
   B*b=mem(cap);
   while(!take(brace?"}":"END")){
    U x=rcNumber(0xffffffffU);int wide=*p=='L'||*p=='l';if(wide)p++;
    if(!wide&&x>65535)fail("use L for DWORD resource values");
    if(size>cap-4){
     if(cap>=DATA_LIMIT)fail("inline resource too large");
     cap*=2;B*next=mem(cap);memcpy(next,b,size);b=next;
    }
    put(b+size,x);size+=wide?4:2;
    if(!take(",")){need(brace?"}":"END");break;}
   }
   rcAdd(kind,id,lang,b,size);continue;
  }
  need("\"");char*t=strchr(p,'"');if(!t)fail("resource file name");
  char*file=copy(p,t-p);p=t+1;
  if(*dir&&*file!='/'&&*file!='\\'&&!strchr(file,':')){
   char*local=joinPath(dir,file);if(readable(local))file=local;
  }
  B*b=readfile(file,&n);
  if(ico)rcIcon(id,lang,b,n);
  else{
   if(bmp){if(n<26||rc16(b)!=0x4d42)fail("invalid BMP");b+=14;n-=14;}
   rcAdd(kind,id,lang,b,n);
  }
 }
 rcEmitStrings();
 if(!rcCount)fail("empty resource script");
}
#include "res_file.h"
static int resource(char*rc,int raw,int rva){
 if(resFile(rc))readRes(rc);else parseScript(rc);
 rcNext=0;rcTree(0,0,rcCount,0,rva);
 if(raw+rcNext>imageCap-50000){
  imageCap=raw+rcNext+2000000;
  B*next=mem(imageCap);memcpy(next,image,raw);image=next;
 }
 rcNext=0;rcTree(image+raw,0,rcCount,0,rva);return rcNext;
}
