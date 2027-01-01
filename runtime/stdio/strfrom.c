#define __TGE_BUILD_CRT 1
#include <stdio.h>
#include <errno.h>

// The strfrom family accepts one floating conversion and optional precision.
// Never pass other conversions (or extra argument requests) to the formatter.
static int convert(char *out,size_t n,const char *fmt,double x){
 if(fmt&&*fmt=='%'&&(out||!n)){
  const char *p=fmt+1;
  if(*p=='.'){
   p++;
   while(*p>='0'&&*p<='9')p++;
  }
  int c=*p;
  if((c=='a'||c=='A'||c=='e'||c=='E'||c=='f'||c=='F'||c=='g'||c=='G')&&!p[1])
   return snprintf(out,n,fmt,x);
 }
 errno=EINVAL;
 return -1;
}
int strfromd(char *s,size_t n,const char *fmt,double x){return convert(s,n,fmt,x);}
int strfromf(char *s,size_t n,const char *fmt,float x){return convert(s,n,fmt,x);}
int strfroml(char *s,size_t n,const char *fmt,long double x){return convert(s,n,fmt,x);}
