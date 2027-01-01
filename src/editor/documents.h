static int edUnits(int c){return c>=240?2:c>=192||c<128?1:0;}
static int edOffset(char*s,int line,int col){
 int i=0;
 while(s[i]&&line>0)if(s[i++]=='\n')line--;
 while(s[i]&&s[i]!='\n'&&s[i]!='\r'&&col>0){
  col-=edUnits((B)s[i++]);while(((B)s[i]&192)==128)i++;
 }
 return i;
}
static void edPosition(EdBuf*b,char*s,int at){
 int line=0,col=0;
 for(int i=0;i<at&&s[i];i++){
  if(s[i]=='\n'){line++;col=0;}else if(s[i]!='\r')col+=edUnits((B)s[i]);
 }
 edStr(b,"{\"line\":");edNum(b,line);edStr(b,",\"character\":");edNum(b,col);edCh(b,'}');
}
static void edRange(EdBuf*b,char*s,int a,int z){
 edStr(b,"{\"start\":");edPosition(b,s,a);edStr(b,",\"end\":");edPosition(b,s,z);edCh(b,'}');
}
static int edPoint(char*s,EdJson*j){return edOffset(s,edInt(j,"line"),edInt(j,"character"));}
static void edDiagnostics(char*program,char*uri,char*src,EdDoc*doc){
 EdBuf b={0},log={0};
 edStr(&b,"{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",\"params\":{\"uri\":");
 edQuote(&b,uri);
 if(doc&&doc->numbered){edStr(&b,",\"version\":");edNum(&b,doc->version);}
 edStr(&b,",\"diagnostics\":[");
 if(src){
  int rc=strlen(src)>4000000?2:edRun(program,edPath(uri),src,&log,0);
  int countDiag=0,errors=0;
  for(char*s=log.s;s&&*s&&countDiag<100;){
   char*e=strchr(s,'\n');if(e){*e=0;if(e>s&&e[-1]=='\r')e[-1]=0;}
   char*m=strstr(s,"tge: "),*warning=strstr(s,"warning: ");
   if(m||warning){
    int at=0;
    char*loc=strstr(s,"): ");
    if(loc){
     char*q=loc;while(q>s&&q[-1]!='(')q--;
     char*comma=strchr(q,',');
     if(comma&&comma<loc){
      int line=strtoul(q,0,10),col=strtoul(comma+1,0,10);
      at=edOffset(src,line-1,0);
      while(col>1&&src[at]&&src[at]!='\n'){at++;col--;}
     }
    }
    if(countDiag++)edCh(&b,',');
    edStr(&b,"{\"range\":");edRange(&b,src,at,at+1);
    edStr(&b,",\"source\":\"tge\",\"severity\":");edNum(&b,warning?2:1);
    if(!warning)errors++;
    edStr(&b,",\"message\":");edQuote(&b,warning?warning+9:m+5);edCh(&b,'}');
   }
   s=e?e+1:0;
  }
  if(rc&&!errors){
   if(countDiag)edCh(&b,',');
   edStr(&b,"{\"range\":");edRange(&b,src,0,1);
   edStr(&b,",\"severity\":1,\"source\":\"tge\",\"message\":\"C analysis failed\"}");
  }
 }
 edStr(&b,"]}}");edSend(&b);
}
static EdDoc*edDocument(char*uri,int create){
 EdDoc*d=edDocs;while(d&&!EQ(d->uri,uri))d=d->next;
 if(!d&&create){
  d=mem(sizeof *d);d->uri=copy(uri,strlen(uri));d->src=copy("",0);d->next=edDocs;edDocs=d;
 }
 return d;
}
static void edUpdate(char*program,EdJson*params,char*method){
 EdJson*doc=edField(params,"textDocument");char*uri=edVal(doc,"uri");
 int open=EQ(method,"textDocument/didOpen");
 EdDoc*d=edDocument(uri,open);if(!d)return;
 if(EQ(method,"textDocument/didClose")){
  EdDoc**q=&edDocs;while(*q!=d)q=&(*q)->next;*q=d->next;
  free(d->src);free(d->uri);free(d);edDiagnostics(program,uri,0,0);return;
 }
 if(open)d->numbered=0;
 if(edField(doc,"version")){
  int ver=edInt(doc,"version");
  if(d->numbered&&ver<=d->version)return;
  d->version=ver;d->numbered=ver>=0;
 }
 if(open){char*s=edVal(doc,"text");free(d->src);d->src=copy(s,strlen(s));}
 EdJson*changes=edField(params,"contentChanges");
 for(EdJson*x=changes?changes->child:0;x;x=x->next){
  char*s=edVal(x,"text");EdJson*r=edField(x,"range");
  int a=r?edPoint(d->src,edField(r,"start")):0;
  int z=r?edPoint(d->src,edField(r,"end")):(int)strlen(d->src);
  if(z<a)continue;
  int n=strlen(s),tail=strlen(d->src+z);
  if(a+n+tail>8000000)continue;
  char*text=mem(a+n+tail+1);memcpy(text,d->src,a);memcpy(text+a,s,n);memcpy(text+a+n,d->src+z,tail);
  free(d->src);d->src=text;
 }
 edDiagnostics(program,uri,d->src,d);
}
