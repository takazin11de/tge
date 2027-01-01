#include "project.h"
#include "buffers.h"
// Only the fixed worker switch goes on the command line, never client text.
static int edAnalyze(char*program,char*path,char*src){
 driverPaths(program);types();target=0;hosted=1;warningOption("-Wall");
 EdProject*project=edProject(path,1);
 for(int i=0;i<project->n;i++)includeDirs[dirCount++]=project->dirs[i];
 includeDirs[dirCount++]=relativeName(driverPath,"include");
 editorHeader=edHeaderText;editorOverlay=src;preprocess(path);p=buffer;compileUnit();return 0;
}
static int edWorker(char*program){
 char*path=edLine();int budget=4000000;
 for(;;){
  char*line=edLine();if(!line)return 2;
  if(!*line)break;
  int n=strtoul(line,0,10);if(n<0||n>budget)return 2;
  budget-=n;
  EdDoc*d=edAlloc(sizeof *d);d->uri=edLine();if(!d->uri)return 2;
  d->src=edAlloc(n);
  for(int i=0;i<n;i++){int c=edGet();if(c<0)return 2;d->src[i]=c;}
  d->next=edDocs;edDocs=d;
 }
 char*src=edSource("-",4000000);
 if(!path||!*path||!src)return 2;
 editorMembers=path[0]=='M';
 return edAnalyze(program,path+1,src);
}
#ifdef ED_WIN
typedef struct {unsigned size;void*descriptor;int inherit;} EdSecurity;
typedef struct {
 unsigned size;char*reserved,*desktop,*title;
 unsigned x,y,w,h,cx,cy,fill,flags;
 unsigned short show,bytes;void*extra,*input,*output,*error;
}EdStartup;
typedef struct {void*process,*thread;unsigned pid,tid;} EdProcess;
extern int CreatePipe(void**,void**,EdSecurity*,unsigned);
extern int SetHandleInformation(void*,unsigned,unsigned);
extern int CreateProcessA(char*,char*,void*,void*,int,unsigned,void*,char*,EdStartup*,EdProcess*);
extern int CloseHandle(void*),GetExitCodeProcess(void*,unsigned*);
extern unsigned WaitForSingleObject(void*,unsigned);
#endif
static int edRun(char*program,char*path,char*src,EdBuf*log,int members){
 static char tmp[4096];int n;
 edStr(log,"");
#ifdef ED_WIN
 EdSecurity sec={sizeof(EdSecurity),0,1};
 void *ri=0,*wi=0,*ro=0,*wo=0;
 EdStartup st={0};EdProcess proc={0};
 unsigned status=2;
 if(!CreatePipe(&ri,&wi,&sec,0)||!CreatePipe(&ro,&wo,&sec,0)||
    !SetHandleInformation(wi,1,0)||!SetHandleInformation(ro,1,0))goto cleanup;
 st.size=sizeof st;st.flags=256;st.input=ri;st.output=wo;st.error=wo;
 char command[]="tge.exe --editor-worker";
 if(!CreateProcessA(program,command,0,0,1,0,0,0,&st,&proc))goto cleanup;
 CloseHandle(proc.thread);CloseHandle(ri);ri=0;CloseHandle(wo);wo=0;
 edWrite(wi,members?"M":"D",1);edWrite(wi,path,strlen(path));edWrite(wi,"\n",1);// Length framing preserves newlines in unsaved headers.
 int budget=4000000;
 for(EdDoc*d=edDocs;d;d=d->next){
  if(edSamePath(edPath(d->uri),path)||strlen(d->uri)>32768||strchr(d->uri,'\n')||strchr(d->uri,'\r'))continue;
  int n=strlen(d->src);if(n>budget)continue;
  budget-=n;EdBuf h={0};edNum(&h,n);edCh(&h,'\n');edStr(&h,d->uri);edCh(&h,'\n');
  edWrite(wi,h.s,h.n);edWrite(wi,d->src,n);
 }
 edWrite(wi,"\n",1);edWrite(wi,src,strlen(src));
 CloseHandle(wi);wi=0;
 while((n=edRead(ro,tmp,sizeof tmp))>0)if(log->n<65536)edPut(log,tmp,n);
 WaitForSingleObject(proc.process,0xffffffffu);
 GetExitCodeProcess(proc.process,&status);CloseHandle(proc.process);
cleanup:
 if(ri)CloseHandle(ri);
 if(wi)CloseHandle(wi);
 if(ro)CloseHandle(ro);
 if(wo)CloseHandle(wo);
 return (int)status;
#else
 int fd[2],status=0;if(pipe(fd))return 2;
 int pid=fork();
 if(!pid){
  close(fd[0]);dup2(fd[1],1);close(fd[1]);
  editorMembers=members;
  exit(edAnalyze(program,path,copy(src,strlen(src))));
 }
 close(fd[1]);
 while((n=read(fd[0],tmp,sizeof tmp))>0)if(log->n<65536)edPut(log,tmp,n);
 close(fd[0]);if(pid<0||waitpid(pid,&status,0)<0||!WIFEXITED(status))return 2;
 return WEXITSTATUS(status);
#endif
}
