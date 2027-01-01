// TGE for Windows x64
#define TGE_VERSION "0.50"
#define TGE_BANNER "TGE " TGE_VERSION " - Tiny Generator for Executables (Windows x64)\n"
#if defined(BOOT) || defined(TGE_SELF)
typedef unsigned long long size_t;
typedef void FILE;
extern FILE *fopen(const char*,const char*);
#ifdef BOOT
#define main tge_driver_main
#endif
extern int fclose(FILE*),printf(const char*,...),fseek(FILE*,long,int);
extern int ftell(FILE*);
extern size_t fread(void*,size_t,size_t,FILE*),fwrite(const void*,size_t,size_t,FILE*);
extern void *calloc(size_t,size_t),*memcpy(void*,const void*,size_t);
extern int strcmp(const char*,const char*),strncmp(const char*,const char*,size_t);
extern char *strchr(const char*,int),*strstr(const char*,const char*);
extern size_t strlen(const char*);
extern unsigned long strtoul(const char*,char**,int);
extern void exit(int);
#else
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#endif
typedef unsigned U;
typedef unsigned long long W;
typedef unsigned char B;
static void location(void);
static void fail(const char *s){location();printf("%s",TOOL_NAME ": ");printf("%s",s);printf("%s","\n");exit(1);}
static void *mem(size_t n){void*p=calloc(1,n);if(!p)fail("memory");return p;}
static char *copy(char*p,size_t n){return memcpy(mem(n+1),p,n);}
enum { DATA_LIMIT=128*1024*1024 };
static B *readfile(char*name,int*n){
 FILE*f=fopen(name,"rb");if(!f)fail(name);
 fseek(f,0,2);*n=ftell(f);fseek(f,0,0);
 if(*n<0||*n>DATA_LIMIT+4000000)fail("file size");
 B*p=mem(*n+4);if(fread(p,1,*n,f)!=(size_t)*n)fail("read");fclose(f);return p;
}
static void save(char*s,void*p,int n){
 FILE*f=fopen(s,"wb");if(!f||fwrite(p,1,n,f)!=(size_t)n||fclose(f))fail(s);
}
static int digit(int c){return c>='0'&&c<='9';}
static int alpha(int c){return (B)c>=128||c=='_'||((c|32)>='a'&&(c|32)<='z');}
static int id(int c){return alpha(c)||digit(c);}
static char *space(char*p){while(*p&&*p<=32&&*p>0)p++;return p;}
#define EQ(a,b) (!strcmp(a,b))
static char*p;
static int take(char*s){
 p=space(p);int n=strlen(s);
 if(strncmp(p,s,n)||(alpha(*s)&&id(s[n-1])&&id(p[n])))return 0;
 p+=n;return 1;
}
static void need(char*s){if(!take(s)){printf("near %.40s\n",p);fail(s);}}
static char*name(void){char*q=p=space(p);if(!alpha(*p))fail("identifier");while(id(*p))p++;return copy(q,p-q);}
#include "../ir/ir.h"
#include ABI_IMPLEMENTATION
#include "../ir/pipeline.h"
#include "../frontend/frontend.h"
#include BACKEND_IMPLEMENTATION
#include "../link/coff.h"
#include "../link/linker.h"
