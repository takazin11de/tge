#define __TGE_BUILD_CRT 1
// Windows x64 va_list is a sequence of eight-byte argument slots.
#define __TGE_FORMAT_IMPL 1
#include <wchar.h>
#include "../../src/core/format.h"
void*malloc(size_t);
void free(void*);
int isspace(int);
int iswspace(unsigned short);
typedef unsigned long long Slot;
typedef struct {
 FILE*file;
 void*buf;
 size_t cap;
 int wide,count;
} Channel;

static void unitPut(void*p,int wide,int at,int c){
 if(wide)((unsigned short*)p)[at]=c;
 else ((unsigned char*)p)[at]=c;
}
static int repeatChar(Channel*d,int c,int n){
 if(n<=0)return 1;
 if(n>2147483647-d->count)return 0;
 int at=d->count;
 d->count+=n;
 if(d->file){
  while(n--){
   if(d->wide){if(fputwc(c,d->file)==WEOF)return 0;}
   else if(fputc(c,d->file)==EOF)return 0;
  }
 }else{
  while(n--&&(size_t)at+1<d->cap){unitPut(d->buf,d->wide,at,c);at++;}
 }
 return 1;
}
static int integerOut(Channel*d,FormatSpec*f,Slot x){
 int c=f->kind;
 int base=fmtIn(c,"bB")?2:(c=='o'?8:(fmtIn(c,"xX")?16:10));
 int sign=0;
 Slot mask=~0ULL>>(64-f->bits);
 x&=mask;
 if(c=='d'||c=='i'){
  if(x>>(f->bits-1)){sign='-';x=(0ULL-x)&mask;}
  else if(f->plus)sign='+';
  else if(f->blank)sign=' ';
 }
 int prefix=f->alt&&x&&(base==2||base==16);
 char digits[65];int n=0;
 if(x||f->prec!=0){
  do{
   int r=x%base;
   digits[n++]=r<10?'0'+r:(fmtIn(c,"XB")?'A':'a')+r-10;
   x/=base;
  }while(x);
 }
 int zeros=f->prec>n?f->prec-n:0;
 if(f->alt&&base==8&&!zeros&&(!n||digits[n-1]!='0'))zeros=1;
 int extra=(sign!=0)+2*prefix;
 if(zeros>2147483647-extra-n)return 0;
 int pad=f->width-n-zeros-extra;
 if(pad<0)pad=0;
 if(f->zero&&!f->left&&f->prec<0){zeros+=pad;pad=0;}
 if(!f->left&&!repeatChar(d,' ',pad))return 0;
 if(sign&&!repeatChar(d,sign,1))return 0;
 if(prefix&&(!repeatChar(d,'0',1)||!repeatChar(d,c,1)))return 0;
 if(!repeatChar(d,'0',zeros))return 0;
 while(n)if(!repeatChar(d,digits[--n],1))return 0;
 return !f->left||repeatChar(d,' ',pad);
}
static void putNumber(void*p,int bits,Slot v){
 if(bits==8)*(unsigned char*)p=v;
 else if(bits==16)*(unsigned short*)p=v;
 else if(bits==32)*(unsigned*)p=v;
 else *(Slot*)p=v;
}
static int nativeOut(Channel*d,const void*fmt,char*args){
 if(d->file){
  if(d->wide)return __stdio_common_vfwprintf(0,d->file,fmt,0,args);
  return __stdio_common_vfprintf(0,d->file,fmt,0,args);
 }
 size_t n=d->cap>(size_t)d->count?d->cap-d->count:0;
 if(d->wide){
  unsigned short*p=d->buf;
  if(n)p+=d->count;
  return __stdio_common_vswprintf(0,p,n,fmt,0,args);
 }
 char*p=d->buf;
 if(n)p+=d->count;
 else p=0;
 return __stdio_common_vsprintf(d->cap==(size_t)-1?0:2,p,n,fmt,0,args);
}
static int extended(const void*fmt,int w,int scan){
 for(int i=0;fmtAt(fmt,w,i);){
  int c=fmtAt(fmt,w,i);i++;
  if(c!='%')continue;
  FormatSpec f;
  if(!fmtParse(fmt,w,i,scan,&f))return 0;
  if(f.length==11||fmtIn(f.kind,"bB")||(scan&&f.kind=='i'))return 1;
  i=f.end;
 }
 return 0;
}
static void*piece(const void*fmt,int w,int start,int end,int scan){
 size_t n=end-start;
 void*p=malloc((n+3)*(w+1));
 if(!p)return 0;
 int i=0;
 while(start<end){unitPut(p,w,i,fmtAt(fmt,w,start));start++;i++;}
 if(scan){unitPut(p,w,i,'%');unitPut(p,w,i+1,'n');i+=2;}
 unitPut(p,w,i,0);return p;
}
int __tge_print(FILE*file,void*buf,size_t cap,int w,const void*fmt,char*args){
 Channel dest={file,buf,cap,w,0};
 if(!extended(fmt,w,0))return nativeOut(&dest,fmt,args);
 for(int i=0;fmtAt(fmt,w,i);){
  int start=i,c=fmtAt(fmt,w,i);i++;
  if(c!='%'){if(!repeatChar(&dest,c,1))return -1;continue;}
  FormatSpec f;
  if(!fmtParse(fmt,w,i,0,&f))return -1;
  i=f.end;
  if(f.kind=='%'){if(!repeatChar(&dest,'%',1))return -1;continue;}
  char*before=args;
  if(f.star){
   int width=*(int*)args;args+=8;
   if(width==(-2147483647-1))return -1;
   if(width<0){width=-width;f.left=1;}f.width=width;
  }
  if(f.precisionStar){f.prec=*(int*)args;args+=8;}
  if(f.kind=='n'){
   putNumber(*(void**)args,f.bits,dest.count);
  }else if(f.length==11||fmtIn(f.kind,"bB")){
   if(!integerOut(&dest,&f,*(Slot*)args))return -1;
  }else{
   void*part=piece(fmt,w,start,i,0);
   if(!part)return -1;
   int n=nativeOut(&dest,part,before);free(part);
   if(n<0||n>2147483647-dest.count)return -1;
   dest.count+=n;
  }
  args+=8;
 }
 if(!file&&cap){
  if(w&&(size_t)dest.count>=cap)return -1;
  int end=(size_t)dest.count<cap?dest.count:(int)(cap-1);
  unitPut(buf,w,end,0);
 }
 return dest.count;
}

