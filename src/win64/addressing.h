// Address selection precedes liveness so the allocator sees the actual
// operands, including an index which survives until the final LEA.
static int *addressDisp;
static B *addressScale;
static int fullAddress(int t){return pointer(t)||t==I64||t==U64;}
static int addressSource(int a){
 while(ir[a].op==CAST&&!ir[a].live&&fullAddress(ir[a].t)&&
       fullAddress(ir[ir[a].a].t))a=ir[a].a;
 return a;
}
static void selectAddresses(void){
 addressDisp=mem((count+1)*sizeof(int));
 addressScale=mem(count+1);
 for(int i=1;i<=count;i++){
  Node*t=ir+i;
  if(t->op==LOAD||t->op==STORE){
   int a=addressSource(t->a);
   W disp=0;
   // Fold signed displacements without changing RIP-relative relocation
   // targets. Keep object boundaries visible to section collection.
   for(int depth=0;depth<8;depth++){
    Node*p=ir+a;
    if((p->op!='+'&&p->op!='-')||!fullAddress(p->t)||
       !fullAddress(ir[p->a].t)||ir[p->b].op!=K)break;
    int base=addressSource(p->a);
    if(ir[base].op==GLOBAL)break;
    W d=disp+(p->op=='+'?ir[p->b].v:0-ir[p->b].v);
    if(!signedWord(d))break;
    if(ir[base].op==ADDR&&(d>960000||d>(W)locals))break;
    a=base;disp=d;
   }
   t->a=a;addressDisp[i]=(int)disp;
  }else if(t->op=='+'&&fullAddress(t->t)&&fullAddress(ir[t->a].t)){
   Node*m=ir+t->b;
   if((m->op!='*'&&m->op!=SHL)||!fullAddress(m->t)||
      !fullAddress(ir[m->a].t)||ir[m->a].op==K||ir[m->b].op!=K)continue;
   W k=ir[m->b].v;
   if(m->op==SHL){if(k<1||k>3)continue;k=1ULL<<k;}
   if(k!=2&&k!=4&&k!=8)continue;
   t->b=m->a;addressScale[i]=k==2?1:k==4?2:3;
  }
 }
}
static void displacedOperand(int reg,int base,int disp){
 int rm=base&7,mode=!disp&&rm!=5?0:disp>=-128&&disp<=127?1:2;
 byte(64*mode+8*(reg&7)+(rm==4?4:rm));
 if(rm==4)byte(0x24);
 if(mode==1)byte(disp);
 if(mode==2)word(disp);
}
