// TGE already tracks individual functions and data blocks in its COFF metadata.
static int sectionOption(char*s){
 if(EQ(s,"--icf=safe")||EQ(s,"--icf=none")){icfMode=EQ(s,"--icf=safe");return 1;}
 if(EQ(s,"-ffunction-sections")||EQ(s,"-fdata-sections"))return 1;
 if(EQ(s,"--gc-sections")||EQ(s,"-Wl,--gc-sections")){gcSections=1;return 1;}
 return 0;
}
static int ccDriver(int argc,char**argv,int stage){
 if(argc==2&&(EQ(argv[1],"--version")||EQ(argv[1],"-v"))){
  printf("%s",TGE_BANNER);return 0;
 }
 if(argc==2&&(EQ(argv[1],"--help")||EQ(argv[1],"-h"))){
  printf("%s",TGE_BANNER);
  printf("  -shared [--export=name ...]  Build a DLL\n  --out-implib=FILE | --no-implib  Override automatic import archive\n");
  printf("%s",
    "tge cc [options] file.c ... [file.o ...] [libname.a ...]\n"
    "  -O0 (default), -O1 (basic), -O2 (SSA, dead code and reciprocal division)\n"
    "  -fno-graph-coloring  Disable register coloring at -O1 and -O2\n"
    "  -fglobal-register-allocation  Whole-function coloring (default at -O2)\n"
    "  -flocal-register-allocation   Block-local coloring (default at -O1)\n"
    "  -fno-cse / -fno-gvn  Disable local / cross-block expression reuse at -O2\n"
    "  -fgvn-report      Print eliminated expressions per function\n"
    "  -fno-mem2reg       Keep scalar objects in memory at -O2\n"
    "  -fno-direct-register-code  Disable direct register instruction generation\n"
    "  -fno-copy-coalescing       Disable copy coalescing\n"
    "  -fno-spill-cost    Disable spill-cost based coloring retry\n"
    "  -fregalloc-report  Print per-function register allocation estimates\n"
    "  -fno-compact-code  Disable short x64 instruction selection at -O1/-O2\n"
    "  --icf=safe | --icf=none  Fold identical address-independent leaves (default with GC)\n"
    "  -fno-compact-frames -fno-fold-addresses (Win64 -O2)\n"
    "  -fcompact-values | -fno-compact-values (Win64 -O2)\n"
    "  -fno-abi-colors -fno-spill-reuse -fno-optimize-sibling-calls\n"
    "  -frounding-math   Observe dynamic rounding and floating exceptions\n"
    "  -Wall -Wextra -Wformat -Werror -w -W[no-]warning-name\n"
    "  -c                Compile one C input to AMD64 COFF (.o or .obj)\n"
    "  -o file.exe       Output file (default: a.exe)\n"
    "  -Dname[=value] -Uname  Define or undefine macros in order\n"
    "  -I dir            Add header search path\n"
    "  -L dir -l name    Find libname.a in a library directory\n"
    "  -rc file.rc       Embed Windows resources\n"
    "  -mstack-reserve=N Reserve N bytes of stack in the PE image (default 1048576)\n"
    "  -ffunction-sections -fdata-sections  Accepted for compatibility (already tracked)\n"
    "  --gc-sections, -Wl,--gc-sections  Remove unreachable functions and data at link\n"
    "  -mwindows         Use the Windows GUI subsystem\n"
    "  -fhosted          Use UCRT hosted startup and standard library linkage\n"
    "  -ffreestanding    Use the original startup policy (default)\n"
    "  -fsyntax-only     Check source without generating a PE image\n"
    "  -E                Print preprocessed source\n"
    "  -ir               Dump intermediate representation\n"
    "  -s                Omit COFF symbols\n"
    "  -M / -MM          Only write Make dependencies\n"
    "  -MD / -MMD        Also write Make dependencies\n"
    "  -MF file -MT target -MQ target -MP -MG\n"
    "tge archive -o library.a file.o ...\n"
    "tge link file.o ... [library.a | library.lib] -o program.exe\n"
    "tge strip input.exe output.exe\n");
  peUsage();printf("%s","tge cc --version | --help\n");return 0;
 }
 target=&DEFAULT_BACKEND;types();
 int compileOnly=0,explicitMode=0,strip=0,pre=stage==1,nfiles=0;char*rc=0,*out=0;
 char**files=mem(argc*sizeof *files);
 for(int i=1;i<argc;i++){
  char*s=argv[i];
  if(s[0]=='-'&&(s[1]=='D'||s[1]=='U')){
   char*arg=s+2;if(!*arg){if(++i>=argc)fail("missing macro argument");arg=argv[i];}
   macroOption(s[1],arg);continue;
  }
  if(sharedOption(s))continue;
  if(sectionOption(s))continue;
  if(EQ(s,"-frounding-math")||EQ(s,"-fno-rounding-math")){fpDefault=EQ(s,"-frounding-math");continue;}
  if(optOption(s)||warningOption(s))continue;
  if(!strncmp(s,"-M",2)){depOption(argc,argv,&i);continue;}
  if(EQ(s,"-o")||EQ(s,"-rc")){
   if(++i==argc)fail("missing file argument");
   if(EQ(s,"-o"))out=argv[i];else rc=argv[i];continue;
  }
  if(EQ(s,"-c")){compileOnly=1;continue;}
  if(EQ(s,"-fhosted")||EQ(s,"-ffreestanding"))explicitMode=1;
  if(EQ(s,"-fhosted")){hosted=1;continue;}
  if(EQ(s,"-ffreestanding")){hosted=0;continue;}
  if(EQ(s,"-fsyntax-only")){target=0;continue;}
  if(EQ(s,"-s")){strip=1;continue;}
  if(!strncmp(s,"-mstack-reserve=",16)){
   int n=0;
   for(char*p=s+16;*p;p++){
    if(*p<48||*p>57||n>100000000)fail("invalid stack reserve");
    n=n*10+(*p-48);
   }
   if(n<65536)fail("invalid stack reserve");
   stackReserve=n;continue;
  }
  if(EQ(s,"-mwindows")){guiSubsystem=1;continue;}
  if(EQ(s,"-E")){pre=1;continue;}
  if(EQ(s,"-ir")){dump=1;continue;}
  if(strncmp(s,"-I",2)&&strncmp(s,"-L",2)&&strncmp(s,"-l",2)){
   if(resFile(s)){if(rc)fail("multiple resource files");rc=s;}
   else if(archivePath(s))requestLibrary(s);
   else files[nfiles++]=s;
   continue;
  }
  int opt=s[1];s+=2;if(!*s){if(++i==argc)fail("missing option argument");s=argv[i];}
  if(!*s)fail("empty option argument");
  if(opt=='l')requestLibrary(s);
  else if(opt=='L'){
   if(libCount>=127)fail("too many library paths");
   libDirs[libCount++]=s;
  }else{
   if(dirCount>=128)fail("too many include paths");
   includeDirs[dirCount++]=s;
  }
 }
 if(exportCount&&!sharedOutput)fail("--export requires -shared");
 driverPaths(argv[0]);
 includeDirs[dirCount++]=relativeName(driverPath,"include");
 if(!depMode&&(depFile||targetN||depPhony))fail("use -M, -MM, -MD or -MMD");
 if(depGenerated&&depMode!=1)fail("-MG requires -M or -MM");
 if(depMode&&!nfiles)fail("no dependency input");
 if(depMode==1&&!depFile)depFile=out;
 if(compileOnly&&depMode!=1&&!pre){
  if(nfiles!=1||objectFile(files[0])||rc||!target)fail("-c requires one C source");
  if(!out)out=depSuffix(files[0],".o",1);
  if(EQ(depKey(out),depKey(files[0])))fail("output overwrites input");
 }
 if(stage&&(!target||nfiles!=1||compileOnly||rc||depMode==1||objectFile(files[0])||(stage==2&&pre)))
  fail("cprep/cfront require one source file");
 int writePre=pre&&out&&depMode!=1;
 if((stage||writePre)&&out&&nfiles&&EQ(depKey(files[0]),depKey(out)))fail("output overwrites input");
 if(writePre&&nfiles!=1)fail("-E -o requires one source");
 if(stage==2){
  if(!out)out=depSuffix(files[0],".ir",1);
  if(EQ(depKey(files[0]),depKey(out)))fail("output overwrites input");
  beginIR();
 }
 if(sharedOutput&&(stage||pre||compileOnly||!target||depMode==1))fail("-shared requires linking");
 if(!out)out=sharedOutput?"a.dll":"a.exe";
 if(depMode==2&&!depFile)depFile=depSuffix(out,".d",0);
 if(!target&&!nfiles)fail("no input files");
 if(hosted&&target)target->library(platform->runtime);
 printPragmas=pre&&depMode!=1;
 for(int i=0;i<nfiles;i++){
  char*s=files[i];depAdd(s,1,0);
  if(objectFile(s)){
   if(!target||pre||depMode==1)fail("expected C input");
   if(EQ(depKey(s),depKey(out)))fail("output overwrites object");
   continue;
  }
  preprocess(s);p=buffer;
  if(depMode==1)depRule(depSuffix(s,".o",1));
  else if(pre){if(writePre)save(out,buffer,end-buffer);else printf("%s",buffer);}
  else compileUnit();
 }
 if(depMode)depCheck(depMode==2&&!pre?out:0);
 if(depMode==2)depRule(out);
 if(depMode==1||pre||!target){depWrite();return 0;}
 if(stage==2){finishIR(out);depWrite();return 0;}
 if(compileOnly){writeObject(out);depWrite();return 0;}
 linkInputs(files,nfiles,out,explicitMode);
 validateProgram();
 if(!nf&&!sharedOutput)fail("tge cc [-M|-MM|-MD|-MMD] [-MF file] [-MT name|-MQ name] [-MP] [-I dir] [-L dir] [-l name] [-mwindows] [-ir] [-s] [-rc file.rc] [-o out.exe] file.c ... | tge strip in.exe out.exe");
 target->finish(out,rc,strip);depWrite();return 0;
}
