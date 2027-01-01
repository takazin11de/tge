#include <inttypes.h>
#include <stdlib.h>
#include <wchar.h>
#include <uchar.h>
#include <time.h>
#include <tgmath.h>
#include <errno.h>
#include <locale.h>
#include <string.h>
#include <stdio.h>

static int compare_values(const void*a,const void*b){
 return *(const int*)a-*(const int*)b;
}
int main(void){
 char*e;
 wchar_t*we;
 if(strtol("  -0B101010!",&e,0)!=-42||*e!='!')return 1;
 if(strtoul("+0b110",&e,2)!=6||*e)return 2;
 if(strtol("0b2",&e,0)!=0||*e!='b')return 3;
 if(strtoll("0x2a",0,0)!=42||strtoull("052",0,0)!=42)return 4;
 if(strtoumax("0b101010",0,2)!=42||strtoimax("-0b1",0,0)!=-1)return 5;
 if(wcstol(L"0b101010!",&we,0)!=42||*we!='!')return 6;
 if(wcstoumax(L"0B11",0,2)!=3||wcstoimax(L"-0B11",0,2)!=-3)return 7;
 errno=0;
 if(strtol("0b10000000000000000000000000000000!",&e,0)!=2147483647L||errno!=ERANGE||*e!='!')return 8;
 errno=0;
 if(strtoll("-0b1000000000000000000000000000000000000000000000000000000000000000",0,0)!=INT64_MIN||errno)return 9;
 if(strtoull("0b10000000000000000000000000000000000000000000000000000000000000000",&e,0)!=UINT64_MAX||errno!=ERANGE||*e)return 10;
 const wchar_t*ws=L"abc";
 if(!_Generic(wcschr(ws,'b'),const wchar_t*:1,default:0))return 11;
 if(wmemchr(ws,'c',3)!=ws+2||wcsstr(ws,L"bc")!=ws+1)return 12;
 const int data[]={1,3,5};
 if(!_Generic(bsearch(data,data,3,sizeof(int),compare_values),const void*:1,default:0))return 13;
 if(bsearch(data+1,data,3,sizeof(int),compare_values)!=data+1)return 14;
 time_t epoch=0;
 struct tm utc,local;
 if(gmtime_r(&epoch,&utc)!=&utc||utc.tm_year!=70||utc.tm_mday!=1)return 15;
 time_t now=time(0);
 if(localtime_r(&now,&local)!=&local)return 16;
 struct timespec res;
 if(timespec_getres(0,TIME_UTC)!=TIME_UTC||timespec_getres(&res,0))return 17;
 if(timespec_getres(&res,TIME_UTC)!=TIME_UTC||res.tv_sec||res.tv_nsec!=100)return 18;
 if(roundeven(2.5)!=2||roundeven(-3.5)!=-4||!signbit(roundeven(-0.5)))return 19;
 if(fmaximum_mag(-7.0,5.0)!=-7||fminimum_mag(3.0,-3.0)!=-3)return 20;
 if(!isnan(fmaximum(NAN,1.0))||fminimum_num(NAN,2.0)!=2)return 21;
 if(!signbit(fminimum(-0.0,0.0))||signbit(fmaximum(-0.0,0.0)))return 22;
 if(!_Generic(roundeven(1.5f),float:1,default:0))return 23;
 if(exp10(2.0)!=100.0||exp2m1(3.0)!=7.0||exp10m1(1.0)!=9.0)return 37;
 if(logp1(0.0)!=0.0||fabs(log2p1(7.0)-3.0)>1e-12||fabs(log10p1(9.0)-1.0)>1e-12)return 38;
 if(rsqrt(4.0)!=0.5||nextup(1.0)<=1.0||nextdown(1.0f)>=1.0f)return 39;
 mbstate_t in={0},out={0};
 if(!mbsinit(0)||!mbsinit(&in)||!mbsinit(&out))return 43;
 char8_t u;
 char buf[16];
 if(mbrtoc8(&u,"A",1,&in)!=1||u!='A'||c8rtomb(buf,u,&out)!=1||buf[0]!='A')return 24;
 if(mbrtoc8(&u,"",1,&in)||u)return 25;
 if(!setlocale(LC_CTYPE,".UTF8"))return 27;
 if(c8rtomb(buf,0xf0,&out)||c8rtomb(buf,0x9f,&out)||c8rtomb(buf,0x98,&out))return 26;
 if(mbsinit(&out))return 44;
 if(c8rtomb(buf,0x80,&out)!=4||memcmp(buf,"\xf0\x9f\x98\x80",4))return 28;
 if(mbrtoc8(&u,buf,4,&in)!=4||u!=0xf0)return 29;
 if(mbsinit(&in))return 45;
 if(mbrtoc8(&u,"",0,&in)!=(size_t)-3||u!=0x9f)return 30;
 if(mbrtoc8(&u,"",0,&in)!=(size_t)-3||u!=0x98)return 31;
 if(mbrtoc8(&u,"",0,&in)!=(size_t)-3||u!=0x80)return 32;
 if(!mbsinit(&in)||!mbsinit(&out))return 33;
 errno=0;
 if(c8rtomb(buf,0xc0,&out)!=(size_t)-1||errno!=EILSEQ)return 34;
#if __STDC_HOSTED__
 FILE*fp=tmpfile();
 if(!fp||fprintf(fp,"%d",42)!=2)return 35;
 rewind(fp);
 if(!fgets(buf,sizeof(buf),fp)||strcmp(buf,"42")||fclose(fp))return 36;
#endif
 return 42;
}
