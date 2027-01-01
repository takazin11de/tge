// Operands are already sign- or zero-extended to 64 bits. RAX holds x.
// Only replace multiplication when one short shift/add/LEA suffices.
static int constOp(Node*n){
 if(!optLevel||n->op==K||!n->b||ir[n->b].op!=K||!integral(n->t))return 0;
 if(n->op!='*'&&n->op!='/'&&n->op!='%')return 0;
 W d=ir[n->b].v;if(!d)return 0;
 if(n->op=='*')return !(d&(d-1))||d==3||d==5||d==9;
 if(!uns(n->t)&&(d>>63))d=0-d;
 return !(d&(d-1))||optLevel>=2;
}
static int floorLogWord(W d){int k=0;while(d>>=1)k++;return k;}
static void shiftAX(int mode,int k){
 if(k){pair(0x48,0xc1);pair(mode,k);}
}
static void immediateR10(W v){immRegister(10,v);}
// For d not a power of two, derive floor(2^(64+k)/d) and its remainder.
// Start at 2^64 using only native 64-bit division (no compiler runtime).
static W reciprocal(W d,int k,int*adjust){
 W q=~0ULL/d,r=~0ULL%d;
 if(++r==d){q++;r=0;}
 for(int i=0;i<k;i++){
  q<<=1;
  if(r>=d-r){q++;r-=d-r;}else r+=r;
 }
 *adjust=d-r>=(1ULL<<k);
 if(*adjust)q=q+q+(r>=d-r);
 return q+1;
}
static void magnitudeAX(void){
 // R9 is the original sign mask. This also handles INT64_MIN.
 byte(0x4c);pair(0x31,0xc8); // xor rax,r9
 byte(0x4c);pair(0x29,0xc8); // sub rax,r9
}
static void constantCode(Node*n){
 W original=ir[n->b].v,d=original;
 if(n->op=='*'){
  if(d==2){byte(0x48);pair(1,0xc0);}
  else if(d==3||d==5||d==9){
   pair(0x48,0x8d);pair(4,d==3?0x40:d==5?0x80:0xc0); // lea rax,[rax+rax*scale]
  }else shiftAX(0xe0,floorLogWord(d));
  return;
 }
 int sign=!uns(n->t),negative=sign&&(d>>63),rem=n->op=='%';
 if(negative)d=0-d;
 int k=floorLogWord(d);
 if(rem&&!sign&&!(d&(d-1))){
  if(d<=0x80000000ULL){pair(0x48,0x25);word(d-1);}
  else{shiftAX(0xe0,64-k);shiftAX(0xe8,64-k);}
  return;
 }
 if(rem){byte(0x49);pair(0x89,0xc0);} // mov r8,rax
 if(!(d&(d-1))){
  if(sign&&k){
   pair(0x48,0x99); // cqo
   pair(0x48,0xc1);pair(0xea,64-k); // bias negative x by 2^k-1
   byte(0x48);pair(1,0xd0);
  }
  shiftAX(sign?0xf8:0xe8,k);
  // x % (+/-2^k) has the sign of x, independent of the divisor sign.
  if(rem){
   shiftAX(0xe0,k);
   byte(0x49);pair(0x29,0xc0);
   byte(0x4c);pair(0x89,0xc0);
   return;
  }
 }else{
  if(sign){
   byte(0x49);pair(0x89,0xc1); // mov r9,rax
   pair(0x49,0xc1);pair(0xf9,63);
   magnitudeAX();
  }
  int adjust;W magic=reciprocal(d,k,&adjust);
  if(adjust){byte(0x49);pair(0x89,0xc3);} // mov r11,rax
  immediateR10(magic);
  byte(0x49);pair(0xf7,0xe2); // mul r10 -> rdx:rax
  if(adjust){
   byte(0x49);pair(0x29,0xd3); // sub r11,rdx
   byte(0x49);pair(0xd1,0xeb);
   byte(0x4c);pair(1,0xda);    // add rdx,r11
  }
  byte(0x48);pair(0x89,0xd0); // mov rax,rdx
  shiftAX(0xe8,k);
  if(sign)magnitudeAX();
 }
 if(negative){byte(0x48);pair(0xf7,0xd8);}
 if(rem){
  immediateR10(original);
  pair(0x49,15);pair(0xaf,0xc2); // imul rax,r10
  byte(0x49);pair(0x29,0xc0); // sub r8,rax
  byte(0x4c);pair(0x89,0xc0); // mov rax,r8
 }
}
