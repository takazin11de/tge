#include "../regalloc/color.h"
#include "../ir/last_use.h"
#include "../regalloc/global.h"
#include "../ir/live_ranges.h"
static ColorNode *locations;
static int gpColors[]={0,8,9,3,5,6,7,12,13,14,15};
static int fpColors[]={0,4,5,6,7,8,9,10,11,12,13,14,15};
static int localbase;
static void localAllocation(void){
 lastUses(locations);
 // R8/R9 and XMM4/XMM5 are volatile. Call setup and reciprocal division
 // may overwrite the integer pair. Keep cross-boundary values in memory.
 int boundary=count+1;
 for(int i=count;i;i--)if(ir[i].live){
  Node*t=ir+i;int op=t->op;
  // The accumulator already holds an immediately consumed first operand.
  // Calls and compare/exchange can reread that value after clobbering RAX.
  if(op!=PHI&&locations[i].last==i+1&&ir[i+1].a==i&&ir[i+1].b!=i&&
     ir[i+1].op!=CALL&&ir[i+1].op!=ACAS)locations[i].last=0;
  if(op!=ADDR&&op!=PHI&&op!=EDGE&&t->t!=VOID&&locations[i].last>i&&locations[i].last<boundary)
   locations[i].bank=real(t->t)?2:1;
  if(op==LAB||op==JMP||op==JZ||op==RET||op==CALL||op==SAVE_CONTEXT||
     op==RESTORE_CONTEXT||constOp(t))boundary=i;
 }
 int palette[]={0,2,2};colorGraph(locations,count,palette);
}
static int globalAllocation(char*name){
 if(!count)return 1;
 for(int i=1;i<=count;i++)if(ir[i].op==SAVE_CONTEXT||ir[i].op==RESTORE_CONTEXT)return 0;
 int *uses=mem((count+1)*sizeof(int)),ops[132];
 B*clobber=mem(count+1),*skip=mem(count+1);
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;int m=rangeUses(t,ops);
  for(int k=0;k<m;k++){int r=ops[k];uses[r]++;locations[r].last=i;}
  // The call clobbers both volatile banks. Only setup of three or
  // more arguments can overwrite R8/R9 before the call; XMM4/5
  // remain available to floating-point operands that die here.
  if(t->op==CALL)clobber[i]=3|(t->v>=3&&(!abiColors||optLevel<2)?4:0);
  else if(constOp(t))clobber[i]=1;
  if(t->a&&directMemory(t))skip[i]|=1;
  if(t->op!=K&&t->b&&(constOp(t)||immediateOp(t)||immediateStore(t)))skip[i]|=2;
 }
 for(int i=1;i<=count;i++)if(ir[i].live&&ir[i].op!=ADDR&&ir[i].t!=VOID&&locations[i].last){
  Node*t=ir+i;ColorNode*v=locations+i;
  if(t->op!=PHI&&uses[i]==1&&v->last==i+1&&ir[i+1].a==i&&
     ir[i+1].op!=CALL&&ir[i+1].op!=ACAS){v->last=0;continue;}
  v->bank=real(t->t)?2:1;
  v->allowed=v->bank==1?0x7feULL:0x1ffeULL;
 }
 // Arguments are prepared from right to left. Only registers already
 // written before this operand is read are forbidden for a dying value.
 if(abiColors&&optLevel>=2)for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;
  if(t->op==ARG&&locations[i].bank==1&&t->v>=2&&t->v<4)locations[i].preferred=t->v-1;
  if(t->op!=CALL||t->v<3)continue;
  W overwritten=0;
  for(int j=(int)t->v-1;j>=0;j--){
   ColorNode*a=locations+t->args[j];
   if(a->bank==1){
    a->allowed&=~overwritten;
    if(j==2||j==3)a->preferred=j-1;
   }
   if(j==2||j==3)overwritten|=1ULL<<(j-1);
  }
  if(t->a)locations[t->a].allowed&=~overwritten;
  if(t->b)locations[t->b].allowed&=~overwritten;
 }
 W volatileColors[]={0,6,6};
 int ok=globalRanges(locations,clobber,volatileColors,skip,name);free(uses);free(clobber);free(skip);return ok;
}
static int allocateWin64(char*name){
 if(!optLevel||!useColoring)return count+1;
 locations=mem((count+1)*sizeof *locations);
 if(!(allocationMode<0?optLevel>=2:allocationMode)||!globalAllocation(name)){
  if(regallocReport)printf("regalloc %s local\n",name);
  free(locations);locations=mem((count+1)*sizeof *locations);localAllocation();
 }
 int slots=0;
 for(int i=1;i<=count;i++)if(locations[i].slot>slots)slots=locations[i].slot;
 for(int i=1;i<=count;i++)if(ir[i].live&&ir[i].op!=ADDR&&!locations[i].color&&
   (locations[i].last||ir[i].op==PHI))
  locations[i].slot=locations[i].slot?locations[i].slot-1:slots++;
 return slots;
}
static int gpLocation(int i){
 return i&&locations&&locations[i].color&&locations[i].bank==1?gpColors[locations[i].color]:-1;
}
static int fpLocation(int i){
 return i&&locations&&locations[i].color&&locations[i].bank==2?fpColors[locations[i].color]:-1;
}
static void gpMove(int dst,int src){
 if(dst==src)return;
 rex(1,src,dst);pair(0x89,0xc0+8*(src&7)+(dst&7));
}
static void fpMove(int dst,int src){
 if(dst==src)return;
 byte(0xf3);rex(0,dst,src);pair(15,0x7e);byte(0xc0+8*(dst&7)+(src&7));
}
static void gpToFP(int dst,int src){
 byte(0x66);rex(1,dst,src);pair(15,0x6e);byte(0xc0+8*(dst&7)+(src&7));
}
static void fpToGP(int dst,int src){
 byte(0x66);rex(1,src,dst);pair(15,0x7e);byte(0xc0+8*(src&7)+(dst&7));
}
static int slotOffset(int i){return baseoff+8*(locations?locations[i].slot:i);}
static void saveValue(int i){
 if(locations){
  ColorNode*v=locations+i;
  if(!v->last)return;
  if(v->color){
   if(v->bank==1){int r=gpColors[v->color];rex(1,0,r);pair(0x89,0xc0+(r&7));}
   else {int r=fpColors[v->color];byte(0x66);rex(1,r,0);pair(15,0x6e);byte(0xc0+8*(r&7));}
   return;
  }
 }
 stackop(0x89,0,slotOffset(i));
}
static void loadValue(int i,int reg){
 if(locations){
  if(ir[i].op==ADDR){stackop(0x8d,reg,localbase+ir[i].v);return;}
  ColorNode*v=locations+i;
  if(v->color){
   if(v->bank==1){
    gpMove(reg,gpColors[v->color]);
   }else{
    int r=fpColors[v->color];byte(0x66);rex(1,r,reg);pair(15,0x7e);byte(0xc0+8*(r&7)+(reg&7));
   }
   return;
  }
 }
 stackop(0x8b,reg,slotOffset(i));
}
// Dedicated, aligned nonvolatile save area above locals and spill slots.
typedef struct {int reg,simd,offset,codeOffset;} SavedReg;
static SavedReg savedRegs[18];
static int nSaved,pushed;
static int smallFrames(void){return compactFrames&&compactCode()&&optLevel>=2;}
static int prepareSaves(int end){
 W gp=0,fp=0;nSaved=0;
 if(locations)for(int i=1;i<=count;i++){
  ColorNode*v=locations+i;if(v->color<3)continue;
  if(v->bank==1)gp|=1ULL<<gpColors[v->color];
  else fp|=1ULL<<fpColors[v->color];
 }
 // Keep probed frames on the original single-allocation path.
 pushed=0;
 int push=smallFrames()&&end+256<4096;
 if(gp&&!push)end=align(end,8);
 for(int r=0;r<16;r++)if(gp&(1ULL<<r)){savedRegs[nSaved++]=(SavedReg){r,0,end,0};if(push)pushed++;else end+=8;}
 if(fp)end=align(end,16);
 for(int r=0;r<16;r++)if(fp&(1ULL<<r)){savedRegs[nSaved++]=(SavedReg){r,1,end,0};end+=16;}
 return end;
}
static void savedRegOp(SavedReg*r,int restore){
 if(!r->simd)stackop(restore?0x8b:0x89,r->reg,r->offset);
 else{
  byte(0xf3);rex(0,r->reg,0);pair(15,restore?0x6f:0x7f);rspOperand(r->reg,r->offset);
 }
}
static void pushPop(int reg,int pop){
 if(reg>=8)byte(0x41);
 byte((pop?0x58:0x50)+(reg&7));
}
static void restoreSaved(void){
 for(int i=nSaved;i>pushed;i--)savedRegOp(savedRegs+i-1,1);
 if(frame>8*pushed)stackAdjust(0,frame-8*pushed);
 for(int i=pushed;i;i--)pushPop(savedRegs[i-1].reg,1);
}
// Incoming parameters are relative to the total change in RSP. XMM
// slots, locals and spills are relative to RSP after the allocation.
static void planFrame(char*name){
 int calls=0,objects=0;
 for(int i=1;i<=count;i++)if(ir[i].live){
  Node*t=ir+i;
  if(t->op==CALL)calls=1;
  if(t->op==ADDR||(directMemory(t)&&ir[t->a].op==ADDR))objects=1;
 }
 int shrink=smallFrames();
 baseoff=shrink&&!calls?0:align(outgoing,abi->stackAlign);
 int slots=allocateWin64(name);
 localbase=align(baseoff+8*slots,abi->stackAlign);
 int end=prepareSaves(shrink&&!objects?baseoff+8*slots:localbase+locals);
 end+=8*pushed;
 frame=shrink?(end?align(end+8,16)-8:0):align(end,abi->stackAlign)+8;
}
