typedef __int128 I;
typedef unsigned __int128 U;
static_assert(sizeof(I)==16 && _Alignof(U)==16);
static_assert(_Generic((I)1+1ULL,I:1,default:0));
static_assert(_Generic((I)1+(U)2,U:1,default:0));
static_assert(((U)1<<127)>0);
static_assert((((U)1<<100)/((U)1<<32))==((U)1<<68));
static_assert((U)1<<100);
static_assert(sizeof(int[(U)4])==16);
static const U mask=~(U)0;
static I twice(I a){return a*2;}
int main(void){
 volatile U a=((U)1<<96)+5;
 I s=-9;
 if(s>=0||s!=-9||!s)return 1;
 if((a>>96)!=1||(unsigned long long)a!=5)return 2;
 U v=a*3;
 if((v>>96)!=3||(unsigned long long)v!=15)return 3;
 if(v/a!=3||v%a!=0)return 4;
 if(twice(s)!=-18)return 5;
 if(s/4!=-2||s%4!=-1)return 6;
 if((s>>65)!=-1)return 7;
 U b=mask;b++;
 if(b||--b!=mask)return 8;
 b=1;b<<=64;b-=1;
 if(b!=~0ULL)return 9;
 if((a?b:2)!=b)return 10;
 double f=(double)a;
 if(f!=0x1p96||(I)f!=((I)1<<96))return 11;
 if((int)(a&255)!=5)return 12;
 return 42;
}
