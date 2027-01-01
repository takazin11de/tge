// Standard Win32 .res records with ordinal type and name; DWORD alignment.
static int resFile(char*path){
 int n=strlen(path);if(n<4)return 0;
 char*s=path+n-4;return *s=='.'&&(s[1]|32)=='r'&&(s[2]|32)=='e'&&(s[3]|32)=='s';
}
static void readRes(char*path){
 int n;B*buf=readfile(path,&n);rcCount=rcBytes=0;
 for(int at=0;at<n;){
  B*q=buf+at;
  if(n-at<32||get(q+4)!=32||rc16(q+8)!=65535||rc16(q+12)!=65535)
   fail("expected numeric Win32 .res header");
  U len=get(q),kind=rc16(q+10),id=rc16(q+14);
  if(len>(U)(n-at-32)||align(len,4)>n-at-32)fail("truncated .res payload");
  if(at||len||kind||id)rcAdd(kind,id,rc16(q+22),q+32,len);
  at+=32+align(len,4);
 }
 if(!rcCount)fail("empty .res file");
}
static void writeRes(char*src,char*out){
 parseScript(src);
 int size=32;
 for(int i=0;i<rcCount;i++)size+=32+align(rcItems[i].size,4);
 B*bytes=mem(size),*q=bytes;
 for(int i=-1;i<rcCount;i++){
  RcItem empty={0},*m=i<0?&empty:rcItems+i;
  put(q,m->size);put(q+4,32);
  put(q+8,65535|(m->key[0]<<16));put(q+12,65535|(m->key[1]<<16));
  put(q+20,(m->key[2]<<16)|(i<0?0:0x30));
  if(m->size)memcpy(q+32,m->bytes,m->size);
  q+=32+align(m->size,4);
 }
 save(out,bytes,size);
}
