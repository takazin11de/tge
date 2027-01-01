typedef struct EdDoc{char*uri,*src;int version,numbered;struct EdDoc*next;}EdDoc;
static EdDoc*edDocs;
static char*edPath(char*uri){
 char*s=uri;
 if(!strncmp(s,"file://",7))s+=7;
 EdBuf b={0};
 while(*s){
  int c=(B)*s++;
  if(c=='%'&&edHex(*s)>=0&&edHex(s[1])>=0){c=16*edHex(*s)+edHex(s[1]);s+=2;}
  if(c<32)return "untitled.c";
  edCh(&b,c);
 }
#ifdef ED_WIN
 if(b.s&&b.n>=3&&b.s[0]=='/'&&b.s[2]==':')return b.s+1;
#endif
 return b.s?b.s:"untitled.c";
}
static char*edHeaderText(char*file){
 char*path=edCanonical(edAbsolute(file));
 for(EdDoc*d=edDocs;d;d=d->next)
  if(edSamePath(path,edCanonical(edPath(d->uri))))return d->src;
 return 0;
}
