#define __TGE_BUILD_CRT 1
#include <_tge_binary.h>
#include <errno.h>
int isspace(int);
int iswspace(unsigned short);
// Accept 0b only when at least one binary digit follows. Otherwise
// leave the entire conversion (including end pointer handling) to UCRT.
static unsigned long long __tge_bin(const void*text,int wide,int base,int bits,int unsign,unsigned long long*used){
 *used=0;
 if(base!=0&&base!=2)return 0;
 const unsigned char*s=text;
 const unsigned short*w=text;
 unsigned long long i=0;
 while(wide?iswspace(w[i]):isspace(s[i]))i++;
#define __TGE_DIGIT(k) (wide?w[i+(k)]:s[i+(k)])
 int neg=__TGE_DIGIT(0)=='-';
 if(neg||__TGE_DIGIT(0)=='+')i++;
 if(__TGE_DIGIT(0)!='0'||(__TGE_DIGIT(1)|32)!='b')return 0;
 i+=2;
 unsigned long long limit=~0ULL>>(64-bits);
 if(!unsign)limit=(limit>>1)+neg;
 unsigned long long x=0;
 int overflow=0;
 while(__TGE_DIGIT(0)=='0'||__TGE_DIGIT(0)=='1'){
  unsigned bit=__TGE_DIGIT(0)-'0';
  if(x>(limit-bit)/2)overflow=1;
  x=x*2+bit;
  *used=++i;
 }
#undef __TGE_DIGIT
 if(overflow){errno=ERANGE;return neg&&!unsign?0ULL-limit:limit;}
 return neg?0ULL-x:x;
}
long strtol(const char*,char**,int);
long __tge_strtol(const char*p,char**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,0,base,32,0,&used);
 if(!used)return strtol(p,end,base);
 if(end)*end=(char*)p+used;
 return (long)x;
}
long long _strtoi64(const char*,char**,int);
long long __tge_strtoll(const char*p,char**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,0,base,64,0,&used);
 if(!used)return _strtoi64(p,end,base);
 if(end)*end=(char*)p+used;
 return (long long)x;
}
unsigned long strtoul(const char*,char**,int);
unsigned long __tge_strtoul(const char*p,char**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,0,base,32,1,&used);
 if(!used)return strtoul(p,end,base);
 if(end)*end=(char*)p+used;
 return (unsigned long)x;
}
unsigned long long _strtoui64(const char*,char**,int);
unsigned long long __tge_strtoull(const char*p,char**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,0,base,64,1,&used);
 if(!used)return _strtoui64(p,end,base);
 if(end)*end=(char*)p+used;
 return (unsigned long long)x;
}
long wcstol(const unsigned short*,unsigned short**,int);
long __tge_wcstol(const unsigned short*p,unsigned short**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,1,base,32,0,&used);
 if(!used)return wcstol(p,end,base);
 if(end)*end=(unsigned short*)p+used;
 return (long)x;
}
long long _wcstoi64(const unsigned short*,unsigned short**,int);
long long __tge_wcstoll(const unsigned short*p,unsigned short**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,1,base,64,0,&used);
 if(!used)return _wcstoi64(p,end,base);
 if(end)*end=(unsigned short*)p+used;
 return (long long)x;
}
unsigned long wcstoul(const unsigned short*,unsigned short**,int);
unsigned long __tge_wcstoul(const unsigned short*p,unsigned short**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,1,base,32,1,&used);
 if(!used)return wcstoul(p,end,base);
 if(end)*end=(unsigned short*)p+used;
 return (unsigned long)x;
}
unsigned long long _wcstoui64(const unsigned short*,unsigned short**,int);
unsigned long long __tge_wcstoull(const unsigned short*p,unsigned short**end,int base){
 unsigned long long used;
 unsigned long long x=__tge_bin(p,1,base,64,1,&used);
 if(!used)return _wcstoui64(p,end,base);
 if(end)*end=(unsigned short*)p+used;
 return (unsigned long long)x;
}
