// Delimiter links and flat widths let us measure a group before emitting it.
typedef struct {
 int parent,end,next,sum,col,indent;
 int gap,ptr,unary,binary,cast,init,fn,flat,split,pack,unsafe;
} EdLayout;
static int edTypeToken(char*s){
 int n=strlen(s);
 return edOneOf(s,"int char float double long short void bool unsigned signed size_t FILE _Bool const volatile restrict _Atomic __int128")||
 (n>2&&EQ(s+n-2,"_t"));
}
static int edAssign(char*s){return edOneOf(s,"= += -= *= /= %= &= |= ^= <<= >>=");}
static int edLayout(EdBuf*b,EdTok*v,int n,EdStyle*f,char*eol){
 EdLayout*m=edAlloc((n+1)*sizeof *m);
 int top=-1,left=0,right=0,unsafe=0;
 for(int i=0;i<n;i++){
  EdLayout*x=m+i;
  char*s=v[i].s,*a=i?v[i-1].s:"",*z=i>1?v[i-2].s:"";
  x->parent=top;x->end=i;x->next=n;
  if(v[i].kind==ED_COMMENT||v[i].kind==ED_RAW)unsafe++;
  x->unsafe=unsafe;
  if(edOneOf(s,"( { [")){
   if(EQ(s,"{")){
    int o=i?m[i-1].parent:-1;
    x->fn=EQ(a,")")&&o>0&&v[o-1].kind==ED_WORD&&!edOneOf(v[o-1].s,"if while for switch sizeof");
    x->init=EQ(a,"=")||(top>=0&&m[top].init&&edOneOf(a,"{ ,"))||
       (EQ(a,")")&&o>=0&&!x->fn&&(m[i-1].cast||edOneOf(v[o+1].s,"struct union")));
   }
   top=i;
  }else if(top>=0&&edOneOf(s,") } ]")){
   m[top].end=i;
   if(EQ(s,")")&&i>top+1&&edTypeToken(v[top+1].s)&&(!top||v[top-1].kind!=ED_WORD||EQ(v[top-1].s,"return"))){
    x->cast=1;
    for(int j=top+1;j<i;j++)if(!edTypeToken(v[j].s)&&!EQ(v[j].s,"*")){x->cast=0;break;}
   }
   top=m[top].parent;
  }
  int prefix=!i||edOneOf(a,"( [ { , ; = return ! ~ ? : ++ --")||(i&&(m[i-1].binary||m[i-1].unary||m[i-1].cast));
  x->ptr=EQ(s,"*")&&(edTypeToken(a)||edOneOf(z,"struct union enum")||(i&&m[i-1].ptr)||
      (i&&v[i-1].kind==ED_WORD&&*a>='A'&&*a<='Z'&&!prefix));
  if(x->ptr&&!EQ(a,"*")&&i+1<n){
   if(!v[i].gap&&v[i+1].gap)left++;
   if(v[i].gap&&!v[i+1].gap)right++;
  }
  x->unary=!x->ptr&&prefix&&edOneOf(s,"+ - * & ! ~ ++ --");
  x->binary=!x->ptr&&!x->unary&&(edAssign(s)||edOneOf(s,"+ - * / % & | ^ && || == != < > <= >= << >>"));
 }
 if(f->derive&&left!=right)f->pointerSide=left>right;
 for(int i=1;i<n;i++){
  EdLayout*x=m+i,*p=x-1;
  char*s=v[i].s,*a=v[i-1].s;
  int g=1;
  if(edOneOf(s,") ; , -> ]]")||edOneOf(a,"( . -> [["))g=0;
  else if(EQ(s,"."))g=edOneOf(a,", =")||(EQ(a,"{")&&f->listSpaces);
  else if(EQ(s,"]")||EQ(a,"["))g=f->brackets&&!(EQ(a,"[")&&EQ(s,"]"));
  else if(EQ(s,"["))g=edOneOf(a,", = return");
  else if(EQ(s,"{")&&x->init&&EQ(a,")"))g=f->beforeList;
  else if(EQ(a,"{")&&EQ(s,"}"))g=0;
  else if((EQ(a,"{")&&p->init)||(EQ(s,"}")&&x->parent>=0&&m[x->parent].init))g=f->listSpaces;
  else if(x->ptr)g=!p->ptr&&f->pointerSide!=1;
  else if(p->ptr)g=f->pointerSide!=0||edOneOf(s,"const volatile restrict");
  else if(p->cast)g=f->castSpace;
  else if(p->unary)g=(*s==*a&&edOneOf(a,"+ - &"));
  else if(edOneOf(s,"++ --")&&!x->unary)g=0;
  else if(EQ(s,"(")&&edTypeToken(a)&&i+1<n&&EQ(v[i+1].s,"*"))g=1;
  else if(EQ(s,"(")&&v[i-1].kind==ED_WORD)
   g=f->parens==2||(f->parens&&edOneOf(a,"if for while switch"))||EQ(a,"return");
  else if(EQ(s,"(")&&edOneOf(a,") ]"))g=0;
  else if(v[i].kind==ED_STRING&&edOneOf(a,"L u U u8")&&!v[i].gap)g=0;
  else if(edAssign(s)&&f->compactAssign)g=0;
  x->gap=g;
 }
 for(int i=0;i<n;i++)m[i+1].sum=m[i].sum+m[i].gap+strlen(v[i].s);
 for(int i=n-1;i>=0;i--){
  int j=m[i].end+1;
  if(j<n)m[i].next=edOneOf(v[j].s,", ; ) }")||m[j].binary?j:m[j].next;
 }
 int depth=0,col=0,continuing=0;
 for(int i=0;i<n;i++){
  EdLayout*x=m+i,*p=i?x-1:m,*group=x->parent>=0?m+x->parent:0;
  char*s=v[i].s,*a=i?v[i-1].s:"";
  int raw=v[i].kind==ED_RAW,close=EQ(s,"}"),brace=EQ(s,"{");
  int inArgs=group&&EQ(v[x->parent].s,"(");
  int end=x->end,len=strlen(s),width=m[end+1].sum-x->sum-x->gap;
  int clean=end>i&&m[end].unsafe==x->unsafe;
  if(close&&depth)depth--;
  int base=depth*f->width,indent=base;
  if(base>2048)return 0;
  int nl=v[i].nl||raw||close||EQ(a,"{")||(EQ(a,";")&&!inArgs)||
    (EQ(a,"}")&&!(p->parent>=0&&m[p->parent].init)&&!edOneOf(s,"; , else while ) ]"));
  if(brace&&i&&v[i-1].kind!=ED_COMMENT&&v[i-1].kind!=ED_RAW){
   nl=!x->init&&(f->allman==1||(x->fn&&f->allman)||(f->allman==2&&!group));
   if(x->init){
    x->flat=clean&&!EQ(v[end-1].s,",")&&(!f->limit||col+x->gap+width<=f->limit);
    x->split=!x->flat;
   }else if(clean&&(x->fn?f->shortFn:f->emptyBlock)){
    int ok=end==i+1;
    if(x->fn&&f->shortFn==2){
     ok=1;int stmts=0;
     for(int j=i+1;j<end;j++){
      if(edOneOf(v[j].s,"{ } if for while switch")||(EQ(v[j].s,";")&&++stmts>1)){ok=0;break;}
     }
    }
    if(ok&&(!f->limit||col+1+width<=f->limit)){x->flat=1;nl=0;}
   }
  }
  if(EQ(a,"}")&&EQ(s,"while"))nl=f->allman==1;
  if(EQ(a,"}")&&EQ(s,"else"))nl=f->allman==1||f->allman==3;
  if(group&&group->flat)nl=0;
  if(EQ(a,"}")&&p->parent>=0&&m[p->parent].init&&edOneOf(s,"; , ) ]"))nl=0;
  if(group&&group->init&&group->split&&EQ(a,","))nl=1;
  if(inArgs&&group->end>x->parent&&group->unsafe==m[group->end].unsafe){
   int first=i==x->parent+1,last=i==group->end;
   if(first||EQ(a,",")||last){
    int next=x->next;
    int need=m[next].sum-x->sum+(next<n?1:0);
    nl=group->split&&((first&&f->alignArgs>=2&&!last)||
       (last&&f->alignArgs==3&&!first)||(EQ(a,",")&&(group->pack||col+need>f->limit)));
    if(nl)indent=last?group->indent:group->col;
   }
  }
  if(i&&f->limit&&!raw&&(!group||!group->flat)&&v[i].kind!=ED_COMMENT){
   int before=x->binary&&(f->binBreak==2||(f->binBreak&&!edAssign(s)));
   int after=p->binary&&(!f->binBreak||(f->binBreak==1&&edAssign(a)));
   int stop=x->next;
   char*op=before?s:a;
   if((before||after)&&edOneOf(op,"|| && + - == !=")){
    for(int k=0;k<32&&stop<n&&m[stop].binary;k++){
     if(!edOneOf(v[stop].s,"* / %")&&!edOneOf(op,"|| &&"))break;
     if(edOneOf(v[stop].s,"|| &&"))break;
     stop=m[stop].next;
    }
   }
   if((before||after)&&!brace&&col+m[stop].sum-x->sum+1>f->limit){
    nl=1;indent=inArgs?group->col:base+f->continuation;
   }else if(nl&&(before||after))indent=inArgs?group->col:base+f->continuation;
  }
  if(v[i].kind==ED_COMMENT&&!v[i].nl)nl=0;
  if(i&&(v[i-1].kind==ED_RAW||(v[i-1].kind==ED_COMMENT&&v[i].nl)))nl=1;
  if(i&&nl){
   edStr(b,eol);for(int j=1;j<v[i].nl&&j<=f->blank;j++)edStr(b,eol);
   col=0;
  }
  if(raw){edStr(b,s);col=len;continue;}
  if(!i||nl){
   if(indent>4096)return 0;
   int tabs=f->tabs==2?base:f->tabs==3&&inArgs&&f->alignArgs==1?base:indent;
   if(f->tabs&&f->tabWidth)while(col+f->tabWidth<=tabs&&col+f->tabWidth<=indent){edCh(b,'\t');col+=f->tabWidth;}
   while(col<indent){edCh(b,' ');col++;}
   continuing=indent;
  }else if(x->gap){edCh(b,' ');col++;}
  edStr(b,s);col+=len;
  if(EQ(s,"(")){
   int decl=i>=2&&v[i-1].kind==ED_WORD&&(edTypeToken(v[i-2].s)||m[i-2].ptr||
    (end+1<n&&EQ(v[end+1].s,"{")));
   x->pack=decl?f->noParams:f->noPack;
   x->split=x->pack==2||(f->limit&&col+width-1+(end+1<n&&EQ(v[end+1].s,";"))>f->limit);
   x->indent=continuing;
   x->col=f->alignArgs==1?col:continuing+f->continuation;
  }
  if(brace)depth++;
 }
 return 1;
}
