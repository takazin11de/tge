// Array types with a runtime bound keep the byte stride in an SSA register.
// Parameter bounds are evaluated after the incoming arguments are available.
static int parameters;
static int atomicQualifier(void){
 char*save=p;
 if(!take("_Atomic"))return 0;
 if(*space(p)!='(')return 1;
 p=save;return 0;
}
static int tlsKeyword(void){return take("thread_local")||take("_Thread_local");}
static int atomicAlignment(int t){
 while(ty[t].k==ARR)t=ty[t].base;
 int n=ty[t].size,al=ty[t].al;
 if(ty[t].k==REC&&(n==2||n==4||n==8)&&al<n)return n;
 return al;
}
static void checkAtomic(int t,int q){
 if((q&Q_ATOMIC)&&(!t||t==VOID||ty[t].k==ARR||!ty[t].size))
  fail("atomic type requires a complete non-array object type");
}
static int pointerPrefix(int t,int *q){
 while(take("*")){
  checkAtomic(t,*q);t=ptrq(t,*q);*q=0;
  for(;;){
   if(take("const"))*q|=1;
   else if(take("volatile"))*q|=2;
   else if(take("restrict"))*q|=4;
   else if(take("_Atomic"))*q|=Q_ATOMIC;
   else break;
  }
 }
 return t;
}

static int checkedBound(void){
 int start=count,seq=commas,r=ordinaryAssign();
 if(ir[r].op==K&&!depth&&!parameters){requireConstant(start,seq,r);integerOperands(start);}
 if(!integral(ir[r].t))fail("integer array bound required");
 if(ir[r].op==K&&(!ir[r].v||(!uns(ir[r].t)&&(ir[r].v>>63))))fail("nonpositive array bound");
 return r;
}
static int arraySuffix(int t,int *adjust){
 static int levels; if(++levels>128)fail("array nesting limit");
 if(!take("[")){levels--;return t;}
 int minimum=0;
 if(adjust)for(;;){
  if(take("static")){if(minimum++)fail("duplicate static array bound");}
  else if(take("const"))*adjust|=1;
  else if(take("volatile"))*adjust|=2;
  else if(take("restrict"))*adjust|=4;
  else if(take("_Atomic"))*adjust|=Q_ATOMIC;
  else break;
 }
 if(minimum&&*space(p)==']')fail("missing static minimum bound");
 int n=0;char*defer=0,*source=0;
 if(!take("]")){
  char*q=p;
  if(parameters){
   int nested=0;
   while(*p&&(*p!=']'||nested)){
    if(*p=='[')nested++;
    if(*p==']')nested--;
    p++;
   }
   if(!*p)fail("unterminated parameter bound");
   // Literal bounds in prototypes must participate in compatibility.
   source=copy(q,p-q);char*end=p,*start=space(q),*z=start;
   while(z<end){
    if(digit(*z)){
     while(z<end&&(digit(*z)||strchr("abcdefABCDEFxXuUlL'",*z)))z++;
    }else if((B)*z<=32||strchr("()+-*/%~&|^<>",*z))z++;
    else break;
   }
   if(!digit(*start)&&*start!='('&&*start!='+'&&*start!='-'&&*start!='~')z=start;
   if(z>start&&space(z)==end){p=start;n=checkedBound();if(space(p)!=end)fail("invalid array bound");p=end;}
   else if(minimum&&*start=='*'&&space(start+1)==end)fail("static requires a bound");
   else defer=copy(q,p-q);
  }else n=checkedBound();
  need("]");
 }
 int inner=arraySuffix(t,0);levels--;
 if(!defer&&!stride[inner]&&!boundExpr[inner]&&(!n||ir[n].op==K)){
  if(n&&ir[n].v>DATA_LIMIT)fail("array bound");
  return type(ARR,inner,n?(int)ir[n].v:0);
 }
 if(nt>=32000)fail("array types");
 int a=nt++;
 ty[a]=(Type){ARR,0,ty[inner].al,inner,0};
 if(parameters)boundExpr[a]=source?source:"";
 else{
  if(!depth)fail("variably modified file-scope type");
  if(n)stride[a]=bin('*',cast(n,model->differenceType),sizeValue(inner));
 }
 return a;
}
static int arrays(int t){return arraySuffix(t,0);}
static int parameterArray(int t,int*q,char**outer){
 int adjust=0;
 t=arraySuffix(t,&adjust);
 if(ty[t].k==ARR){if(outer)*outer=boundExpr[t];t=ptrq(ty[t].base,*q);*q=adjust;}
 return t;
}
static int parameterBound(char*source){
 char*save=p;p=source;
 char*start=space(p);
 if(!*start||(*start=='*'&&!*space(start+1)))fail("unspecified bound in definition");
 int n=checkedBound();
 if(*space(p))fail("invalid parameter bound");
 p=save;return n;
}
static void evalBounds(int t){
 if(pointer(t)){evalBounds(ty[t].base);return;}
 if(ty[t].k!=ARR||!boundExpr[t])return;
 evalBounds(ty[t].base);
 int n=parameterBound(boundExpr[t]);
 stride[t]=bin('*',cast(n,model->differenceType),sizeValue(ty[t].base));
}
static int qualifiedSpec(int *q){
 *q=0;
 while(1){
  if(take("const"))*q|=1;
  else if(take("volatile"))*q|=2;
  else if(take("restrict"))*q|=4;
  else if(atomicQualifier())*q|=Q_ATOMIC;
  else break;
 }
 int b=spec();*q|=specQual;
 while(1){
  if(take("const"))*q|=1;
  else if(take("volatile"))*q|=2;
  else if(take("restrict"))*q|=4;
  else if(atomicQualifier())*q|=Q_ATOMIC;
  else break;
 }
 if((*q&4)&&(!pointer(b)||functionPointer[b]))fail("restrict requires an object pointer");
 checkAtomic(b,*q);return b;
}
