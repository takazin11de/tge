static int unitType(Field *f){
 switch(ty[f->t].size){
 case 1:return UC;
 case 2:return US;
 case 4:return UINT;
 default:return U64;
 }
}
static W fieldMask(Field *f){
 return ~0ULL>>(64-f->width);
}

// The address in a bit-field Expr refers to the raw unsigned storage
// unit. In particular a bool load must not normalize the whole byte.
static int extractField(Field *f,int raw){
 int bits=cast(raw,U64);
 if(f->shift)bits=bin(SHR,bits,num(f->shift));
 if(f->width!=64){
  bits=bin('&',bits,cn(U64,fieldMask(f)));
  if(!uns(f->t)){
   // Sign-extend from the field's sign bit without a shift by 64.
   int sign=cn(U64,1ULL<<(f->width-1));
   bits=bin('-',bin('^',bits,sign),sign);
  }
 }
 return cast(bits,f->t);
}
static int fieldWrite(Expr x,int rhs,int old){
 Field *f=x.field;
 W mask=fieldMask(f);
 int bits=cast(cast(rhs,f->t),U64);
 if(f->width!=64)bits=bin('&',bits,cn(U64,mask));
 int shifted=f->shift?bin(SHL,bits,num(f->shift)):bits;
 int result=extractField(f,shifted);
 if(f->width<8*ty[f->t].size){
  if(!old)old=load(x.a);
  int keep=bin('&',cast(old,U64),cn(U64,~(mask<<f->shift)));
  shifted=bin('|',keep,shifted);
 }
 store(x.a,shifted);
 return result;
}
static Expr member(int base,Field*f,int ro){
 int a=offset(base,f->width?unitType(f):f->t,f->off);
 if(f->atomic)a=cast(a,ptrq(f->t,Q_ATOMIC));
 return (Expr){0,a,f->t,ro||f->ro,f->width?f:0,f->vol,0};
}
static int readExpr(Expr x,int raw){
 if(x.r)return x.r;
 if(wideType(x.t))fail("128-bit value requires a typed conversion");
 if(ty[x.t].k==ARR)return cast(x.a,ptrq(ty[x.t].base,(x.ro==1)|2*x.vol|(pointeeQual[ir[x.a].t]&Q_ATOMIC)));
 if(!raw&&x.ro==1&&ty[x.t].k!=REC){
  int t=x.field?unitType(x.field):x.t,n=ty[t].size,at=imageOffset(x.a,n);
  if(at>=0){
   W bits=0;for(int j=0;j<n;j++)bits|=(W)data[at+j]<<(8*j);
   raw=cn(t,bits);
  }
 }
 if(!raw)raw=load(x.a);
 if(x.vol)ir[raw].live=1;
 return x.field?extractField(x.field,raw):raw;
}
static int value(Expr x){return readExpr(x,0);}
static int promoteField(Expr x,int r){
 if(!x.field||widths[x.t])return r;
 // Windows x64: choose the promoted type from the field's effective range.
 if(x.field->width<32)return cast(r,INT);
 if(x.field->width==32)return cast(r,uns(x.t)?UINT:INT);
 return r;
}
static int promoted(Expr x){return promoteField(x,value(x));}
static void staticField(Field*f,int off,int r){
 r=cast(r,f->t);
 if(ir[r].op!=K)fail("constant bit-field initializer required");
 W mask=fieldMask(f)<<f->shift;
 W bits=(ir[r].v<<f->shift)&mask;
 for(int i=0;i<ty[f->t].size;i++){
  int shift=8*i;
  data[off+i]=(B)((data[off+i]&~(mask>>shift))|(bits>>shift));
 }
}
