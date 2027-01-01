// Windows x64 data layout and predefined names. Sizes and alignments are bytes.
static const DataModel llp64={
 .scalar={
  [BOOL]={1,1},[CHAR]={1,1},[SC]={1,1},[UC]={1,1},
  [SHORT]={2,2},[US]={2,2},[INT]={4,4},[UINT]={4,4},
  [LONG]={4,4},[ULONG]={4,4},[I64]={8,8},[U64]={8,8},
  [F32]={4,4},[F64]={8,8},[LD]={8,8},[NULLTYPE]={8,8},[PTR]={8,8}
 },
 .sizeType=U64,.differenceType=I64,.wideType=US,.maxAlign=16,.maxBitInt=64
};
static const Predefine winMacros[]={
 {"__SIZEOF_INT128__","16"},
 {"__TGE_JMP_WORDS","32"},
 {"_WIN32","1"},{"_WIN64","1"},{"_M_X64","100"},{"_M_AMD64","100"},
 {"WINVER","0x0A00"},{"_WIN32_WINNT","0x0A00"},{"UNICODE","1"},{"_UNICODE","1"},
 {"__stdcall",""},{"__cdecl",""},{"__fastcall",""},{0,0}
};
static int winCarrier(int);
static void winField(Type*,Field*,int,int,BitRun*,int);
static void winEntry(char*,int,int,int*,int);
static const CallABI msX64={
 .slotBytes=8,.homeBytes=32,.stackAlign=16,.copyAlign=16,
 .registerCount=4,.registers={1,2,8,9}, // RCX, RDX, R8, R9
 .recordCarrier=winCarrier,.placeField=winField,.checkEntry=winEntry
};
#define ABI_IMPLEMENTATION "../win64/abi_win64.h"
#define BACKEND_IMPLEMENTATION "../win64/backend_win64.h"
#define DEFAULT_BACKEND win64
static const TargetInfo windowsX64={"Windows x64","ucrtbase",&llp64,&msX64,winMacros};
static const TargetInfo *const platform=&windowsX64;
