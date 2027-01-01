// Build-time selection. The target remains available during syntax-only checks.
typedef struct {int size,alignment;} Layout;
typedef struct {char *name,*value;} Predefine;
typedef struct {
 Layout scalar[PTR+1];
 int sizeType,differenceType,wideType,maxAlign,maxBitInt;
} DataModel;
typedef struct {int bytes,start,taken;} BitRun;
typedef struct {
 int slotBytes,homeBytes,stackAlign,copyAlign,registerCount;
 int registers[8];
 int (*recordCarrier)(int);
 void (*placeField)(Type*,Field*,int,int,BitRun*,int);
 void (*checkEntry)(char*,int,int,int*,int);
} CallABI;
typedef struct {
 char *name,*runtime;
 const DataModel *model;
 const CallABI *calling;
 const Predefine *macros;
} TargetInfo;
#include "../win64/target_win64.h"
static const DataModel *model;
static const CallABI *abi;
static int argumentBytes(int slots){
 int bytes=slots*abi->slotBytes;
 return bytes<abi->homeBytes?abi->homeBytes:bytes;
}
