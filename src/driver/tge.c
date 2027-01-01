// TGE: one executable, one command per process.
#define TOOL_NAME "tge"
#include "toolchain.h"
#include "../ir/ir_file.h"
#include "cc_driver.h"
#include "ld_driver.h"
#include "../editor/editor.h"

static int singleStage(int argc,char**argv,int resourceMode){
 char*src=0,*out=0;
 for(int i=2;i<argc;i++){
  if(!resourceMode&&optOption(argv[i]))continue;
  if(EQ(argv[i],"-o")){
   if(out||++i>=argc)fail("expected one output filename");
   out=argv[i];
  }else if(src||argv[i][0]=='-')fail("expected one input file");
  else src=argv[i];
 }
 if(!src)fail("missing input");
 if(!out)out=depSuffix(src,resourceMode?".res":".o",1);
 if(EQ(depKey(src),depKey(out)))fail("refusing to overwrite input");
 if(resourceMode)writeRes(src,out);else generateIR(src,out);
 return 0;
}
static int usage(void){
 printf("%s",TGE_BANNER
 "tge clsp                                  C language server (stdio)\n"
 "tge cformat [-i|--check] [file.c ...]      Format C source or stdin\n"
 "tge cc source.c ... [-c] [-o output]      Compile or build a program\n"
 "tge cprep source.c [-o source.i]          Preprocess C source\n"
 "tge cfront source.c|source.i [-o file.ir] Write TGE IR\n"
 "tge genobj [-O2] file.ir [-o file.o]            Generate AMD64 COFF\n"
 "tge link file.o ... [lib.a] [-o app.exe]  Link objects and resources\n"
 "tge windres app.rc [-o app.res]           Compile Windows resources\n"
 "tge gendef file.dll [-o file.def]         Export definitions\n"
 "tge imports file.exe|file.dll [--json]    Inspect imports\n"
 "tge def2lib file.def [-o libfile.a]       Create import library\n"
 "tge archive -o libfile.a file.o ...       Create static library\n"
 "tge strip in.exe -o out.exe               Strip symbols\n"
 "tge cc --help | tge link --help | tge --version\n");
 return 0;
}
int main(int argc,char**argv){
 if(argc<2)return usage();
 char*cmd=argv[1];
 if(EQ(cmd,"clsp")||EQ(cmd,"cformat")||EQ(cmd,"--editor-worker"))return editorMain(argc,argv);
 if(EQ(cmd,"--version")||EQ(cmd,"-v")){printf("%s",TGE_BANNER);return 0;}
 if(EQ(cmd,"--help")||EQ(cmd,"help")||EQ(cmd,"-h"))return usage();
 if(EQ(cmd,"cc")||EQ(cmd,"cfront")||EQ(cmd,"cprep")||EQ(cmd,"link")){
  argv[1]=argv[0];
  if(EQ(cmd,"link"))return ldDriver(argc-1,argv+1);
  return ccDriver(argc-1,argv+1,EQ(cmd,"cfront")?2:EQ(cmd,"cc")?0:1);
 }
 if(EQ(cmd,"gendef")||EQ(cmd,"imports")||EQ(cmd,"def2lib"))return peCommand(argc,argv);
 if(!EQ(cmd,"genobj")&&!EQ(cmd,"windres")&&!EQ(cmd,"archive")&&!EQ(cmd,"strip"))
  fail("unknown command; see tge --help");
 if(argc==3&&(EQ(argv[2],"--help")||EQ(argv[2],"-h")))return usage();
 if(EQ(cmd,"archive"))return libraryCommand(argc,argv);
 if(EQ(cmd,"strip")){
  if(argc!=4&&!(argc==5&&EQ(argv[3],"-o")))fail("strip input.exe -o output.exe");
  if(EQ(depKey(argv[2]),depKey(argv[argc-1])))fail("refusing to overwrite input");
  stripfile(argv[2],argv[argc-1]);return 0;
 }
 return singleStage(argc,argv,EQ(cmd,"windres"));
}
#include "tool_entry.h"
