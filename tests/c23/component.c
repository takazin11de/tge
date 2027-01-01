#define TOOL_NAME "jump-unit"
#include "toolchain.h"
#include "../ir/ir_file.h"
int main(int argc,char**argv){
 types();includeDirs[dirCount++]="include";optLevel=argv[1][0]-'0';
 target=&win64;
 if(argv[2][0]=='i')beginIR();
 if(argv[2][0]=='g'){generateIR(argv[3],argv[4]);return 0;}
 for(int i=3;i<argc;i++){
  if(argv[2][0]=='o'){
   int n;B*bytes=readfile(argv[i],&n);linkObject(bytes,n,0);
  }else{preprocess(argv[i]);p=buffer;compileUnit();}
 }
 if(argv[2][0]=='i'){finishIR(getenv("AUDIT_IR"));return 0;}
 resolveData();validateProgram();
 for(int i=0;i<nfix;i++)put(image+fix[i].at,resolve(fix[i].s,fix[i].arity)-fix[i].at-4);
 printf(".text\n.globl jump_test\n");
 for(int i=512;i<pos;i++){
  if(i==resolve("main",0))puts("jump_test:");
  int j=0;while(j<nr&&refs[j].at!=i)j++;
  if(j<nr){printf(".long globals+%d-.-4\n",refs[j].offset);i+=3;}
  else printf(".byte %u\n",image[i]);
 }
 puts(".data\n.balign 16\nglobals:");
 for(int i=0;i<used;i++)printf(".byte %u\n",data[i]);
 puts(".section .note.GNU-stack,\"\",@progbits");
}
