// Track individual allocations, including literals, independently of symbols.
typedef struct {int at,size,live,pinned,zero,dest;} Block;
static Block *blocks;
static int blockCount,blockCap;
static void recordBlock(int at,int size){
 if(!size)return;
 blocks=growTable(blocks,blockCount,&blockCap,sizeof *blocks);
 blocks[blockCount++]=(Block){at,size,0,0,0,0};
}
static Block*blockAt(int at){
 int lo=0,hi=blockCount;
 while(lo<hi){
  int mid=(lo+hi)/2;
  if(blocks[mid].at<=at)lo=mid+1;else hi=mid;
 }
 if(!lo||at>=blocks[lo-1].at+blocks[lo-1].size)fail("invalid data block");
 return blocks+lo-1;
}
