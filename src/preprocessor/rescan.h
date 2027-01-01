// Tokens carry an immutable set of macros disabled for this occurrence.
typedef struct Hide{Macro*m;struct Hide*next;}Hide;
typedef struct PPToken{char*s;int gap;Hide*h;struct PPToken*next;}PPToken;
static int hidden(Hide*h,Macro*m){
 for(;h;h=h->next)if(h->m==m)return 1;
 return 0;
}
static Hide*disable(Hide*h,Macro*m){
 if(hidden(h,m))return h;
 Hide*n=mem(sizeof *n);n->m=m;n->next=h;return n;
}
static Hide*intersect(Hide*a,Hide*b){
 if(a==b)return a;
 Hide*r=0;
 for(;a;a=a->next)if(hidden(b,a->m))r=disable(r,a->m);
 return r;
}
static PPToken*tokenList(char*q,Hide*h,PPToken*rest){
 PPToken*head=0,**tail=&head;
 while(*q){
  int gap=0;
  while(*q&&*q!=1&&(B)*q<=32){gap=1;q++;}
  if(!*q)break;
  int marked=*q==1;if(marked)q++;
  if(!*q)break;
  char*e=ppTokenEnd(q);
  PPToken*t=mem(sizeof *t);t->s=copy(q,e-q);t->gap=gap;t->h=h;
  if(marked)t->h=disable(h,macro(t->s));
  *tail=t;tail=&t->next;q=e;
 }
 *tail=rest;if(rest)rest->gap=1;
 return head;
}
static int tokenIs(PPToken*t,char*s){return t&&EQ(t->s,s);}
static char*collectArg(PPToken**cursor,int variadic){
 PPToken*t=*cursor;char*start=end;int nest=0;
 for(;t;t=t->next){
  if(!nest&&(tokenIs(t,")")||(!variadic&&tokenIs(t,","))))break;
  nest+=tokenIs(t,"(")-tokenIs(t,")");
  if(end!=start&&t->gap)text(" ");
  Macro*m=macro(t->s);if(m&&hidden(t->h,m))text("\001");
  text(t->s);
 }
 if(!t)fail("unterminated macro arguments");
 *cursor=t;char*s=copy(start,end-start);end=start;*end=0;return s;
}
static void expand(char*q,int level){
 if(level>80)fail("macro nesting");
 PPToken*t=tokenList(q,0,0);
 int steps=0;
 while(t){
  PPToken*origin=t;char*s=t->s;t=t->next;
  if(origin->gap)text(" ");
  // Preserve argument spelling through # and ##, then convert complete tokens.
  if(!level&&s[1]&&!s[2]){
   if(EQ(s,"<:"))s="[";
   else if(EQ(s,":>"))s="]";
   else if(EQ(s,"<%"))s="{";
   else if(EQ(s,"%>"))s="}";
  }
  if(!alpha(*s)||strchr(s,'"')||strchr(s,39)){text(s);continue;}
  if(inCondition&&EQ(s,"defined")){
   int par=tokenIs(t,"(");if(par)t=t->next;
   if(!t||!alpha(*t->s))fail("defined argument");
   text(macro(t->s)?"1":"0");t=t->next;
   if(par){if(!tokenIs(t,")"))fail("defined");t=t->next;}
   continue;
  }
  if(EQ(s,"_Pragma")||(inCondition&&(EQ(s,"__has_include")||EQ(s,"__has_embed")||EQ(s,"__has_c_attribute")))){
   if(!tokenIs(t,"("))fail("feature query");
   t=t->next;char*arg=collectArg(&t,1);t=t->next;
   if(!EQ(s,"_Pragma"))decimal(featureQuery(s,EQ(s,"__has_include")?includeArg(arg,level):EQ(s,"__has_embed")?embedArg(arg,level):expanded(arg,level)));
   continue;
  }
  if(EQ(s,"__LINE__")){decimal(lineNo);continue;}
  if(EQ(s,"__FILE__")){stringify(fileName);continue;}
  Macro*m=macro(s);
  if(!m||hidden(origin->h,m)||(m->fn&&!tokenIs(t,"("))){
   if(level&&m&&hidden(origin->h,m))text("\001");
   text(inCondition&&!EQ(s,"true")&&!EQ(s,"false")?"0":s);continue;
  }
  if(++steps>100000)fail("macro expansion limit");
  Hide*h=origin->h;char**args=0;
  if(m->fn){
   t=t->next;args=mem((m->n+1)*sizeof *args);
   for(int i=0;i<m->n;i++){
    if(i&&tokenIs(t,")")&&m->variadic&&i==m->n-1){args[i]="";break;}
    if(i){if(!tokenIs(t,","))fail("macro arity");t=t->next;}
    args[i]=collectArg(&t,m->variadic&&i==m->n-1);
   }
   if(!tokenIs(t,")"))fail("macro arity");
   h=intersect(h,t->h);t=t->next;
  }
  char*v=m->v;
  if(m->fn||strstr(v,"##")||strstr(v,"%:%:")){
   char*start=end;substitute(m,args,v,level);
   v=joinTokens(copy(start,end-start));end=start;*end=0;
  }
  text(" ");t=tokenList(v,disable(h,m),t);
 }
}
