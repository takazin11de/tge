static int editorMembers;
typedef struct Var{
 char*s;int t,addr,imageAt,staticValue,attrs,ro,vol,restricted,atomic,tls,noLinkage,internalLink,initDone,isType,isGlobal,isConst,level;W value;struct Var*next;char*declPos;int mentioned;
}Var;
typedef struct Fn{char*s;int t,n,*params,varargs;struct Fn*next;char*link;int attrs;}Fn;
static Fn*functions,*signatures[32000],*functionTypes[32000];
static int unions[32000];static char*tags[32000];
#include "compatibility.h"
static Var*vars;
typedef struct JumpUse{Label*label;Var*scope;int target;struct JumpUse*next;}JumpUse;
static JumpUse*jumps;
static int variablyModified(int t){
 while(pointer(t)||ty[t].k==ARR){
  if(stride[t]||boundExpr[t])return 1;
  t=ty[t].base;
 }
 return 0;
}
static void checkEntry(Var*from,Var*to){
 for(Var*v=to;v&&v->level;v=v->next){
  if(!variablyModified(v->t))continue;
  Var*u=from;while(u&&u!=v)u=u->next;
  if(!u)fail("jump enters scope of variably modified identifier");
 }
}
static Label*recordJump(Label*l,int target){
 JumpUse*u=mem(sizeof *u);*u=(JumpUse){l,vars,target,jumps};jumps=u;return l;
}
static void validateJumps(void){
 for(JumpUse*u=jumps;u;u=u->next)if(!u->target){
  JumpUse*v=jumps;while(v&&(!v->target||v->label!=u->label))v=v->next;
  if(!v)fail("undefined label");
  checkEntry(u->scope,v->scope);
 }
 jumps=0;
}
typedef struct Storage{
 char*s;int bytes,at,defined,unit,type,referenced;struct Storage*next;
}Storage;
static Storage*storage;
static int unitId;
// Keep every declaration: compatibility with an incomplete type is not transitive.
typedef struct ExternalUse{char*key;int type,flags,fn;struct ExternalUse*next;}ExternalUse;
static ExternalUse*externalUses;
static void externalUse(char*s,int t,int flags,int fn){
 for(ExternalUse*u=externalUses;u;u=u->next)if(EQ(s,u->key)){
  if(fn!=u->fn)fail("external object/function conflict");
  if(!fn&&(flags!=u->flags||!matchingTypes(t,u->type,0)))fail("incompatible external declaration");
 }
 ExternalUse*u=mem(sizeof *u);*u=(ExternalUse){s,t,flags,fn,externalUses};externalUses=u;
}
static int lateCount;
static Storage**late;static int lateCap;
static int dataOffset(int off){
 if(off>=0)return off;
 Storage*m=late[-off];
 if(!m||m->at<0)fail("unresolved incomplete object");
 return m->at;
}
static int object(char*s,int t,int define){
 Storage*m=storage;while(m&&!EQ(m->s,s))m=m->next;
 if(!m){
  m=mem(sizeof *m);m->s=s;m->next=storage;storage=m;
  m->type=t;m->bytes=ty[t].size;
  if(m->bytes)m->at=reserve(m->bytes);
  else{
   if(!lateCap)late=growTable(0,0,&lateCap,sizeof *late);
   late=growTable(late,++lateCount,&lateCap,sizeof *late);
   late[lateCount]=m;m->at=-lateCount;
  }
 }
 if(!matchingTypes(m->type,t,0))fail("conflicting global type");
 if(!m->bytes&&ty[t].size){
  m->bytes=ty[t].size;m->at=reserve(m->bytes);m->type=t;
 }
 if(define){
  if(m->defined&&(m->unit!=unitId||(define==2&&m->defined==2)))fail("duplicate global definition");
  m->unit=unitId;if(m->defined<define)m->defined=define;
 }
 return m->at;
}
static char*internal(char*s){
 char*k=mem(strlen(s)+7);k[0]='$';
 int n=unitId;for(int i=1;i<=5;i++){k[i]='0'+n%10;n/=10;}
 memcpy(k+6,s,strlen(s));return k;
}
static int depth,retType,specQual;static char*currentFunction;
static Var*lookup(char*s){
 for(Var*v=vars;v;v=v->next)if(EQ(v->s,s))return v;
 return 0;
}
static Var*declare(char*s,int t){
 Var*v=lookup(s);if(v&&v->level==depth)fail("duplicate declaration");
 v=mem(sizeof *v);v->s=s;v->t=t;v->level=depth;v->next=vars;vars=v;return v;
}
static Fn*function(char*s){
 for(Fn*f=functions;f;f=f->next)if(EQ(f->s,s))return f;
 return 0;
}
static char*peek(void){
 char*q=p=space(p);if(!alpha(*q))return "";
 while(id(*q))q++;
 return copy(p,q-p);
}
static int hex(int c){
 if(digit(c))return c-'0';
 c|=32;return c>='a'&&c<='f'?c-'a'+10:99;
}
#include "unicode.h"
static int escape(void){
 if(!*p)fail("unterminated literal");
 int c=(B)*p++;if(c!='\\')return c;
 c=*p++;switch(c){
 case 'n':return 10;case 't':return 9;case 'b':return 8;case 'r':return 13;
 case 'a':return 7;case 'f':return 12;case 'v':return 11;
 case 'x':{U n=0;if(hex(*p)>15)fail("hex escape");while(hex(*p)<16){n=16*n+hex(*p++);if(n>255)fail("hex escape out of range");}return n;}
 default:if(c>='0'&&c<='7'){
  int n=c-'0';for(int i=0;i<2&&*p>='0'&&*p<='7';i++)n=n*8+(*p++-'0');
  if(n>255)fail("octal escape out of range");
  return n;
 }
 if(c!='\\'&&c!=39&&c!='"'&&c!='?')fail("unknown escape sequence");
 return c;
 }
}
static void rewindData(int mark){while(blockCount&&blocks[blockCount-1].at>=mark)blockCount--;while(used>mark)data[--used]=0;}
#include "strings.h"
static int ppMode,typeOnly;
#include "literals.h"
typedef struct{int r,a,t,ro;Field*field;int vol,designator;}Expr;
static Expr val(int r){return (Expr){r,0,ir[r].t,0,0,0,0};}
// Keep the function designator distinct from the pointer produced by decay.
static Expr functionExpr(int r){Expr x=val(r);x.designator=1;return x;}
static Expr obj(int a,int ro){return (Expr){0,a,ty[ir[a].t].base,ro,0,0,0};}
static int offset(int,int,int);
#include "const_data.h"
#include "bitfield.h"
static Expr expr(int min);
static int assign(void){return value(expr(2));}
static int commas;
static void requireConstant(int start,int seq,int r){
 if(ir[r].op!=K||seq!=commas)fail("constant expression required");
 for(int i=start+1;i<=count;i++)
  if(ir[i].op==STORE||ir[i].op==CALL||ir[i].op==SAVE_CONTEXT||ir[i].op==RESTORE_CONTEXT||ir[i].op==COPY||ir[i].op==LOAD)
   fail("nonconstant expression");
}
// K.b records the source of a floating constant until ICE validation.
// A literal may be the immediate operand of an integer cast.
enum { FP_LITERAL=1, FP_CAST_OPERAND=2 };
static void integerOperands(int start){
 for(int i=start+1;i<=count;i++){
  Node*x=ir+i;
  if(x->op==K&&real(x->t)&&x->b!=FP_CAST_OPERAND)
   fail("floating expression is not an integer constant expression");
  if(x->op==K&&pointer(x->t))fail("pointer cast in integer constant expression");
 }
}
// Nested type bounds and enumerators retain their own constant-expression rules.
static int wideIndex(Expr);
static int wideTruth(Expr);
static int ordinaryAssign(void){
 int saved=staticEval;staticEval=0;
 Expr x=expr(2);
 int r=wideType(x.t)?wideIndex(x):value(x);staticEval=saved;return r;
}
static void assertionValue(void){
 int start=count,seq=commas,saved=staticEval,fp=fpBody;
 fpBody=staticEval=0;Expr x=expr(2);
 int r=wideType(x.t)?wideTruth(x):value(x);
 fpBody=fp;staticEval=saved;
 requireConstant(start,seq,r);integerOperands(start);
 if(!integral(ir[r].t))fail("integer constant required");
 if(!ir[r].v)fail("static assertion");
}
static W ice(void){
 int saveFP=fpBody;fpBody=0;
 int start=count,seq=commas,r=ordinaryAssign();fpBody=saveFP;requireConstant(start,seq,r);
 integerOperands(start);if(!integral(ir[r].t))fail("integer constant required");
 return ir[r].v;
}
static int integer(void){
 W v=ice();if(v>2147483647ULL)fail("integer index or width out of range");return (int)v;
}
static int spec(void);
#include "declarators.h"
#include "attributes.h"
#include "characters.h"
static void qualifiers(int *ro,int *vol){
 for(;;){
  if(take("const"))*ro=1;
  else if(take("volatile"))*vol=1;
  else return;
 }
}
static int declarator(int,char**,int*);
static int alignmentValue(void){
 need("(");int q=0,t=qualifiedSpec(&q),a;
 if(t){
  char*id=0;t=arrays(declarator(t,&id,&q));
  if(id||(!ty[t].size&&!stride[t]))fail("invalid alignment type");
  a=ty[t].al;
 }else a=integer();
 need(")");if(a>model->maxAlign||(a&(a-1)))fail("unsupported alignment");
 return a;
}
static int packAt(char*pos);
static int record(int un,int en){
 int limit=en?0:packAt(p);
 char*tag=0;int t=0;
 attributes();
 if(alpha(*space(p))){
  char*s=name();tag=mem(strlen(s)+2);tag[0]='$';memcpy(tag+1,s,strlen(s));
  Var*v=lookup(tag);
  if(v&&(v->level==depth||(*space(p)!='{'&&*space(p)!=';')))t=v->t;
 }
 int fresh=!t;
 if(!t){t=type(REC,0,0);unions[t]=un;tags[t]=tag;if(tag)declare(tag,t);}
 if(en&&!fresh&&!enumBase[t])fail("enum tag conflict");
 if(!en&&(ty[t].k!=REC||unions[t]!=un))fail("tag kind conflict");
 int identity=t;char*colon=p;int fixed=en&&take(":");
 if(fixed&&!fresh){
   char*id=peek();Var*alias=lookup(id);
   if(!(alias&&alias->isType)&&!EQ(id,"int")&&!EQ(id,"unsigned")&&!EQ(id,"signed")&&
      !EQ(id,"short")&&!EQ(id,"long")&&!EQ(id,"char")&&!EQ(id,"bool")){p=colon;fixed=0;}
 }
 if(fixed){
  t=spec();if(!integral(t)||widths[t]||enumBase[t])fail("invalid fixed enum type");
  if(!fresh&&enumBase[identity]!=t)fail("enum base mismatch");
  enumBase[identity]=t;ty[identity]=ty[t];
 }
 if(!take("{")){
  if(en&&fresh&&!fixed)fail("unknown enum");
  return identity;
 }
 if(en){
  if(enumDefined[identity]++)fail("enum redefinition");
  if(!fresh&&!fixed)fail("missing fixed base");
  __int128 next=0,low=0,high=0;Var*before=vars;
  if(*space(p)=='}')fail("empty enum");
  while(!take("}")){
   char*s=name();int attrs=attributes();
   if(take("=")){
    int first=count,seq=commas,r=ordinaryAssign();requireConstant(first,seq,r);integerOperands(first);
    int k=ir[r].t;if(!integral(k))fail("integer enumerator");
    next=uns(k)?(__int128)ir[r].v:(long long)ir[r].v;
   }
   if(next< -((__int128)1<<63)||next>(((__int128)1<<64)-1))fail("enum range");
   if(next<low)low=next;
   if(next>high)high=next;
   int k=fixed?t:next>=-2147483648LL&&next<=2147483647?INT:next>0x7fffffffffffffffLL?U64:I64;
   if(fixed){
    int bits=precision(t);
    __int128 lim=(__int128)1<<(bits-!uns(t));
    if(next< (uns(t)?0:-lim)||next>=lim||(t==BOOL&&next>1))fail("enumerator out of range");
   }
   Enumerator*item=mem(sizeof *item);*item=(Enumerator){s,(W)next,enumItems[identity]};enumItems[identity]=item;
   Var*v=declare(s,k);v->attrs=attrs;v->isConst=1;v->value=(W)next++;
   if(!take(",")){need("}");break;}
  }
  if(!fixed){
   if(low<0&&high>0x7fffffffffffffffLL)fail("no compatible enum type");
   t=low>=-2147483648LL&&high<=2147483647?INT:
     low>=0&&high<=0xffffffffULL?UINT:high<=0x7fffffffffffffffLL?I64:U64;
   enumBase[identity]=t;ty[identity]=ty[t];
  }
  if(fixed||t!=INT)for(Var*v=vars;v!=before;v=v->next)if(v->isConst)v->t=identity;
  t=identity;
 }else{
  Type*r=ty+t;if(r->k!=REC||r->size)fail("record definition");
  // Publish the layout only after the closing brace. Earlier members
  // must not make a self-reference by value appear complete.
  Type layout=*r;r=&layout;
  int flexible=0;
  Field**last=&r->fields;
  BitRun run={0};
  while(!take("}")){
   if(take("static_assert")||take("_Static_assert")){
    need("(");assertionValue();
    if(take(",")){need("\"");utfString=0;stringlit();}
    need(")");need(";");continue;
   }
   attributes();int ro=0,vol=0,memberAlign=0;
   while(take("alignas")||take("_Alignas")){
    int al=alignmentValue();
    if(al<0||al>model->maxAlign||(al&(al-1)))fail("member alignment");
    if(al>memberAlign)memberAlign=al;
   }
   if(flexible)fail("flexible array must be the final member");
   int fq=0,b=qualifiedSpec(&fq);if(!b)fail("field type");
   ro=fq&1;vol=!!(fq&2);
   if(ty[b].k==REC&&take(";")){
    if(!ty[b].size)fail("incomplete anonymous member");
    if(fq&Q_ATOMIC)fail("atomic member layout not implemented");
    Field container={0};container.t=b;container.alignment=memberAlign;
    abi->placeField(r,&container,un,0,&run,limit);
    for(Field*m=ty[b].fields;m;m=m->next){
     for(Field*z=r->fields;z;z=z->next)if(EQ(z->s,m->s))fail("duplicate anonymous member");
     Field*c=mem(sizeof *c);*c=*m;c->off+=container.off;c->next=0;c->ro|=ro;c->vol|=vol;
     *last=c;last=&c->next;
    }
    continue;
   }
   do{
    if(flexible)fail("flexible array must be the final member");
    int q=fq;char*s=0;int k=declarator(b,&s,&q);
    if(!s&&*space(p)!=':')fail("missing member name");
    if(s){attributes();k=arrays(k);if(variablyModified(k))fail("variably modified member");}
    if(!ty[k].size){
     if(ty[k].k!=ARR)fail("incomplete member type");
     if(un||!r->fields)fail("flexible array requires a preceding named structure member");
     flexible=1;
    }
    Field*f=mem(sizeof *f);f->s=s;f->t=k;f->alignment=memberAlign;f->ro=q&1;f->vol=!!(q&2);
    f->atomic=q&Q_ATOMIC;
    if(f->atomic){
     int item=k;while(ty[item].k==ARR)item=ty[item].base;
     int required=atomicAlignment(item);
     if(f->alignment<required)f->alignment=required;
    }
    int bit=take(":");if(bit&&f->atomic)fail("atomic bit field");
    if(bit){
     if(k==VOID||real(k)||ty[k].k>=PTR)fail("integer bit-field type required");
     int limit=k==BOOL?1:widths[k]?widths[k]:ty[k].size*8;
     int old=count;
     W width=ice();
     if(width>(W)limit)fail("bit-field width outside type range");
     f->width=(int)width;count=old;
     if(!f->width&&s)fail("zero-width bit-field must be unnamed");
    }
    abi->placeField(r,f,un,bit,&run,limit);
    if(s){
     for(Field*prev=r->fields;prev;prev=prev->next)
      if(EQ(prev->s,s))fail("duplicate member");
     *last=f;last=&f->next;
    }
   }while(take(","));need(";");
  }
  if(!r->fields)fail("record requires a named member");
  r->size=align(r->size,r->al);ty[t]=layout;
 }
 return t;
}
static int declarator(int,char**,int*);
static int specBody(void);
static int spec(void){enterSyntax();int r=specBody();syntaxDepth--;return r;}
static int specBody(void){
 specQual=0;
 while(take("const")||take("volatile")){}
 if(take("_Atomic")){
  need("(");int q=0,t=qualifiedSpec(&q);char*id=0;
  if(!t)fail("expected atomic type name");
  t=arrays(declarator(t,&id,&q));need(")");
  if(id||q)fail("unqualified type name required in _Atomic");
  checkAtomic(t,Q_ATOMIC);specQual=Q_ATOMIC;return t;
 }
 if(take("struct")){int r=record(0,0);specQual=0;return r;}
 if(take("union")){int r=record(1,0);specQual=0;return r;}
 if(take("enum"))return record(0,1);
 if(take("void"))return VOID;
 if(take("__wcc_nulltype"))return NULLTYPE;
 if(take("bool")||take("_Bool"))return BOOL;
 int domain=take("_Complex")?1:take("_Imaginary")?2:0;
 if(domain||take("float")){
  int b=F32;
  if(domain){
   if(take("long")){need("double");b=LD;}
   else if(take("double"))b=take("long")?LD:F64;
   else need("float");
  }else domain=take("_Complex")?1:take("_Imaginary")?2:0;
  return domain==2?imType(b):domain?cxType(b):b;
 }
 if(take("double")){
  domain=take("_Complex")?1:take("_Imaginary")?2:0;
  int b=take("long")?LD:F64;
  if(!domain)domain=take("_Complex")?1:take("_Imaginary")?2:0;
  return domain==2?imType(b):domain?cxType(b):b;
 }
 int keep=take("typeof");
 if(keep||take("typeof_unqual")){
  need("(");int old=count,seq=commas,q=0,t=qualifiedSpec(&q);
  if(t){char*id=0;t=arrays(declarator(t,&id,&q));if(id)fail("identifier in typeof type");}
  else{
   skipped++;typeOnly++;Expr e=expr(1);typeOnly--;skipped--;
   if(e.field)fail("typeof on bit-field");
   t=e.t;q=(e.ro==1)|2*e.vol|(e.a?(pointeeQual[ir[e.a].t]&(Q_ATOMIC|4)):0);
  }
  if(!variablyModified(t))count=old;
  commas=seq;specQual=keep?q:0;need(")");return t;
 }
 int u=0,sg=0,sh=0,l=0,ch=0,in=0;
 for(;;){
  if(take("signed"))sg++;
  else if(take("unsigned"))u++;
  else if(take("long"))l++;
  else if(take("short"))sh++;
  else if(take("int"))in++;
  else if(take("char"))ch++;
  else if((u||sg||sh||l||ch||in)&&atomicQualifier())specQual|=Q_ATOMIC;
  else if((u||sg||sh||l||ch||in)&&take("const"))specQual|=1;
  else if((u||sg||sh||l||ch||in)&&take("volatile"))specQual|=2;
  else break;
 }
 if(sg+u>1||in>1||l>2||sh>1||ch>1||(sh&&l)||(ch&&(in||l||sh)))fail("invalid type combination");
 if(!in&&!ch&&!sh&&!l&&take("__int128")){
  if(take("unsigned"))u++;else if(take("signed"))sg++;
  if(u+sg>1)fail("invalid __int128 sign");
  return wideKind(u);
 }
 if(!in&&!ch&&!sh&&!l&&take("_BitInt")){
  need("(");W n=ice();need(")");if(n>64)fail("_BitInt width");
  if(take("unsigned"))u++;
  else if(take("signed"))sg++;
  if(sg+u>1)fail("invalid _BitInt sign");
  return bitType(n,u);
 }
 if(l==1&&!in&&!u&&!sg){
  if(take("_Imaginary")){need("double");return imType(LD);}
  if(take("_Complex")){need("double");return cxType(LD);}
  if(take("double"))return take("_Complex")?cxType(LD):take("_Imaginary")?imType(LD):LD;
 }
 if(ch)return u?UC:sg?SC:CHAR;
 if(in||u||sg||l||sh)return (sh?SHORT:l==2?I64:l?LONG:INT)+u;
 Var*v=lookup(peek());if(v&&v->isType){name();specQual=v->ro|2*v->vol|v->restricted|v->atomic;return v->t;}
 return 0;
}
static int fnptr(Fn*f){
 for(int i=NULLTYPE+1;i<nt;i++)if(signatures[i]){
  Fn*a=signatures[i];if(a->n!=f->n||a->t!=f->t||a->varargs!=f->varargs)continue;
  int j=0;while(j<f->n&&a->params[j]==f->params[j])j++;
  if(j==f->n)return i;
 }
 int t=ptr(type(REC,0,0));Fn*copyFn=mem(sizeof *f);*copyFn=*f;
 signatures[t]=functionTypes[ty[t].base]=copyFn;functionPointer[t]=1;return t;
}
static int mergeSignature(int a,int b,int build){
 Fn*x=functionTypes[a],*y=functionTypes[b];
 if(!x||!y||x->n!=y->n||x->varargs!=y->varargs||!compatible(x->t,y->t))return 0;
 for(int i=0;i<x->n;i++)if(!compatible(x->params[i],y->params[i]))return 0;
 if(!build)return 1;
 Fn z=*x;z.t=composite(x->t,y->t);z.params=mem((x->n+1)*sizeof(int));
 for(int i=0;i<x->n;i++)z.params[i]=composite(x->params[i],y->params[i]);
 return ty[fnptr(&z)].base;
}
#include "nested.h"
#include "format_check.h"
#include "aggregate_abi.h"
#include "atomic_ops.h"
static Expr wideModify(Expr x,int op,Expr y,int post){
 int atomic=atomicAddress(x.a);
 if(atomic&&wideType(y.t)){
  int tmp=temporaryRecord(y.t);copyRecord(y.t,tmp,y);y=obj(tmp,TEMPORARY);
 }else if(atomic)y=val(value(y));
 int a=temporaryRecord(x.t);copyRecord(x.t,a,x);
 Expr old=obj(a,TEMPORARY);
 Label*again=0;if(atomic){again=label();here(again);}
 Expr next=wideConvert(x.t,wideBinary(op,old,y));
 if(atomic)branch(JZ,blockAtomic(x.t,x.a,a,next.a,1),again);
 else copyRecord(x.t,x.a,next);
 return post?old:next;
}
static Expr update(Expr x,int delta,int post){
 if(!x.a)fail("modifiable object expected");
 if(x.ro)fail("const assignment");
 if(wideType(x.t))return wideModify(x,'+',val(num(delta)),post);
 if(atomicAddress(x.a))return val(atomicModify(x.a,'+',num(delta),post));
 int raw=x.field?load(x.a):0;
 int old=readExpr(x,raw);
 int next=bin('+',promoteField(x,old),num(delta));
 int r=x.field?fieldWrite(x,next,raw):store(x.a,next);
 return val(post?old:r);
}
typedef struct DataFix{int at,globalOffset;W delta;char*func;struct DataFix*next;}DataFix;
static DataFix*addresses;
static void clearFixups(int at,int bytes){
 DataFix**link=&addresses;
 while(*link){
  DataFix*m=*link;
  if(m->at>=at&&m->at-at<bytes)*link=m->next;
  else link=&m->next;
 }
}
static void staticPointer(int at,int r){
 DataFix*m=mem(sizeof *m);m->next=addresses;addresses=m;m->at=at;
 int base=addressBase(r,&m->delta);
 if(!base)fail("static address");
 if(ir[base].op==GLOBAL)m->globalOffset=(int)ir[base].v;
 else m->func=ir[base].s;
}
// A single string, optionally enclosed in braces, initializes the
// entire character array. Preserve ordinary lists of pointers/arrays.
static int bracedString(int t){
 int elem=ty[t].base;
 if(!(elem==CHAR||elem==SC||elem==UC||elem==US||elem==UINT))return 0;
 char*saved=p;int old=utfString;
 if(take("{")){
  char*inside=p;
  if(openString()){p=inside;utfString=old;return 1;}
 }
 p=saved;utfString=old;return 0;
}
static int inferredArray(int t){
  if(ty[t].k==ARR&&!ty[t].size){
   char*q=p;int n=0,old=count,prevData=used;
   int wrapped=bracedString(t);
   if(openString()){int at=stringlit();n=(used-at)/ty[stringType()].size;
    if(wrapped){take(",");need("}");}
   }
   else{
    need("{");int index=0;
    while(!take("}")){
     if(take("[")){index=integer();if(index<0||index>=DATA_LIMIT)fail("array index");need("]");need("=");}
     if(*space(p)=='{'){
      need("{");int nesting=1;
      while(nesting){
       if(!*p)fail("initializer");
       if(*p=='"'||*p==39){int c=*p++;while(*p!=c)escape();p++;continue;}
       if(*p=='{')nesting++;
       if(*p=='}')nesting--;
       p++;
      }
     }else expr(2);
     if(++index>n)n=index;
     if(!take(",")){need("}");break;}
    }
   }
   p=q;count=old;rewindData(prevData);if(!n)fail("empty inferred array");t=type(ARR,ty[t].base,n);
  }
 return t;
}
static void init(int,int,int,int);
static Expr unary(void);
#include "bits.h"
typedef struct InlineState{Fn*f;int ordinary,requested,body,bad,index;struct InlineState*next;}InlineState;
static InlineState*states,*activeInline;
static void finishInline(void){
 for(InlineState*u=states;u;u=u->next){
  if(u->requested&&!u->body)fail("missing inline definition");
  if(!u->body)continue;
  if(u->ordinary){
   for(int j=0;j<u->index;j++)if(EQ(funcs[j].s,u->f->link))fail("duplicate external definition");
   continue;
  }
  if(u->bad)fail("invalid static reference in inline definition");
  funcs[u->index].s=internal(u->f->s);
 }
 states=0;
}
static Expr primary(void){
 if(!strncmp(space(p),"__wcc_at_",9))return atomicBuiltin(name()+9);
 // Preserve the bit pattern of floating constants, including signaling NaNs.
 int restore=take("__tge_restore_context");
 if(restore||take("__tge_save_context")){
  Var*state=lookup("__tge_jump_state");
  if(!state||!state->isType||!depth)fail("nonlocal jump requires setjmp.h and function scope");
  need("(");int env=implicit(assign(),ptr(state->t));
  if(restore){
   need(",");int result=implicit(assign(),INT);need(")");
   return val(emit(RESTORE_CONTEXT,VOID,env,result,0));
  }
  need(")");return val(emit(SAVE_CONTEXT,INT,env,0,0));
 }
 if(take("__tge_imaginary_unit"))return imMake(F32,cast(num(1),F32));
 int cb=take("__tge_cxf")?F32:take("__tge_cxd")?F64:take("__tge_cxl")?LD:0;
 if(cb){
  need("(");int a=assign();need(",");int b=assign();need(")");
  return cxMake(cb,a,b);
 }
 if(take("__tge_real")){need("(");Expr z=expr(2);need(")");return val(cxPart(z,0));}
 if(take("__tge_imag")){need("(");Expr z=expr(2);need(")");return val(cxPart(z,1));}
 if(take("__wcc_inf_f"))return val(cn(F32,infinity(F32)));
 if(take("__wcc_qnan_f"))return val(cn(F32,quietNan(F32)));
 if(take("__wcc_snan_FLT"))return val(cn(F32,infinity(F32)|1));
 if(take("__wcc_snan_DBL"))return val(cn(F64,infinity(F64)|1));
 if(take("__wcc_snan_LDBL"))return val(cn(LD,infinity(LD)|1));
 if(take("__wcc_offsetof")){
  need("(");int t=spec(),off=0;need(",");
  do{
   char*s=name();Field*f=ty[t].fields;
   while(f&&!EQ(f->s,s))f=f->next;
   if(!f)fail("offsetof requires a member");
   if(f->width)fail("offsetof on bit-field");
   off+=f->off;t=f->t;
   while(take("[")){
    int j=integer();need("]");
    if(ty[t].k!=ARR||j<0||j>=ty[t].size/ty[ty[t].base].size)fail("offsetof index");
    t=ty[t].base;off+=j*ty[t].size;
   }
  }while(take("."));
  need(")");return val(cn(model->sizeType,off));
 }
 if(take("__wcc_ckd_add"))return val(checked('+'));
 if(take("__wcc_ckd_sub"))return val(checked('-'));
 if(take("__wcc_ckd_mul"))return val(checked('*'));
 if(!strncmp(space(p),"__wcc_bit_",10))return val(bits(name()+10));
 if(take("_Generic")){
  need("(");int save=count,seq=commas;skipped++;typeOnly++;Expr control=expr(2);typeOnly--;
  int t=recordType(control.t)?control.t:ir[value(control)].t;count=save;
  char*match=0,*fallback=0;int*seen=mem(512*sizeof(int)),*seenQual=mem(512*sizeof(int)),number=0;
  do{
   need(",");int def=take("default"),k=0,qual=0;
   if(!def){k=qualifiedSpec(&qual);char*dummy=0;k=arrays(declarator(k,&dummy,&qual));if(dummy)fail("identifier in generic type");}
   need(":");
   if(!def){
    if(!k||!ty[k].size||variablyModified(k))fail("generic association type");
    for(int j=0;j<number;j++)if(qual==seenQual[j]&&compatible(k,seen[j]))fail("duplicate generic association");
    if(number>=512)fail("generic association limit");
    seenQual[number]=qual;seen[number++]=k;
   }
   if(def){if(fallback)fail("duplicate default");fallback=p;}
   else if(!qual&&compatible(k,t)){if(match)fail("generic ambiguity");match=p;}
   expr(2);count=save;
  }while(*space(p)==',');
  skipped--;commas=seq;need(")");char*after=p;p=match?match:fallback;if(!p)fail("no generic selection");
  Expr e=expr(2);p=after;return e;
 }
 if(take("__wcc_start")){
  if(!variadic)fail("va_start outside variadic function");
  need("(");Expr x=expr(2);need(")");
  return val(store(x.a,emit(VA_START,ptr(CHAR),0,0,namedArgs)));
 }
 if(take("__wcc_arg")){
  need("(");Expr x=expr(2);need(",");int q=0,t=qualifiedSpec(&q);char*dummy=0;
  if(!t)fail("va_arg type");
  t=declarator(t,&dummy,&q);if(dummy||t==VOID)fail("va_arg type");need(")");
  int old=value(x);store(x.a,bin('+',old,num(abi->slotBytes)));return variadicValue(t,old);
 }
 if(take("(")){Expr x=expr(1);need(")");return x;}
 if(take("__func__")){
  if(!depth||!nf)fail("__func__ outside function");
  char*s=currentFunction;if(*s=='$')s+=6;
  int n=strlen(s)+1,at=reserve(n);memcpy(data+at,s,n);
  return obj(global(type(ARR,CHAR,n),at),1);
 }
 if(take("true"))return val(cn(BOOL,1));
 if(take("false"))return val(cn(BOOL,0));
 if(take("nullptr"))return val(cn(NULLTYPE,0));
 if(take("u8'"))return characterConstant(UC,1);
 if(take("u'"))return characterConstant(US,0);
 if(take("L'"))return characterConstant(model->wideType,0);
 if(take("U'"))return characterConstant(UINT,0);
 if(take("'")){int c=escape();if(*p++!=39)fail("character");return val(num(c));}
 if(openString()){int at=stringlit();int width=ty[stringType()].size;int r=global(type(ARR,stringType(),(used-at)/width),at);ir[r].literal=width;return obj(r,0);}
 if(digit(*p)||*p=='.'){
  int r=number();if(real(ir[r].t))ir[r].b=FP_LITERAL;
  return val(r);
 }
 char*s=name();if(ppMode)return val(cn(I64,0));Var*v=lookup(s);
 if(!v){
  Fn*f=function(s);if(!f)fail(s);
  if(f->attrs&DEPRECATED)warning("deprecated function",s);
  if(activeInline&&f->link[0]==36)activeInline->bad=1;
  if(take("("))return call(f->link,f,0);
  int r=emit(FADDR,fnptr(f),0,0,0);ir[r].s=f->link;return functionExpr(r);
 }
 if(activeInline&&!v->level&&v->internalLink)activeInline->bad=1;
 v->mentioned=1;
 if(v->attrs&DEPRECATED)warning("deprecated identifier",s);
 if(!v->t)fail("inferred object used in its own initializer");
 if(v->isType)fail(s);
 if(v->isConst){
  Expr e=val(cn(v->t,v->value));
  if(v->initDone){e.a=v->isGlobal?global(v->t,v->addr):v->addr;e.ro=1;}
  return e;
 }
 int imported=v->isGlobal&&!v->internalLink&&!v->noLinkage&&dllMode(v->s)==1;
 if(imported&&staticEval&&!typeOnly)fail("imported data address is not a link-time constant");
 if(!imported&&!typeOnly&&v->isGlobal&&v->addr<0)late[-v->addr]->referenced=1;
 if(!imported&&!typeOnly&&v->isGlobal)for(Storage*m=storage;m;m=m->next)if(m->at==v->addr)m->referenced=1;
 int addr=imported?emit(FADDR,ptr(v->t),0,0,0):v->tls?emit(TLSADDR,ptr(v->t),0,0,v->addr):v->isGlobal?global(v->t,v->addr):v->addr;
 if(imported){
  char*q=mem(strlen(v->s)+3);q[0]='@';q[1]='D';memcpy(q+2,v->s,strlen(v->s));ir[addr].s=q;
 }
 if(staticEval&&v->staticValue)markImage(addr,v->addr,ty[v->t].size);
 if(v->imageAt)markImage(addr,v->imageAt-1,ty[v->t].size);
 if(v->atomic)addr=cast(addr,ptrq(v->t,Q_ATOMIC|v->ro|2*v->vol));
 Expr result=obj(addr,v->ro);
 if(v->restricted)result.a=cast(result.a,ptrq(v->t,v->restricted));
 result.vol=v->vol;return result;
}
static int offset(int a,int t,int bytes){
 return cast(bin('+',cast(a,model->differenceType),cn(model->differenceType,bytes)),ptr(t));
}
static Expr unaryBody(void);
static Expr unary(void){
 enterSyntax();Expr result=unaryBody();syntaxDepth--;return result;
}
static Expr unaryBody(void){
 Expr x;
 int sz=take("sizeof");
 if(sz||take("alignof")||take("_Alignof")){
  int old=count,t=0,seq=commas,before=used;char*q=p;
  int ql=0;if(take("(")&&(t=qualifiedSpec(&ql))){char*dummy=0;t=arrays(declarator(t,&dummy,&ql));if(dummy)fail("identifier in type name");need(")");
   if(sz&&*space(p)=='{'){
    count=old;commas=seq;rewindData(before);p=q;
    skipped++;typeOnly++;Expr e=unary();typeOnly--;skipped--;
    if(e.field)fail("sizeof bit-field");
    t=e.t;
   }
  }
  else{if(!sz)fail("alignof requires type name");p=q;skipped++;typeOnly++;Expr e=unary();typeOnly--;skipped--;if(e.designator)fail("sizeof applied to function");if(e.field)fail("sizeof or alignof on bit-field");t=e.t;}
  commas=seq;
  if(sz&&stride[t])return val(cast(stride[t],model->sizeType));
  count=old;rewindData(before);if(!ty[t].size&&!stride[t])fail("incomplete type");
  return val(cn(model->sizeType,sz?ty[t].size:(ql&Q_ATOMIC)?atomicAlignment(t):ty[t].al));
 }
 char*q=p;
 if(take("(")){
  int stat=0,ce=0,reg=0,tl=0;
  for(;;){
   if(take("static"))stat++;
   else if(take("constexpr"))ce++;
   else if(take("register"))reg++;
   else if(tlsKeyword())tl++;
   else break;
  }
  if(stat>1||ce>1||reg>1||tl>1)fail("duplicate compound literal specifier");
  int qual=0;int t=qualifiedSpec(&qual);if(t){
   char*dummy=0;t=arrays(declarator(t,&dummy,&qual));if(dummy)fail("identifier in cast type");need(")");
   if(*space(p)=='{'){
    if(ce&&((qual&(2|4|Q_ATOMIC))||variablyModified(t)))fail("invalid constexpr literal");
    if(ty[t].k==ARR&&variablyModified(t))fail("variable compound literal");
    if((qual&Q_ATOMIC)&&recordType(t))locals=align(locals,atomicAlignment(t));
    if((reg&&(stat||!depth))||(tl&&(ce||(!stat&&depth))))fail("compound literal storage");
    t=inferredArray(t);
    int a;
    if(stat||!depth||ce||tl){
     if(tl&&target)target->reserveTLS();
     used=align(used,ty[t].al);int at=reserve(ty[t].size);
     if(ce){verifyConstType(t);constInit++;}
     init(t,0,at,0);
     if(ce)constInit--;
     if(tl){if(target)target->registerTLS(at,ty[t].size);a=emit(TLSADDR,ptr(t),0,0,at);}
     else if(ce&&depth&&!stat){a=local(t);emit(COPY,VOID,a,global(t,at),ty[t].size);}
     else a=global(t,at);
     if(ce)markImage(a,at,ty[t].size);
    }else{a=local(t);init(t,a,0,0);}
    if(qual&Q_ATOMIC)a=cast(a,ptrq(t,Q_ATOMIC));
    x=obj(a,ce||(qual&1));x.vol=!!(qual&2);goto suffix;
   }
   if(stat||ce||tl||reg)fail("storage class in cast");
   Expr operand=unary();
   if(t==VOID&&!skipped)commas++;
   if(t==VOID){
    if(!recordType(operand.t))value(operand);
    return val(emit(K,VOID,0,0,0));
   }
   if(ty[t].k==ARR)fail("cast to array type");
   if(wideType(t)||wideType(operand.t)){
    if(pointer(t)&&wideType(operand.t))return val(cast(value(wideConvert(U64,operand)),t));
    if(wideType(t)&&pointer(operand.t))operand=val(cast(value(operand),U64));
    return wideConvert(t,operand);
   }
   if(cxBase[t]||cxBase[operand.t])return cxConvert(t,operand);
   int r=value(operand);
   if(integral(t)&&ir[r].op==K&&real(ir[r].t)&&ir[r].b==FP_LITERAL)ir[r].b=FP_CAST_OPERAND;
   if(real(t)&&ir[r].op==K&&real(ir[r].t))ir[r].b=0;
   if((pointer(t)&&real(ir[r].t))||(real(t)&&pointer(ir[r].t)))fail("invalid pointer cast");
   return val(cast(r,t));
  }
  p=q;
 }
 if(take("++"))return update(unary(),1,0);
 if(take("--"))return update(unary(),-1,0);
 if(take("&")){Expr x=unary();if(x.ro==TEMPORARY)fail("address of temporary");if(x.field)fail("address of bit-field");if(x.designator)return val(x.r);if(!x.a)fail("address required");return val(cast(x.a,ptrq(x.t,x.ro|2*x.vol|(pointeeQual[ir[x.a].t]&(Q_ATOMIC|4)))));}
 if(take("*")){int r=value(unary());if(signatures[ir[r].t])return functionExpr(r);if(ty[ir[r].t].k!=PTR)fail("pointer required");Expr d=obj(r,pointeeQual[ir[r].t]&1);d.vol=!!(pointeeQual[ir[r].t]&2);return d;}
 if(take("!"))return val(bin(EE,cxTruth(unary()),num(0)));
 if(take("~")){Expr u=unary();if(wideType(u.t))return wideBinary('^',u,val(num(-1)));int r=promoted(u);int t=ir[r].t;
  return val(bin('^',r,widths[t]?cn(t,~0ULL):num(-1)));}
 if(take("+")){Expr u=unary();if(wideType(u.t)||cxBase[u.t]){u=atomicSnapshot(u);u.ro=TEMPORARY;return u;}int r=promoted(u);if(real(ir[r].t)&&ir[r].op==K)ir[r].b=0;if(!integral(ir[r].t)&&!real(ir[r].t))fail("unary plus");return val(cast(r,promote(ir[r].t)));}
 if(take("-")){
  Expr u=unary();
  if(wideType(u.t))return wideBinary('-',val(num(0)),u);
  if(cxBase[u.t])u=atomicSnapshot(u);
  if(imaginaryType[u.t])return imMake(cxBase[u.t],cxNeg(cxPart(u,1)));
  if(cxBase[u.t])return cxMake(cxBase[u.t],cxNeg(cxPart(u,0)),cxNeg(cxPart(u,1)));
  int r=promoted(u),t=ir[r].t;
  if(real(t)){
   if(ir[r].op==K)return val(cn(t,ir[r].v^signbitof(t)));
   return val(emit(NEG,t,r,0,0));
  }
  return val(bin('-',widths[t]?cn(t,0):num(0),r));
 }
 x=primary();
suffix:
 for(;;){
  if(take("(")){int r=value(x);x=call("indirect",signatures[ir[r].t],r);continue;}
  if(take("[")){Expr idx=expr(1);int r=value(wideType(idx.t)?wideConvert(I64,idx):idx);need("]");int a=bin('+',value(x),r);
   if(ty[ir[a].t].k!=PTR)fail("subscript");
   int qual=pointeeQual[ir[a].t];
   Expr element=obj(a,qual&1);element.vol=ty[x.t].k==ARR?x.vol:!!(qual&2);x=element;continue;}
  int arrow=take("->");
  if(arrow||take(".")){
   int a=arrow?value(x):x.a;char*s=name();
   if(pointeeQual[ir[a].t]&Q_ATOMIC)fail("member of atomic object");
   Field*f=ty[ty[ir[a].t].base].fields;
   // Isolated editor worker only. The expression preceding . or ->
   // has already undergone normal lookup, conversions and type checking.
   if(editorMembers&&EQ(s,"__tge_editor_member_probe")){
    for(;f;f=f->next)if(f->s)printf("TGE_FIELD %s\n",f->s);
    exit(0);
   }
   while(f&&!EQ(f->s,s))f=f->next;
   if(!f)fail("unknown member");
   Expr m=member(a,f,arrow?(pointeeQual[ir[a].t]&1):x.ro);if(!arrow&&x.ro==TEMPORARY&&!f->ro)m.ro=TEMPORARY;m.vol|=arrow?!!(pointeeQual[ir[a].t]&2):x.vol;x=m;continue;
  }
  if(take("++"))return update(x,1,1);
  if(take("--"))return update(x,-1,1);
  return x;
 }
}
typedef struct{char*s;int op,prec;}Operator;
static Operator operators[]={
 {"<<=",SHL,2},{">>=",SHR,2},{"==",EE,9},{"!=",NE,9},{"<=",LE,10},{">=",GE,10},
 {"<<",SHL,11},{">>",SHR,11},{"&&",LAND,5},{"||",LOR,4},
 {"+=",'+',2},{"-=",'-',2},{"*=",'*',2},{"/=",'/',2},{"%=",'%',2},
 {"&=",'&',2},{"^=",'^',2},{"|=",'|',2},{"=",'=',2},{",",',',1},{"?",'?',3},
 {"|",'|',6},{"^",'^',7},{"&",'&',8},{"<",'<',10},{">",'>',10},
 {"+",'+',12},{"-",'-',12},{"*",'*',13},{"/",'/',13},{"%",'%',13},{0,0,0}
};
static Expr exprBody(int min);
static Expr expr(int min){
 enterSyntax();Expr result=exprBody(min);syntaxDepth--;return result;
}
static Expr exprBody(int min){
 Expr x=unary();
 for(;;){
  p=space(p);Operator*o=operators;
  while(o->s&&strncmp(p,o->s,strlen(o->s)))o++;
  if(o->prec<min)return x;
  p+=strlen(o->s);int op=o->op;
  if(op==','){
   if(!skipped)commas++;
   if(atomicAddress(x.a)&&recordType(x.t))atomicSnapshot(x);
   if(x.a&&(x.vol||atomicAddress(x.a))&&!recordType(x.t))value(x);
   x=expr(2);
   // Keep aggregate storage for member access, but never yield an lvalue.
   if(recordType(x.t))x.ro=TEMPORARY;
   else{
    x=val(value(x)); // array decay and lvalue conversion, no promotion
    // A function has decayed to a pointer, so &(0,f) is invalid.
    if(ir[x.r].op==FADDR)x.ro=TEMPORARY;
   }
   continue;
  }
  if(o->prec==2){
   if(x.ro||!x.a)fail("modifiable object expected");
   if(wideType(x.t)){
    int destination=x.a;Expr rhs=expr(2);
    if(op!='=')x=wideModify(x,op,rhs,0);
    else{
     rhs=wideConvert(x.t,rhs);
     int tmp=temporaryRecord(x.t);copyRecord(x.t,tmp,rhs);
     x=obj(tmp,TEMPORARY);copyRecord(x.t,destination,x);
    }
    continue;
   }
   if(cxBase[x.t]){
    Expr rhs=expr(2);
    if(op!='='&&atomicAddress(x.a)){x=atomicComplexModify(x,op,rhs);continue;}
    if(op!='=')rhs=cxBinary(op,x,rhs);
    rhs=cxConvert(x.t,rhs);copyRecord(x.t,x.a,rhs);
    if(atomicAddress(x.a))x=rhs;
    x.ro=TEMPORARY;continue;
   }
   if(ty[x.t].k==REC&&op=='='){
    Expr source=atomicSnapshot(expr(2));copyRecord(x.t,x.a,source);
    if(atomicAddress(x.a))x=source;
    x.ro=TEMPORARY;continue;
   }
   Expr rhs=expr(2);
   if(wideType(rhs.t)){
    if(atomicAddress(x.a)&&op!='=')fail("atomic scalar with wide compound operand");
    if(op!='=')rhs=wideBinary(op,x,rhs);
    if(wideType(rhs.t))rhs=wideConvert(x.t,rhs);
    op='=';
   }
   if(cxBase[rhs.t]){
    if(op!='=')rhs=cxBinary(op,x,rhs);
    if(cxBase[rhs.t])rhs=cxConvert(x.t,rhs);
    op='=';
   }
   int r=op=='='?value(rhs):promoted(rhs);
   if(op!='='&&atomicAddress(x.a)){x=val(atomicModify(x.a,op,r,0));continue;}
   int raw=0;
   if(op!='='){
    if(x.field)raw=load(x.a);
    r=bin(op,promoteField(x,readExpr(x,raw)),r);
   }
   x=val(x.field?fieldWrite(x,r,raw):store(x.a,r));continue;
  }
  int a=(wideType(x.t)||cxBase[x.t])?((op==LAND||op==LOR||op=='?')?cxTruth(x):0):promoted(x);
  if(op==LAND||op==LOR){
   int b=truth(a);
   if(ir[b].op==K){
    int old=count,skip=!!ir[b].v==(op==LOR);
    if(skip)skipped++;
    int y=cxTruth(expr(o->prec+1));
    if(skip){skipped--;count=old;y=b;}x=val(y);
   }else{
    Label*done=label(),*skip=label();
    branch(JZ,op==LAND?b:bin(EE,b,num(0)),skip);
    int l=edge(cxTruth(expr(o->prec+1)));jump(done);here(skip);
    int r=edge(b);here(done);x=val(join(l,r));
   }
   continue;
  }
  if(op=='?'){
   int b=truth(a);
   if(ir[b].op==K){
    int old=count,yes=!!ir[b].v;
    if(!yes)skipped++;
    Expr left=expr(1);need(":");
    if(!yes)skipped--;
    if(left.t==VOID){
     if(!yes)count=old;
     int cut=count;if(yes)skipped++;
     Expr right=expr(3);if(right.t!=VOID)fail("conditional void mismatch");
     if(yes){skipped--;count=cut;}
     x=val(emit(K,VOID,0,0,0));continue;
    }
    int ltype=left.t;
    int r=recordType(ltype)?0:promoted(left),nullA=r&&isNull(r);
    if(r)ltype=ir[r].t;
    if(!yes)count=old;
    int cut=count;if(yes)skipped++;
    Expr right=expr(3);
    int y=recordType(right.t)?0:promoted(right),rtype=y?ir[y].t:right.t;
    if(yes)skipped--;
    if(wideType(ltype)||wideType(rtype)){
     int dest=wideCommon(ltype,rtype);
     if(yes)count=cut;
     Expr chosen=yes?left:right;
     if(yes?r:y)chosen=val(yes?r:y);
     x=wideConvert(dest,chosen);x.ro=TEMPORARY;continue;
    }
    if(cxBase[ltype]||cxBase[rtype]){
     int dest=cxCommon(ltype,rtype);
     if(yes)count=cut;
     Expr chosen=yes?left:right;
     if(yes?r:y)chosen=val(yes?r:y);
     x=cxConvert(dest,chosen);x.ro=TEMPORARY;continue;
    }
    if(recordType(ltype)){
     checkRecord(ltype,right);
     if(yes)count=cut;
     x=obj(yes?left.a:right.a,TEMPORARY);continue;
    }
    if(!y)fail("incompatible conditional operands");
    int dest=conditionalType(ltype,rtype,nullA,isNull(y));
    if(yes)count=cut;
    x=val(cast(yes?r:y,dest));
   }else{
    Label*no=label(),*yesEnd=label(),*done=label();
    branch(JZ,b,no);Expr left=expr(1);need(":");
    if(left.t==VOID){
     jump(done);here(no);Expr right=expr(3);
     if(right.t!=VOID)fail("conditional void mismatch");
     here(done);x=val(emit(K,VOID,0,0,0));continue;
    }
    if(recordType(left.t)&&!wideType(left.t)&&!cxBase[left.t]){
     int l=edge(atomicSnapshot(left).a);jump(done);here(no);
     Expr right=expr(3);checkRecord(left.t,right);
     int m=edge(atomicSnapshot(right).a);here(done);
     x=obj(join(l,m),TEMPORARY);continue;
    }
    int r=recordType(left.t)?0:promoted(left);if(r)left=val(r);jump(yesEnd);
    here(no);Expr right=expr(3);
    if(wideType(left.t)||wideType(right.t)){
     int t=wideCommon(left.t,right.t);
     Expr b=wideType(right.t)||wideType(t)?wideConvert(t,right):val(value(right));
     int l=edge(wideType(t)?b.a:b.r);jump(done);
     here(yesEnd);Expr a=wideType(left.t)||wideType(t)?wideConvert(t,left):left;
     int m=edge(wideType(t)?a.a:a.r);here(done);
     x=wideType(t)?obj(join(l,m),TEMPORARY):val(join(l,m));continue;
    }
    if(cxBase[left.t]||cxBase[right.t]){
     int t=cxCommon(left.t,right.t);
     int l=edge(cxConvert(t,right).a);jump(done);
     here(yesEnd);int m=edge(cxConvert(t,left).a);here(done);
     x=obj(join(l,m),TEMPORARY);continue;
    }
    int y=promoted(right);int dest=conditionalType(ir[r].t,ir[y].t,isNull(r),isNull(y));
    int l=edge(cast(y,dest));jump(done);
    here(yesEnd);int m=edge(cast(r,dest));here(done);x=val(join(l,m));
   }
   continue;
  }
  Expr rhs=expr(o->prec+1);
  if(wideType(x.t)||wideType(rhs.t)){x=wideBinary(op,a?val(a):x,rhs);continue;}
  if(cxBase[x.t]||cxBase[rhs.t]){x=cxBinary(op,a?val(a):x,rhs);continue;}
  int y=promoted(rhs);checkArithmetic(op,a,y);x=val(bin(op,a,y));
 }
}
static void initLevel(int t,int a,int off,int zero,int nested);
typedef struct WriteRange{int offset,size,first,last;Field*bit;struct WriteRange*next;}WriteRange;
static WriteRange*writes;
static void init(int t,int a,int off,int zero){
 WriteRange*outer=writes;writes=0;
 int saved=staticEval;staticEval=!a&&!constInit&&!ppMode;
 initLevel(t,a,off,zero,0);writes=outer;staticEval=saved;
}
static void initBody(int,int,int,int,int);
static void initLevel(int t,int a,int off,int zero,int nested){
 enterSyntax();initBody(t,a,off,zero,nested);syntaxDepth--;
}
static void initBody(int t,int a,int off,int zero,int nested){
 int k=ty[t].k;
 if(wideType(t)||cxBase[t]){
  int first=count,seq=commas,br=!zero&&take("{");
  Expr z=zero||(br&&*space(p)=='}')?val(num(0)):expr(2);
  if(br){take(",");need("}");}
  z=wideType(t)?wideConvert(t,z):cxConvert(t,z);
  if(a)copyRecord(t,a,z);
  else{
   int at=imageOffset(z.a,ty[t].size);
   if(at<0)fail("constant initializer required");
   requireConstant(first,seq,num(0));clearFixups(off,ty[t].size);
   memcpy(data+off,data+at,ty[t].size);
  }
  return;
 }
 int wrapped=k==ARR&&!zero&&bracedString(t);
 if(k==ARR&&!zero&&openString()){
  int at=stringlit(),n=used-at;
  if(wrapped){take(",");need("}");}
  if(ty[t].base!=stringType()&&!(utfString<=1&&ty[t].base>=CHAR&&ty[t].base<=UC))fail("string array type");
  if(n>ty[t].size+ty[stringType()].size)fail("string too long");
  for(int i=0;i<ty[t].size;i++){
   int v=i<n?data[at+i]:0;
   if(a)store(offset(a,CHAR,i),num(v));else data[off+i]=v;
  }
  return;
 }
 int elide=nested&&(k==ARR||k==REC)&&*space(p)!='{';
 if(elide&&k==REC){
  char*s=peek();Var*v=lookup(s);Fn*fn=function(s);
  if((v&&v->t==t)||(fn&&fn->t==t))elide=0;
  if(*space(p)=='('){
   char*saved=p;p=space(p)+1;
   Var*alias=lookup(peek());
   if(alias&&alias->isType&&alias->t==t)elide=0;
   p=saved;
  }
 }
 if(k==REC&&!zero&&!elide&&*space(p)!='{'){
  int start=count,seq=commas;
  Expr source=expr(2);
  if(a){copyRecord(t,a,source);return;}
  checkRecord(t,source);
  int from=imageOffset(source.a,ty[t].size);
  if(from<0)fail("constant record initializer required");
  requireConstant(start,seq,num(0));
  clearFixups(off,ty[t].size);
  memcpy(data+off,data+from,ty[t].size);return;
 }
 if(k==ARR||k==REC){
  if(!a){
   clearFixups(off,ty[t].size);
   for(int j=0;j<ty[t].size;j++)data[off+j]=0;
  }
  if(a){
   // Zero-fill omitted elements before evaluating explicit initializers.
   int i=0;
   for(;i+8<=ty[t].size;i+=8)store(offset(a,U64,i),num(0));
   for(;i<ty[t].size;i++)store(offset(a,UC,i),num(0));
  }
  if(zero)return;
  if(!elide)need("{");
  // A fully overridden automatic initializer need not be evaluated.

  Field*f=ty[t].fields;int i=0;
  while(elide||!take("}")){
   int b,delta,designated=0;Field*bf=0;
   if(k==ARR){
    if(take("[")){i=integer();need("]");designated=1;}
    b=ty[t].base;
    if(i<0||i>=ty[t].size/ty[b].size)fail("array initializer index");
    delta=i++*ty[b].size;
   }else{
    if(take(".")){
     char*s=name();designated=1;f=ty[t].fields;
     while(f&&!EQ(f->s,s))f=f->next;
    }
    if(!f)fail("field initializer");
    if(f->width)bf=f;
    b=f->t;delta=f->off;f=unions[t]?0:f->next;
   }
   typedef struct Cursor{int base,delta,index;Field*next;struct Cursor*parent;}Cursor;
   Cursor*path=0;
   if(designated){
    while(!bf){
     if(take(".")){
      char*s=name();Field*m=ty[b].fields;
      while(m&&!EQ(m->s,s))m=m->next;
      if(!m)fail("unknown designated member");
      Cursor*c=mem(sizeof *c);*c=(Cursor){b,delta,0,unions[b]?0:m->next,path};path=c;
      delta+=m->off;b=m->t;if(m->width)bf=m;
     }else if(take("[")){
      int j=integer();need("]");
      if(ty[b].k!=ARR||j<0||j>=ty[b].size/ty[ty[b].base].size)fail("array designator");
      Cursor*c=mem(sizeof *c);*c=(Cursor){b,delta,j+1,0,path};path=c;
      b=ty[b].base;delta+=j*ty[b].size;
     }else break;
    }
    need("=");
   }
   for(;;){
   int firstNode=count+1;WriteRange*prior=writes;
   if(bf){
    int first=count,seq=commas;
    int br=take("{");int r=br&&*space(p)=='}'?num(0):assign();
    if(br){take(",");need("}");}
    if(a){Expr dst={0,offset(a,unitType(bf),delta),bf->t,0,bf,0,0};fieldWrite(dst,r,0);}
    else{requireConstant(first,seq,r);staticField(bf,off+delta,r);}
   }else initLevel(b,a?offset(a,b,delta):0,off+delta,0,1);
   if(a){
    int size=ty[b].size;
    if(designated)for(WriteRange*w=prior;w;w=w->next){
     if(w->offset<off+delta||w->offset+w->size>off+delta+size)continue;
     if(bf&&bf!=w->bit)continue;
     for(int j=w->first;j<=w->last;j++)ir[j]=(Node){.op=K,.t=INT};
    }
    WriteRange*w=mem(sizeof *w);
    *w=(WriteRange){off+delta,size,firstNode,count,bf,writes};writes=w;
   }
   while(path){
    int parent=path->base;
    if(ty[parent].k==ARR?path->index<ty[parent].size/ty[ty[parent].base].size:path->next!=0)break;
    path=path->parent;
   }
   if(!path)break;
   char*save=p;
   if(!take(",")||*space(p)=='}'||*space(p)=='['||*space(p)=='.'){p=save;break;}
   bf=0;
   if(ty[path->base].k==ARR){
    b=ty[path->base].base;delta=path->delta+path->index++*ty[b].size;
   }else{
    Field*m=path->next;path->next=m->next;b=m->t;delta=path->delta+m->off;
    if(m->width)bf=m;
   }
   }
   if(elide){
    if(k==ARR?i>=ty[t].size/ty[ty[t].base].size:!f)break;
    char*mark=p;
    if(!take(",")||*space(p)=='}'||*space(p)=='['||*space(p)=='.'){p=mark;break;}
   }else if(!take(",")){need("}");break;}
  }
  return;
 }
 int start=count,seq=commas;
 int br=!zero&&take("{");
 Expr initExpr=zero||(br&&*space(p)=='}')?val(num(0)):expr(2);
 int r=value(wideType(initExpr.t)?wideConvert(t,initExpr):cxBase[initExpr.t]?cxConvert(t,initExpr):initExpr);
 if(br){take(",");need("}");}
 if(a)store(a,r);else{
  if(seq!=commas)fail("comma in static initializer");
  if(constInit)constantRange(t,r);
  clearFixups(off,ty[t].size);r=implicit(r,t);
  if(ir[r].op!=K&&ty[t].k==PTR){
   for(int i=start+1;i<=count;i++)if(ir[i].op==CALL||ir[i].op==SAVE_CONTEXT||ir[i].op==RESTORE_CONTEXT||ir[i].op==STORE||ir[i].op==LOAD)fail("nonconstant address initializer");
   staticPointer(off,r);return;
  }
  requireConstant(start,seq,r);
  for(int j=0;j<ty[t].size;j++)data[off+j]=ir[r].v>>(8*j);
 }
}
static void statement(void);
// External library definitions in TGE headers have one address per image.
// Each translation unit still parses the body and checks the signature.
typedef struct LibraryBody{char*symbol;struct LibraryBody*next;}LibraryBody;
static LibraryBody*libraryBodies;
static int firstLibraryBody(char*s){
 for(LibraryBody*b=libraryBodies;b;b=b->next)if(EQ(s,b->symbol))return 0;
 LibraryBody*b=mem(sizeof *b);b->symbol=s;b->next=libraryBodies;libraryBodies=b;
 return 1;
}
static int functionDecl(char*s,int t,int priv,int inl,int requested,int attr,int first,int libraryBody){
 char**outer=mem(128*sizeof(char*));
 parameters++;int*quals=mem(128*sizeof(int));
 int n=0,varargs=0;int*params=mem(128*sizeof(int));char**names=mem(128*sizeof(char*));
 if(!take(")")){
  do{
   if(take("...")){varargs=1;break;}
   if(n>=127)fail("parameter limit");
   take("register");int b=qualifiedSpec(&quals[n]);if(!b)fail("parameter type");
   b=declarator(b,&names[n],&quals[n]);
   if(b==VOID&&n==0&&!names[n]&&*space(p)==')')break;
   if(b==VOID)fail("void parameter");
   if(take("("))b=ptr(functionType(b));
   b=parameterArray(b,&quals[n],&outer[n]);
   params[n++]=b;
  }while(take(","));need(")");
 }
 parameters--;
 Fn*f=function(s);
 if(f){
  if(f->n!=n||!compatible(f->t,t)||f->varargs!=varargs)fail("conflicting declaration");
  for(int i=0;i<n;i++)params[i]=composite(f->params[i],params[i]);
  f->params=params;f->t=t=composite(f->t,t);
 }else{
  f=mem(sizeof *f);*f=(Fn){s,t,n,params,varargs,functions,priv?internal(s):s,0};functions=f;
 }
 f->attrs|=attr;
 if(depth&&requested)fail("block scope inline declaration");
 if(priv&&f->link[0]!='$')fail("static after external function");
 if(f->link[0]=='$')priv=1;
 InlineState*u=states;while(u&&u->f!=f)u=u->next;
 if(!u){u=mem(sizeof *u);u->f=f;u->next=states;states=u;}
 if(!depth)u->ordinary|=!inl||priv;
 u->requested|=requested&&!priv;
 if(!priv)externalUse(s,0,0,1);
 checkAggregateABI(f);
 if(*space(p)==',')return 0;
 if(take(";"))return 1;
 if(!priv&&dllMode(s)==1)fail("definition of dllimport function");
 if(!first)fail("function definition after comma");
 if(u->body++)fail("duplicate function");
 activeInline=u;

 s=f->link;
 if(EQ(s,"main")&&recordType(t))fail("main cannot return a record");
 for(int i=0;i<n;i++)if(recordType(params[i])&&!ty[params[i]].size)
  fail("incomplete aggregate parameter");
 if(depth)fail("function definition");
 funcs=growTable(funcs,nf,&funcCap,sizeof *funcs);
 abi->checkEntry(s,t,n,params,varargs);
 int hidden=!wideType(t)&&indirectRecord(t),slots=n+hidden;
 u->index=nf;funcs[nf++]=(Symbol){s,0,varargs?-slots-1:slots};
 currentFunction=s;
 if(dump)printf("%s:\n",s);
 variadic=varargs;namedArgs=slots;count=locals=0;outgoing=argumentBytes(0);labels=0;retType=t;Var*save=vars;depth++;
 returnAddress=hidden?emit(ARG,ptr(t),0,0,0):0;
 for(int i=0;i<n;i++)if(names[i]){
  Var*v=declare(names[i],params[i]);v->atomic=quals[i]&Q_ATOMIC;v->restricted=quals[i]&4;v->ro=quals[i]&1;v->vol=!!(quals[i]&2);
  receiveParameter(v,i+hidden);if(!v->vol&&!v->atomic&&ir[v->addr].op==ADDR)ir[v->addr].s="scalar";
 }
 for(int i=0;i<n;i++){
  if(outer[i]&&*space(outer[i]))parameterBound(outer[i]);
  evalBounds(params[i]);
 }
 int saveAccess=fpAccess;fpBody=1;
 need("{");while(!take("}"))statement();
 fpBody=0;fpAccess=saveAccess;
 activeInline=0;validateJumps();emit(RET,VOID,num(0),0,0);
 if(libraryBody&&!firstLibraryBody(s)){nf--;u->body=0;}
 else submitFunction(&funcs[u->index]);
 checkUnused(save);depth--;vars=save;return 1;
}
static int fpPragma(void){
 if(!take("__tge_fenv"))return 0;
 char*mode=name();
 fpAccess=EQ(mode,"DEFAULT")?fpDefault:EQ(mode,"ON");return 1;
}
static int decl(void){
 if(fpPragma())return 1;
 int attr=pendingAttrs|attributes();pendingAttrs=0;
 if(take("static_assert")||take("_Static_assert")){
  need("(");assertionValue();
  if(take(",")){need("\"");utfString=0;stringlit();}
  need(")");need(";");return 1;
 }
 int dll=0;
 int tls=0,atom=0,reg=0,res=0,noReturnSpec=0,libraryBody=take("__wcc_libfn");
 int hasAlign=0,alias=0,con=0,ro=0,vol=0,st=!depth,autoType=0,priv=0,ext=0,alignment=0,inl=0;
 for(;;){
  if(take("__declspec")){
   need("(");int mode=take("dllimport")?1:take("dllexport")?2:0;
   if(!mode||(dll&&dll!=mode))fail("unsupported or conflicting __declspec");
   dll=mode;need(")");continue;
  }
  if(take("__cdecl")||take("__stdcall"))continue;
  if(take("alignas")||take("_Alignas")){
   hasAlign=1;int a=alignmentValue();
   if(a<0||a>model->maxAlign||(a&(a-1)))fail("alignment");
   if(a>alignment)alignment=a;
  }else if(take("typedef")){if(alias)fail("duplicate typedef");alias=1;}
  else if(take("constexpr")){if(con)fail("duplicate constexpr");con=1;}
  else if(take("static")){if(priv)fail("duplicate static");st=priv=1;}
  else if(take("extern")){if(ext)fail("duplicate extern");st=ext=1;}
  else if(take("const"))ro=1;
  else if(take("volatile"))vol=1;
  else if(take("auto")){if(autoType)fail("duplicate auto");autoType=1;}
  else if(take("inline"))inl=1;
  else if(take("_Noreturn")){noReturnSpec=1;attr|=NORETURN;}
  else if(take("register")){if(reg)fail("duplicate register");reg=1;}
  else if(take("restrict"))res=4;
  else if(atomicQualifier())atom=Q_ATOMIC;
  else if(tlsKeyword()){if(tls++)fail("duplicate thread_local");}
  else break;
 }
 char *baseSpec=space(p);
 int b=spec();if(!b&&!autoType)return 0;
 ro|=specQual&1;vol|=!!(specQual&2);
 atom|=specQual&Q_ATOMIC;res|=specQual&4;
 for(;;){
  qualifiers(&ro,&vol);
  if(take("__declspec")){
   need("(");int mode=take("dllimport")?1:take("dllexport")?2:0;
   if(!mode||(dll&&dll!=mode))fail("unsupported or conflicting __declspec");
   dll=mode;need(")");continue;
  }
  if(take("__cdecl")||take("__stdcall"))continue;
  if(take("restrict"))res=4;
  else if(atomicQualifier())atom=Q_ATOMIC;
  else if(tlsKeyword()){if(tls++)fail("duplicate thread_local");}
  else if(take("alignas")||take("_Alignas")){hasAlign=1;int a=alignmentValue();if(a>alignment)alignment=a;}
  else if(take("extern")){if(ext)fail("duplicate extern");st=ext=1;}
  else if(take("static")){if(priv)fail("duplicate static");st=priv=1;}
  else if(take("constexpr")){if(con)fail("duplicate constexpr");con=1;}
  else if(take("typedef")){if(alias)fail("duplicate typedef");alias=1;}
  else if(take("inline"))inl=1;
  else if(take("_Noreturn")){noReturnSpec=1;attr|=NORETURN;}
  else if(take("register")){if(reg)fail("duplicate register");reg=1;}
  else if(take("auto")){if(autoType)fail("duplicate auto");autoType=1;}
  else break;
 }
 if((alias&&(reg||priv||ext||con||autoType||tls||hasAlign))||(reg&&(priv||ext||!depth||hasAlign))||(ext&&(con||priv))||(autoType&&b&&(!depth||priv||ext||tls||reg||con)))fail("invalid storage class combination");
 if(res&&(!pointer(b)||functionPointer[b]))fail("restrict requires an object pointer");
 checkAtomic(b,atom);
 if(tls&&(alias||reg||con||inl||(depth&&!priv&&!ext)))fail("invalid thread_local storage class");
 if(take(";")){char *after=p;p=baseSpec;
  int tagSpec=take("enum")||take("struct")||take("union");p=after;
  if(!tagSpec||!b||tls||atom||(!tags[b]&&!enumBase[b]))fail("missing object declarator");
  return 1;}
 int itemNumber=0;
 do{
  itemNumber++;
  if(!b&&((ext&&depth)||alias||(!alpha(*space(p))&&*space(p)!='(')))fail("auto needs a plain identifier");
  char*s=0;int qual=ro|vol*2|atom|res;int t=declarator(b,&s,&qual);if(!s)fail("declarator");int itemAttr=attr|attributes();
  if(dll){
   if(alias||priv||tls||con||depth)fail("invalid DLL declaration");
   declareDll(s,dll);
   if(dll==1)ext=1;
  }
  if(*space(p)=='('&&tls)fail("unsupported atomic return or thread_local function");
  if(!b&&(t||*space(p)!='='))fail("inferred object needs an initializer");
  if((qual&4)&&(!pointer(t)||functionPointer[t]))fail("restrict requires an object pointer");
  if(alias&&take("(")){t=functionType(t);}
  else if(take("(")){if(reg||autoType||con||hasAlign||(priv&&depth))fail("invalid function specifier");if(lookup(s))fail("function name conflict");if(functionDecl(s,t,priv,inl&&!ext&&!priv,inl,itemAttr,itemNumber==1,libraryBody))return 1;continue;}
  if(noReturnSpec)fail("_Noreturn requires a function");
  if(inl)fail("inline object");
  if(!alias&&(itemAttr&(NORETURN|FALLTHROUGH|UNSEQUENCED|REPRODUCIBLE)))fail("invalid object attribute");
  t=arrays(t);
  if(variablyModified(t)&&(!depth||ext||tls||con))fail("variably modified type with linkage");
  Var*v=lookup(s);
  int redecl=v&&v->level==depth;
  if(v&&!redecl&&depth&&!ext&&!alias&&!v->isType&&!skipped)
   diagnose(WARN_SHADOW,"declaration shadows outer name [-Wshadow]",s);
  if(ext&&depth&&v&&v->isGlobal&&!v->noLinkage&&!v->isType&&!alias){
   if(priv||con||take("="))fail("invalid block extern declaration");
   if(!compatible(v->t,t)||v->tls!=tls||v->atomic!=(qual&8)||v->ro!=(qual&1)||
      v->vol!=!!(qual&2)||v->restricted!=(qual&4))fail("block extern type conflict");
   int merged=composite(v->t,t);
   if(!redecl){
    Var*localName=declare(s,merged);Var*prev=localName->next;
    *localName=*v;localName->next=prev;localName->level=depth;v=localName;
   }
   v->t=merged;continue;
  }
  if(redecl){
   if(!compatible(v->t,t)||v->isType!=alias||(!alias&&(depth||!v->isGlobal||con||v->isConst)))
    fail("incompatible redeclaration");
   if(priv&&!v->internalLink)fail("static follows external declaration");
   if(v->internalLink){if(!priv&&!ext)fail("linkage conflict");priv=1;}
   if(v->tls!=tls||v->atomic!=(qual&Q_ATOMIC))fail("atomic or thread_local redeclaration mismatch");
   if(v->restricted!=(qual&4)||v->ro!=(qual&1)||v->vol!=!!(qual&2))fail("qualifier mismatch");
  }else v=declare(s,t);
  v->attrs|=itemAttr;v->restricted=qual&4;v->tls=tls;v->atomic=qual&Q_ATOMIC;v->ro=(qual&1)||con;v->vol=!!(qual&2);v->internalLink=priv;v->noLinkage=depth&&!ext;
  if(activeInline&&priv&&depth&&!alias&&!con&&!(qual&1))activeInline->bad=1;
  if(alias){v->isType=1;continue;}
  if(depth&&!ext&&!redecl&&!(qual&2)&&!skipped)v->declPos=p;
  if(t==VOID)fail("void object");
  if(ext&&priv)fail("incompatible storage classes");
  if(!depth&&function(s))fail("object and function name conflict");
  if(redecl)v->t=t=composite(v->t,t);
  if(stride[t])fail("automatic VLA objects not supported");
  if(!priv&&(!depth||ext)&&t&&!con)externalUse(s,t,qual|(tls<<4),0);
  int has=take("=");
  if(v->atomic){
   int item=t;while(ty[item].k==ARR)item=ty[item].base;
   if(con)fail("atomic constexpr");
   if(alignment<atomicAlignment(item))alignment=atomicAlignment(item);
  }
  if(tls&&target)target->reserveTLS();
  if(!depth&&!priv&&dllMode(s)==1&&(has||!ext))fail("definition of dllimport data");
  if(ext&&depth&&has)fail("block extern initializer");
  if(has&&v->initDone)fail("duplicate initializer");
  v->initDone|=has;
  if(con&&(ext||v->vol||v->restricted||v->atomic))fail("invalid constexpr qualifiers");
  if(con&&(ty[t].k==ARR||recordType(t))){
   if(!has)fail("constexpr initializer required");
   t=v->t=inferredArray(t);verifyConstType(t);
   used=align(used,ty[t].al);int at=reserve(ty[t].size);
   constInit++;init(t,0,at,0);constInit--;
   v->imageAt=at+1;v->isGlobal=st;v->addr=st?at:local(t);
   if(!st)emit(COPY,VOID,v->addr,global(t,at),ty[t].size);
   continue;
  }
  if(!t||con){
   if(!has)fail("initializer required");
   int start=count,seq=commas,br=t&&take("{");
   int savedEval=staticEval;staticEval=st&&!con;
   if(con)constInit++;
   Expr initializer=br&&*space(p)=='}'?val(cn(t,0)):expr(2);
   if(br){take(",");need("}");}
   staticEval=savedEval;
   if(!t&&initializer.t==VOID)fail("cannot infer void object");
   if(!t&&*space(p)==',')fail("only one inferred declarator allowed");
   if(recordType(initializer.t)){
    if(con)constInit--;
    if(t)fail("aggregate in scalar initializer");
    t=v->t=initializer.t;
    if(con)verifyConstType(t);
    if(st||con){
     int from=imageOffset(initializer.a,ty[t].size);
     if(from<0)fail("constant aggregate initializer required");
     requireConstant(start,seq,num(0));
     if(!priv&&!con)externalUse(s,t,qual|(tls<<4),0);
     used=align(used,ty[t].al);
     int at=priv||con?reserve(ty[t].size):object(s,t,2);
     memcpy(data+at,data+from,ty[t].size);
     if(tls&&target)target->registerTLS(at,ty[t].size);
     v->isGlobal=st;v->addr=st?at:local(t);
     if(con)v->imageAt=at+1;
     if(!st)emit(COPY,VOID,v->addr,global(t,at),ty[t].size);
    }else{
     v->addr=local(t);copyRecord(t,v->addr,initializer);
    }
    continue;
   }
   int r=value(initializer);if(!t)t=v->t=ir[r].t;
   if(con)constantRange(t,r);
   r=implicit(r,t);
   if(con){
    constInit--;
    requireConstant(start,seq,r);v->isConst=1;v->value=ir[r].v;v->isGlobal=st;
    if(st){
     v->addr=reserve(ty[t].size);
     for(int j=0;j<ty[t].size;j++)data[v->addr+j]=ir[r].v>>(8*j);
    }else{v->addr=local(t);store(v->addr,r);}
    continue;
   }
   if(st){
    if(seq!=commas)fail("comma in static inferred initializer");
    if(!priv)externalUse(s,t,qual|(tls<<4),0);
    v->isGlobal=1;v->addr=priv?reserve(ty[t].size):object(s,t,2);
    if(tls&&target&&(!ext||has))target->registerTLS(v->addr,ty[t].size);
    if(ir[r].op!=K&&pointer(t)){
     requireConstant(start,seq,num(0));staticPointer(v->addr,r);continue;
    }
    requireConstant(start,seq,r);
    for(int j=0;j<ty[t].size;j++)data[v->addr+j]=ir[r].v>>(8*j);
    continue;
   }
   v->addr=local(t);if(!v->vol&&!v->atomic)ir[v->addr].s="scalar";store(v->addr,r);continue;
  }
  if(ty[t].k==ARR&&!ty[t].size&&!has&&!depth){
   if(priv)fail("incomplete static tentative definition");
   v->isGlobal=1;v->addr=object(s,t,ext?0:1);continue;
  }
  if(has)t=v->t=inferredArray(t);
  v->isGlobal=st;
  if(st)used=align(used,ty[t].al);
  if(alignment){
   if(alignment<ty[t].al)fail("weak alignment");
   if(st)used=align(used,alignment);else locals=align(locals,alignment);
  }
  if(!st){v->addr=local(t);if(!v->vol&&!v->atomic)ir[v->addr].s="scalar";}
  else if(priv||(!ext&&depth)){if(!redecl||v->addr<0)v->addr=reserve(ty[t].size);}
  else v->addr=object(s,t,has?2:!ext);
  if(tls&&target&&(!ext||has))target->registerTLS(v->addr,ty[t].size);
  if(has){
   init(t,st?0:v->addr,st?v->addr:0,0);
   // Only completed, immutable arithmetic definitions have a reusable image.
   v->staticValue=st&&v->ro&&!v->vol&&!v->atomic&&!tls&&(integral(t)||real(t));
  }
 }while(take(","));
 need(";");return 1;
}
static Label*brk,*cont;
typedef struct Case{Label*l;W v,high;struct Case*next;}Case;
typedef struct{Case*cases;Label*other;int t;Var*scope;}Switch;
static Switch*sw;
static Label*findLabel(char*s){
 for(Label*l=labels;l;l=l->next)if(EQ(l->s,s))return l;
 Label*l=label();l->s=s;l->next=labels;labels=l;return l;
}
static int condition(void){need("(");int r=cxTruth(expr(1));need(")");return r;}
static void statementBody(void);
static void statement(void){
 enterSyntax();statementBody();syntaxDepth--;
}
static void statementBody(void){
 if(fpPragma())return;
 int attrs=attributes();
 if(attrs&FALLTHROUGH){
  if(!sw||!take(";")||(!EQ(peek(),"case")&&!EQ(peek(),"default")))fail("invalid fallthrough");
  return;
 }
 if(take(";"))return;
 if(take("{")){
  int saveAccess=fpAccess;Var*save=vars;depth++;while(!take("}"))statement();fpAccess=saveAccess;checkUnused(save);depth--;vars=save;return;
 }
 if(take("return")){
  if(activeInline&&(activeInline->f->attrs&NORETURN))warning("return from noreturn function",currentFunction);
  int r=0;
  if(!take(";")){
   if(retType==VOID)fail("void return");
   r=returnValue(retType,expr(1));need(";");
  }else if(retType!=VOID)fail("return value required");
  emit(RET,VOID,r,0,wideType(retType)?16:0);return;
 }
 if(take("if")){
  Label*no=label();branch(JZ,condition(),no);statement();
  if(take("else")){Label*done=label();jump(done);here(no);statement();here(done);}
  else here(no);
  return;
 }
 if(take("break")){need(";");jump(brk);return;}
 if(take("continue")){need(";");jump(cont);return;}
 if(take("goto")){jump(recordJump(findLabel(name()),0));need(";");return;}
 if(take("switch")){
  need("(");Expr key=expr(1);need(")");
  int r=0,h=0;
  if(wideType(key.t)){
   key=atomicSnapshot(key);r=widePart(key,0);h=widePart(key,1);
  }else{
   r=promoted(key);
   if(!integral(ir[r].t))fail("integer switch expression required");
   r=cast(r,promote(ir[r].t));
  }
  Switch*outer=sw,s={0};sw=&s;s.scope=vars;s.t=h?key.t:ir[r].t;Label*old=brk,*dispatch=label();brk=label();
  jump(dispatch);statement();jump(brk);here(dispatch);
  for(Case*c=s.cases;c;c=c->next){
   int diff=bin(NE,r,cn(h?U64:s.t,c->v));
   if(h)diff=bin('|',diff,bin(NE,h,cn(U64,c->high)));
   branch(JZ,diff,c->l);
  }
  jump(s.other?s.other:brk);here(brk);brk=old;sw=outer;return;
 }
 if(take("case")){
  if(!sw)fail("case outside switch");
  checkEntry(sw->scope,vars);
  W v,hi=0;
  if(wideType(sw->t)){
   int start=count,seq=commas;Expr e=expr(2);
   if(!wideType(e.t)&&!integral(e.t))fail("integer case required");
   e=wideConvert(sw->t,e);
   if(imageOffset(e.a,16)<0)fail("constant case required");
   requireConstant(start,seq,num(0));integerOperands(start);
   TgePair bits=wideImage(e);v=bits.lo;hi=bits.hi;
  }else v=norm(ice(),sw->t);
  need(":");
  for(Case*c=sw->cases;c;c=c->next)if(c->v==v&&c->high==hi)fail("duplicate case");
  Case*c=mem(sizeof *c);*c=(Case){label(),v,hi,sw->cases};sw->cases=c;here(c->l);if(*space(p)!='}')statement();return;
 }
 if(take("default")){
  if(!sw||sw->other)fail("invalid default");
  checkEntry(sw->scope,vars);need(":");here(sw->other=label());if(*space(p)!='}')statement();return;
 }
 int loop=take("for")?1:take("while")?2:take("do")?3:0;
 if(loop){
  Label*ob=brk,*oc=cont,*head=label(),*body=label();
  Var*save=vars;depth++;brk=label();cont=label();
  if(loop==1){
   need("(");if(!decl()&&!take(";")){expr(1);need(";");}
   here(head);if(!take(";")){branch(JZ,cxTruth(expr(1)),brk);need(";");}
   jump(body);here(cont);if(!take(")")){expr(1);need(")");}jump(head);
   here(body);statement();jump(cont);
  }else if(loop==2){
   here(cont);branch(JZ,condition(),brk);statement();jump(cont);
  }else{
   here(head);statement();here(cont);need("while");branch(JZ,condition(),brk);need(";");jump(head);
  }
  here(brk);brk=ob;cont=oc;checkUnused(save);vars=save;depth--;return;
 }
 char*q=p;
 if(alpha(*space(p))){char*s=peek();if(*space(p+strlen(s))==':'){s=name();need(":");here(recordJump(findLabel(s),1));if(*space(p)!='}')statement();return;}p=q;}
 pendingAttrs=attrs;
 if(decl())return;
 Expr unused=expr(1);
 if(unused.r&&ir[unused.r].op==CALL){
  Fn*f=function(ir[unused.r].s);if(f&&(f->attrs&NODISCARD))warning("discarded result of",f->s);
 }
 if(atomicAddress(unused.a)&&recordType(unused.t))atomicSnapshot(unused);
 if((unused.vol||atomicAddress(unused.a))&&unused.a&&!recordType(unused.t))value(unused);
 need(";");
}
static void unit(void){
 fpAccess=fpDefault;fpBody=0;unitId++;vars=0;functions=0;depth=0;count=0;
 while(*space(p)){if(!decl())fail("declaration expected");count=0;}
 finishInline();
 for(Storage*m=storage;m;m=m->next)if(m->unit==unitId&&m->defined&&m->at<0){
  if(ty[m->type].k!=ARR)fail("incomplete tentative definition");
  m->type=type(ARR,ty[m->type].base,1);m->bytes=ty[m->type].size;
  m->at=reserve(m->bytes);
  for(Var*v=vars;v;v=v->next)if(v->tls&&EQ(v->s,m->s)&&target)target->registerTLS(m->at,m->bytes);
 }
}
