static int ldDriver(int argc,char**argv){
 if(argc==2&&(EQ(argv[1],"--version")||EQ(argv[1],"-v"))){printf("%s","TGE link " TGE_VERSION " (Windows x64)\n");return 0;}
 if(argc==2&&(EQ(argv[1],"--help")||EQ(argv[1],"-h"))){
  printf("  -shared [--export=name ...]  Build a DLL\n  --out-implib=FILE | --no-implib  Override automatic import archive\n");
  printf("%s","tge link [options] file.o ... [library.a | library.lib] -o program.exe\n"
    "  -L dir -l name -rc file.rc -s --gc-sections -mwindows -fhosted -ffreestanding\n"
    "  -Wl,--gc-sections (alias for --gc-sections)\n"
    "  -ffunction-sections -fdata-sections (compatibility)\n"
    "  --icf=safe | --icf=none  Control identical code folding\n"
    "tge archive -o library.a file.o ...\n");return 0;
 }
 types();int strip=0,explicitMode=0,n=0;char*out=0,*rc=0;
 char**files=mem(argc*sizeof *files);
 for(int i=1;i<argc;i++){
  char*s=argv[i];
  if(sharedOption(s))continue;
  if(sectionOption(s))continue;
  if(EQ(s,"-o")||EQ(s,"-rc")){
   if(++i==argc)fail("missing filename");
   if(EQ(s,"-o"))out=argv[i];else rc=argv[i];
  }else if(EQ(s,"-s"))strip=1;
  else if(EQ(s,"-mwindows"))guiSubsystem=1;
  else if(EQ(s,"-fhosted")||EQ(s,"-ffreestanding")){hosted=EQ(s,"-fhosted");explicitMode=1;}
  else if(!strncmp(s,"-L",2)||!strncmp(s,"-l",2)){
   int opt=s[1];s+=2;if(!*s){if(++i==argc)fail("missing library option");s=argv[i];}
   if(opt=='l')requestLibrary(s);
   else{if(libCount>=127)fail("too many library paths");libDirs[libCount++]=s;}
  }else if(resFile(s)){if(rc)fail("multiple resource files");rc=s;}
   else if(archivePath(s))requestLibrary(s);
  else if(objectFile(s))files[n++]=s;
  else fail("tge link expects TGE objects and libraries");
 }
 if(!out)out=sharedOutput?"a.dll":"a.exe";
 if(!n)fail("no input objects");
 if(exportCount&&!sharedOutput)fail("--export requires -shared");
 driverPaths(argv[0]);if(hosted)requestLibrary(platform->runtime);
 linkInputs(files,n,out,explicitMode);
 finishWin64(out,rc,strip);return 0;
}
