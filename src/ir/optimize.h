// Run only on complete functions, after all C constant-expression checks.
// Keep indices stable so branches and incoming SSA copies remain valid.
static int optLevel,compactValues=1;
static int abiColors=1,reuseSpills=1,tailCalls=1;
static int useMem2reg=1;
static int useCSE=1,useGVN=1,reportGVN;
static int useColoring=1;
static int allocationMode=-1;
static int useSpillCost=1,regallocReport;
static int useShortCode=1;
static int useDirectRegisters=1,useCopyCoalescing=1;
static int compactFrames=1,foldAddresses=1;
static int optOption(char*s){
 if(EQ(s,"-fno-compact-frames")||EQ(s,"-fcompact-frames")){compactFrames=EQ(s,"-fcompact-frames");return 1;}
 if(EQ(s,"-fno-fold-addresses")||EQ(s,"-ffold-addresses")){foldAddresses=EQ(s,"-ffold-addresses");return 1;}
 if(EQ(s,"-fcompact-values")||EQ(s,"-fno-compact-values")){compactValues=EQ(s,"-fcompact-values");return 1;}
 if(EQ(s,"-fno-abi-colors")||EQ(s,"-fabi-colors")){abiColors=EQ(s,"-fabi-colors");return 1;}
 if(EQ(s,"-fno-spill-reuse")||EQ(s,"-fspill-reuse")){reuseSpills=EQ(s,"-fspill-reuse");return 1;}
 if(EQ(s,"-fno-optimize-sibling-calls")||EQ(s,"-foptimize-sibling-calls")){tailCalls=EQ(s,"-foptimize-sibling-calls");return 1;}
 if(EQ(s,"-fcse")||EQ(s,"-fno-cse")){useCSE=EQ(s,"-fcse");return 1;}
 if(EQ(s,"-fgvn")||EQ(s,"-fno-gvn")){useGVN=EQ(s,"-fgvn");return 1;}
 if(EQ(s,"-fgvn-report")){reportGVN=1;return 1;}
 if(EQ(s,"-fmem2reg")||EQ(s,"-fno-mem2reg")){useMem2reg=EQ(s,"-fmem2reg");return 1;}
 if(EQ(s,"-fdirect-register-code")||EQ(s,"-fno-direct-register-code")){useDirectRegisters=EQ(s,"-fdirect-register-code");return 1;}
 if(EQ(s,"-fcopy-coalescing")||EQ(s,"-fno-copy-coalescing")){useCopyCoalescing=EQ(s,"-fcopy-coalescing");return 1;}
 if(EQ(s,"-fspill-cost")||EQ(s,"-fno-spill-cost")){useSpillCost=EQ(s,"-fspill-cost");return 1;}
 if(EQ(s,"-fregalloc-report")){regallocReport=1;return 1;}
 if(EQ(s,"-flocal-register-allocation")||EQ(s,"-fglobal-register-allocation")){allocationMode=EQ(s,"-fglobal-register-allocation");return 1;}
 if(EQ(s,"-fno-compact-code")||EQ(s,"-fcompact-code")){useShortCode=EQ(s,"-fcompact-code");return 1;}
 if(EQ(s,"-fno-graph-coloring")||EQ(s,"-fgraph-coloring")){useColoring=EQ(s,"-fgraph-coloring");return 1;}
 if(strncmp(s,"-O",2))return 0;
 if(!s[2])optLevel=1;
 else if(s[2]>='0'&&s[2]<='2'&&!s[3])optLevel=s[2]-'0';
 else fail("expected -O0, -O1 or -O2");
 return 1;
}
static void setConstant(Node*n,W value){
 *n=(Node){.op=K,.t=n->t,.v=norm(value,n->t)};
}
static int canFold(int op,int t,W x,W y){
 int bits=precision(t);
 if(bits<1||bits>64)return 0;
 if((op=='/'||op=='%')&&!y)return 0;
 if((op==SHL||op==SHR)&&y>=(W)bits)return 0;
 if(uns(t))return 1;
 __int128 lo=-((__int128)1<<(bits-1)),hi=-lo-1;
 __int128 a=(long long)x,b=(long long)y,r=0;
 if((op=='/'||op=='%')&&a==lo&&b==-1)return 0;
 if(op=='+')r=a+b;
 if(op=='-')r=a-b;
 if(op=='*')r=a*b;
 if(op==SHL){if(a<0)return 0;r=a<<y;}
 return r>=lo&&r<=hi;
}
static void foldIR(void){
 if(!optLevel)return;
 for(int i=1;i<=count;i++){
  Node*n=&ir[i];int op=n->op;
  if(!integral(n->t)||!n->a||op==K)continue;
  Node*a=&ir[n->a];
  if(!integral(a->t))continue;
  if(op==CAST&&a->op==K){setConstant(n,a->v);continue;}
  if(!n->b)continue;
  Node*b=&ir[n->b];
  if(!integral(b->t))continue;
  if(op==PHI){
   if(a->op==K&&b->op==K&&a->v==b->v)setConstant(n,a->v);
   continue;
  }
  if(!(comparison(op)||op==SHL||op==SHR||
       (op>0&&op<128&&strchr("+-*/%&|^",(char)op))))continue;
  if(a->op==K&&b->op==K){
   if(canFold(op,a->t,a->v,b->v))setConstant(n,calculate(op,a->t,a->v,b->v));
   continue;
  }
  if(a->op==K&&(op=='*'||op=='+'||op=='&'||op=='|'||op=='^')){
   int r=n->a;n->a=n->b;n->b=r;a=&ir[n->a];b=&ir[n->b];
  }
  if(b->op!=K||a->t!=n->t)continue;
  W v=b->v;
  if((!v&&(op=='+'||op=='-'||op=='|'||op=='^'||op==SHL||op==SHR))||
     (v==1&&(op=='*'||op=='/'))||(op=='&'&&v==norm(~0ULL,n->t))){
   n->op=CAST;n->b=0;
  }else if((!v&&(op=='*'||op=='&'))||(v==1&&op=='%')){
   setConstant(n,0);
  }
 }
 for(int i=1;i<=count;i++)
  if(ir[i].op==EDGE&&ir[ir[i].v].op==K)ir[i]=(Node){.op=K,.t=VOID};
 verifyIR();verifyFlow();
}

#include "promote.h"
#include "sccp.h"
#include "eliminate.h"
#include "mem2reg.h"
#include "gvn.h"
static void optimizeIR(void){
 if(!optLevel)return;
 for(int i=1;i<=count;i++)if(ir[i].op==PHI&&ir[i].v){
  if(optLevel>=2){valueNumbering();verifyIR();verifyFlow();}
  return;
 }
 foldIR();
 if(optLevel<2||!count)return;
 // A returns-twice call has a hidden incoming control edge.
 for(int i=1;i<=count;i++)if(ir[i].op==SAVE_CONTEXT||ir[i].op==RESTORE_CONTEXT)return;
 CFG g=buildCFG();pruneBlocks(&g);
 if(useMem2reg)promoteSlots(&g);
 forwardCopies();propagate(&g);dropCFG(&g);
 for(int pass=0;pass<4;pass++){
  CFG flow=buildCFG();pruneBlocks(&flow);sweepIR();
  int removed=deadStores(&flow);
  if(removed)sweepIR();
  int changed=pruneControl(&flow);dropCFG(&flow);
  if(!changed&&!removed)break;
 }
 CFG end=buildCFG();pruneBlocks(&end);dropCFG(&end);sweepIR();compactIR();
 if(useMem2reg&&count)promoteSSA();
 valueNumbering();
 verifyIR();verifyFlow();
}
