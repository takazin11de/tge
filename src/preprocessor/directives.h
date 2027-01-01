// C23 preprocessing operators and resource parameters.
static char *physicalFile;
static char *expanded(char *input,int level){
 char *start=end;
 int saved=inCondition;inCondition=0;
 expand(input,level+1);
 inCondition=saved;
 char *out=copy(start,end-start);
 end=start;*end=0;
 return out;
}
static char *relativeName(char *file,char *leaf){
 if(*leaf=='/'||*leaf=='\\'||(*leaf&&leaf[1]==':'))return leaf;
 int len=0;
 for(int i=0;file[i];i++)if(file[i]=='/'||file[i]=='\\')len=i+1;
 char *path=mem(len+strlen(leaf)+1);
 memcpy(path,file,len);memcpy(path+len,leaf,strlen(leaf));return path;
}
static char*includeDirs[129];
static int dirCount;
typedef struct Once{char*file;struct Once*next;}Once;
static Once*onceFiles;
static char*(*editorHeader)(char*);
static int readable(char*path){
 if(editorHeader&&editorHeader(path))return 1;
 FILE*f=fopen(path,"rb");if(!f)return 0;
 fclose(f);return 1;
}
static char*resolveHeader(char*file,char*leaf,int angle,int*sys){
 if(*leaf=='/'||*leaf=='\\'||leaf[1]==':')return readable(leaf)?leaf:0;
 if(!angle){char*path=relativeName(file,leaf);if(readable(path))return path;}
 for(int i=0;i<dirCount;i++){
  char*dir=includeDirs[i];int n=strlen(dir);
  char*path=mem(n+strlen(leaf)+2);memcpy(path,dir,n);
  if(dir[n-1]!='/'&&dir[n-1]!='\\')path[n++]='/';
  memcpy(path+n,leaf,strlen(leaf));
  if(readable(path)){if(sys)*sys=i==dirCount-1;return path;}
 }
 return 0;
}
static char*findHeader(char*file,char*leaf,int angle){return resolveHeader(file,leaf,angle,0);}
static char*includeArg(char*s,int level){
 char*q=space(s);return *q=='<'||*q=='"'?q:expanded(q,level);
}
// Keep literal resource names intact; macro-expand their parameter list.
static char*embedArg(char*input,int level){
 char*s=space(input);
 if(*s!='<'&&*s!='"')return expanded(s,level);
 char*after=strchr(s+1,*s=='<'?'>':'"');
 if(!after)fail("unterminated resource name");
 after++;
 char*args=expanded(after,level);
 int n=after-s;char*out=mem(n+strlen(args)+2);
 memcpy(out,s,n);out[n]=' ';memcpy(out+n+1,args,strlen(args));return out;
}
static int ppInteger(char*s){
 char*save=p;p=s;count=0;ppMode=1;
 W n=ice();ppMode=0;
 if(*space(p)||n>2147483647)fail("preprocessing integer range");
 p=save;count=0;return (int)n;
}
typedef struct{char *leaf,*tail,*before,*after,*empty;int limit,angle,unknown;}Resource;
static Resource resourceName(char*s,int embed){
 Resource x={0};x.limit=2147483647;
 s=space(s);x.angle=*s=='<';
 if(!x.angle&&*s!='"')fail("expected header or resource name");
 char*stop=strchr(++s,x.angle?'>':'"');if(!stop||s==stop)fail("invalid header name");
 x.leaf=copy(s,stop-s);s=space(stop+1);
 int seen=0;
 while(embed&&*s){
  char*q=s;while(id(*s)||*s==':')s++;
  char*key=copy(q,s-q);
  if(*key=='_'&&key[1]=='_'&&strlen(key)>4&&EQ(key+strlen(key)-2,"__")){
   key[strlen(key)-2]=0;key+=2;
  }
  s=space(s);if(*s!='('){x.unknown=1;break;}
  stop=fieldEnd(++s,1);char*contents=copy(s,stop-s);s=space(stop+1);
  int bit=0;
  if(EQ(key,"limit")){bit=1;x.limit=ppInteger(contents);}
  else if(EQ(key,"prefix")){bit=2;x.before=contents;}
  else if(EQ(key,"suffix")){bit=4;x.after=contents;}
  else if(EQ(key,"if_empty")){bit=8;x.empty=contents;}
  else x.unknown=1;
  if(seen&bit)fail("duplicate embed parameter");
  seen|=bit;
 }
 x.tail=s;return x;
}
static int featureQuery(char*op,char*args){
 if(EQ(op,"__has_c_attribute")){
  char*s=space(args),*e=wordEnd(s);
  if(*space(e))return 0;
  s=copy(s,e-s);
  if(EQ(s,"maybe_unused")||EQ(s,"deprecated")||EQ(s,"fallthrough"))return 201904;
  if(EQ(s,"nodiscard"))return 202003;
  if(EQ(s,"noreturn"))return 202202;
  if(EQ(s,"unsequenced")||EQ(s,"reproducible"))return 202207;
  return 0;
 }
 int embed=EQ(op,"__has_embed");Resource x=resourceName(args,embed);
 if(x.unknown||*x.tail)return 0;
 if(!embed)return findHeader(physicalFile,x.leaf,x.angle)!=0;
 char*path=findHeader(physicalFile,x.leaf,x.angle);if(!path)return 0;
 FILE*f=fopen(path,"rb");if(!f)return 0;
 fseek(f,0,2);int n=ftell(f);fclose(f);
 return embed&&(!n||!x.limit)?2:1;
}
static void embedResource(Resource x){
 if(x.unknown)fail("unsupported embed parameter");
 int sys=0;
 char*path=resolveHeader(physicalFile,x.leaf,x.angle,&sys);
 if(!path)fail(x.leaf);
 depAdd(path,0,depSystem||sys);
 int n;B*bytes=readfile(path,&n);
 if(n>x.limit)n=x.limit;
 if(!n){if(x.empty)text(x.empty);}
 else{
  if(x.before)text(x.before);
  for(int i=0;i<n;i++){if(i)text(",");decimal(bytes[i]);}
  if(x.after)text(x.after);
 }
 text("\n");
}
static char *digits2(char*s,int n){
 *s++='0'+n/10;*s++='0'+n%10;return s;
}
static void calendarMacros(void){
#if defined(BOOT) || defined(TGE_SELF)
 extern long long _time64(long long*);
 extern int *_localtime64(const long long*);
 long long now=_time64(0);int*tm=_localtime64(&now);
 if(!tm)fail("local time");
 int second=tm[0],minute=tm[1],hour=tm[2],day=tm[3],month=tm[4],year=tm[5]+1900;
#else
 time_t now=time(0);struct tm*tm=localtime(&now);if(!tm)fail("local time");
 int second=tm->tm_sec,minute=tm->tm_min,hour=tm->tm_hour,day=tm->tm_mday,month=tm->tm_mon,year=tm->tm_year+1900;
#endif
 char*d=copy("\"Jan 01 2000\"",13),*t=copy("\"00:00:00\"",10);
 memcpy(d+1,&"JanFebMarAprMayJunJulAugSepOctNovDec"[month*3],3);
 digits2(d+5,day);if(day<10)d[5]=' ';
 digits2(d+8,year/100);digits2(d+10,year%100);
 digits2(t+1,hour);digits2(t+4,minute);digits2(t+7,second);
 define("__DATE__",d);define("__TIME__",t);
}
