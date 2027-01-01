// Microsoft x64 ABI. Spill slots follow the outgoing argument area.
typedef struct{int at,offset;}Rel;
static Rel*refs;static int nr,refCap;
#include "tls.h"
#include "nonlocal_jump.h"
typedef struct Import{char*s,*dll;int at,ordinal,isData,iat;struct Import*next;}Import;
static Import*imports;
static int nimports;
static Import*lookupImport(char*s){
 for(Import*m=imports;m;m=m->next)if(EQ(s,m->s))return m;
 return 0;
}
static void dllImport(char*s,char*dll,int ordinal,int isData){
 Import*existing=lookupImport(s);
 if(existing){if(existing->isData!=isData||existing->ordinal!=ordinal||!EQ(existing->dll,dll))fail("ambiguous DLL import");return;}
 Import*m=mem(sizeof *m);m->s=s;m->dll=dll;m->ordinal=ordinal;m->isData=isData;m->next=imports;imports=m;nimports++;
}

static void reference(int offset){
 refs=growTable(refs,nr,&refCap,sizeof *refs);
 refs[nr++]=(Rel){pos,offset};word(0);
}
#include "encoding.h"
#include "constant_ops.h"
#include "memory_select.h"
static void liveness(void){
 for(int i=count;i;i--){
  Node*t=ir+i;
  switch(t->op){
  case CALL:for(int j=0;j<(int)t->v;j++)ir[t->args[j]].live=1;
   t->live=1;break;
  case ACAS:ir[t->v].live=1;t->live=1;break;
  case SAVE_CONTEXT:case RESTORE_CONTEXT:
  case AXCHG:case FENCE:case COPY:case EDGE:case RET:case JMP:case LAB:case JZ:case STORE:t->live=1;break;
  }
  if(t->live){
   if(t->a&&!directMemory(t))ir[t->a].live=1;
   if(t->op!=K&&t->b&&!constOp(t)&&!immediateOp(t)&&!immediateStore(t))ir[t->b].live=1;
  }
 }
}
static int cached,frame,baseoff;
static void stackop(int op,int reg,int off){
 rex(1,reg,0);byte(op);rspOperand(reg,off);
}
#include "registers.h"
#include "addressing.h"
#include "memory_ops.h"
#include "branches.h"
static void reload(int i,int reg){
 if(reg||cached!=i)loadValue(i,reg);
}
static void widen(int t){
 t=underlying(t);
 if(widths[t]){
  int n=64-widths[t];if(!n)return;
  pair(0x48,0xc1);pair(0xe0,n);
  pair(0x48,0xc1);pair(uns(t)?0xe8:0xf8,n);return;
 }
 if(t==BOOL){byte(0x48);pair(0x85,0xc0);pair(15,149);byte(0xc0);t=UC;}
 if(t==INT||t==LONG){byte(0x48);pair(0x63,0xc0);}
 else if(t==UINT||t==ULONG||t==F32)pair(0x89,0xc0);
 else if(t==SHORT||t==US||t==CHAR||t==SC||t==UC){
  byte(0x48);pair(15,(uns(t)?0xb6:0xbe)+(ty[t].size==2));byte(0xc0);
 }
}
// Generalize the canonical scalar representation to any allocated GPR.
static void rexLow(int wide,int reg,int rm){
 int v=0x40+8*wide+4*(reg>=8)+(rm>=8);
 if(v!=0x40||rm>=4)byte(v);
}
static void widenReg(int t,int r){
 if(!r){widen(t);return;}
 t=underlying(t);int m=0xc0+9*(r&7);
 if(widths[t]){
  int n=64-widths[t];if(!n)return;
  rex(1,0,r);pair(0xc1,0xe0+(r&7));byte(n);
  rex(1,0,r);pair(0xc1,(uns(t)?0xe8:0xf8)+(r&7));byte(n);return;
 }
 if(t==BOOL){
  rex(1,r,r);pair(0x85,m);
  rexLow(0,0,r);pair(15,149);byte(0xc0+(r&7));t=UC;
 }
 if(t==INT||t==LONG){rex(1,r,r);pair(0x63,m);}
 else if(t==UINT||t==ULONG||t==F32){rex(0,r,r);pair(0x89,m);}
 else if(t==SHORT||t==US||t==CHAR||t==SC||t==UC){
  rex(1,r,r);pair(15,(uns(t)?0xb6:0xbe)+(ty[t].size==2));byte(m);
 }
}
// Move integer bit patterns between GP and SIMD registers.
static void xmm(int reg,int reverse){
 pair(0x66,0x48);pair(15,reverse?0x7e:0x6e);byte(0xc0+8*reg);
}
static void intToFloat(int t){
 byte(t==F32?0xf3:0xf2);pair(0x48,15);pair(0x2a,0xc0);
}
static void floatToInt(int a){
 byte(a==F32?0xf3:0xf2);pair(0x48,15);pair(0x2c,0xc0);
}
static void conversion(int a,int t){
 if(real(a)&&real(t)&&a!=F32&&t!=F32)return;
 if(real(a)){
  if(t==BOOL){byte(a==F32?0x90:0x48);pair(1,0xc0);return;}
  xmm(0,0);
  if(real(t)){byte(a==F32?0xf3:0xf2);pair(15,0x5a);byte(0xc0);xmm(0,1);}
  else if(uns(t)&&precision(t)==64){
   // Subtract 2^63 when CVTT would overflow, then restore bit 63.
   W high=a==F32?0x5f000000ULL:0x43e0000000000000ULL;
   pair(0x49,0xba);word(high);word(high>>32);
   pair(0x66,0x49);pair(15,0x6e);byte(0xca);
   if(a!=F32)byte(0x66);
   pair(15,0x2e);byte(0xc1); // UCOMIS against the unsigned conversion threshold
   byte(0x72);int lower=pos;byte(0);
   byte(a==F32?0xf3:0xf2);pair(15,0x5c);byte(0xc1);
   floatToInt(a);pair(0x48,15);pair(0xba,0xe8);byte(63);
   pair(0xeb,5);image[lower]=pos-lower-1;
   floatToInt(a);
  }else floatToInt(a);
 }else if(real(t)){
  if(uns(a)&&precision(a)==64){
   // Round a shifted value with the low bit folded into a sticky bit.
   byte(0x48);pair(0x85,0xc0);byte(0x79);int lower=pos;byte(0);
   byte(0x49);pair(0x89,0xc2);
   byte(0x48);pair(0xd1,0xe8);
   pair(0x41,0x83);pair(0xe2,1);
   byte(0x4c);pair(9,0xd0);
   intToFloat(t);byte(t==F32?0xf3:0xf2);pair(15,0x58);byte(0xc0);
   pair(0xeb,5);image[lower]=pos-lower-1;
  }
  intToFloat(t);xmm(0,1);
 }
}
// Avoid assigning a temporary for a constant or global address used
// solely as a register argument. Emit it at the ABI transfer point.
static B*argumentRecipe;
static int callcode(Node*t,int tail){
 // Private runtime intrinsics. The outgoing Win64 home area is scratch.
 if(!t->a&&t->s&&EQ(t->s,"__tge_getcsr")&&!t->v){
  cached=0;pair(15,0xae);pair(0x1c,0x24);pair(0x8b,4);byte(0x24);return 0;
 }
 if(!t->a&&t->s&&EQ(t->s,"__tge_setcsr")&&t->v==1){
  reload(t->args[0],0);cached=0;byte(0x25);word(0xffbf);
  pair(0x89,4);byte(0x24);pair(15,0xae);pair(0x14,0x24);return 0;
 }
 // An indirect target may have displaced the last result from RAX.
 cached=0;

 for(int j=(int)t->v-1;j>=0;j--){
  int r=t->args[j];
  if(j>=abi->registerCount){reload(r,0);stackop(0x89,0,abi->slotBytes*j);cached=0;}
  else{
   int dst=abi->registers[j];
   if(argumentRecipe&&argumentRecipe[r]){
    if(ir[r].op==K)immRegister(dst,norm(ir[r].v,ir[r].t));
    else{rex(1,dst,0);pair(0x8d,5+8*(dst&7));reference(ir[r].v);}
    continue;
   }
   reload(r,dst);
   if(real(ir[r].t)){
    int fp=fpLocation(r);
    if(useDirectRegisters&&compactCode()&&fp>=0)fpMove(j,fp);
    else{reload(r,0);xmm(j,0);}
    cached=0;
   }
  }
 }
 if(t->a){reload(t->a,11);byte(0x41);pair(0xff,0xd3);}
 else{
  fix=growTable(fix,nfix,&fixCap,sizeof *fix);
  int direct=dllMode(t->s)==1;
  if(tail)restoreSaved();
  if(direct)pair(0xff,tail?0x25:0x15);else byte(tail?0xe9:0xe8);
  fix[nfix++]=(Symbol){t->s,pos,direct?-2:(int)t->v};word(0);
 }
 if(tail)return 1;
 // Win64 __int128 arguments are indirect, but results arrive in XMM0.
 if(t->b){
  loadValue(t->b,0);
  pair(0xf3,0x0f);pair(0x7f,0x00); // movdqu [rax],xmm0
 }else if(real(t->t)){
  int fp=fpLocation(t-ir);
  if(useDirectRegisters&&compactCode()&&fp>=0){
   if(t->t==F32){
    // The ABI leaves upper bits of a float return unspecified.
    pair(0x66,15);pair(0x7e,0xc0); // movd eax,xmm0
    byte(0x66);rex(0,fp,0);pair(15,0x6e);byte(0xc0+8*(fp&7));
   }else fpMove(fp,0);
   return 1;
  }
  xmm(0,1);
 }
 return 0;
}
static char*opname(int op){
 switch(op){
 case SAVE_CONTEXT:return "setjmp";case RESTORE_CONTEXT:return "longjmp";
 case AXCHG:return "atomic_exchange";case ACAS:return "cmpxchg";case TLSADDR:return "tls";case FENCE:return "fence";
 case COPY:return "copy";case FADDR:return "function";case PHI:return "phi";case EDGE:return "incoming";case VA_START:return "va_start";case K:return "const";case STORE:return "store";case LOAD:return "load";
 case CAST:return "cast";case ARG:return "arg";case RET:return "ret";
 case LAB:return "label";case JMP:return "jump";case JZ:return "jz";
 case ADDR:return "local";case GLOBAL:return "global";
 case EE:return "==";case NE:return "!=";case LE:return "<=";case GE:return ">=";
 case SHL:return "<<";case SHR:return ">>";default:return "op";
 }
}
// RAX = destination, R10 = source. Copy exactly size bytes, including
// padding. Use volatile registers only; never read beyond a short tail.
static void recordCopy(int size){
 if(size>=8){
  pair(0x41,0xbb);word(size/8); // mov r11d, count
  int loop=pos;
  byte(0x49);pair(0x8b,0x12); // mov rdx,[r10]
  byte(0x48);pair(0x89,0x10); // mov [rax],rdx
  pair(0x49,0x83);pair(0xc2,8);
  pair(0x48,0x83);pair(0xc0,8);
  byte(0x49);pair(0xff,0xcb);
  pair(0x75,loop-pos-2);
 }
 for(int j=0;j<(size&7);j++){
  pair(0x41,0x8a);pair(0x52,j);
  pair(0x88,0x50);byte(j);
 }
}
#include "unwind.h"
#include "compact_code.h"
#include "value_width.h"
#include "direct_code.h"

