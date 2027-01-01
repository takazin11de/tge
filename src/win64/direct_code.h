// Emit into the assigned registers when x86 permits it. RAX/R10/R11 and
// XMM0/XMM1 remain reserved scratch. Never assume a spilled value has a
// slot if the previous instruction intentionally left it only in RAX.
static int knownGP(int i){
 int r=gpLocation(i);return r>=0?r:cached==i?0:-1;
}
static void readGP(int i,int dst){
 int r=knownGP(i);
 if(r>=0)gpMove(dst,r);else loadValue(i,dst);
}
static void readFP(int i,int dst){
 int r=fpLocation(i);
 if(r>=0){fpMove(dst,r);return;}
 if(cached==i){gpToFP(dst,0);return;}
 byte(ir[i].t==F32?0xf3:0xf2);rex(0,dst,0);pair(15,0x10);rspOperand(dst,slotOffset(i));
}
static void finishGP(int i,int dst,int normalized){
 if(!normalized&&(!lowOnly||!lowOnly[i]))widenReg(ir[i].t,dst);
 if(!dst){saveValue(i);cached=i;}else cached=0;
}
static void finishFP(int i,int dst){
 if(fpLocation(i)<0){fpToGP(0,dst);finishGP(i,0,0);}
 else cached=0;
}
static int regMod(int r,int m){return 0xc0+8*(r&7)+(m&7);}
static void groupImmediate(int reg,int wide,int group,W v){
 if(group==7&&!v){rex(wide,reg,reg);pair(0x85,regMod(reg,reg));}
 else if(signedByte(v)){rex(wide,0,reg);pair(0x83,regMod(group,reg));byte(v);}
 else if(!reg){rex(wide,0,reg);byte(5+8*group);word(v);}
 else{rex(wide,0,reg);pair(0x81,regMod(group,reg));word(v);}
}
static void shiftReg(int r,int w,int mode,int k){
 if(!k)return;
 rex(w,0,r);
 if(k==1)pair(0xd1,regMod(mode,r));
 else{pair(0xc1,regMod(mode,r));byte(k);}
}
// LEA can express three-operand addition without a preparatory MOV.
static void leaPair(int rd,int base,int index,int scale,int wide){
 if((base&7)==5&&(index&7)!=5&&scale==0){int r=base;base=index;index=r;}
 int prefix=0x40+8*wide+4*(rd>=8)+2*(index>=8)+(base>=8);
 if(prefix!=0x40)byte(prefix);
 int disp=(base&7)==5;
 pair(0x8d,4+8*(rd&7)+(disp?0x40:0));
 byte(64*scale+8*(index&7)+(base&7));
 if(disp)byte(0);
}
static void leaImmediate(int rd,int base,W value,int wide){
 W disp=wide?value:(W)(long long)(int)value;
 int shortDisp=signedByte(disp),rm=base&7;
 rex(wide,rd,base);pair(0x8d,(shortDisp?0x40:0x80)+8*(rd&7)+rm);
 if(rm==4)byte(0x24);
 if(shortDisp)byte(disp);else word(disp);
}
static int directBinary(int i){
 Node*t=ir+i;int op=t->op,a=t->a,b=t->b,type=ir[a].t;
 if(!twoAddress(op)||real(type)||real(t->t)||!b)return 0;
 int out=gpLocation(i),ar=knownGP(a),br=knownGP(b),rd=out<0?0:out;
 if(out<0&&gpLocation(a)<0&&gpLocation(b)<0)return 0;
 int w=!shortInteger(type),normalized=!w&&uns(t->t)&&precision(t->t)==32;
 // Strength reduction for multiplication must retain the canonical width
 // (the original constant path uses a full-width shift before narrowing).
 if(op=='*'&&constOp(t)){
  W d=ir[b].v;
  if(!(d&(d-1))){
   readGP(a,rd);shiftReg(rd,1,4,floorLogWord(d));finishGP(i,rd,0);return 1;
  }
  if((d==3||d==5||d==9)&&ar>=0&&(ar&7)!=5&&ar!=4){
   leaPair(rd,ar,ar,d==3?1:d==5?2:3,w);finishGP(i,rd,normalized);return 1;
  }
 }
 if(immediateOp(t)){
  W v=ir[b].v;
  if(op=='+'&&ar>=0&&ar!=rd){
   leaImmediate(rd,ar,v,w);finishGP(i,rd,normalized);return 1;
  }
  if(op=='*'){
   if(ar<0){readGP(a,rd);ar=rd;}
   rex(w,rd,ar);pair(signedByte(v)?0x6b:0x69,regMod(rd,ar));
   if(signedByte(v))byte(v);else word(v);
  }else{
   readGP(a,rd);
   if(op==SHL||op==SHR)shiftReg(rd,w,op==SHL?4:uns(type)?5:7,v);
   else groupImmediate(rd,w,op=='+'?0:op=='|'?1:op=='&'?4:op=='-'?5:6,v);
  }
  // A zero shift emitted no instruction; the input is already canonical.
  finishGP(i,rd,normalized);return 1;
 }
 if(op==SHL||op==SHR){
  // RCX is reserved. Read the count before overwriting a shared destination.
  readGP(b,1);readGP(a,rd);
  rex(1,0,rd);pair(0xd3,regMod(op==SHL?4:uns(type)?5:7,rd));
  finishGP(i,rd,0);return 1;
 }
 if(op=='+'&&ar>=0&&br>=0&&ar!=rd&&br!=rd&&br!=4&&ar!=4){
  leaPair(rd,ar,br,0,w);finishGP(i,rd,normalized);return 1;
 }
 if(br==rd&&ar!=rd){
  if(commutativeInt(op)){
   int tmp=a;a=b;b=tmp;tmp=ar;ar=br;br=tmp;
  }else{gpMove(11,br);br=11;}
 }
 readGP(a,rd);
 int memRight=0;
 if(a==b)br=rd;
 else if(br<0){
  // A spill is already a sign/zero extended 64-bit scalar. Use it
  // as the r/m operand instead of loading it into a scratch register.
  if(ir[b].op!=ADDR&&locations[b].last)memRight=1;
  else{readGP(b,10);br=10;}
 }
 rex(w,rd,memRight?0:br);
 if(op=='*')pair(15,0xaf);
 else byte(op=='+'?3:op=='-'?0x2b:op=='&'?0x23:op=='|'?0x0b:0x33);
 if(memRight)rspOperand(rd,slotOffset(b));else byte(regMod(rd,br));
 finishGP(i,rd,normalized);return 1;
}
static int directComparison(int i,int fused){
 Node*t=ir+i;int a=t->a,b=t->b,rd=gpLocation(i),type=ir[a].t;
 if(!comparison(t->op)||!a||!b)return 0;
 if(real(type)){
  int ar=fpLocation(a),br=fpLocation(b);
  if(rd<0&&ar<0&&br<0)return 0;
  if(ar<0){readFP(a,0);ar=0;}
  if(br<0){readFP(b,1);br=1;}
  if(type!=F32)byte(0x66);
  rex(0,ar,br);pair(15,t->v&&t->op!=EE&&t->op!=NE?0x2f:0x2e);byte(regMod(ar,br));
 }else{
  if(rd<0&&gpLocation(a)<0&&gpLocation(b)<0)return 0;
  int ar=knownGP(a),br=knownGP(b),w=!shortInteger(type);
  if(ar<0){readGP(a,10);ar=10;}
  if(immediateOp(t))groupImmediate(ar,w,7,ir[b].v);
  else{
   if(br<0){readGP(b,11);br=11;}
   rex(w,br,ar);pair(0x39,regMod(br,ar));
  }
 }
 if(fused){cached=0;return 1;}
 if(rd<0)rd=0;
 int op=t->op;
 rexLow(0,0,rd);pair(15,0x90+conditionCode(op,uns(type)||real(type)));byte(regMod(0,rd));
 if(real(type)&&(op==EE||op==NE||op=='<'||op==LE)){
  // As in the accumulator path, combine parity for unordered operands.
  pair(15,op==NE?0x9a:0x9b);byte(0xc2);
  rexLow(0,2,rd);pair(op==NE?8:0x20,regMod(2,rd));
 }
 rexLow(0,rd,rd);pair(15,0xb6);byte(regMod(rd,rd));
 finishGP(i,rd,1);return 1;
}
// Encode a memory operand with any allocated base. R12 requires SIB;
// RBP/R13 require a displacement even when its value is zero.
static int directBase(Node*t){
 if(directMemory(t))return -1;
 int base=knownGP(t->a);
 if(base<0){readGP(t->a,11);base=11;}
 return base;
}
static void baseOperand(Node*t,int reg,int base){
 if(base<0){memoryOperand(t,reg);return;}
 displacedOperand(reg,base,addressDisp?addressDisp[t-ir]:0);
}
static int directLoad(int i){
 Node*t=ir+i;int rd=gpLocation(i),fp=fpLocation(i);
 if(rd<0&&fp<0&&gpLocation(t->a)<0)return 0;
 int base=directBase(t),rm=base<0?0:base;
 if(fp>=0){
  byte(t->t==F32?0xf3:0xf2);rex(0,fp,rm);pair(15,0x10);baseOperand(t,fp,base);
  cached=0;return 1;
 }
 if(rd<0)rd=0;
 int type=underlying(t->t),n=ty[type].size,simple=!widths[type]&&type!=BOOL;
 int sign=simple&&!uns(type)&&!real(type)&&integral(type);
 if(n==1||n==2){rex(sign,rd,rm);pair(15,(sign?0xbe:0xb6)+(n==2));}
 else if(n==4&&sign){rex(1,rd,rm);byte(0x63);}
 else{rex(n==8,rd,rm);byte(0x8b);}
 baseOperand(t,rd,base);finishGP(i,rd,simple);return 1;
}
static int directStore(Node*t){
 int src=gpLocation(t->b),fp=fpLocation(t->b),n=ty[ir[t->b].t].size;
 if(src<0&&fp<0&&gpLocation(t->a)<0)return 0;
 int base=directBase(t),rm=base<0?0:base;
 if(fp>=0){
  byte(n==4?0xf3:0xf2);rex(0,fp,rm);pair(15,0x11);baseOperand(t,fp,base);
 }else{
  int imm=immediateStore(t);
  if(imm)src=0;
  else if(src<0){src=knownGP(t->b);if(src<0){readGP(t->b,10);src=10;}}
  if(n==2)byte(0x66);
  if(n==1&&src>=4&&src<8&&rm<8)byte(0x40);else rex(n==8,src,rm);
  byte(imm?(n==1?0xc6:0xc7):(n==1?0x88:0x89));
  baseOperand(t,src,base);
  if(imm){W v=ir[t->b].v;if(n==1)byte(v);else if(n==2)pair(v,v>>8);else word(v);}
 }
 cached=0;return 1;
}
static int directFloat(int i){
 Node*t=ir+i;int op=t->op,a=t->a,b=t->b,rd=fpLocation(i);
 if(!a||!b||!real(t->t)||!real(ir[a].t)||
    !(op=='+'||op=='-'||op=='*'||op=='/'))return 0;
 if(rd<0&&fpLocation(a)<0&&fpLocation(b)<0)return 0;
 if(rd<0)rd=0;
 int br=fpLocation(b);
 // Preserve the right operand before overwriting it. Do not swap operands:
 // IEEE NaN selection and exception behavior must retain the original order.
 if(br==rd&&a!=b){fpMove(1,br);br=1;}
 readFP(a,rd);
 if(a==b)br=rd;
 else if(br<0){readFP(b,1);br=1;}
 byte(t->t==F32?0xf3:0xf2);rex(0,rd,br);
 pair(15,op=='+'?0x58:op=='-'?0x5c:op=='*'?0x59:0x5e);byte(regMod(rd,br));
 finishFP(i,rd);return 1;
}
static int directCopy(int i){
 Node*t=ir+i;int a=t->a,op=t->op,d=op==EDGE?(int)t->v:i;
 if(op!=EDGE&&op!=CAST)return 0;
 if(op==EDGE&&(!ir[d].live||!locations[d].last)){cached=0;return 1;}
 int rd=gpLocation(d),fp=fpLocation(d),as=gpLocation(a),af=fpLocation(a);
 if(rd<0&&fp<0&&as<0&&af<0)return 0;
 if(op==CAST&&real(t->t)!=real(ir[a].t))return 0;
 if(op==CAST&&real(t->t)&&t->t!=ir[a].t&&(t->t==F32||ir[a].t==F32))return 0;
 if(op==CAST){
  if(real(t->t)){
   if(fp<0)fp=0;
   readFP(a,fp);finishFP(i,fp);
  }else{
   if(rd<0)rd=0;
   if(fitsCast&&fitsCast[i]){
    readGP(a,rd);finishGP(i,rd,1);return 1;
   }
   int src=knownGP(a),type=underlying(t->t);
   // A 32-bit move zeroes the high half. MOVSXD can copy and sign
   // extend in one instruction, including when the source is RAX.
   if(src>=0&&src!=rd&&t->t!=ir[a].t&&
      (type==INT||type==LONG||type==UINT||type==ULONG)){
    int sign=!uns(type)&&!lowOnly[i];
    rex(sign,rd,src);pair(sign?0x63:0x8b,regMod(rd,src));
    finishGP(i,rd,1);
   }else{
    readGP(a,rd);finishGP(i,rd,t->t==ir[a].t);
   }
  }
  return 1;
 }
 if(rd>=0)readGP(a,rd);
 else if(fp>=0)readFP(a,fp);
 else if(as>=0)stackop(0x89,as,slotOffset(d));
 else if(af>=0){
  byte(0x66);rex(0,af,0);pair(15,0xd6);rspOperand(af,slotOffset(d));
 }else return 0;
 cached=0;return 1;
}
static int directCode(int i,B*fuse){
 if(!locations||!compactCode())return 0;
 Node*t=ir+i;int rd=gpLocation(i),fp=fpLocation(i);
 if((useDirectRegisters||useCopyCoalescing)&&directCopy(i))return 1;
 if(!useDirectRegisters)return 0;
 switch(t->op){
 case K:if(rd>=0){immRegister(rd,norm(t->v,t->t));cached=0;return 1;}break;
 case ARG:
  if(rd>=0){
   stackop(0x8b,rd,frame+8+abi->slotBytes*t->v);
   if(t->t==BOOL)widenReg(UC,rd);
   finishGP(i,rd,0);return 1;
  }
  if(fp>=0){
   byte(t->t==F32?0xf3:0xf2);rex(0,fp,0);pair(15,0x10);rspOperand(fp,frame+8+abi->slotBytes*t->v);cached=0;return 1;
  }
  break;
 case GLOBAL:case FADDR:
  if(rd>=0){
   rex(1,rd,0);pair(0x8d,5+8*(rd&7));
   if(t->op==GLOBAL)reference(t->v);
   else{
    fix=growTable(fix,nfix,&fixCap,sizeof *fix);
    fix[nfix++]=(Symbol){t->s,pos,-1};word(0);
   }
   cached=0;return 1;
  }
  break;
 case LOAD:return directLoad(i);
 case STORE:return directStore(t);
 case JZ:
  if(!(fuse&&fuse[i]==2)&&gpLocation(t->a)>=0){
   int r=gpLocation(t->a);rex(1,r,r);pair(0x85,regMod(r,r));
   localBranch(4,(Label*)t->v);cached=0;return 1;
  }
  break;
 case RET:
  if(real(ir[t->a].t)&&fpLocation(t->a)>=0&&!t->v){
   fpMove(0,fpLocation(t->a));emitReturn();return 1;
  }
  break;
 default:
  if(directComparison(i,fuse&&fuse[i]))return 1;
  if(directFloat(i))return 1;
  if(directBinary(i))return 1;
 }
 return 0;
}

// A single-use address immediately consumed by an integer load can use
// the load's SIB byte. No intervening definition may clobber either input.
static int indexedLoad(int i,int base,int index,int scale){
 int type=underlying(ir[i].t);
 if((!integral(type)&&!pointer(type))||widths[type]||type==BOOL)return 0;
 int rd=gpLocation(i),n=ty[type].size,sign=integral(type)&&!uns(type);
 if(rd<0)rd=0;
 int disp=addressDisp[i];
 int mod=!disp&&(base&7)!=5?0:disp>=-128&&disp<=127?1:2;
 int prefix=0x40+8*(n==8||sign)+4*(rd>=8)+2*(index>=8)+(base>=8);
 if(prefix!=0x40)byte(prefix);
 if(n==1||n==2)pair(15,(sign?0xbe:0xb6)+(n==2));
 else byte(n==4&&sign?0x63:0x8b);
 pair(64*mod+8*(rd&7)+4,64*scale+8*(index&7)+(base&7));
 if(mod==1)byte(disp);
 if(mod==2)word(disp);
 finishGP(i,rd,1);return 1;
}
