// Type identity is independent of representation. Ranks distinguish equal-width standard integers.
enum { Q_ATOMIC=8 };
static int pointer(int t){return ty[t].k==PTR;}
static int integral(int t){return enumBase[t]|| (t>=BOOL&&t<=U64)||widths[t];}
static int precision(int t){return widths[t]?widths[t]:ty[t].size*8;}
static int promote(int t){t=underlying(t);return t>=BOOL&&t<INT?INT:t;}
static int rankOf(int t){
 if(widths[t])return widths[t]*4;
 if(t==LONG||t==ULONG)return precision(t)*4+2;
 if(t==I64||t==U64)return precision(t)*4+3;
 return precision(t)*4+1;
}
static int unsignedType(int t){
 if(widths[t])return bitType(widths[t],1);
 return uns(t)?t:t+1;
}
static int common(int a,int b){
 if((!real(a)&&!integral(a))||(!real(b)&&!integral(b)))fail("arithmetic operands required");
 if(real(a)||real(b))return !real(a)?b:!real(b)?a:a>b?a:b;
 if(!integral(a)||!integral(b))fail("arithmetic operands required");
 a=promote(a);b=promote(b);
 if(rankOf(a)<rankOf(b)){int tmp=a;a=b;b=tmp;}
 if(uns(a)==uns(b)||uns(a))return a;
 if(precision(a)>precision(b))return a;
 return unsignedType(a);
}
// Function types have a private REC identity; their signatures live in parse.h.
static int mergeSignature(int,int,int);
static int compatible(int a,int b){
 if(a!=b&&(cxBase[a]||cxBase[b]))return 0;
 if(a!=b&&ty[a].k==REC&&ty[b].k==REC)return !!mergeSignature(a,b,0);
 if(a==b)return 1;
 if(enumBase[a]||enumBase[b])return enumBase[a]==b||enumBase[b]==a;
 if(ty[a].k!=ty[b].k)return 0;
 if(ty[a].k==ARR)
  return (!ty[a].size||!ty[b].size||ty[a].size==ty[b].size)&&compatible(ty[a].base,ty[b].base);
 if(pointer(a))return pointeeQual[a]==pointeeQual[b]&&compatible(ty[a].base,ty[b].base);
 return 0;
}
// Merge only after checking compatibility. Keep the active runtime stride
// when no constant bound is available. Never modify shared typedef nodes.
static int composite(int a,int b){
 if(a==b)return a;
 if(!compatible(a,b))fail("incompatible composite type");
 if(enumBase[a]||enumBase[b])return enumBase[a]?a:b;
 if(pointer(a))return ptrq(composite(ty[a].base,ty[b].base),pointeeQual[a]);
 if(ty[a].k==REC)return mergeSignature(a,b,1);
 if(ty[a].k!=ARR)return a;
 int chosen=ty[b].size?b:ty[a].size?a:
            (stride[b]||(boundExpr[b]&&*boundExpr[b]))?b:a;
 int inner=composite(ty[a].base,ty[b].base);
 if(inner==ty[chosen].base)return chosen;
 if(stride[chosen]||boundExpr[chosen]){
  if(nt>=32000)fail("array types");
  int k=nt++;ty[k]=ty[chosen];ty[k].base=inner;
  stride[k]=stride[chosen];boundExpr[k]=boundExpr[chosen];return k;
 }
 int n=ty[chosen].size?ty[chosen].size/ty[ty[chosen].base].size:0;
 return type(ARR,inner,n);
}
static int isNull(int r){
 int t=ir[r].t;
 return t==NULLTYPE||(ir[r].op==K&&!ir[r].v&&
        (integral(t)||(pointer(t)&&ty[t].base==VOID)));
}
static int pointerMatch(int a,int b){
 int x=ty[a].base,y=ty[b].base;
 return (compatible(x,y)&&!((pointeeQual[a]^pointeeQual[b])&Q_ATOMIC))||((x==VOID||y==VOID)&&!functionPointer[a]&&!functionPointer[b]);
}
static int implicit(int r,int t){
 int a=ir[r].t;
 if(a==t)return r;
 if(t==VOID||a==VOID)fail("void value used");
 if(pointer(t)){
  if(!isNull(r)){
   if(!pointer(a)||!pointerMatch(a,t))fail("incompatible pointer conversion");
   if(pointeeQual[a]&~pointeeQual[t])fail("discarding pointer qualifiers");
  }
 }else if(t==NULLTYPE){
  if(!isNull(r))fail("expected null pointer constant");
 }else if((pointer(a)||a==NULLTYPE)&&t!=BOOL)fail("pointer assigned to arithmetic type");
 return cast(r,t);
}
static int conditionalType(int a,int b,int nullA,int nullB){
 if(a==b&&(!integral(a)||a==NULLTYPE))return a;
 if(pointer(a)&&nullB)return a;
 if(pointer(b)&&nullA)return b;
 if(pointer(a)&&pointer(b)&&pointerMatch(a,b)){
  int t=ty[a].base==VOID||ty[b].base==VOID?VOID:composite(ty[a].base,ty[b].base);
  return ptrq(t,pointeeQual[a]|pointeeQual[b]);
 }
 if(a==NULLTYPE&&nullB)return a;
 if(b==NULLTYPE&&nullA)return b;
 return common(a,b);
}
