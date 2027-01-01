enum {VOID=1,BOOL,CHAR,SC,UC,SHORT,US,INT,UINT,LONG,ULONG,I64,U64,F32,F64,LD,NULLTYPE,PTR,ARR,REC};
typedef struct Field{char*s;int t,off,width,shift,ro,vol,atomic,alignment;struct Field*next;}Field;
typedef struct {int k,size,al,base;Field*fields;} Type;
static Type ty[32000];static int nt;
#include "target.h"
static void types(void){
 model=platform->model;abi=platform->calling;
 for(nt=1;nt<=NULLTYPE;nt++){
  Layout layout=model->scalar[nt];
  ty[nt]=(Type){nt,layout.size,layout.alignment,0,0};
 }
}
static int pointeeQual[32000],functionPointer[32000],stride[32000];
static char*boundExpr[32000];
static int type(int k,int b,int n){
 if(nt>=32000)fail("too many types");
 if(k==PTR){
  for(int i=NULLTYPE+1;i<nt;i++)if(ty[i].k==PTR&&ty[i].base==b&&!pointeeQual[i])return i;
  ty[nt]=(Type){k,model->scalar[PTR].size,model->scalar[PTR].alignment,b,0};
 }else if(k==ARR){
  if(n<0||!ty[b].size||n>DATA_LIMIT/ty[b].size)fail("array bound");
  ty[nt]=(Type){k,n*ty[b].size,ty[b].al,b,0};
 }else ty[nt]=(Type){REC,0,1,0,0};
 return nt++;
}
static int ptr(int b){return type(PTR,b,0);}
static int ptrq(int b,int q){
 if(!q)return ptr(b);
 for(int i=NULLTYPE+1;i<nt;i++)if(ty[i].k==PTR&&ty[i].base==b&&pointeeQual[i]==q)return i;
 int t=type(REC,0,0);ty[t]=(Type){PTR,model->scalar[PTR].size,model->scalar[PTR].alignment,b,0};pointeeQual[t]=q;return t;
}
// Bit-precise integers use the smallest addressable storage unit up to 64 bits.
static int widths[32000],unsignedBits[32000];
static int bitType(int bits,int u){
 if(bits<2-u||bits>model->maxBitInt)fail("_BitInt width");
 for(int i=NULLTYPE+1;i<nt;i++)if(widths[i]==bits&&unsignedBits[i]==u)return i;
 int t=type(REC,0,0);widths[t]=bits;unsignedBits[t]=u;
 int n=bits<=8?1:bits<=16?2:bits<=32?4:8;
 ty[t]=(Type){INT+u,n,n,0,0};return t;
}
static int enumBase[32000],enumDefined[32000];
static int underlying(int t){return enumBase[t]?enumBase[t]:t;}
static int real(int t){return t==F32||t==F64||t==LD;}
static int uns(int t){t=underlying(t);return unsignedBits[t]||t==BOOL||t==UC||t==US||t==UINT||t==ULONG||t==NULLTYPE||t==U64||ty[t].k==PTR;}
static W norm(W v,int t){
 if(t==BOOL)return !!v;
 int n=widths[t]?widths[t]:ty[t].size*8;
 if(n>=64)return v;
 if(!n)fail("incomplete type");
 W m=(1ULL<<n)-1;v&=m;
 return !uns(t)&&!real(t)&&(v>>(n-1))?v|~m:v;
}

static int wideIds[2];
static int wideKind(int u){
 if(!wideIds[u]){
  int t=type(REC,0,0);ty[t].size=16;ty[t].al=16;wideIds[u]=t;
 }
 return wideIds[u];
}
static int wideType(int t){return t&&(t==wideIds[0]||t==wideIds[1]);}
static int wideUnsigned(int t){return t&&t==wideIds[1];}
static int cxBase[32000],cxTypes[LD+1];
static int cxType(int b){
 if(!cxTypes[b]){
  int t=type(REC,0,0);
  ty[t].size=2*ty[b].size;ty[t].al=ty[b].al;
  cxBase[t]=b;cxTypes[b]=t;
 }
 return cxTypes[b];
}

static int imaginaryType[32000],imTypes[LD+1];
static int imType(int b){
 if(!imTypes[b]){
  int t=type(REC,0,0);
  ty[t].size=ty[b].size;ty[t].al=ty[b].al;
  cxBase[t]=b;imaginaryType[t]=1;imTypes[b]=t;
 }
 return imTypes[b];
}
