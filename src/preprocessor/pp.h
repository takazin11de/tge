typedef struct Macro{char*k,*v;struct Macro*next;int fn,n,busy,variadic,source;char**args;}Macro;
static Macro*mac;
static char buffer[8000000],*end;
typedef struct{int offset,line;char*file;int packing;} SourceLine;
static SourceLine*linesMap;static int nlines,linesCap,parsing;
// The entire translation unit is preprocessed before parsing. Preserve
// the packing state at each source location, including nested includes.
static int printPragmas,packing,packDepth,packStack[128];
static int packAt(char*pos){
 if(!parsing||!nlines||(W)pos<(W)buffer||(W)pos>(W)end)return 0;
 int lo=0,hi=nlines;
 while(lo<hi){int mid=(lo+hi)/2;if(linesMap[mid].offset<=pos-buffer)lo=mid+1;else hi=mid;}
 return lo?linesMap[lo-1].packing:0;
}
static void packPragma(void){
 need("(");
 if(take(")"))packing=0;
 else if(take("pop")){
  if(!packDepth)fail("unmatched pack(pop)");
  packing=packStack[--packDepth];need(")");
 }else{
  int push=take("push");
  if(push){
   if(packDepth==128)fail("pack stack full");
   packStack[packDepth++]=packing;
  }
  if(!push||take(",")){
   p=space(p);if(!digit(*p))fail("pack alignment expected");
   unsigned long n=strtoul(p,&p,10);
   if(n>(W)model->maxAlign||(n&(n-1)))fail("invalid pack alignment");
   packing=(int)n;
  }
  need(")");
 }
 if(*space(p))fail("trailing pack tokens");
}
static void noteLine(char*file,int line){
 if(nlines>=linesCap){
  linesCap=linesCap?2*linesCap:256;
  SourceLine*q=mem(linesCap*sizeof *q);
  if(nlines)memcpy(q,linesMap,nlines*sizeof *q);
  linesMap=q;
 }
 linesMap[nlines++]=(SourceLine){(int)(end-buffer),line,file,packing};
}
static void location(void){
 if(!parsing||!nlines||(W)p<(W)buffer||(W)p>(W)end)return;
 int i=nlines-1;
 while(i>0&&linesMap[i].offset>p-buffer)i--;
 printf("%s(%d,%d): ",linesMap[i].file,linesMap[i].line,(int)(p-buffer)-linesMap[i].offset+1);
}
static void append(char*p,int n){
 if(n<0||(size_t)(end-buffer+n)>=sizeof buffer)fail("expanded source too large");
 memcpy(end,p,n);end+=n;*end=0;
}
static void text(char*s){append(s,strlen(s));}
static void decimal(U x){if(x>=10)decimal(x/10);char c='0'+x%10;append(&c,1);}
static Macro*macro(char*s){
 for(Macro*m=mac;m;m=m->next)if(EQ(m->k,s))return m->v?m:0;
 return 0;
}
static Macro*define(char*s,char*v){
 Macro*m=mem(sizeof *m);m->k=s;m->v=v;m->next=mac;mac=m;return m;
}
static char*quoteEnd(char*q){
 int c=*q++;
 while(*q&&*q!=c){if(*q=='\\'&&q[1])q++;q++;}
 if(!*q)fail("unclosed quote");
 return q+1;
}
#include "unicode_pp.h"
static char*wordEnd(char*q){while(id(*q))q++;return q;}
static char*fieldEnd(char*q,int rest){
 int level=0;
 while(*q){
  if(*q=='"'||*q==39){q=quoteEnd(q);continue;}
  if(!level&&(*q==')'||(!rest&&*q==',')))return q;
  if(*q=='(')level++;
  if(*q==')')level--;
  q++;
 }
 fail("macro arguments");return q;
}
static void stringify(char*s){
 text("\"");
 while(*s){if(*s=='"'||*s=='\\')text("\\");append(s++,1);}
 text("\"");
}
static void stringifyArgument(char*s){
 char*result=mem(strlen(s)+1),*w=result;
 while(*s){
  if((B)*s<=32){s=space(s);if(w>result&&*s)*w++=' ';continue;}
  if(*s=='"'||*s==39){
   char*e=quoteEnd(s);while(s<e)*w++=*s++;
  }else if(digit(*s)){
   while(id(*s)||*s==39||*s=='.')*w++=*s++;
  }else *w++=*s++;
 }
 stringify(result);
}
static char*fileName;static int lineNo,inCondition;
static void expand(char*q,int level);
#include "deps.h"
#include "directives.h"

