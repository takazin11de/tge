// Win64 entry wrappers. Keep argument vectors alive until code() consumes IR.
static int guiSubsystem;
static int startupCall(char*name,int type,int argc,int*args){
 runtimeImport(name,platform->runtime);int r=emit(CALL,type,0,0,argc);ir[r].s=name;ir[r].args=args;return r;
}
static int mainEntry(void){
 Symbol*chosen=0;int rank=0;
 for(int i=0;i<nf;i++){
  char*s=funcs[i].s;
  int priority=guiSubsystem&&EQ(s,"wWinMain")?4:guiSubsystem&&EQ(s,"WinMain")?3:EQ(s,"wmain")?2:EQ(s,"main");
  if(priority>rank){chosen=&funcs[i];rank=priority;}
 }
 if(!chosen)fail("missing entry function");
 if(!hosted&&rank<=2&&!chosen->arity){
  Import*m=imports;while(m&&!EQ(m->dll,"ucrtbase.dll"))m=m->next;
  if(!m)return chosen->at;
 }
 int wide=rank==2||rank==4,entry=pos;
 count=locals=variadic=namedArgs=0;outgoing=argumentBytes(5);
 int b[4]={0},cfg[1],err[1],infoArg[1],moduleArg[1],result[1];
 if(rank>=3){
  runtimeImport("GetModuleHandleW","kernel32");runtimeImport("GetStartupInfoW","kernel32");
  moduleArg[0]=num(0);
  int h=emit(CALL,ptr(VOID),0,0,1);ir[h].s="GetModuleHandleW";ir[h].args=moduleArg;
  b[0]=h;b[1]=num(0);
  b[2]=startupCall(wide?"_get_wide_winmain_command_line":"_get_narrow_winmain_command_line",ptr(wide?US:CHAR),0,0);
  int info=local(type(ARR,U64,13));infoArg[0]=info;
  int call=emit(CALL,VOID,0,0,1);ir[call].s="GetStartupInfoW";ir[call].args=infoArg;
  int flags=load(cast(bin('+',cast(info,U64),num(60)),ptr(UINT)));
  int show=local(INT);store(show,num(10));
  Label*ready=label();branch(JZ,bin('&',flags,num(1)),ready);
  store(show,load(cast(bin('+',cast(info,U64),num(64)),ptr(US))));
  here(ready);b[3]=load(show);
 }else if(hosted||chosen->arity==2){
  cfg[0]=num(1);
  int status=startupCall(wide?"_configure_wide_argv":"_configure_narrow_argv",INT,1,cfg);
  Label*ok=label();branch(JZ,status,ok);
  err[0]=num(1);startupCall("exit",VOID,1,err);here(ok);
  if(chosen->arity==2){
  int n=startupCall("__p___argc",ptr(INT),0,0);
  int v=startupCall(wide?"__p___wargv":"__p___argv",ptr(ptr(ptr(wide?US:CHAR))),0,0);
  b[0]=load(n);b[1]=load(v);
  }
 }
 int r=emit(CALL,INT,0,0,chosen->arity);ir[r].s=chosen->s;ir[r].args=b;
 result[0]=r;startupCall("exit",VOID,1,result);
 emit(RET,VOID,r,0,0);verifyIR();verifyFlow();code("$entry");return entry;
}
