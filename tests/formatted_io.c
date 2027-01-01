#include <stdio.h>
#include <wchar.h>
#include <string.h>
#include <inttypes.h>
#include <stdarg.h>
static int via(char*buf,const char*fmt,...){
 va_list args;
 va_start(args,fmt);
 int n=vsnprintf(buf,128,fmt,args);
 va_end(args);
 return n;
}
int main(void){
 char buf[128];wchar_t wb[64];
 if(snprintf(buf,128,"%#08b|%-5B|%#.0b",5u,3u,0u)!=15||strcmp(buf,"0b000101|11   |"))return 1;
 if(via(buf,"%d:%#B:%.2f:%s:%%",-7,10u,1.25,"ok")!=19||strcmp(buf,"-7:0B1010:1.25:ok:%"))return 2;
 if(snprintf(buf,5,"%b",42u)!=6||strcmp(buf,"1010"))return 3;
 if(snprintf(0,0,"%*.*b",10,5,7u)!=10)return 4;
 if(via(buf,"%*.*b",-8,5,7u)!=8||strcmp(buf,"00111   "))return 5;
 if(via(buf,"%w8d/%wf16u/%w32x/%w64d",-12,65535,255u,-42LL)!=16||strcmp(buf,"-12/65535/ff/-42"))return 6;
 if(via(buf,"%" PRIb64,1ULL<<63)!=64||buf[0]!='1'||buf[63]!='0')return 7;
 if(via(buf,"%#" PRIBFAST16,10)!=6||strcmp(buf,"0B1010"))return 8;
 unsigned x=0,y=0;
 int z=0,n=-1;
 if(sscanf("12:0B101!","%d:%b%n",&z,&x,&n)!=2||z!=12||x!=5||n!=8)return 9;
 if(sscanf("101011","%3b%3b",&x,&y)!=2||x!=5||y!=3)return 10;
 if(sscanf("-0b101 0x10","%i%i",&z,&n)!=2||z!=-5||n!=16)return 11;
 uint8_t a=0;int16_t b=0;int64_t u=0;
 if(sscanf("101 111 -42 0b1001","%*b %" SCNb8 " %wf16d %w64i",&a,&b,&u)!=3||a!=7||b!=-42||u!=9)return 12;
 if(sscanf("","%b",&x)!=EOF||sscanf("2","%b",&x)!=0)return 13;
 if(swprintf(wb,64,L"%#B/%w8d",6u,-3)!=8||wcscmp(wb,L"0B110/-3"))return 14;
 if(swscanf(wb,L"%b/%w32d",&x,&z)!=2||x!=6||z!=-3)return 15;
 FILE*f=tmpfile();if(!f)return 16;
 if(fprintf(f,"%#b %d",42u,-5)!=11)return 17;
 rewind(f);
 if(fscanf(f,"%b %d",&x,&z)!=2||x!=42||z!=-5)return 18;
 fclose(f);
 char text[10];
 if(sscanf("101 hello","%b %9s",&x,text)!=2||x!=5||strcmp(text,"hello"))return 19;
 if(snprintf(buf,128,"%w64d %wf8u",-42LL,9)!=5||strcmp(buf,"-42 9"))return 20;
 return 42;
}
