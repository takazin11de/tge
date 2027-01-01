#include "io.h"
#include "lex.h"
#include "format.h"
#include "json.h"
#include "worker.h"
#include "documents.h"
static char*edTypes="int void double char float long short bool unsigned signed struct union enum auto typeof _Bool _BitInt __int128";
static char*edWords="alignas alignof auto bool break case char const constexpr continue default do double else enum extern false float for goto if inline int long nullptr register restrict return short signed sizeof static static_assert struct switch thread_local true typedef typeof typeof_unqual union unsigned void volatile while _Atomic _BitInt _Complex _Generic _Imaginary _Noreturn";
static int edDeclaration(EdTok*v,int i){
 if(!i||v[i].kind!=ED_WORD||edOneOf(v[i].s,edWords))return 0;
 int k=i-1;
 while(k>0&&edOneOf(v[k].s,"* const volatile restrict"))k--;
 if(v[k].kind!=ED_WORD||(!edOneOf(v[k].s,edTypes)&&edOneOf(v[k].s,edWords)))return 0;
 return v[i+1].s&&EQ(v[i+1].s,"(")?3:6;
}
static void edSuggest(EdBuf*b,char*s,int kind){
 if(b->s[b->n-1]!='[')edCh(b,',');
 edStr(b,"{\"label\":");edQuote(b,s);edStr(b,",\"kind\":");edNum(b,kind);edCh(b,'}');
}
// Collect declarations from the open buffer first, then direct includes.
// Do not recursively expand arbitrary header graphs on each keystroke.
static void edCandidates(EdBuf*b,EdLex*l,char*prefix,int len,char**seen,int*countNames,int header){
 EdTok*v=l->v;
 for(int i=0;i<l->n&&*countNames<512;i++){
  int kind=edDeclaration(v,i);char*s=v[i].s;
  if(v[i].kind==ED_RAW){
   char*q=space(s);
   if(*q!='#')continue;
   q=space(q+1);if(strncmp(q,"define",6)||id(q[6]))continue;
   q=space(q+6);char*t=q;while(id(*q))q++;
   if(q==t)continue;
   s=edSlice(t,q-t);kind=21;
  }
  if(!kind||(header&&kind==6)||strncmp(prefix,s,len))continue;
  int k=0;while(k<*countNames&&!EQ(seen[k],s))k++;
  if(k<*countNames)continue;
  seen[*countNames]=s;(*countNames)++;edSuggest(b,s,kind);
 }
}
#include "navigation.h"
static void edHints(EdBuf*b,EdDoc*d,EdJson*params,char*method){
 char*src=d->src;
 int at=edPoint(src,edField(params,"position")),a=at,z=at;
 while(a&&id(src[a-1]))a--;
 while(id(src[z]))z++;
 int completion=EQ(method,"textDocument/completion");
 if(completion&&edMembers(b,d,a,at,z))return;
 EdUnit*u=edAlloc(33*sizeof *u);
 u->path=edCanonical(edAbsolute(edPath(d->uri)));u->uri=d->uri;u->src=src;
 EdLex l=edLex(src);u->lex=l;EdTok*v=l.v;
 if(EQ(method,"textDocument/definition")){
  for(int i=0;i<l.n;i++){
   if(v[i].kind!=ED_RAW||at<v[i].at||at>v[i].at+(int)strlen(v[i].s))continue;
   char*s=space(v[i].s);
   if(*s!='#')continue;
   s=space(s+1);if(strncmp(s,"include",7))continue;
   s=space(s+7);if(*s!='"'&&*s!='<')continue;
   int local=*s=='"';char*q=strchr(s+1,local?'"':'>');
   int off=at-v[i].at;
   if(!q||off<s-v[i].s||off>q-v[i].s)continue;
   char*file=edSlice(s+1,q-s-1);
   EdProject*p=edProject(u->path,0);
   for(int h=local?-1:0;h<=p->n;h++){
    char*dir=h<0?edDir(u->path):h==p->n?edJoin(edDir(edAbsolute(driverPath)),"include"):p->dirs[h];
    char*path=edRelative(dir,file);
    int budget=4000000;
    if(*file&&edAddUnit(u,1,path,&budget)){
     edStr(b,"{\"uri\":");edQuote(b,u[1].uri?u[1].uri:u->uri);
     edStr(b,",\"range\":");edRange(b,"",0,0);edCh(b,'}');return;
    }
   }
   edStr(b,"null");return;
  }
 }
 int units=edHeaders(u);
 if(EQ(method,"textDocument/completion")){
  edCh(b,'[');
  char**seen=edAlloc(512*sizeof(char*));int n=0;
  edCandidates(b,&l,src+a,at-a,seen,&n,0);
  for(int j=1;j<units&&n<512;j++)edCandidates(b,&u[j].lex,src+a,at-a,seen,&n,1);
  char*q=edWords;
  while(*q){
   char*t=q;while(*q&&*q!=' ')q++;
   char*s=edSlice(t,q-t);if(!strncmp(s,src+a,at-a))edSuggest(b,s,14);
   if(*q)q++;
  }
  edCh(b,']');return;
 }
 int signature=EQ(method,"textDocument/signatureHelp"),active=0,found=-1;
 char*word=signature?edCallee(&l,at,&active):edSlice(src+a,z-a);
 if(!word||!*word){edStr(b,"null");return;}
 for(int j=0;j<units;j++){
  v=u[j].lex.v;
  for(int i=0;i<u[j].lex.n;i++)if(EQ(word,v[i].s)){
   int kind=edDeclaration(v,i);
   if(kind&&(!signature||kind==3)&&(found<0||(!j&&v[i].at<=a)))found=i;
  }
  if(found>=0){u+=j;src=u->src;l=u->lex;break;}
 }
 if(found<0){edStr(b,"null");return;}
 int start=v[found].at,stop=start+strlen(word);
 if(EQ(method,"textDocument/definition")){
  edStr(b,"{\"uri\":");edQuote(b,u->uri);edStr(b,",\"range\":");edRange(b,src,start,stop);edCh(b,'}');
 }else{
  int k=found-1;
  while(k&&edOneOf(v[k].s,"* const volatile restrict long short signed unsigned struct enum union"))k--;
  if(signature){edSignature(b,u,k,found,active);return;}
  if(edDeclaration(v,found)==3){
   for(int j=found+1;j<l.n&&j<found+80;j++)if(EQ(v[j].s,")")){stop=v[j].at+1;break;}
  }
  edStr(b,"{\"contents\":{\"language\":\"c\",\"value\":");edQuote(b,edSlice(src+v[k].at,stop-v[k].at));edStr(b,"}}");
 }
}
static void edReply(EdJson*j,char*m,EdJson*params,int state){
 EdJson*request=edField(j,"id");if(!request||!request->s)return;
 EdBuf b={0},result={0};edStr(&b,"{\"jsonrpc\":\"2.0\",\"id\":");
 if(request->kind=='"')edQuote(&b,request->s);else edStr(&b,request->s);
 char*error=0;int code=32602;
 char*uri=edVal(edField(params,"textDocument"),"uri");EdDoc*d=edDocument(uri,0);
 if(EQ(m,"initialize")&&!state){
  edStr(&result,"{\"capabilities\":{\"positionEncoding\":\"utf-16\",\"textDocumentSync\":{\"openClose\":true,\"change\":2,\"save\":true},\"completionProvider\":{\"triggerCharacters\":[\".\",\">\"]},\"signatureHelpProvider\":{\"triggerCharacters\":[\"(\",\",\"]},\"hoverProvider\":true,\"definitionProvider\":true,\"documentFormattingProvider\":true},\"serverInfo\":{\"name\":\"tge\",\"version\":\"" TGE_VERSION "\"}}");
 }else if(!state){error="Server not initialized";code=32002;}
 else if(state==2||EQ(m,"initialize")){error="Invalid server state";code=32600;}
 else if(EQ(m,"shutdown"))edStr(&result,"null");
 else if(EQ(m,"textDocument/formatting")){
  if(!d)error="Document not open";
  else{
   EdJson*o=edField(params,"options");int w=edInt(o,"tabSize");
   EdStyle style={w>0&&w<=16?w:2,EQ(edVal(o,"insertSpaces"),"false"),0,1,0,4,0,0,w>0?w:2,0,1,0,0,0,0,0,0,0,0,0,0,0};
   char*out=edConfig(&style,"file",edPath(uri))?edFormat(d->src,&style):0;
   if(!out)error="Unsupported formatting configuration or unsafe edit";
   else if(EQ(out,d->src))edStr(&result,"[]");
   else{
    edStr(&result,"[{\"range\":");edRange(&result,d->src,0,strlen(d->src));
    edStr(&result,",\"newText\":");edQuote(&result,out);edStr(&result,"}]");
   }
  }
 }else if(EQ(m,"textDocument/completion")||EQ(m,"textDocument/signatureHelp")||EQ(m,"textDocument/hover")||EQ(m,"textDocument/definition")){
  if(d)edHints(&result,d,params,m);else error="Document not open";
 }else{code=32601;error="Method not found";}
 if(error){
  edStr(&b,",\"error\":{\"code\":-");edNum(&b,code);edStr(&b,",\"message\":");edQuote(&b,error);edCh(&b,'}');
 }else{edStr(&b,",\"result\":");edStr(&b,result.s);}
 edCh(&b,'}');edSend(&b);
}
static int editorMain(int argc,char**argv){
 if(EQ(argv[1],"cformat"))return edFormatMain(argc,argv);
 if(EQ(argv[1],"--editor-worker"))return edWorker(argv[0]);
 if(argc==3&&EQ(argv[2],"--version")){edOut(0,TGE_BANNER);return 0;}
 if(argc==3&&EQ(argv[2],"--help")){edOut(0,"tge clsp [--stdio]\n");return 0;}
 if(argc>3||(argc==3&&!EQ(argv[2],"--stdio"))){edOut(1,"tge clsp: expected --stdio\n");return 2;}
 driverPaths(argv[0]);int state=0;
 for(;;){
  edReset();EdJson*j=edMessage();if(!j)return state==2?0:1;
  char*m=edVal(j,"method");EdJson*params=edField(j,"params");
  if(EQ(m,"exit"))return state==2?0:1;
  if(edField(j,"id")){
   edReply(j,m,params,state);
   if(!state&&EQ(m,"initialize"))state=1;
   if(state==1&&EQ(m,"shutdown"))state=2;
  }else if(state==1&&(EQ(m,"textDocument/didOpen")||EQ(m,"textDocument/didClose")||EQ(m,"textDocument/didSave")||EQ(m,"textDocument/didChange")))
   edUpdate(driverPath,params,m);
 }
}
