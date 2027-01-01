// Retain original token bytes, including comments and literal escapes.
enum {ED_WORD=1,ED_NUM,ED_STRING,ED_COMMENT,ED_RAW,ED_OP};
typedef struct EdTok{char*s;int at,kind,nl,gap;}EdTok;
typedef struct {EdTok*v;int n;}EdLex;
static int edOneOf(char*s,char*list){
 int n=strlen(s);if(!n)return 0;
 while(*list){char*q=list;while(*q&&*q!=' ')q++;
  if(q-list==n&&!strncmp(s,list,n))return 1;
  list=*q?q+1:q;
 }
 return 0;
}
static char*edPhysical(char*q){
 char*start=q;
 while(*q){
  if(*q=='\n'&&q==start)break;
  if(*q=='\n'&&q[-1]!='\\'&&!(q[-1]=='\r'&&q>start+1&&q[-2]=='\\'))break;
  q++;
 }
 if(*q=='\n'&&q>start&&q[-1]=='\r')q--;
 return q;
}
static EdLex edLex(char*src){
 EdLex l={0};int cap=0;
 char*q=src;
 while(*q){
  int nl=0;char*ws=q;
  while(*q&&(B)*q<=32){if(*q=='\n')nl++;q++;}
  if(!*q)break;
  char*a=q;int kind=ED_OP;
  if(*q=='#'||*q=='\\'){
   kind=ED_RAW;q=edPhysical(q);
  }else if(*q=='/'&&q[1]=='/'){kind=ED_COMMENT;q=edPhysical(q);}
  else if(*q=='/'&&q[1]=='*'){
   kind=ED_COMMENT;q+=2;while(*q&&!(q[0]=='*'&&q[1]=='/'))q++;if(*q)q+=2;
  }else if(*q=='"'||(*q==39)){
   kind=ED_STRING;int c=*q++;
   while(*q&&*q!=c){if(*q=='\\'&&q[1])q++;q++;}
   if(*q)q++;
  }else if(alpha(*q)){
   kind=ED_WORD;while(id(*q))q++;
  }else if(digit(*q)||(*q=='.'&&digit(q[1]))){
   kind=ED_NUM;q++;
   while(id(*q)||*q=='.'||*q==39||((*q=='+'||*q=='-')&&strchr("EePp",q[-1])))q++;
  }else{
   static char*ops[]={"<<=",">>=","...","->","++","--","&&","||","==","!=","<=",">=","<<",">>","+=","-=","*=","/=","%=","&=","|=","^=","[[","]]","<:",":>","<%","%>","%:",0};
   int k=0;while(ops[k]&&strncmp(q,ops[k],strlen(ops[k])))k++;
   q+=ops[k]?strlen(ops[k]):1;
  }
  if(l.n+3>=cap){
   cap=cap?cap*2:128;EdTok*v=edAlloc(cap*sizeof *v);
   if(l.n)memcpy(v,l.v,l.n*sizeof *v);
   l.v=v;
  }
  char*s=edSlice(a,q-a);
  // One opaque region: do not re-indent, collapse blank lines or parse
  // braces in disabled code. Only a comment may re-enable formatting.
  if(kind==ED_COMMENT&&strstr(s,"clang-format off")){
   kind=ED_RAW;
   while(*q){
    char*line=strchr(q,'\n');if(!line){q+=strlen(q);break;}
    line++;
    if(!*line)break;
    q=edPhysical(line);
    char*first=line;while(*first==' '||*first=='\t')first++;
    if(!strncmp(first,"//",2)||!strncmp(first,"/*",2)){
     char*on=strstr(first,"clang-format on");if(on&&on<q)break;
    }
   }
   s=edSlice(a,q-a);
  }
  if(kind==ED_RAW&&a>ws){while(a>ws&&a[-1]!='\n')a--;s=edSlice(a,q-a);}
  l.v[l.n++]=(EdTok){s,(int)(a-src),kind,nl,a!=ws};
 }
 return l;
}