static void code(char*name){
 fitsCast=0;
 if(compactCode()&&optLevel>=2&&compactValues)simplifyValues();
 // A comparison already produces an integer 0 or 1. The truth conversion
 // in the frontend need not materialize another comparison before JZ.
 if(compactCode())for(int i=1;i<=count;i++)if(ir[i].op==JZ){
  Node*n=ir+ir[i].a;
  if(n->op==NE&&ir[n->b].op==K&&!ir[n->b].v&&comparison(ir[n->a].op))
   ir[i].a=n->a;
 }
 if(foldAddresses&&compactCode()&&optLevel>=2)selectAddresses();
 liveness();
 // A tail jump reuses the caller's 32-byte home area. Do not expose
 // pointers to a discarded frame or bypass a second return conversion.
 int sibling=optLevel>=2&&tailCalls&&!variadic&&!EQ(name,"$entry");
 for(int i=1;i<=count&&sibling;i++)if(ir[i].live){
  int op=ir[i].op;
  if(op==ADDR||op==VA_START||op==SAVE_CONTEXT||op==RESTORE_CONTEXT)sibling=0;
 }
 int firstFix=nfix,firstRef=nr,firstTLS=nTlsRefs;
 returnSite.at=0;lowOnly=0;argumentRecipe=0;
 B*fuse=0;
 if(compactCode()){
  analyzeWidths();
  int*uses=mem((count+1)*sizeof(int));
  fuse=mem(count+1);
  for(int i=1;i<=count;i++)if(ir[i].live&&ir[i].op!=K){
   Node*t=ir+i;
   if(t->a)uses[t->a]++;
   if(t->b)uses[t->b]++;
   if(t->op==ACAS)uses[t->v]++;
   if(t->op==CALL)for(int k=0;k<(int)t->v;k++)uses[t->args[k]]++;
  }
  int previous=0;
  for(int i=1;i<=count;i++)if(ir[i].live){
   if(previous&&ir[i].op==JZ&&ir[i].a==previous&&(uses[previous]==1||fitsCast)&&
      comparison(ir[previous].op)&&!real(ir[ir[previous].a].t)){
    // SETcc, MOVZX and result stores preserve integer flags. When
    // shared, keep the result but branch on the original comparison.
    if(uses[previous]==1)fuse[previous]=1;
    fuse[i]=2;
   }
   previous=i;
  }
  for(int i=1;i<=count;i++){
   if(!uses[i]&&ir[i].op==CALL&&!ir[i].b)fuse[i]=3;
   if(addressScale&&addressScale[i]&&uses[i]==1&&i<count&&ir[i+1].live&&
      ir[i+1].op==LOAD&&ir[i+1].a==i)fuse[i]=5;
   if(uses[i]==1&&(ir[i].op==GLOBAL||ir[i].op==FADDR))fuse[i]=4;
  }
  if(optLevel>=2&&abiColors&&useDirectRegisters){
   argumentRecipe=mem(count+1);
   for(int i=1;i<=count;i++)if(ir[i].live&&ir[i].op==CALL){
    Node*t=ir+i;
    if(t->s&&!strncmp(t->s,"__tge_",6))continue;
    for(int j=0;j<abi->registerCount&&j<(int)t->v;j++){
     int r=t->args[j];
     if(uses[r]==1&&!real(ir[r].t)&&(ir[r].op==K||ir[r].op==GLOBAL)){
      argumentRecipe[r]=1;ir[r].live=0;
     }
    }
   }
  }
  free(uses);
 }
 planFrame(name);
 if(frame>960000)fail("stack frame");
 RuntimeEntry*runtime=prologue(frame);cached=0;
 // Save incoming slots before parameter setup can clobber volatile registers.
 int directArgs[4]={0};registerArgs(directArgs);
 int fp[8]={0},incoming[8]={0};
 for(int i=1;i<=count;i++)if(ir[i].op==ARG&&ir[i].v<(W)abi->registerCount){fp[ir[i].v]=real(ir[i].t);if(ir[i].live)incoming[ir[i].v]=1;}
 for(int j=0;j<abi->registerCount&&(variadic||j<namedArgs);j++){
  if(compactCode()&&!variadic&&!incoming[j])continue;
  if(directArgs[j])continue;
  if(fp[j])xmm(j,1);
  stackop(0x89,fp[j]?0:abi->registers[j],frame+8+abi->slotBytes*j);
 }
 // A goto or switch can bypass an ordinary object declaration.
 for(int i=1;i<=count;i++)if(!locations&&ir[i].live&&ir[i].op==ADDR){
  stackop(0x8d,0,localbase+ir[i].v);stackop(0x89,0,baseoff+8*i);
 }
 cached=0;
 for(int i=1;i<=count;i++){
  Node*t=ir+i;if(!t->live)continue;
  int op=t->op,a=ir[t->a].t;
  if(dump)printf(" %%%d = %s %%%d %%%d [%u]\n",i,op==CALL?t->s:op<256?(char[]){op,0}:opname(op),t->a,t->b,
   op==LAB||op==JMP||op==JZ?0:(U)t->v);
  if(op==PHI){cached=0;continue;}
  if(op==LAB){((Label*)t->v)->at=pos;cached=0;continue;}
  if(op==ARG&&t->v<4&&directArgs[t->v]==i){
   if(real(t->t)){
    int dst=fpLocation(i);
    if(t->t==F32){xmm(t->v,1);byte(0x66);rex(0,dst,0);pair(15,0x6e);byte(0xc0+8*(dst&7));}
    else fpMove(dst,t->v);
    cached=0;continue;
   }
   int r=gpLocation(i);gpMove(r,abi->registers[t->v]);
   if(t->t==BOOL)widenReg(UC,r);
   finishGP(i,r,0);continue;
  }
  if(fuse&&fuse[i]==4){
   int next=foldAddress(i);
   if(next){i=next;continue;}
  }
  if(sibling&&op==CALL&&!t->a&&!t->b&&t->v<=4&&t->s&&
     i<count&&ir[i+1].live&&ir[i+1].op==RET&&ir[i+1].a==i&&!ir[i+1].v&&
     (t->t==INT||t->t==UINT||t->t==LONG||t->t==ULONG||t->t==I64||t->t==U64||
      t->t==F64||pointer(t->t))&&strncmp(t->s,"__tge_",6)){
   callcode(t,1);cached=0;i++;continue;
  }
  if(addressScale&&addressScale[i]){
   int base=knownGP(t->a),index=knownGP(t->b),rd=gpLocation(i);
   if(base<0){readGP(t->a,11);base=11;}
   if(index<0){readGP(t->b,10);index=10;}
   if(fuse[i]==5&&indexedLoad(i+1,base,index,addressScale[i])){
    if(dump)printf(" %%%d = load %%%d %%0 [0]\n",i+1,i);
    i++;continue;
   }
   if(rd<0)rd=0;
   leaPair(rd,base,index,addressScale[i],1);
   finishGP(i,rd,1);continue;
  }
  if(directCode(i,fuse))continue;
  if(t->a&&!directMemory(t)&&!(op==JZ&&fuse&&fuse[i]==2))reload(t->a,0);
  if(constOp(t)){
   constantCode(t);widen(t->t);saveValue(i);cached=i;continue;
  }
  int imm=immediateOp(t),normalized=0,small=compactCode()&&shortInteger(a);
  if(op!=K&&t->b&&!imm&&!immediateStore(t))reload(t->b,10);
  if(op==JMP||op==JZ){
   int cc=-1;
   if(op==JZ){
    if(fuse&&fuse[i]==2){
     Node*c=ir+t->a;cc=conditionCode(c->op,uns(ir[c->a].t))^1;
    }else{byte(0x48);pair(0x85,0xc0);cc=4;}
   }
   localBranch(cc,(Label*)t->v);cached=0;continue;
  }
  if(imm)normalized=immediateCode(t);
  else if(real(a)&&t->b&&op!=STORE){
   xmm(0,0);pair(0x66,0x49);pair(15,0x6e);byte(0xca);
   if(comparison(op)){
    if(a!=F32)byte(0x66);
    // Ordered comparisons signal invalid even for quiet NaNs in strict mode.
    pair(15,(t->v&&op!=EE&&op!=NE)?0x2f:0x2e);byte(0xc1);
   }else{
    byte(a==F32?0xf3:0xf2);pair(15,op=='+'?0x58:op=='-'?0x5c:op=='*'?0x59:0x5e);
    byte(0xc1);xmm(0,1);
   }
  }else switch(op){
  case SAVE_CONTEXT:saveContext();break;
  case RESTORE_CONTEXT:restoreContext();cached=0;continue;
  case ARG:
   stackop(0x8b,0,frame+8+abi->slotBytes*t->v);
   if(t->t==BOOL)widen(UC);
   break;
  case EDGE:if(ir[t->v].live)saveValue(t->v);cached=0;continue;
  case VA_START:stackop(0x8d,0,frame+8+abi->slotBytes*t->v);break;
  case ADDR:continue;
  case FADDR:
   fix=growTable(fix,nfix,&fixCap,sizeof *fix);
   byte(0x48);pair(0x8d,5);fix[nfix++]=(Symbol){t->s,pos,-1};word(0);break;
  case TLSADDR:
   // GS:[58h] -> TLS vector, indexed by loader-assigned DWORD.
   pair(0x65,0x48);pair(0x8b,4);byte(0x25);word(0x58);
   pair(0x44,0x8b);byte(0x15);reference(tlsIndex);
   pair(0x4a,0x8b);pair(4,0xd0);
   byte(0x48);pair(0x8d,0x80);tlsReference(t->v);break;
  case FENCE:pair(15,0xae);byte(0xf0);cached=0;continue;
  case AXCHG:{
   int n=ty[t->t].size;
   if(n==2)byte(0x66);
   byte(n==8?0x4c:0x44);pair(n==1?0x86:0x87,0x10);
   byte(0x4c);pair(0x89,0xd0);if(t->t==BOOL)widen(UC);break;
  }
  case ACAS:{
   // r11 = object, r10 = desired, rax = expected. Return observed bits.
   int n=ty[t->t].size;
   byte(0x49);pair(0x89,0xc3);cached=0;reload(t->v,0);
   byte(0xf0);if(n==2)byte(0x66);
   byte(n==8?0x4d:0x45);pair(15,n==1?0xb0:0xb1);byte(0x13);
   if(t->t==BOOL)widen(UC);
   break;
  }
  case GLOBAL:byte(0x48);pair(0x8d,5);reference(t->v);break;
  case LOAD:if(compactCode()){normalized=loadMemory(t);break;}
   switch(ty[t->t].size){
   case 1:pair(15,0xb6);byte(0);break;case 2:pair(15,0xb7);byte(0);break;
   case 8:byte(0x48);pair(0x8b,0);break;default:pair(0x8b,0);
   }break;
  case COPY:recordCopy(t->v);cached=0;continue;
  case STORE:{
   if(compactCode()){storeMemory(t);cached=0;continue;}
   int n=ty[ir[t->b].t].size;
   if(n==2)byte(0x66);
   byte(n==8?0x4c:0x44);pair(n==1?0x88:0x89,0x10);
   cached=0;continue;
  }
  case MULHI:byte(0x49);pair(0xf7,0xe2);byte(0x48);pair(0x89,0xd0);if(t->t==BOOL)widen(UC);break;
  case NEG:byte(0x48);pair(15,0xba);pair(0xf8,a==F32?31:63);break;
  case CAST:if(fitsCast&&fitsCast[i])normalized=1;else conversion(a,t->t);break;
  case K:
   if(compactCode()&&t->t!=VOID){immRegister(0,norm(t->v,t->t));normalized=1;}
   else immRegister(0,t->v);
   break;
  case RET:
   if(t->v==16){pair(0xf3,0x0f);pair(0x6f,0x00);} // movdqu xmm0,[rax]
   else if(real(a))xmm(0,0);
   emitReturn();continue;
  case CALL:if(callcode(t,0)||(fuse&&fuse[i]==3)){cached=0;continue;}if(t->t==BOOL)widen(UC);break;
  case '+':case '-':case '&':case '|':case '^':
   byte(small?0x44:0x4c);pair(op=='+'?1:op=='-'?0x29:op=='&'?0x21:op=='|'?9:0x31,0xd0);normalized=small&&uns(t->t)&&precision(t->t)==32;break;
  case SHL:case SHR:byte(0x44);pair(0x89,0xd1);byte(0x48);pair(0xd3,op==SHL?0xe0:uns(a)?0xe8:0xf8);break;
  case '*':pair(small?0x41:0x49,15);pair(0xaf,0xc2);normalized=small&&uns(t->t)&&precision(t->t)==32;break;
  case '/':case '%':
   if(uns(a))pair(0x31,0xd2);else pair(0x48,0x99);
   byte(0x49);pair(0xf7,uns(a)?0xf2:0xfa);
   if(op=='%'){byte(0x48);pair(0x89,0xd0);}break;
  default:byte(small?0x44:0x4c);pair(0x39,0xd0);
  }
  if(comparison(op)){
   if(fuse&&fuse[i]){cached=0;continue;}
   int u=uns(a)||real(a);
   pair(15,0x90+conditionCode(op,u));
   byte(0xc0);
   if(real(a)&&(op==EE||op==NE||op=='<'||op==LE)){
    // UCOMIS sets PF for unordered pairs. Only != is true for NaNs.
    pair(15,op==NE?0x9a:0x9b);byte(0xc2);
    pair(op==NE?8:0x20,0xd0);
   }
   pair(15,0xb6);byte(0xc0);
   if(compactCode())normalized=1;
  }
  if(!normalized&&(!lowOnly||!lowOnly[i]))widen(t->t);
  saveValue(i);cached=i;
 }
 relaxBranches(firstFix,firstRef,firstTLS);
 if(fitsCast){free(fitsCast);fitsCast=0;}
 if(addressDisp){free(addressDisp);free(addressScale);addressDisp=0;addressScale=0;}
 if(fuse)free(fuse);
 if(lowOnly)free(lowOnly);
 if(argumentRecipe)free(argumentRecipe);
 runtime->end=pos;
 if(locations){free(locations);locations=0;}
}
