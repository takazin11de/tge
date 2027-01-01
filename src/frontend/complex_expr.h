// Lower each complex operation to two scalar IR values. Only memory and
// calling conventions use the record carrier of the corresponding size.
static int cxPart(Expr x,int imag){
 x=atomicSnapshot(x);
 int b=cxBase[x.t];
 if(!b){
  if(!real(x.t)&&!integral(x.t))fail("complex arithmetic requires numbers");
  return imag?num(0):value(x);
 }
 if(imaginaryType[x.t]){
  if(!imag)return cn(b,0);
  imag=0;
 }
 int n=ty[b].size,at=imageOffset(x.a,ty[x.t].size);
 if(at>=0){
  W bits=0;
  for(int i=0;i<n;i++)bits|=(W)data[at+imag*n+i]<<(8*i);
  return cn(b,bits);
 }
 int r=load(offset(x.a,b,imag*n));if(x.vol)ir[r].live=1;
 return r;
}
static Expr cxMake(int b,int re,int im){
 int t=cxType(b),n=ty[b].size;
 re=cast(re,b);im=cast(im,b);
 if(ir[re].op==K&&ir[im].op==K){
  int at=reserve(2*n),a=global(t,at);
  for(int i=0;i<n;i++){
   data[at+i]=ir[re].v>>(8*i);data[at+n+i]=ir[im].v>>(8*i);
  }
  markImage(a,at,2*n);return obj(a,TEMPORARY);
 }
 int a=temporaryRecord(t);
 store(offset(a,b,0),re);store(offset(a,b,n),im);
 return obj(a,TEMPORARY);
}
static Expr imMake(int b,int coefficient){
 int t=imType(b),n=ty[b].size,r=cast(coefficient,b);
 if(ir[r].op==K){
  int at=reserve(n),a=global(t,at);
  for(int i=0;i<n;i++)data[at+i]=ir[r].v>>(8*i);
  markImage(a,at,n);return obj(a,TEMPORARY);
 }
 int a=temporaryRecord(t);store(offset(a,b,0),r);
 return obj(a,TEMPORARY);
}
static int cxTruth(Expr x){
 if(wideType(x.t))return wideTruth(x);
 x=atomicSnapshot(x);
 if(!cxBase[x.t])return truth(value(x));
 int a=truth(cxPart(x,0)),b=truth(cxPart(x,1));
 return bin('|',a,b);
}
static Expr cxConvert(int t,Expr x){
 x=atomicSnapshot(x);
 if(cxBase[t]){
  if(t==x.t)return x;
  if(imaginaryType[t])return imMake(cxBase[t],cxPart(x,1));
  int a=cxPart(x,0),b=cxPart(x,1);
  return cxMake(cxBase[t],a,b);
 }
 if(!integral(t)&&!real(t))fail("invalid complex conversion");
 return val(cast(t==BOOL?cxTruth(x):cxPart(x,0),t));
}
static int cxNeg(int r){
 int t=ir[r].t;
 return ir[r].op==K?cn(t,ir[r].v^signbitof(t)):emit(NEG,t,r,0,0);
}
static int cxCommon(int a,int b){
 int t=common(cxBase[a]?cxBase[a]:a,cxBase[b]?cxBase[b]:b);
 return imaginaryType[a]&&imaginaryType[b]?imType(t):cxType(t);
}
static Expr cxBinary(int op,Expr x,Expr y){
 x=atomicSnapshot(x);y=atomicSnapshot(y);
 int l=cxBase[x.t],r=cxBase[y.t],t=common(l?l:x.t,r?r:y.t);
 int a=cast(cxPart(x,0),t),b=cast(cxPart(x,1),t);
 int c=cast(cxPart(y,0),t),d=cast(cxPart(y,1),t);
 if(op==EE||op==NE)return val(bin(op==EE?'&':'|',bin(op,a,c),bin(op,b,d)));
 int ix=imaginaryType[x.t],iy=imaginaryType[y.t];
 if(op=='+'||op=='-'){
  if(ix&&iy)return imMake(t,bin(op,b,d));
  int re=ix?(op=='-'?cxNeg(c):c):iy?a:bin(op,a,c);
  int im=!r?b:!l?(op=='-'?cxNeg(d):d):bin(op,b,d);
  return cxMake(t,re,im);
 }
 if(op=='*'||op=='/'){
  if(ix&&iy)return val(op=='*'?cxNeg(bin('*',b,d)):bin('/',b,d));
  if(ix&&!r)return imMake(t,bin(op,b,c));
  if(!l&&iy)return imMake(t,op=='*'?bin('*',a,d):cxNeg(bin('/',a,d)));
  if(iy)return cxMake(t,op=='*'?cxNeg(bin('*',b,d)):bin('/',b,d),
                     op=='*'?bin('*',a,d):cxNeg(bin('/',a,d)));
  if(ix&&op=='*')return cxMake(t,cxNeg(bin('*',b,d)),bin('*',b,c));
 }
 if(op=='*'&&!l)return cxMake(t,bin('*',a,c),bin('*',a,d));
 if((op=='*'||op=='/')&&!r)return cxMake(t,bin(op,a,c),bin(op,b,c));
 if(op=='*')return cxMake(t,bin('-',bin('*',a,c),bin('*',b,d)),bin('+',bin('*',a,d),bin('*',b,c)));
 if(op=='/'){
  // Divide all components by the dominant denominator component first.
  // This keeps the sum of squares in [1,2] for finite nonzero divisors.
  int nd=cxNeg(d);
  int large=bin('|',bin('&',bin(GE,c,d),bin(GE,c,nd)),bin('&',bin(LE,c,d),bin(LE,c,nd)));
  int scale;
  if(ir[large].op==K)scale=ir[large].v?c:d;
  else{
   Label*other=label(),*done=label();
   branch(JZ,large,other);int first=edge(c);jump(done);
   here(other);int second=edge(d);here(done);scale=join(first,second);
  }
  a=bin('/',a,scale);b=bin('/',b,scale);c=bin('/',c,scale);d=bin('/',d,scale);
  int den=bin('+',bin('*',c,c),bin('*',d,d));
  int re=bin('+',bin('*',a,c),bin('*',b,d));
  int im=bin('-',bin('*',b,c),bin('*',a,d));
  return cxMake(t,bin('/',re,den),bin('/',im,den));
 }
 fail("invalid complex operator");return x;
}
