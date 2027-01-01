// Parse a parenthesized declarator from outside to inside. The suffix
// following ')' belongs to the base before applying the inner '*'.
static int declarator(int,char**,int*);
static int functionType(int result){
 Fn*f=mem(sizeof *f);f->t=result;f->params=mem(128*sizeof(int));
 parameters++;
 if(!take(")")){
  do{
   if(take("...")){f->varargs=1;break;}
   int q=0,k=qualifiedSpec(&q);
   if(!k||f->n>=127)fail("function type parameter");
   char*ignored=0;
   k=declarator(k,&ignored,&q);
   if(k==VOID&&*space(p)==')'&&!f->n&&!ignored)break;
   if(k==VOID)fail("void parameter");
   k=parameterArray(k,&q,0);
   if(take("("))k=ptr(functionType(k));
   f->params[f->n++]=k;
  }while(take(","));
  need(")");
 }
 parameters--;
 return ty[fnptr(f)].base;
}
static int declaratorBody(int b,char**s,int*q);
static int declarator(int b,char**s,int*q){
 enterSyntax();int result=declaratorBody(b,s,q);syntaxDepth--;return result;
}
static int declaratorBody(int b,char**s,int*q){
 b=pointerPrefix(b,q);
 if(!take("(")){
  if(alpha(*space(p)))*s=name();
  return b;
 }
 char*begin=p;
 int nesting=1;
 while(*p&&nesting){
  if(*p=='(')nesting++;
  if(*p==')')nesting--;
  p++;
 }
 if(nesting)fail("unterminated declarator");
 char*stop=p-1;
 if(take("(")){b=functionType(b);*q=0;}
 else if(*space(p)=='[')b=arrays(b);
 char*after=p;
 p=begin;
 int result=declarator(b,s,q);
 if(*space(p)=='[')result=arrays(result);
 if(*space(p)=='('){
  // Function returning a pointer. Give functionDecl just the remaining
  // parameter list followed by the body or declaration terminator.
  if(!*s||p>=stop)fail("invalid function declarator");
  size_t n=stop-p,m=strlen(after);
  char*rest=mem(n+m+1);memcpy(rest,p,n);memcpy(rest+n,after,m);p=rest;
 }else{
  if(space(p)!=stop)fail("invalid parenthesized declarator");
  p=after;
 }
 return result;
}
