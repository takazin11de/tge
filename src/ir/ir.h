// Shared types, symbols, virtual registers and IR builders.
typedef struct {char*s;int at,arity;} Symbol;
static Symbol *funcs;static int nf,funcCap;
static void*growTable(void*old,int n,int*cap,size_t size){
 if(n<*cap)return old;
 if(n>=262144)fail("table capacity exceeded");
 *cap=n?2*n:128;
 void*p=mem(*cap*size);if(n)memcpy(p,old,n*size);return p;
}
static int align(int x,int a){return (x+a-1)&-a;}
#include "../core/type_system.h"
enum {K=256,ADDR,GLOBAL,LOAD,STORE,CAST,ARG,CALL,RET,JZ,JMP,LAB,LE,GE,NE,EE,SHL,SHR,LAND,LOR,NEG,MULHI,FADDR,PHI,EDGE,VA_START,COPY,TLSADDR,AXCHG,ACAS,FENCE,SAVE_CONTEXT,RESTORE_CONTEXT};
#include "../core/soft.h"
typedef struct{int op,t,a,b,live;W v;char*s;int*args;int literal;}Node;
static Node*ir;static int count,cap,dump,locals,outgoing;
static int emit(int op,int t,int a,int b,W v){
 if(count>=262143)fail("IR capacity exceeded");
 if(++count>=cap){
  int old=cap;cap=old?old*2:256;
  Node*q=mem(sizeof(Node)*cap);
  if(old)memcpy(q,ir,sizeof(Node)*old);
  ir=q;
 }
 ir[count]=(Node){op,t,a,b,0,v,0,0,0};return count;
}
static int cn(int t,W v){return emit(K,t,0,0,norm(v,t));}
static int num(W v){return cn(INT,v);}
static int fpDefault,fpAccess,fpBody,skipped,staticEval,constInit;
static int observeFP(void){return fpBody&&fpAccess&&!staticEval&&!constInit&&!skipped;}
static int fpEmit(int op,int t,int a,int b){
 int r=emit(op,t,a,b,1);ir[r].live=1;return r;
}
static int cast(int r,int t){
 int a=ir[r].t;if(a==t)return r;
 if(t==VOID)return num(0);
 if(a==VOID||ty[t].k==REC||ty[a].k==REC)fail("scalar required");
 if(observeFP()&&(real(a)||real(t)))return fpEmit(CAST,t,r,0);
 if(ir[r].op==K){
  int ok;W result=tryConvert(ir[r].v,a,t,&ok);
  if(ok)return cn(t,result);
 }
 return emit(CAST,t,r,0,0);
}
#include "../core/types.h"