static int readUnit(Channel*d){
 int c;
 if(d->file){
  if(d->wide){c=fgetwc(d->file);if(c==WEOF)return -1;}
  else{c=fgetc(d->file);if(c==EOF)return -1;}
 }else{c=fmtAt(d->buf,d->wide,d->count);if(!c)return -1;}
 d->count++;return c;
}
static void backUnit(Channel*d,int c){
 if(c<0)return;
 if(d->file){
  if(d->wide)ungetwc(c,d->file);else ungetc(c,d->file);
 }
 d->count--;
}
static int spaceUnit(int w,int c){
 if(c<0)return 0;
 return w?iswspace(c):isspace(c);
}
static int skipSpace(Channel*d){
 int c=readUnit(d);
 while(spaceUnit(d->wide,c))c=readUnit(d);
 return c;
}
static int digitValue(int c){
 if(c>='0'&&c<='9')return c-'0';
 if(c>='a'&&c<='f')return c-'a'+10;
 if(c>='A'&&c<='F')return c-'A'+10;
 return 16;
}
static int integerIn(Channel*d,FormatSpec*f,void*p){
 int left=f->width?f->width:2147483647;
 int c=skipSpace(d);
 if(c<0)return -1;
 int neg=c=='-';
 if(neg||c=='+'){left--;if(!left)return 0;c=readUnit(d);}
 int k=f->kind;
 int base=k=='b'?2:(k=='o'?8:(fmtIn(k,"xX")?16:10));
 int valid=0;
 if(c=='0'){
  valid=1;left--;
  if(k=='i')base=8;
  c=left?readUnit(d):-1;
  if((fmtIn(c,"bB")&&fmtIn(k,"ib"))||(fmtIn(c,"xX")&&fmtIn(k,"ixX"))){
   base=fmtIn(c,"bB")?2:16;valid=0;left--;c=left?readUnit(d):-1;
  }
 }
 Slot value=0;
 while(digitValue(c)<base){
  value=value*base+digitValue(c);valid=1;
  left--;c=left?readUnit(d):-1;
 }
 backUnit(d,c);
 if(valid&&!f->skip)putNumber(p,f->bits,neg?0ULL-value:value);
 return valid;
}
static int nativeIn(Channel*d,const void*fmt,char*args){
 if(d->file){
  if(d->wide)return __stdio_common_vfwscanf(0,d->file,fmt,0,args);
  return __stdio_common_vfscanf(0,d->file,fmt,0,args);
 }
 if(d->wide)return __stdio_common_vswscanf(0,(unsigned short*)d->buf+d->count,(size_t)-1,fmt,0,args);
 return __stdio_common_vsscanf(0,(char*)d->buf+d->count,(size_t)-1,fmt,0,args);
}
int __tge_scan(FILE*file,const void*buf,int w,const void*fmt,char*args){
 Channel src={file,(void*)buf,0,w,0};
 if(!extended(fmt,w,1))return nativeIn(&src,fmt,args);
 int assigned=0,matched=0;
 for(int i=0;fmtAt(fmt,w,i);){
  int start=i,c=fmtAt(fmt,w,i);i++;
  if(spaceUnit(w,c)){int ch=skipSpace(&src);backUnit(&src,ch);continue;}
  FormatSpec f;
  if(c=='%'){
   if(!fmtParse(fmt,w,i,1,&f))return assigned;
   i=f.end;
  }
  if(c!='%'||f.kind=='%'){
   int ch=readUnit(&src);
   if(ch<0)return matched?assigned:-1;
   if(ch!=c){backUnit(&src,ch);return assigned;}
   continue;
  }
  void*p=0;
  if(!f.skip){p=*(void**)args;args+=8;}
  if(f.kind=='n'){
   if(!f.skip)putNumber(p,f.bits,src.count);
   matched=1;continue;
  }
  if(f.length==11||fmtIn(f.kind,"bdiouxX")){
   int ok=integerIn(&src,&f,p);
   if(ok<=0)return ok<0&&!matched?-1:assigned;
  }else{
   // Ask UCRT to report exactly how many code units this field consumed.
   void*part=piece(fmt,w,start,i,1);
   if(!part)return matched?assigned:-1;
   int consumed=-1;
   void*slots[2];slots[0]=p;slots[1]=&consumed;
   int result=nativeIn(&src,part,(char*)(slots+f.skip));free(part);
   if(consumed<0)return result<0&&!matched?-1:assigned;
   src.count+=consumed;
  }
  matched=1;
  if(!f.skip)assigned++;
 }
 return assigned;
}
