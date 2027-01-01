#define __TGE_BUILD_CRT 1
#include <uchar.h>

// UCRT handles the active multibyte locale. Between complete Unicode
// scalars the state can instead hold pending UTF-8 code units.
size_t mbrtoc8(char8_t*out,const char*s,size_t n,mbstate_t*ps){
 static mbstate_t internal;
 if(!ps)ps=&internal;
 if(!s){out=0;s="";n=1;}
 if(ps->_State==0x8c01){
  if(out)*out=0x80|(ps->_Wchar&63);
  ps->_Wchar>>=6;
  ps->_Byte--;
  if(!ps->_Byte){ps->_State=0;ps->_Wchar=0;}
  return (size_t)-3;
 }
 char32_t x=0;
 size_t r=mbrtoc32(&x,s,n,ps);
 if(r==(size_t)-1||r==(size_t)-2)return r;
 if(x<128){if(out)*out=x;return r;}
 if(x>0x10ffff||(x>=0xd800&&x<=0xdfff)){errno=EILSEQ;return (size_t)-1;}
 int count=x<2048?1:(x<65536?2:3);
 if(out)*out=(count==1?192:(count==2?224:240))|(x>>(count*6));
 unsigned pending=1;
 for(int j=0;j<count;j++){pending=(pending<<6)|(x&63);x>>=6;}
 ps->_Wchar=pending;ps->_Byte=count;ps->_State=0x8c01;
 return r;
}
size_t c8rtomb(char*out,char8_t unit,mbstate_t*ps){
 static mbstate_t internal;
 if(!ps)ps=&internal;
 if(!out)unit=0;
 unsigned x=unit;
 if(ps->_State==0x8c02){
  unsigned first=ps->_Wchar>>24;
  unsigned left=ps->_Byte;
  if(x<128||x>191||(left==2&&((first==224&&x<160)||(first==237&&x>=160)))||
     (left==3&&((first==240&&x<144)||(first==244&&x>=144)))){
   errno=EILSEQ;return (size_t)-1;
  }
  x=((ps->_Wchar&0xffffff)<<6)|(x&63);
  ps->_Byte--;
  if(ps->_Byte){ps->_Wchar=(first<<24)|x;return 0;}
  ps->_Wchar=0;ps->_State=0;
 }else if(x>=128){
  if(x<194||x>244){errno=EILSEQ;return (size_t)-1;}
  ps->_Byte=x<224?1:(x<240?2:3);
  ps->_Wchar=(x<<24)|(x&(63>>ps->_Byte));
  ps->_State=0x8c02;
  return 0;
 }
 return c32rtomb(out,x,ps);
}
