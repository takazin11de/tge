// Fold only live leaf bodies without relocation sites or observable addresses.
// Keep both symbols, but share code and one RUNTIME_FUNCTION entry.
static int icfMode=-1;
static void excludeFold(B*skip,char*s){
 for(int i=0;i<nf;i++)if(EQ(funcs[i].s,s)){skip[owner(funcs[i].at)]=1;return;}
}
static int sameCodeBytes(B*a,B*b,int n){
 for(int i=0;i<n;i++)if(a[i]!=b[i])return 0;
 return 1;
}
static void foldIdentical(int entry){
 if(!nRuntime)return;
 int n=nRuntime,cap=16;
 while(cap<2*n)cap*=2;
 B*skip=mem(n);int*table=mem(cap*sizeof(int)),*alias=mem(n*sizeof(int));
 if(entry)skip[owner(entry)]=1;
 for(int i=0;i<exportCount;i++)excludeFold(skip,exportNames[i]);
 for(int i=0;i<nfix;i++){
  skip[owner(fix[i].at)]=1;
  if(fix[i].arity==-1)excludeFold(skip,fix[i].s);
 }
 for(int i=0;i<nr;i++)skip[owner(refs[i].at)]=1;
 for(int i=0;i<nTlsRefs;i++)skip[owner(tlsRefs[i].at)]=1;
 for(DataFix*m=addresses;m;m=m->next)if(m->func)excludeFold(skip,m->func);
 int merged=0,bytes=0;
 for(int i=0;i<n;i++)if(codeMap[i]&&!skip[i]){
  RuntimeEntry*r=runtimeEntries+i;int len=r->end-r->begin;
  U hash=0;
  for(int j=r->begin;j<r->end;j++)hash=hash*33+image[j];
  int k=hash&(cap-1);
  while(table[k]){
   RuntimeEntry*q=runtimeEntries+table[k]-1;
   if(q->end-q->begin==len&&r->unwindSize==q->unwindSize&&
      sameCodeBytes(image+r->begin,image+q->begin,len)&&
      sameCodeBytes(r->unwind,q->unwind,r->unwindSize)){
    alias[i]=q->begin;codeMap[i]=0;merged++;bytes+=len;break;
   }
   k=(k+1)&(cap-1);
  }
  if(!alias[i])table[k]=i+1;
 }
 for(int i=0;i<nf;i++){
  int to=alias[owner(funcs[i].at)];
  if(to)funcs[i].at=to;
 }
 if(regallocReport)printf("icf merged=%d code_bytes=%d\n",merged,bytes);
 free(skip);free(table);free(alias);
}
