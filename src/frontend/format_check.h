#include "../core/format.h"

static int formatInteger(FormatSpec*f,int sign){
 int l=f->length;
 if(f->bits==8)return sign?SC:UC;
 if(f->bits==16)return sign?SHORT:US;
 if(f->bits==64)return sign?I64:U64;
 if(l==3)return sign?LONG:ULONG;
 return sign?INT:UINT;
}
static int formatMatches(FormatSpec*f,int t,int scan){
 int c=f->kind,l=f->length;
 if(c=='p')return pointer(t)&&(scan?pointer(ty[t].base)&&ty[ty[t].base].base==VOID:ty[t].base==VOID);
 if(scan||c=='n'){
  if(!pointer(t)||(pointeeQual[t]&1))return 0;
  t=ty[t].base;
 }
 if(fmtIn(c,"aAeEfFgG")){
  if(l==8)return t==LD;
  return t==(scan&&l!=3?F32:F64);
 }
 if(fmtIn(c,"sScC[")){
  int wc=l==3||((c=='S'||c=='C')&&!l);
  if(!scan&&(c=='c'||c=='C'))return t==INT||t==UINT;
  if(!scan){if(!pointer(t))return 0;t=ty[t].base;}
  return t==(wc?US:CHAR);
 }
 int want=formatInteger(f,fmtIn(c,"din"));
 if(scan||c=='n')return t==want;
 if(f->bits<32)return t==INT||t==UINT;
 return t==want;
}
static void formatWarning(int arg,char*why){
 location();
 printf("%s",warnErrors?"error (-Werror): ":"warning: ");
 printf("argument %d: %s [-Wformat]\n",arg,why);
 if(warnErrors)exit(1);
}
static void checkFormat(char*s,int*args,int n){
 if(!(warnFlags&WARN_FORMAT)||warnSilent||!s)return;
 if(*s=='$')s+=6;
 int pos=0,wide=0,scan=0;
 if(EQ(s,"snprintf"))pos=2;
 else if(EQ(s,"swprintf")){pos=2;wide=1;}
 else{
  if((*s=='s'&&!EQ(s,"scanf"))||*s=='f'){pos=1;s++;}
  if(*s=='w'){wide=1;s++;}
  if(EQ(s,"scanf"))scan=1;
  else if(!EQ(s,"printf"))return;
 }
 if(n<=pos)return;
 int r=args[pos];
 while(ir[r].op==CAST)r=ir[r].a;
 if(ir[r].op!=GLOBAL||!ir[r].literal||ir[r].v>=(W)used)return;
 B*fmt=data+ir[r].v;
 int unit=wide?2:1;
 if(ir[r].literal!=unit)return;
 int a=pos+1;
 for(int i=0;fmtAt(fmt,wide,i);){
  int c=fmtAt(fmt,wide,i);i++;
  if(c!='%')continue;
  FormatSpec f;
  if(!fmtParse(fmt,wide,i,scan,&f)){formatWarning(pos+1,"invalid format conversion");return;}
  i=f.end;
  if(f.skip||f.kind=='%')continue;
  int stars=f.star+f.precisionStar;
  while(stars--){
   if(a>=n){formatWarning(a+1,"missing field width or precision");return;}
   if(ir[args[a]].t!=INT)formatWarning(a+1,"field width or precision requires int");
   a++;
  }
  if(a>=n){formatWarning(a+1,"missing format argument");return;}
  if(!formatMatches(&f,ir[args[a]].t,scan))formatWarning(a+1,"argument type does not match format");
  a++;
 }
 if(a<n)formatWarning(a+1,"extra format argument");
}
