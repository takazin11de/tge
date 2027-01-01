extern int ferror(FILE*);
// Short-lived allocations belong to one request or one format input.
typedef struct EdBlock{struct EdBlock*next;int used,cap;} EdBlock;
static EdBlock*edPool;
static void*edAlloc(int n){
 n=align(n+1,16);
 if(!edPool||n>edPool->cap-edPool->used){
  int cap=n>32768?n:32768;
  EdBlock*b=mem(sizeof *b+cap);b->next=edPool;b->cap=cap;edPool=b;
 }
 char*s=(char*)(edPool+1)+edPool->used;edPool->used+=n;return s;
}
static void edReset(void){
 while(edPool){EdBlock*b=edPool;edPool=b->next;free(b);}
}
static char*edSlice(char*s,int n){return memcpy(edAlloc(n),s,n);}
typedef struct {char*s;int n,cap;} EdBuf;
static void edPut(EdBuf*b,char*s,int n){
 if(n<0||n>64000000-b->n)exit(2);
 if(b->n+n>=b->cap){
  b->cap=2*(b->n+n)+128;char*q=edAlloc(b->cap);
  if(b->n)memcpy(q,b->s,b->n);
  b->s=q;
 }
 if(n)memcpy(b->s+b->n,s,n);
 b->n+=n;b->s[b->n]=0;
}
static void edStr(EdBuf*b,char*s){edPut(b,s,strlen(s));}
static void edCh(EdBuf*b,int c){char x=c;edPut(b,&x,1);}
static void edNum(EdBuf*b,int n){if(n>=10)edNum(b,n/10);edCh(b,'0'+n%10);}
#if defined(_WIN32) || defined(TGE_SELF)
#define ED_WIN 1
extern void*GetStdHandle(unsigned);
extern int ReadFile(void*,void*,unsigned,unsigned*,void*);
extern int WriteFile(void*,const void*,unsigned,unsigned*,void*);
static int edRead(void*h,char*s,int n){
 unsigned k=0;return ReadFile(h,s,n,&k,0)?(int)k:0;
}
static int edWrite(void*h,char*s,int n){
 while(n){unsigned k=0;if(!WriteFile(h,s,n,&k,0)||!k)return 0;s+=k;n-=k;}
 return 1;
}
static int edIn(char*s,int n){return edRead(GetStdHandle(-10),s,n);}
static void edOut(int err,char*s){if(!edWrite(GetStdHandle(err?-12:-11),s,strlen(s)))exit(2);}
#else
#define brk edSystemBrk
#include <unistd.h>
#undef brk
#include <sys/wait.h>
static int edIn(char*s,int n){return read(0,s,n);}
static void edOut(int err,char*s){FILE*f=err?stderr:stdout;fwrite(s,1,strlen(s),f);fflush(f);}
#endif
static char edInput[8192];
static int edAt,edEnd;
static int edGet(void){
 if(edAt==edEnd){edAt=0;edEnd=edIn(edInput,sizeof edInput);if(edEnd<=0){edEnd=0;return -1;}}
 return (B)edInput[edAt++];
}
static char*edLine(void){
 EdBuf b={0};int c;
 while((c=edGet())>=0&&c!='\n'){if(b.n>32768)return 0;if(c!='\r')edCh(&b,c);}
 return c<0?0:b.s?b.s:"";
}
static char*edSource(char*file,int limit){
 EdBuf out={0};edStr(&out,"");
 if(!file||EQ(file,"-")){
  int c;while((c=edGet())>=0){if(!c||out.n>=limit)return 0;edCh(&out,c);}
 }else{
  FILE*f=fopen(file,"rb");if(!f)return 0;
  static char buf[4096];int n;
  while((n=fread(buf,1,sizeof buf,f))>0){
   if(out.n+n>limit){fclose(f);return 0;}edPut(&out,buf,n);
  }
  int bad=ferror(f);fclose(f);if(bad)return 0;
 }
 if(strlen(out.s)!=(size_t)out.n)return 0;
 return out.s;
}
static char*edDir(char*s){
 int n=strlen(s);
 while(n&&s[n-1]!='/'&&s[n-1]!='\\')n--;
 return edSlice(s,n);
}
static char*edJoin(char*a,char*b){
 EdBuf r={0};edStr(&r,a);edStr(&r,b);return r.s;
}
#ifdef ED_WIN
extern unsigned GetFullPathNameA(char*,unsigned,char*,char**);
extern int MoveFileExA(char*,char*,unsigned),DeleteFileA(char*);
#else
#include <sys/stat.h>
#endif
static char*edAbsolute(char*file){
 if(*file=='/'||*file=='\\'||(*file&&file[1]==':'))return file;
 char*q=edAlloc(32768);
#ifdef ED_WIN
 unsigned n=GetFullPathNameA(file,32768,q,0);return n&&n<32768?q:file;
#else
 return getcwd(q,32768)?edJoin(edJoin(q,"/"),file):file;
#endif
}
// Write a complete sibling file first. Never truncate the input on failure.
static int edReplace(char*path,char*text){
 char*t=edJoin(path,".tge-format.tmp");
 FILE*f=fopen(t,"wbx");if(!f)return 0;
 size_t n=strlen(text);int ok=fwrite(text,1,n,f)==n;
 if(fclose(f))ok=0;
#ifdef ED_WIN
 if(ok&&MoveFileExA(t,path,1))return 1;
 DeleteFileA(t);
#else
 struct stat st;
 if(ok&&!lstat(path,&st)&&S_ISREG(st.st_mode)&&!chmod(t,st.st_mode&0777)&&!rename(t,path))return 1;
 remove(t);
#endif
 return 0;
}
