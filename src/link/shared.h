// Keep export selection independent of the image format.
static char*implibPath;
static int noImplib;
static int lookupData(char*);
typedef struct DllAttr{char*name;int mode;struct DllAttr*next;}DllAttr;
static DllAttr*dllAttrs;
static int dllMode(char*s){
 for(DllAttr*d=dllAttrs;d;d=d->next)if(EQ(d->name,s))return d->mode;
 return 0;
}
// Preserve declaration attributes in the IR/COFF linker-directive stream.
static void dllDirective(char*s){
 int mode=s[1]=='I'?1:2;
 int old=dllMode(s+2);
 if(old&&old!=mode)fail("conflicting DLL attributes");
 if(!old){
  DllAttr*d=mem(sizeof *d);d->name=s+2;d->mode=mode;d->next=dllAttrs;dllAttrs=d;
 }
}
static void declareDll(char*s,int mode){
 char*q=mem(strlen(s)+3);q[0]='@';q[1]=mode==1?'I':'E';memcpy(q+2,s,strlen(s));
 dllDirective(q);if(target)target->library(q);
}
static int sharedOutput,exportCount,exportCapacity;
static char **exportNames;
static void addExport(char *s){
 if(!*s||*s=='$')fail("invalid export name");
 exportNames=growTable(exportNames,exportCount,&exportCapacity,sizeof *exportNames);
 exportNames[exportCount++]=s;
}
static int sharedOption(char*s){
 if(EQ(s,"-shared"))sharedOutput=1;
 else if(!strncmp(s,"--out-implib=",13)){implibPath=s+13;if(!*implibPath)fail("empty import library path");}
 else if(EQ(s,"--no-implib"))noImplib=1;
 else if(!strncmp(s,"--export=",9))addExport(s+9);
 else return 0;
 return 1;
}
static void selectExports(void){
 if(!sharedOutput)return;
 for(DllAttr*d=dllAttrs;d;d=d->next)if(d->mode==2){
  int found=0;for(int i=0;i<exportCount;i++)if(EQ(exportNames[i],d->name))found=1;
  if(!found)addExport(d->name);
 }
 if(exportCount)return;
 for(int i=0;i<nf;i++){
  char*s=funcs[i].s;
  if(*s!='$'&&!EQ(s,"DllMain"))addExport(s);
 }
}
