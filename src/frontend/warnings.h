// Warning groups are opt-in. Existing attribute and #warning diagnostics
// stay enabled until explicitly disabled.
enum {WARN_UNUSED=1,WARN_SHADOW=2,WARN_ZERO=4,WARN_SHIFT=8,WARN_SIGN=16,
      WARN_ATTR=32,WARN_CPP=64,WARN_FORMAT=128,WARN_ALL=WARN_FORMAT|WARN_UNUSED|WARN_ZERO|WARN_SHIFT,
      WARN_EXTRA=WARN_SHADOW|WARN_SIGN};
static int warnFlags=WARN_ATTR|WARN_CPP,warnErrors,warnSilent;
static int warningOption(char*s){
 if(EQ(s,"-w")){warnSilent=1;return 1;}
 if(strncmp(s,"-W",2))return 0;
 s+=2;int enable=strncmp(s,"no-",3)!=0;
 if(!enable)s+=3;
 if(EQ(s,"error")){warnErrors=enable;return 1;}
 int mask=EQ(s,"format")?WARN_FORMAT:EQ(s,"all")?WARN_ALL:EQ(s,"extra")?WARN_EXTRA:
   EQ(s,"unused-variable")?WARN_UNUSED:EQ(s,"shadow")?WARN_SHADOW:
   EQ(s,"div-by-zero")?WARN_ZERO:EQ(s,"shift-count-overflow")?WARN_SHIFT:
   EQ(s,"sign-compare")?WARN_SIGN:EQ(s,"attributes")?WARN_ATTR:EQ(s,"cpp")?WARN_CPP:0;
 if(!mask)fail("unknown warning option");
 if(enable)warnFlags|=mask;else warnFlags&=~mask;
 return 1;
}
static void diagnose(int flag,char*message,char*detail){
 if(warnSilent||!(warnFlags&flag))return;
 location();
 printf("%s",warnErrors?"error (-Werror): ":"warning: ");
 printf("%s",message);
 if(detail&&*detail){printf("%s"," ");printf("%s",detail);}
 printf("%s","\n");
 if(warnErrors)exit(1);
}
static void checkArithmetic(int op,int a,int b){
 if(warnSilent||!(warnFlags&(WARN_SIGN|WARN_SHIFT|WARN_ZERO))||skipped||typeOnly||ppMode)return;
 int x=ir[a].t,y=ir[b].t;
 if(!integral(x)||!integral(y))return;
 if((op=='/'||op=='%')&&ir[b].op==K&&!ir[b].v)
  diagnose(WARN_ZERO,"integer division or remainder by zero","[-Wdiv-by-zero]");
 if((op==SHL||op==SHR)&&ir[b].op==K&&ir[b].v>=(W)precision(promote(x)))
  diagnose(WARN_SHIFT,"shift count negative or too large","[-Wshift-count-overflow]");
 if((warnFlags&WARN_SIGN)&&comparison(op)&&uns(promote(x))!=uns(promote(y))&&uns(common(x,y))){
  int r=uns(promote(x))?b:a;
  if(ir[r].op!=K||(long long)ir[r].v<0)
   diagnose(WARN_SIGN,"comparison converts signed value to unsigned","[-Wsign-compare]");
 }
}
static void checkUnused(Var*saved){
 if(!(warnFlags&WARN_UNUSED)||warnSilent)return;
 for(Var*v=vars;v&&v!=saved;v=v->next)if(v->declPos&&!v->mentioned&&!(v->attrs&MAYBE_UNUSED)){
  char*resume=p;p=v->declPos;
  diagnose(WARN_UNUSED,"unused local variable [-Wunused-variable]",v->s);
  p=resume;
 }
}
