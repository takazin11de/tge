// Compile with gcc -O1 tests/verify_ir.c -o verify_ir
// Each argument names a malformed IR graph that must be rejected.
#define main compiler_main
#include "../src/driver/tge.c"
#undef main
int main(int argc,char**argv){
 types();
 if(argc!=2)return 2;
 if(EQ(argv[1],"use"))emit(RET,VOID,2,0,0);
 else if(EQ(argv[1],"phi")){
  int r=num(0);emit(PHI,INT,r,r,0);
 }else if(EQ(argv[1],"dominance")){
  Label*end=label();branch(JZ,num(0),end);
  int r=num(42);here(end);emit(RET,VOID,r,0,0);
 }else return 2;
 verifyIR();verifyFlow();return 0;
}