// Peel only address-preserving casts and constant byte displacements.
// Never subtract unrelated symbols or use their current PE layout.
static int addressBase(int r,W *delta){
 *delta=0;
 while(r){
  Node*n=ir+r;
  if(n->op==GLOBAL||n->op==FADDR)return r;
  if(!pointer(n->t)&&n->t!=model->differenceType&&n->t!=model->sizeType)return 0;
  if(n->op==CAST){r=n->a;continue;}
  if((n->op=='+'||n->op=='-')&&ir[n->b].op==K&&integral(ir[n->b].t)){
   W step=ir[n->b].v;
   *delta+=n->op=='+'?step:0-step;r=n->a;continue;
  }
  break;
 }
 return 0;
}
static int sizeValue(int t){
 if(stride[t])return stride[t];
 if(!ty[t].size)fail("incomplete object type");
 return cn(model->differenceType,ty[t].size);
}
static int comparison(int op){return op==EE||op==NE||op==LE||op==GE||op=='<'||op=='>';}
static int bin(int op,int a,int b){
 int x=ir[a].t,y=ir[b].t;
 if(op=='+'&&ty[y].k==PTR&&ty[x].k!=PTR)return bin(op,b,a);
 if(ty[x].k==PTR&&(op=='+'||op=='-')){
  int z=sizeValue(ty[x].base);
  if(ty[y].k==PTR){
   if(op!='-'||!compatible(ty[x].base,ty[y].base))fail("invalid pointer difference");
   if(staticEval&&ir[z].op==K&&ir[z].v){
    W left,right;
    int l=addressBase(a,&left),r=addressBase(b,&right);
    if(l&&r&&ir[l].op==GLOBAL&&ir[r].op==GLOBAL&&ir[l].v==ir[r].v){
     long long bytes=(long long)(left-right),size=(long long)ir[z].v;
     if(bytes%size==0)return cn(model->differenceType,bytes/size);
    }
   }
   return bin('/',bin('-',cast(a,model->differenceType),cast(b,model->differenceType)),z);
  }
  if(!integral(y))fail("integer index required");
  b=bin('*',cast(b,model->differenceType),z);
  return emit(op,x,a,b,0);
 }
 int t,invalidShift=0;
 if(pointer(x)||pointer(y)||x==NULLTYPE||y==NULLTYPE){
  if(!comparison(op))fail("invalid pointer operator");
  if(op!=EE&&op!=NE&&(functionPointer[x]||functionPointer[y]))fail("ordered function pointer comparison");
  if(op!=EE&&op!=NE&&(!pointer(x)||!pointer(y)||!compatible(ty[x].base,ty[y].base)))fail("pointer comparison");
  t=conditionalType(x,y,isNull(a),isNull(b));
 }else if(op==SHL||op==SHR){
  if(!integral(x)||!integral(y))fail("integer shift operands required");
  t=promote(x);
  if(op==SHL&&!skipped&&!uns(t)&&ir[a].op==K&&ir[b].op==K&&ir[b].v<(W)precision(t)){
   W max=(1ULL<<(precision(t)-1))-1;
   if(ir[a].v>(max>>ir[b].v))invalidShift=1;
  }
  if(!skipped&&ir[b].op==K&&ir[b].v>=(W)precision(t))invalidShift=1;
 }else t=common(x,y);
 if(real(t)&&!comparison(op)&&(op>255||!strchr("+-*/",op)))fail("float operator");
 a=cast(a,t);b=cast(b,t);
 int dest=comparison(op)?INT:t;
 if(real(t)&&observeFP())return fpEmit(op,dest,a,b);
 if(invalidShift)return emit(op,dest,a,b,0);
 if(ir[a].op==K&&ir[b].op==K){
  W u=ir[a].v,v=ir[b].v;
  if(!real(t)&&!skipped){
   if((op=='/'||op=='%')&&!v)return emit(op,dest,a,b,0);
   if(!uns(t)){
    __int128 lo=-((__int128)1<<(precision(t)-1)),hi=-lo-1;
    __int128 l=(long long)u,r=(long long)v,z=0;
    if(op=='+')z=l+r;
    if(op=='-')z=l-r;
    if(op=='*')z=l*r;
    if((op=='/'||op=='%')&&l==lo&&r==-1)return emit(op,dest,a,b,0);
    if(z<lo||z>hi)return emit(op,dest,a,b,0);
   }
  }
  if(skipped)return cn(dest,0);
  return cn(dest,calculate(op,t,u,v));
 }
 if(!real(t)&&ir[b].op==K&&((op=='+'&&!ir[b].v)||(op=='*'&&ir[b].v==1)))return a;
 return emit(op,dest,a,b,0);
}
static int truth(int r){if(ir[r].t==VOID)fail("void condition");return bin(NE,r,cn(ir[r].t,0));}
static int local(int t){
 if(ty[t].size<=0||ty[t].size>800000-align(locals,ty[t].al))fail("local storage");
 locals=align(locals,ty[t].al);int off=locals;locals+=ty[t].size;
 return emit(ADDR,ptr(t),0,0,off);
}
static int load(int a){
 int t=ty[ir[a].t].base;if(!t||t==VOID)fail("invalid dereference");
 if(ty[t].k==ARR)return cast(a,ptr(ty[t].base));
 if(ty[t].k==REC)fail("aggregate value");
 int r=emit(LOAD,t,a,0,0);if(pointeeQual[ir[a].t]&Q_ATOMIC)ir[r].live=1;return r;
}
static int store(int a,int r){
 if(!a)fail("modifiable lvalue required");
 int t=ty[ir[a].t].base;if(!t||ty[t].k==ARR)fail("invalid assignment");
 r=implicit(r,t);
 if(pointeeQual[ir[a].t]&Q_ATOMIC)emit(AXCHG,t,a,r,0);
 else emit(STORE,VOID,a,r,0);
 return r;
}
static B *data;
static int used,dataCap;
static void ensureData(int need){
 if(need<0||need>DATA_LIMIT)fail("data size");
 if(need<=dataCap)return;
 int cap=dataCap?dataCap:65536;
 while(cap<need)cap*=2;
 B*next=mem(cap);
 if(dataCap)memcpy(next,data,dataCap);
 data=next;dataCap=cap;
}
#include "blocks.h"
static int reserve(int n){
 used=align(used,model->scalar[PTR].alignment);if(n<=0||n>DATA_LIMIT-used)fail("data size");
 ensureData(used+n);
 int at=used;recordBlock(at,n);used+=n;return at;
}
static int global(int t,int at){return emit(GLOBAL,ptr(t),0,0,at);}
typedef struct Label{int at,defined;char*s;struct Label*next;}Label;
static Label*labels;
static Label*label(void){return mem(sizeof(Label));}
static void branch(int op,int a,Label*l){
 if(!l)fail("invalid jump");
 if(op==LAB&&l->defined++)fail("duplicate label");
 emit(op,VOID,a,0,(W)l);
}
// A phi is fed by a copy on each incoming edge. No new load at the join.
static int edge(int r){return emit(EDGE,VOID,r,0,0);}
static int join(int left,int right){
 int a=ir[left].a,b=ir[right].a;
 int r=emit(PHI,ir[a].t,a,b,0);ir[left].v=ir[right].v=r;return r;
}
static void here(Label*l){branch(LAB,0,l);}
static void jump(Label*l){branch(JMP,0,l);}
