static void memoryOperand(Node*t,int reg){
 int d=addressDisp?addressDisp[t-ir]:0;
 if(directMemory(t)){
  Node*a=ir+t->a;
  if(a->op==ADDR)rspOperand(reg,localbase+(int)a->v+d);
  else{byte(5+8*(reg&7));reference(a->v);}
 }else displacedOperand(reg,0,d);
}
static int loadMemory(Node*t){
 int type=underlying(t->t),n=ty[type].size;
 // Bit-precise integers and bool retain explicit normalization.
 int simple=!widths[type]&&type!=BOOL;
 int sign=simple&&!uns(type)&&!real(type)&&integral(type);
 if(n==1||n==2){
  rex(sign,0,0);pair(15,(sign?0xbe:0xb6)+(n==2));
 }else if(n==4&&sign){pair(0x48,0x63);}
 else{rex(n==8,0,0);byte(0x8b);}
 memoryOperand(t,0);return simple;
}
static void storeMemory(Node*t){
 int n=ty[ir[t->b].t].size,imm=immediateStore(t);
 if(n==2)byte(0x66);
 rex(n==8,imm?0:10,0);
 byte(imm?(n==1?0xc6:0xc7):(n==1?0x88:0x89));
 memoryOperand(t,imm?0:10);
 if(imm){
  W v=ir[t->b].v;
  if(n==1)byte(v);else if(n==2)pair(v,v>>8);else word(v);
 }
}
