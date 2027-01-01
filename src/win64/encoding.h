// AMD64 short encodings. Preserve the canonical 64-bit value of IR scalars.
static int compactCode(void){return optLevel&&useShortCode;}
static int signedByte(W v){return v==(W)(long long)(signed char)v;}
static int signedWord(W v){return v==(W)(long long)(int)v;}
static void rex(int wide,int reg,int rm){
 int v=0x40+8*wide+4*(reg>=8)+(rm>=8);
 if(v!=0x40)byte(v);
}
static void immRegister(int reg,W v){
 if(compactCode()){
  if(!v){rex(0,reg,reg);pair(0x31,0xc0+9*(reg&7));return;}
  if(v<=0xffffffffULL){rex(0,0,reg);byte(0xb8+(reg&7));word(v);return;}
  if(signedWord(v)){rex(1,0,reg);pair(0xc7,0xc0+(reg&7));word(v);return;}
 }
 rex(1,0,reg);byte(0xb8+(reg&7));word(v);word(v>>32);
}
static void rspOperand(int reg,int off){
 int r=8*(reg&7);
 if(compactCode()&&!off){pair(4+r,0x24);return;}
 if(compactCode()&&signedByte((W)(long long)off)){pair(0x44+r,0x24);byte(off);return;}
 pair(0x84+r,0x24);word(off);
}
static void stackAdjust(int subtract,int bytes){
 if(compactCode()&&bytes<=127){pair(0x48,0x83);pair(subtract?0xec:0xc4,bytes);}
 else{pair(0x48,0x81);byte(subtract?0xec:0xc4);word(bytes);}
}
static int shortInteger(int t){return integral(t)&&ty[t].size<=4;}
static int immediateOp(Node*t){
 if(!compactCode()||t->op==K||!t->b||ir[t->b].op!=K||!t->a||real(ir[t->a].t))return 0;
 int op=t->op,a=ir[t->a].t;
 if(!(integral(a)||pointer(a)||a==NULLTYPE))return 0;
 W v=ir[t->b].v;
 if(op==SHL||op==SHR)return v<(W)precision(a);
 if(!(comparison(op)||op=='+'||op=='-'||op=='&'||op=='|'||op=='^'||op=='*'))return 0;
 return shortInteger(a)||signedWord(v);
}
static int conditionCode(int op,int u){
 return op==EE?4:op==NE?5:op=='<'?(u?2:12):op==GE?(u?3:13):op==LE?(u?6:14):(u?7:15);
}
// Return whether EAX has already zero-extended an unsigned 32-bit result.
static int immediateCode(Node*t){
 int op=t->op,a=ir[t->a].t,w=!shortInteger(a);
 W v=ir[t->b].v;
 if(op==SHL||op==SHR){
  // Keep the existing 64-bit shift semantics for out-of-range narrow shifts.
  int mode=op==SHL?4:uns(a)?5:7;
  rex(w,0,0);
  if(v==1)pair(0xd1,0xc0+8*mode);
  else{pair(0xc1,0xc0+8*mode);byte(v);}
 }else if(op=='*'){
  rex(w,0,0);
  if(signedByte(v)){pair(0x6b,0xc0);byte(v);}
  else{pair(0x69,0xc0);word(v);}
 }else{
  int group=op=='+'?0:op=='|'?1:op=='&'?4:op=='-'?5:op=='^'?6:7;
  rex(w,0,0);
  if(comparison(op)&&!v)pair(0x85,0xc0); // test reg,reg
  else if(signedByte(v)){pair(0x83,0xc0+8*group);byte(v);}
  else{byte(5+8*group);word(v);}
 }
 return !w&&uns(t->t)&&precision(t->t)==32;
}
