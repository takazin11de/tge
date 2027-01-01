typedef struct {EdLex lex;char*path,*uri,*src;}EdUnit;
static char*edUri(char*path){
 EdBuf b={0};edStr(&b,*path=='/'?"file://":"file:///");
 char*hex="0123456789ABCDEF";
 for(;*path;path++){
  int c=(B)*path;
  if((c<128&&id(c))||strchr("/:-.~",c))edCh(&b,c);
  else{edCh(&b,'%');edCh(&b,hex[c>>4]);edCh(&b,hex[c&15]);}
 }
 return b.s;
}
static int edAddUnit(EdUnit*u,int n,char*path,int*budget){
 for(int i=0;i<n;i++)if(edSamePath(u[i].path,path))return 1;
 char*src=0,*uri=0;
 for(EdDoc*d=edDocs;d;d=d->next)if(edSamePath(edCanonical(edPath(d->uri)),path)){
  src=d->src;uri=d->uri;break;
 }
 if(!src)src=edSource(path,*budget);
 if(!src)return 0;
 if(strlen(src)>(size_t)*budget)return 1;
 *budget-=strlen(src);
 u[n].src=src;u[n].path=path;u[n].uri=uri?uri:edUri(path);
 u[n].lex=edLex(src);return 1;
}
static int edHeaders(EdUnit*u){
 EdProject*p=edProject(u->path,0);
 char*installed=edJoin(edDir(edAbsolute(driverPath)),"include");
 int n=1,budget=1000000,attempts=0;
 for(int j=0;j<n;j++)for(int i=0;i<u[j].lex.n;i++){
  if(n>=33||budget<=0||attempts>=256)return n;
  EdTok*t=u[j].lex.v+i;if(t->kind!=ED_RAW)continue;
  char*s=space(t->s);if(*s!='#')continue;
  s=space(s+1);if(strncmp(s,"include",7))continue;
  s=space(s+7);if(*s!='<'&&*s!='"')continue;
  int local=*s=='"';char*q=strchr(s+1,local?'"':'>');if(!q)continue;
  char*file=edSlice(s+1,q-s-1);
  if(!*file||strchr(file,':')||*file=='/'||*file=='\\')continue;
  for(int h=local?-1:0;h<=p->n;h++){
   if(++attempts>256)return n;
   char*dir=h<0?edDir(u[j].path):h==p->n?installed:p->dirs[h];
   if(edAddUnit(u,n,edRelative(dir,file),&budget)){
    if(u[n].src)n++;
    break;
   }
  }
 }
 return n;
}
static int edMembers(EdBuf*b,EdDoc*d,int a,int at,int z){
 int i=a;while(i&&(B)d->src[i-1]<=32)i--;
 if(!i||(d->src[i-1]!='.'&&(i<2||strncmp(d->src+i-2,"->",2))))return 0;
 EdBuf probe={0},log={0};edPut(&probe,d->src,a);edStr(&probe,"__tge_editor_member_probe");
 edStr(&probe,d->src+z);edCh(b,'[');
 if(probe.n<=4000000){
  edRun(driverPath,edPath(d->uri),probe.s,&log,1);
  for(char*s=log.s;*s;){
   char*e=strchr(s,'\n');if(e)*e=0;
   if(!strncmp(s,"TGE_FIELD ",10)){
    char*q=s+10;while(id(*q))q++;*q=0;
    if(!strncmp(s+10,d->src+a,at-a))edSuggest(b,s+10,5);
   }
   if(!e)break;
   s=e+1;
  }
 }
 edCh(b,']');return 1;
}
// Scan backwards through balanced subexpressions. A comma in an inner
// call, an initializer or a literal is not a parameter separator here.
static char*edCallee(EdLex*l,int at,int*active){
 int depth=0;EdTok*v=l->v;
 for(int i=l->n-1;i>=0;i--){
  if(v[i].at>=at)continue;
  char*s=v[i].s;
  if(edOneOf(s,") ] }"))depth++;
  else if(edOneOf(s,"( [ {")){
   if(depth){depth--;continue;}
   if(EQ(s,"(")&&i&&v[i-1].kind==ED_WORD&&!edOneOf(v[i-1].s,edWords))return v[i-1].s;
   if(EQ(s,"{"))break;
   *active=0;
  }else if(!depth&&EQ(s,","))(*active)++;
  else if(!depth&&EQ(s,";"))break;
 }
 return 0;
}
static void edSignature(EdBuf*b,EdUnit*u,int k,int found,int active){
 EdTok*v=u->lex.v;
 int first=found+2,depth=0,params=0;
 EdBuf list={0};edStr(&list,"[");
 for(int i=first;i<u->lex.n;i++){
  char*s=v[i].s;
  if(!depth&&(EQ(s,",")||EQ(s,")"))){
   if(i>first&&!(i==first+1&&EQ(v[first].s,"void"))){
    if(params++)edCh(&list,',');
    edStr(&list,"{\"label\":");
    int stop=v[i-1].at+strlen(v[i-1].s);
    edQuote(&list,edSlice(u->src+v[first].at,stop-v[first].at));edCh(&list,'}');
   }
   if(EQ(s,")")){
    edStr(b,"{\"signatures\":[{\"label\":");
    edQuote(b,edSlice(u->src+v[k].at,v[i].at+1-v[k].at));
    edStr(b,",\"parameters\":");edStr(b,list.s);
    edStr(b,"]}],\"activeSignature\":0,\"activeParameter\":");
    edNum(b,params&&active>=params?params-1:active);edCh(b,'}');return;
   }
   first=i+1;
  }else if(EQ(s,"("))depth++;
  else if(EQ(s,")"))depth--;
 }
 edStr(b,"null");
}
