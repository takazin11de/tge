// GNU Make rules for preprocessor inputs. Standalone -M/-MM produce one
// rule per translation unit. TGE links directly, so -MD/-MMD use one PE rule.
typedef struct {char *name;int source,system;} DepInput;
typedef struct {char *name;int quote;} DepTarget;
static DepInput *depInputs;
static DepTarget *depTargets;
static int depN,depCap,depStart,targetN,targetCap;
static int depMode,depUser,depPhony,depGenerated,depSystem;
static char *depFile,*depText;
static int depLen,depSpace,depColumn;
static char*depPath(char*s){
 char*r=copy(s,strlen(s));
 for(int i=0;r[i];i++){
  if(r[i]=='\\')r[i]='/';
  if(r[i]=='\n'||r[i]=='\r')fail("newline in dependency path");
 }
 return r;
}
static char*depSuffix(char*s,char*ext,int basename){
 char*start=s,*dot=0;
 for(char*q=s;*q;q++){
  if(*q=='/'||*q=='\\'){start=q+1;dot=0;}
  if(*q=='.'&&q!=start)dot=q;
 }
 if(!dot)dot=s+strlen(s);
 if(basename)s=start;
 char*r=mem(dot-s+strlen(ext)+1);
 memcpy(r,s,dot-s);memcpy(r+(dot-s),ext,strlen(ext));return r;
}
static void depAdd(char*file,int source,int system){
 if(!depMode)return;
 char*path=depPath(file);
 for(int i=depStart;i<depN;i++)if(EQ(depInputs[i].name,path)){
  depInputs[i].source|=source;depInputs[i].system&=system;return;
 }
 depInputs=growTable(depInputs,depN,&depCap,sizeof *depInputs);
 depInputs[depN++]=(DepInput){path,source,system};
}
static void depPut(char c){
 if(depLen+1>=depSpace){
  if(depSpace>=DATA_LIMIT)fail("dependency output too large");
  depSpace=depSpace?depSpace*2:1024;
  char*t=mem(depSpace);if(depLen)memcpy(t,depText,depLen);depText=t;
 }
 depText[depLen++]=c;depColumn=c=='\n'?0:depColumn+1;
}
static void depWord(char*s,int quote,int target){
 for(;*s;s++){
  if(quote){
   if(*s=='$')depPut('$');
   if(*s==' '||*s=='\t'||*s=='#'||(target&&*s=='%'))depPut('\\');
  }
  depPut(*s);
 }
}
static void depRule(char*target){
 if(!targetN)depWord(depPath(target),1,1);
 for(int i=0;i<targetN;i++){
  if(i)depPut(' ');
  depWord(depTargets[i].name,depTargets[i].quote,1);
 }
 depPut(':');
 for(int i=depStart;i<depN;i++){
  DepInput x=depInputs[i];if(depUser&&x.system)continue;
  if(depColumn+1+strlen(x.name)>78){depPut(' ');depPut('\\');depPut('\n');}
  depPut(' ');depWord(x.name,1,0);
 }
 depPut('\n');
 if(depPhony)for(int i=depStart;i<depN;i++){
  DepInput x=depInputs[i];if(x.source||(depUser&&x.system))continue;
  depWord(x.name,1,1);depPut(':');depPut('\n');
 }
 depStart=depN;
}
static char*depKey(char*s){
 char*r=depPath(s),*w=r;
 for(char*q=r;*q;){
  if((q==r||q[-1]=='/')&&q[0]=='.'&&q[1]=='/'){q+=2;continue;}
  if((q==r||q[-1]=='/')&&q[0]=='.'&&q[1]=='.'&&q[2]=='/'&&w>r+1&&w[-1]=='/'){
   char*b=w-1;while(b>r&&b[-1]!='/')b--;
   if(!(w-b==3&&b[0]=='.'&&b[1]=='.')&&w[-2]!=':'){w=b;q+=3;continue;}
  }
  char c=*q++;
#ifdef _WIN32
  if(c>='A'&&c<='Z')c+='a'-'A';
#endif
  *w++=c;
 }
 *w=0;return r;
}
static void depCheck(char*out){
 if(!depFile||EQ(depFile,"-"))return;
 char*key=depKey(depFile);
 if(out&&EQ(key,depKey(out)))fail("dependency file conflicts with executable");
 for(int i=0;i<depN;i++)if(EQ(key,depKey(depInputs[i].name)))fail("dependency file conflicts with input");
}
static void depWrite(void){
 if(!depMode)return;
 if(!depN)fail("no dependency input");
 if(!depFile||EQ(depFile,"-"))printf("%s",depText);
 else save(depFile,depText,depLen);
}
static void depOption(int argc,char**argv,int*i){
 char*s=argv[*i];
 if(EQ(s,"-M")||EQ(s,"-MM")||EQ(s,"-MD")||EQ(s,"-MMD")){
  depMode=strchr(s,'D')?2:1;depUser=s[2]=='M';return;
 }
 if(EQ(s,"-MP")){depPhony=1;return;}
 if(EQ(s,"-MG")){depGenerated=1;return;}
 if(!s[2]||!strchr("FTQ",s[2]))fail("unknown dependency option");
 char*v=s+3;
 if(!*v){if(++*i>=argc)fail("missing dependency option argument");v=argv[*i];}
 if(!*v)fail("empty dependency option argument");
 if(s[2]=='F'){depFile=v;return;}
 int quote=s[2]=='Q';
 depTargets=growTable(depTargets,targetN,&targetCap,sizeof *depTargets);
 depTargets[targetN++]=(DepTarget){quote?depPath(v):v,quote};
}
