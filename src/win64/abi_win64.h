// Microsoft x64 record layout, optional pack limit. The record size already
// includes the entire active allocation unit, even if only one bit is used.


static void winField(Type *r, Field *f, int un, int bit, BitRun *run,int limit){
 int size=ty[f->t].size, al=ty[f->t].al;
 if(limit&&al>limit)al=limit;
 if(f->alignment){
  if(bit||f->alignment<al)fail("invalid member alignment");
  al=f->alignment;
 }
 if(!al || size>DATA_LIMIT-r->size)fail("invalid member size");
 if(bit && !f->width){
  // A zero-width field only has an effect immediately after a bit-field.
  if(!run->bytes)return;
  run->bytes=0;
  if(un){
   if(size>r->size)r->size=size;
  }else{
   r->size=align(r->size,al);
   if(al>r->al)r->al=al;
  }
  return;
 }
 if(!un && bit && run->bytes==size && run->taken+f->width<=8*size){
  f->off=run->start;
  f->shift=run->taken;
  run->taken+=f->width;
  return;
 }
 f->off=un?0:align(r->size,al);
 if(!un || !bit){
  if(al>r->al)r->al=al;
 }
 if(f->off+size>r->size)r->size=f->off+size;
 *run=(BitRun){bit?size:0,f->off,f->width};
}

static int winCarrier(int t){

 switch(ty[t].size){
 case 0:fail("incomplete aggregate in function ABI");return 0;
 case 1:return UC;
 case 2:return US;
 case 4:return UINT;
 case 8:return U64;
 default:return ptr(t);
 }
}

static void winEntry(char*s,int t,int n,int*params,int varargs){
 if(EQ(s,"main")||EQ(s,"wmain")){
  int ch=EQ(s,"main")?CHAR:model->wideType;
  if(t!=INT||varargs||(n!=0&&n!=2)||(n==2&&(params[0]!=INT||!compatible(params[1],ptr(ptr(ch))))))fail("invalid console entry signature");
 }
 if(EQ(s,"WinMain")||EQ(s,"wWinMain")){
  int ch=EQ(s,"WinMain")?CHAR:model->wideType;
  if(t!=INT||varargs||n!=4||ty[params[0]].k!=PTR||ty[params[1]].k!=PTR||!compatible(params[2],ptr(ch))||params[3]!=INT)fail("invalid GUI entry signature");
 }
}
