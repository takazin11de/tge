// Build checked arithmetic in a pair of 64-bit virtual registers.
// The result fits iff sign/zero extension of the stored value restores both halves.
static int highWord(int r){
 if(uns(ir[r].t))return cn(U64,0);
 return cast(bin(SHR,cast(r,I64),num(63)),U64);
}
static int checkedType(int t){return t>=SC&&t<=U64;}
static int checked(int op){
 need("(");int dst=assign();need(",");int a=assign();need(",");int b=assign();need(")");
 int t=ty[ir[dst].t].base;
 if(!pointer(ir[dst].t)||(pointeeQual[ir[dst].t]&(1|Q_ATOMIC))||!checkedType(t)||!checkedType(ir[a].t)||!checkedType(ir[b].t))fail("checked integer type");
 int x=cast(a,U64),y=cast(b,U64),hx=highWord(a),hy=highWord(b);
 int low=bin(op,x,y),hi;
 if(op=='*'){
  int upper=emit(MULHI,U64,x,y,0);
  hi=bin('-',upper,bin('+',bin('&',x,hy),bin('&',y,hx)));
 }else{
  int carry=op=='+'?bin('<',low,x):bin('<',x,y);
  hi=bin(op,bin(op,hx,hy),carry);
 }
 int out=store(dst,low);
 return cast(bin('|',bin(NE,low,cast(out,U64)),bin(NE,hi,highWord(out))),BOOL);
}
static int bits(char*name){
 need("(");int arg=assign();need(")");int t=ir[arg].t;
 if(!uns(t)||t==BOOL||ty[t].k==PTR)fail("unsigned integer expected");
 int width=widths[t]?widths[t]:ty[t].size*8;
 W mask=width==64?~0ULL:(1ULL<<width)-1;
 int x=cast(arg,U64),one=cn(U64,1);
 if(EQ(name,"has_single_bit"))return cast(bin('&',truth(x),bin(EE,bin('&',x,bin('-',x,one)),num(0))),BOOL);
 int zeros=!!strstr(name,"zero"),leading=!!strstr(name,"leading");
 if(EQ(name,"count_ones")||EQ(name,"count_zeros")){
  if(zeros)x=bin('^',x,cn(U64,mask));
  int r=cn(UINT,0);
  for(int i=0;i<width;i++)r=bin('+',r,cast(bin('&',bin(SHR,x,num(i)),one),UINT));
  return r;
 }
 int start=!strncmp(name,"first_",6);
 if(!strncmp(name,"bit_",4)){
  if(EQ(name,"bit_ceil"))x=bin('-',x,cast(truth(x),U64));
  for(int i=1;i<width;i*=2)x=bin('|',x,bin(SHR,x,num(i)));
  if(EQ(name,"bit_floor"))return cast(bin('-',x,bin(SHR,x,num(1))),t);
  if(EQ(name,"bit_ceil"))return cast(bin('+',x,one),t);
  if(!EQ(name,"bit_width"))fail(name);
  leading=zeros=1;
 }else if(!leading&&!strstr(name,"trailing"))fail(name);
 if(start==zeros)x=bin('^',x,cn(U64,mask));
 int sum=cn(UINT,0),run=cn(UINT,1);
 for(int i=0;i<width;i++){
  int bit=bin('&',bin(SHR,x,num(leading?width-1-i:i)),one);
  run=bin('&',run,bin(EE,bit,num(0)));sum=bin('+',sum,run);
 }
 if(start)return bin('*',bin('+',sum,num(1)),bin(NE,sum,num(width)));
 return EQ(name,"bit_width")?bin('-',cn(UINT,width),sum):sum;
}
