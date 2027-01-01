// Fold fixed-frame and RIP-relative addresses into loads/stores.
static int directMemory(Node*t){
 return compactCode()&&(t->op==LOAD||t->op==STORE)&&t->a&&
  (ir[t->a].op==ADDR||ir[t->a].op==GLOBAL);
}
static int immediateStore(Node*t){
 if(!compactCode()||t->op!=STORE||ir[t->b].op!=K)return 0;
 if(ir[t->a].op==GLOBAL)return 0; // RIP-relative REL32 has no trailing immediate.
 int n=ty[ir[t->b].t].size;
 return n==1||n==2||n==4||(n==8&&signedWord(ir[t->b].v));
}
