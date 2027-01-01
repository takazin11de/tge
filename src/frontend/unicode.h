#include "unicode_data.h"
static int xidFlags(U c){
 int l=0,h=sizeof xidRanges/sizeof *xidRanges;
 while(l<h){
  int m=(l+h)/2;
  if(c<xidRanges[m][0])h=m;
  else if(c>xidRanges[m][1])l=m+1;
  else return xidRanges[m][2];
 }
 return 0;
}
static int canCompose(U a,U b){
 if(a>=0x1100&&a<=0x1112&&b>=0x1161&&b<=0x1175)return 1;
 if(a>=0xac00&&a<=0xd7a3&&!((a-0xac00)%28)&&b>=0x11a8&&b<=0x11c2)return 1;
 int l=0,h=sizeof compositions/sizeof *compositions;
 while(l<h){
  int m=(l+h)/2;U x=compositions[m][0],y=compositions[m][1];
  if(a==x&&b==y)return 1;
  if(a<x||(a==x&&b<y))h=m;else l=m+1;
 }
 return 0;
}
static U scalar(U c){
 if(c>0x10ffff||(c>=0xd800&&c<=0xdfff))fail("invalid Unicode scalar");
 return c;
}
static U utf8read(char**src){
 B c=*(*src)++;
 if(c<128)return c;
 if(c<194||c>244)fail("invalid UTF-8 lead byte");
 int n=c<224?1:c<240?2:3;
 U v=c&(127>>(n+1)),min=n==1?128:n==2?2048:65536;
 while(n--){
  B b=*(*src)++;if((b&192)!=128)fail("invalid UTF-8 continuation");
  v=v*64+(b&63);
 }
 if(v<min)fail("overlong UTF-8");
 return scalar(v);
}
static int utf8write(char*out,U c){
 if(c<128){*out=c;return 1;}
 int n=c<2048?2:c<65536?3:4;
 for(int i=n-1;i;i--){out[i]=128|(c&63);c>>=6;}
 out[0]=(n==2?192:n==3?224:240)|c;return n;
}
static int isUCN(char*s){return *s=='\\'&&(s[1]=='u'||s[1]=='U');}
static U readUCN(char**src){
 char*q=*src+2;int digits=(*src)[1]=='u'?4:8;
 U c=0;
 for(int i=0;i<digits;i++){
  int v=hex(*q++);if(v>15)fail("invalid universal character name");
  c=16*c+v;
 }
 *src=q;return scalar(c);
}
