typedef struct {int width,tabs,allman,parens,limit,continuation,pointerSide,compactAssign,tabWidth,disable,blank,brackets,emptyBlock,shortFn,alignArgs,noPack,noParams,listSpaces,beforeList,binBreak,derive,castSpace;} EdStyle;
static int edStyle(EdStyle*f,char*s){
 char*q=s;
 while(*q){
  q=space(q);if(!*q)break;
  if(*q=='#'){while(*q&&*q!='\n')q++;continue;}
  if(*q=='{'||*q=='}'||*q==','){q++;continue;}
  if(!strncmp(q,"---",3)||!strncmp(q,"...",3)){q+=3;continue;}
  char*k=q;while(id(*q))q++;
  if(k==q)return 0;
  k=edSlice(k,q-k);q=space(q);
  char*v=k;
  if(*q==':'){
   q=space(q+1);char*t=q;while(id(*q))q++;
   v=edSlice(t,q-t);
  }else k="BasedOnStyle";
  if(EQ(k,"BasedOnStyle")){
   if(!edOneOf(v,"LLVM Google Chromium Mozilla WebKit Microsoft GNU llvm google chromium mozilla webkit microsoft gnu"))return 0;
   int ms=edOneOf(v,"Microsoft microsoft");
   *f=(EdStyle){ms||edOneOf(v,"WebKit webkit")?4:2,0,ms,1,0,4,0,0,8,0,1,0,0,0,0,0,0,0,0,0,0,0};
  }else if(EQ(k,"AllowShortFunctionsOnASingleLine")){
   if(!edOneOf(v,"None Empty All true false Inline InlineOnly"))return 0;
   f->shortFn=edOneOf(v,"All true")?2:edOneOf(v,"Empty Inline");
  }else if(EQ(k,"AlignAfterOpenBracket")){
   if(!edOneOf(v,"Align DontAlign AlwaysBreak BlockIndent true false"))return 0;
   f->alignArgs=edOneOf(v,"Align true")?1:EQ(v,"AlwaysBreak")?2:EQ(v,"BlockIndent")?3:0;
  }else if(EQ(k,"BreakBeforeBinaryOperators")){
   if(!edOneOf(v,"None NonAssignment All"))return 0;
   f->binBreak=EQ(v,"All")?2:EQ(v,"NonAssignment");
  }else if(EQ(k,"BinPackParameters")){
   if(!edOneOf(v,"true false BinPack OnePerLine AlwaysOnePerLine"))return 0;
   f->noParams=EQ(v,"AlwaysOnePerLine")?2:edOneOf(v,"false OnePerLine");
  }else if(edOneOf(k,"BinPackArguments Cpp11BracedListStyle SpaceBeforeCpp11BracedList DerivePointerAlignment SpaceAfterCStyleCast")){
   if(!edOneOf(v,"true false"))return 0;
   int on=EQ(v,"true");
   if(EQ(k,"BinPackArguments"))f->noPack=!on;
   if(EQ(k,"Cpp11BracedListStyle"))f->listSpaces=!on;
   if(EQ(k,"SpaceBeforeCpp11BracedList"))f->beforeList=on;
   if(EQ(k,"DerivePointerAlignment"))f->derive=on;
   if(EQ(k,"SpaceAfterCStyleCast"))f->castSpace=on;
  }else if(EQ(k,"TabWidth")||EQ(k,"MaxEmptyLinesToKeep")){
   if(!*v||strlen(v)>2)return 0;
   for(char*m=v;*m;m++)if(!digit(*m))return 0;
   int n=strtoul(v,0,10);
   if(EQ(k,"TabWidth")){if(!n)return 0;f->tabWidth=n;}
   else f->blank=n;
  }else if(EQ(k,"DisableFormat")||EQ(k,"SpacesInSquareBrackets")){
   if(!edOneOf(v,"true false"))return 0;
   if(EQ(k,"DisableFormat"))f->disable=EQ(v,"true");
   else f->brackets=EQ(v,"true");
  }else if(EQ(k,"AllowShortBlocksOnASingleLine")){
   if(!edOneOf(v,"Never Empty false"))return 0;
   f->emptyBlock=EQ(v,"Empty");
  }else if(EQ(k,"IndentWidth")){
   int n=strtoul(v,0,10);if(n<1||n>16)return 0;f->width=n;
  }else if(EQ(k,"ColumnLimit")||EQ(k,"ContinuationIndentWidth")){
   if(!*v||strlen(v)>5)return 0;
   for(char*m=v;*m;m++)if(!digit(*m))return 0;
   int n=strtoul(v,0,10);
   if(EQ(k,"ColumnLimit"))f->limit=n;
   else{if(n>32)return 0;f->continuation=n;}
  }else if(EQ(k,"PointerAlignment")){
   if(!edOneOf(v,"Left Right Middle"))return 0;
   f->pointerSide=EQ(v,"Left")?1:EQ(v,"Middle")?2:0;
  }else if(EQ(k,"SpaceBeforeAssignmentOperators")){
   if(!edOneOf(v,"true false"))return 0;
   f->compactAssign=EQ(v,"false");
  }else if(EQ(k,"SortIncludes")){
   if(!edOneOf(v,"Never false"))return 0;
  }else if(EQ(k,"UseTab")){
   if(!edOneOf(v,"Always ForIndentation ForContinuationAndIndentation AlignWithSpaces Never true false"))return 0;
   f->tabs=EQ(v,"ForIndentation")?2:edOneOf(v,"ForContinuationAndIndentation AlignWithSpaces")?3:!edOneOf(v,"Never false");
  }else if(EQ(k,"BreakBeforeBraces")){
   if(!edOneOf(v,"Attach Allman Linux Stroustrup"))return 0;
   f->allman=EQ(v,"Linux")?2:EQ(v,"Stroustrup")?3:EQ(v,"Allman");
  }else if(EQ(k,"SpaceBeforeParens")){
   if(!edOneOf(v,"Always Never ControlStatements"))return 0;
   f->parens=EQ(v,"Never")?0:EQ(v,"Always")?2:1;
  }else if(!EQ(k,"Language")||!edOneOf(v,"C Cpp"))return 0;
 }
 return 1;
}
static int edConfig(EdStyle*f,char*style,char*file){
 if(!strncmp(style,"file:",5)){
  char*s=edSource(style+5,65536);return s&&edStyle(f,s);
 }
 if(!EQ(style,"file"))return edStyle(f,style);
 char*d=edDir(edAbsolute(file));
 for(;;){
  char*c=edSource(edJoin(d,".tge-c-format"),65536);

  if(c)return edStyle(f,c);
  int n=strlen(d);if(n<2||(n==3&&d[1]==':'))break;
  d=edDir(edSlice(d,n-1));
 }
 return 1;
}
#include "layout.h"
static char*edFormat(char*src,EdStyle*f){
 if(f->disable)return src;
 if(!strncmp(src,"\xef\xbb\xbf",3)){
  if(!strncmp(src+3,"\xef\xbb\xbf",3))return 0;
  char*out=edFormat(src+3,f);return out?edJoin("\xef\xbb\xbf",out):0;
 }
 EdLex l=edLex(src);EdTok*v=l.v;
 EdBuf b={0};edStr(&b,"");
 char*eol=strstr(src,"\r\n")?"\r\n":"\n";
 if(!edLayout(&b,v,l.n,f,eol))return 0;
 if(l.n)edStr(&b,eol);
 // Reject accidental token merges, especially around unary operators.
 EdLex check=edLex(b.s);
 if(check.n!=l.n)return 0;
 for(int i=0;i<l.n;i++)if(!EQ(check.v[i].s,v[i].s))return 0;
 return b.s;
}
static int edFormatMain(int argc,char**argv){
 int inplace=0,dry=0,strict=0,files=0,options=1,rc=0;
 char*style="file",*assume="stdin.c";
 for(int i=2;i<argc;i++){
  char*s=argv[i];
  if(!options||*s!='-'||!s[1]){argv[files++]=s;continue;}
  if(EQ(s,"--")){options=0;continue;}
  if(s[1]=='-')s++;
  if(EQ(s,"-i"))inplace=1;
  else if(EQ(s,"-dry-run")||EQ(s,"-n"))dry=1;
  else if(EQ(s,"-Werror"))strict=1;
  else if(EQ(s,"-check"))dry=strict=1;
  else if(EQ(s,"-style")&&i+1<argc)style=argv[++i];
  else if(EQ(s,"-assume-filename")&&i+1<argc)assume=argv[++i];
  else if(!strncmp(s,"-style=",7))style=s+7;
  else if(!strncmp(s,"-assume-filename=",17))assume=s+17;
  else if(EQ(s,"-version")){edOut(0,TGE_BANNER);return 0;}
  else if(EQ(s,"-help")||EQ(s,"-h")){
   edOut(0,"tge cformat [-i | --dry-run [-Werror] | --check] [--style=file|LLVM|{...}] [--assume-filename=path] [file ...]\n");return 0;
  }else{edOut(1,"tge cformat: unsupported option\n");return 2;}
 }
 if(inplace&&(dry||!files)){edOut(1,"tge cformat: -i requires file input and no check mode\n");return 2;}
 if(!files){argv[0]="-";files=1;}
 for(int i=0;i<files;i++){
  char*file=argv[i];int input=EQ(file,"-");
  if(input&&inplace){edOut(1,"tge cformat: cannot edit stdin\n");return 2;}
  EdStyle f={2,0,0,1,0,4,0,0,8,0,1,0,0,0,0,0,0,0,0,0,0,0};
  if(!edConfig(&f,style,input?assume:file)){edOut(1,"tge cformat: unsupported style or configuration\n");return 2;}
  char*src=edSource(file,4000000),*out=src?edFormat(src,&f):0;
  if(!out){edOut(1,file);edOut(1,": unreadable, too large, or unsafe format\n");return 2;}
  if(!dry&&!inplace)edOut(0,out);
  else if(!EQ(src,out)){
   if(inplace){
    if(!edReplace(file,out)){edOut(1,"tge cformat: cannot replace file safely\n");return 2;}
   }
   else{edOut(1,file);edOut(1,": code should be formatted\n");if(strict)rc=1;}
  }
  edReset();
 }
 return rc;
}
