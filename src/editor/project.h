// Project flags are data, never a command to execute. Keep the same search
// paths for the preprocessor and editor requests without mutating the latter.
typedef struct {char*dirs[127];int n,apply;}EdProject;
static char*edCanonical(char*s){
 char*r=edSlice(s,strlen(s));int n=0;
 for(int i=0;s[i];){
  int a=i;while(s[i]&&s[i]!='/'&&s[i]!='\\')i++;
  int k=i-a;
  if(!k&&i==0)r[n++]='/';
  else if(k==2&&s[a]=='.'&&s[a+1]=='.'&&n>1&&r[n-1]!=':'){
   while(n>1&&r[n-1]!='/')n--;
   if(n>1)n--;
  }else if(k&&!(k==1&&s[a]=='.')){
   if(n&&r[n-1]!='/')r[n++]='/';
   memcpy(r+n,s+a,k);n+=k;
  }
  if(s[i])i++;
 }
 r[n]=0;return r;
}
static int edSamePath(char*a,char*b){
#ifdef ED_WIN
 while(*a&&*b){
  int x=(B)*a++,y=(B)*b++;
  if(x>='A'&&x<='Z')x+=32;
  if(y>='A'&&y<='Z')y+=32;
  if(x!=y)return 0;
 }
 return !*a&&!*b;
#else
 return EQ(a,b);
#endif
}
static char*edRelative(char*dir,char*file){
 if(*file=='/'||*file=='\\'||(*file&&file[1]==':'))return edCanonical(file);
 return edCanonical(edJoin(edJoin(dir,"/"),file));
}
static void edOption(EdProject*p,char*d,char*q){
 if(!*q)return;
 if(!strncmp(q,"-I",2)&&q[2]&&p->n<127){
  p->dirs[p->n++]=edRelative(d,q+2);
 }else if(p->apply){
  if((*q=='-')&&(q[1]=='D'||q[1]=='U')&&q[2])macroOption(q[1],q+2);
  else if(edOneOf(q,"-Wall -Wextra -Wformat -Werror -Wno-unused-variable -w"))warningOption(q);
  else if(EQ(q,"-ffreestanding"))hosted=0;
  else if(EQ(q,"-fhosted"))hosted=1;
 }
}
static char*edArgument(char**input){
 char*s=space(*input);if(!*s)return 0;
 EdBuf b={0};int quoted=0;
 while(*s&&(quoted||(B)*s>32)){
  int c=(B)*s++;
  if(quoted&&c==quoted){quoted=0;continue;}
  if(!quoted&&(c=='"'||c==39)){quoted=c;continue;}
  if(c=='\\'&&quoted!=39&&(*s=='"'||(!quoted&&*s==' ')))c=*s++;
  edCh(&b,c);
 }
 *input=s;return b.s?b.s:"";
}
static int edDatabase(EdProject*p,char*d,char*path){
 char*s=edSource(edJoin(d,"compile_commands.json"),4000000);
 if(!s)return 0;
 EdJson*db=edParse(&s,0);if(!db||db->kind!='['||*space(s))return 0;
 for(EdJson*row=db->child;row;row=row->next){
  char*file=edVal(row,"file");if(!*file)continue;
  char*dir=edRelative(d,edVal(row,"directory"));
  if(!edSamePath(path,edRelative(dir,file)))continue;
  EdJson*args=edField(row,"arguments"),*arg=args?args->child:0;
  char*cmd=edVal(row,"command"),*pending=0;
  for(;;){
   char*q;
   if(args){if(!arg)break;q=arg->s;arg=arg->next;}
   else q=edArgument(&cmd);
   if(!q)break;
   if(pending){edOption(p,dir,edJoin(pending,q));pending=0;}
   else if(edOneOf(q,"-I -D -U -isystem -iquote"))pending=strlen(q)==2?q:"-I";
   else edOption(p,dir,q);
  }
  return 1;
 }
 return 0;
}
static EdProject*edProject(char*file,int apply){
 EdProject*p=edAlloc(sizeof *p);p->apply=apply;
 char*path=edCanonical(edAbsolute(file)),*d=edDir(path);
 for(;;){
  if(edDatabase(p,d,path)||edDatabase(p,edJoin(d,"build/"),path))break;
  char*s=edSource(edJoin(d,"compile_flags.txt"),65536);
  if(s){
   while(*s){
    char*e=strchr(s,'\n');if(e)*e=0;
    char*q=space(s);int n=strlen(q);
    while(n&&(B)q[n-1]<=32)q[--n]=0;
    if(n>2&&q[0]=='-'&&strchr("IDU",q[1]))q=edJoin(edSlice(q,2),space(q+2));
    edOption(p,d,q);
    if(!e)break;
    s=e+1;
   }
   break;
  }
  int n=strlen(d);if(n<2||(n==3&&d[1]==':'))break;
  d=edDir(edSlice(d,n-1));
 }
 return p;
}