#include "paste.h"
static int pasteLength(char*q){
 return !strncmp(q,"##",2)?2:!strncmp(q,"%:%:",4)?4:0;
}
static void substitute(Macro*m,char**args,char*q,int depth){
 if(depth>80)fail("macro nesting");
 int pasting=0;char*begin=end;
 while(*q){
  if(*q=='"'||*q==39||((*q=='L'||*q=='u'||*q=='U')&&(q[1]=='"'||q[1]==39))||
     (!strncmp(q,"u8",2)&&(q[2]=='"'||q[2]==39))){
   char*e=ppTokenEnd(q);append(q,e-q);q=e;pasting=0;continue;
  }
  int join=pasteLength(q);
  if(join){
   while(end>begin&&(B)end[-1]<=32&&end[-1]>3)*--end=0;
   text("\002");
   q=space(q+join);pasting=1;continue;
  }
  int str=m->fn?(*q=='#'?1:!strncmp(q,"%:",2)?2:0):0;if(str)q=space(q+str);
  if(!alpha(*q)){
   if(!*q||str)fail("invalid #");
   char*e=ppTokenEnd(q);append(q,e-q);q=e;pasting=0;continue;
  }
  char*e=wordEnd(q),*s=copy(q,e-q);
  if(EQ(s,"__VA_OPT__")&&m->variadic){
   q=space(e);if(*q++!='(')fail("__VA_OPT__");e=fieldEnd(q,1);
   if(*space(expanded(args[m->n-1],depth)))substitute(m,args,copy(q,e-q),depth+1);
   q=e+1;continue;
  }
  int i=0;while(i<m->n&&!EQ(m->args[i],s))i++;
  if(str&&i==m->n)fail("stringification requires a macro parameter");
  if(i==m->n)text(s);
  else if(str)stringifyArgument(args[i]);
  else if(pasting||pasteLength(space(e)))text(*args[i]?args[i]:"\003");
  else{text(" ");text(expanded(args[i],depth));text(" ");}
  pasting=0;q=e;
 }
}
#include "rescan.h"
// Compare preprocessing tokens and whitespace separation, ignoring edge whitespace.
static void checkReplacement(Macro*m,Macro*prev){
 PPToken*first=tokenList(m->v,0,0);
 for(PPToken*t=first;t;t=t->next){
  if((tokenIs(t,"##")||tokenIs(t,"%:%:"))&&(t==first||!t->next))fail("misplaced ##");
  if(m->fn&&(tokenIs(t,"#")||tokenIs(t,"%:"))){
   int i=0;while(i<m->n&&!tokenIs(t->next,m->args[i]))i++;
   if(i==m->n)fail("stringification requires a macro parameter");
  }
  if(!m->variadic&&(tokenIs(t,"__VA_ARGS__")||tokenIs(t,"__VA_OPT__")))fail("variadic macro required");
 }
 if(!prev||!prev->source)return;
 if(m->fn!=prev->fn||m->variadic!=prev->variadic||m->n!=prev->n)fail("macro redefinition");
 for(int i=0;i<m->n;i++)if(!EQ(m->args[i],prev->args[i]))fail("macro parameter mismatch");
 PPToken*a=first,*b=tokenList(prev->v,0,0);
 for(;a&&b;a=a->next,b=b->next)
  if(!EQ(a->s,b->s)||(a!=first&&a->gap!=b->gap))fail("macro replacement mismatch");
 if(a||b)fail("macro replacement mismatch");
}
static int testDirective(char*s){
 char*start=end;inCondition=1;expand(s,0);inCondition=0;
 // After macro expansion, identifiers including C type keywords become 0.
 PPToken*list=tokenList(start,0,0);end=start;*end=0;
 for(PPToken*t=list;t;t=t->next){
  char*w=t->s;
  if(alpha(*w)&&!strchr(w,39)&&!strchr(w,'"'))w=EQ(w,"true")?"1":"0";
  text(w);text(" ");
 }
 p=start;count=0;ppMode=1;W result=ice();ppMode=0;
 if(*space(p))fail("preprocessor expression");
 int res=!!result;end=start;*end=0;count=0;return res;
}
static void parseDefinition(void){
   char*s=name();Macro*prevMacro=macro(s);Macro*m=define(s,"");m->source=1;
   if(*p=='('){
    p++;m->fn=1;m->args=mem(128*sizeof(char*));
    if(!take(")")){do{
     if(m->n>=127)fail("macro parameters");
     if(take("...")){m->variadic=1;m->args[m->n++]="__VA_ARGS__";break;}
     char*param=name();
     for(int j=0;j<m->n;j++)if(EQ(param,m->args[j]))fail("duplicate macro parameter");
     m->args[m->n++]=param;
    }while(take(","));need(")");}
   }
   m->v=space(p);
   checkReplacement(m,prevMacro);
}
static char**macroOptions;
static int macroCount,macroCap;
static void macroOption(char op,char*arg){
 if(!alpha(*arg)||strchr(arg,'\n')||strchr(arg,'\r'))fail("invalid macro argument");
 char*q=mem(strlen(arg)+4);q[0]=op;memcpy(q+1,arg,strlen(arg));
 char*endName=wordEnd(q+1);
 if(op=='U'){if(*endName)fail("invalid -U");}
 else{
  if(*endName=='('){endName=strchr(endName,')');if(!endName)fail("invalid macro parameters");endName++;}
  if(*endName=='=')*endName=' ';
  else if(!*endName){*endName=' ';endName[1]='1';}
  else fail("invalid -D");
 }
 macroOptions=growTable(macroOptions,macroCount,&macroCap,sizeof *macroOptions);
 macroOptions[macroCount++]=q;
}
static char *editorOverlay;
static void pp(char*file,int level){
 for(Once*o=onceFiles;o;o=o->next)if(EQ(file,o->file))return;
 if(level>48)fail("include nesting");
 int n;char*buf;
 char*overlay=level?(editorHeader?editorHeader(file):0):editorOverlay;
 if(overlay){n=strlen(overlay);buf=mem(n+4);memcpy(buf,overlay,n);}
 else buf=(char*)readfile(file,&n);
 char*out=buf;
 for(char*src=buf;src<buf+n;){
  if(!*src)fail("NUL in source");
  utf8read(&src);
 }
 for(char*q=buf;*q;){
  if(*q=='\\'&&q[1]=='\n'){q+=2;continue;}
  if(*q=='\\'&&q[1]=='\r'&&q[2]=='\n'){q+=3;continue;}
  *out++=*q++;
 }
 *out=0;
 for(char*q=buf;*q;){
  if(*q=='"'||*q==39){q=quoteEnd(q);continue;}
  if(digit(*q)){while(id(*q)||*q==39||*q=='.')q++;continue;}
  if(!strncmp(q,"//",2)){while(*q&&*q!='\n')*q++=' ';}
  else if(!strncmp(q,"/*",2)){char*t=strstr(q+2,"*/");if(!t)fail("comment");while(q<t+2){if(*q!='\n')*q=' ';q++;}}
  else q++;
 }
 sourceIdentifiers(buf);
 char*prevPhysical=physicalFile;physicalFile=file;
 char*prev=fileName;int oldLine=lineNo;fileName=file;lineNo=0;
 int*active=mem(256*sizeof(int)),*seen=mem(256*sizeof(int)),k=0;active[0]=1;
 for(char*q=buf;*q;){
  lineNo++;p=q;q=strchr(q,'\n');if(q)*q++=0;else q=p+strlen(p);
  if(!take("#")&&!take("%:")){
   if(active[k]){
    char*scan=p;int balance=0,lines=0;
    for(;;){
     while(*scan){
      if(*scan=='"'){scan=quoteEnd(scan);continue;}
      if(digit(*scan)){while(id(*scan)||*scan==39)scan++;continue;}
      if(*scan==39){scan=quoteEnd(scan);continue;}
      if(*scan=='(')balance++;
      if(*scan==')')balance--;
      scan++;
     }
     if(!*q||*space(q)=='#'||!strncmp(space(q),"%:",2))break;
     if(balance<=0){
      if(*space(q)!='(')break;
      char*z=scan;while(z>p&&(B)z[-1]<=32)z--;
      char*w=z;while(w>p&&id(w[-1]))w--;
      if(w==z||!macro(copy(w,z-w)))break;
     }
     *scan=' ';scan=q;lines++;
     q=strchr(q,'\n');if(q)*q++=0;else q=scan+strlen(scan);
    }
    noteLine(fileName,lineNo);expand(p,0);text("\n");lineNo+=lines;
   }
   continue;
  }
  if(!*space(p))continue;
  char*cmd=name();p=space(p);
  if(EQ(cmd,"endif")){if(!k||(active[k-1]&&*space(p)))fail("endif");k--;continue;}
  int elif=EQ(cmd,"elif")||EQ(cmd,"elifdef")||EQ(cmd,"elifndef");
  if(elif||EQ(cmd,"if")||EQ(cmd,"ifdef")||EQ(cmd,"ifndef")||EQ(cmd,"else")){
   if(!elif&&!EQ(cmd,"else")){if(++k>=256)fail("if depth");seen[k]=0;}
   if(!k||seen[k]==2)fail("conditional directive");
   if(active[k-1]&&EQ(cmd,"else")&&*space(p))fail("tokens after else");
   int ok=active[k-1]&&!seen[k];
   if(ok&&!EQ(cmd,"else")){
    if(EQ(cmd,"if")||EQ(cmd,"elif"))ok=testDirective(p);
    else {ok=!!macro(name())!=!!strstr(cmd,"ndef");if(*space(p))fail("expected one macro name");}
   }
   active[k]=ok;if(ok)seen[k]=1;if(EQ(cmd,"else"))seen[k]=2;continue;
  }
  if(!active[k])continue;
  if(EQ(cmd,"define")){
   parseDefinition();
  }else if(EQ(cmd,"undef")){define(name(),0);if(*space(p))fail("tokens after undef");}
  else if(EQ(cmd,"include")||EQ(cmd,"embed")){
   int embed=EQ(cmd,"embed");
   Resource resource=resourceName(embed?embedArg(p,0):includeArg(p,0),embed);
   if(embed)embedResource(resource);
   else if(*resource.tail)fail("trailing include tokens");
   else {
    int sys=0;
    char*path=resolveHeader(file,resource.leaf,resource.angle,&sys);
    if(path){
     int saved=depSystem;depSystem|=sys;
     depAdd(path,0,depSystem);pp(path,level+1);depSystem=saved;
    }else if(depGenerated)depAdd(resource.leaf,0,depSystem||resource.angle);
    else fail(resource.leaf);
   }
  }else if(EQ(cmd,"pragma")&&take("pack")){
   if(printPragmas){text("#pragma pack");text(p);text("\n");}
   packPragma();
  }else if(EQ(cmd,"pragma")&&take("wcc_lib")){
   char*lib=name();if(*space(p))fail("invalid library pragma");
   if(printPragmas){text("#pragma wcc_lib ");text(lib);text("\n");}
   if(target)target->library(lib);
  }else if(EQ(cmd,"pragma")&&take("STDC")&&take("FENV_ACCESS")){
   char*mode=name();
   if((*space(p))||(!EQ(mode,"ON")&&!EQ(mode,"OFF")&&!EQ(mode,"DEFAULT")))fail("invalid FENV_ACCESS");
   text(printPragmas?"#pragma STDC FENV_ACCESS ":" __tge_fenv ");text(mode);text("\n");
  }else if(EQ(cmd,"pragma")&&take("once")){
   Once*o=mem(sizeof *o);o->file=file;o->next=onceFiles;onceFiles=o;
  }else if(EQ(cmd,"line")){
   p=expanded(p,0);
   lineNo=strtoul(p,&p,10)-1;
   if(lineNo<0)fail("line number");
   if(take("\"")){char*t=quoteEnd(p-1);fileName=copy(p,t-p-1);}
  }
  else if(EQ(cmd,"warning")){if(depMode!=1)diagnose(WARN_CPP,p,0);}
  else if(!EQ(cmd,"pragma"))fail(EQ(cmd,"error")?p:cmd);
 }
 if(k)fail("missing endif");
 physicalFile=prevPhysical;fileName=prev;lineNo=oldLine;
}
static void preprocess(char*s){
 packing=packDepth=0;onceFiles=0;nlines=0;end=buffer;*end=0;mac=0;vars=0;functions=0;
 for(const Predefine*d=platform->macros;d->name;d++)define(d->name,d->value);
 calendarMacros();define("__STDC__","1");
 define("__STDC_EMBED_NOT_FOUND__","0");define("__STDC_EMBED_FOUND__","1");define("__STDC_EMBED_EMPTY__","2");
 define("__LINE__","1");define("__FILE__","1");
 define("__has_embed","1");define("__has_include","1");define("__has_c_attribute","1");
 define("__STDC_VERSION__","202311L");define("__STDC_HOSTED__",hosted?"1":"0");
 define("__STDC_NO_VLA__","1");
 for(int i=0;i<macroCount;i++){
  char*q=macroOptions[i];p=q+1;define(copy(p,wordEnd(p)-p),0);
  if(*q=='D')parseDefinition();
 }
 pp(s,0);
}
