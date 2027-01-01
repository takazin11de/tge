// Shared by the front end and the Win64 runtime. Offsets are code units.
typedef struct {
 int end,kind,length,bits,width,prec,star,precisionStar,skip,left,zero,alt,plus,blank;
} FormatSpec;
static int fmtAt(const void*s,int wide,int i){
 if(wide)return ((const unsigned short*)s)[i];
 return ((const unsigned char*)s)[i];
}
static int fmtIn(int c,const char*set){
 while(*set){if(*set==c)return 1;set++;}return 0;
}
static int fmtDigits(const void*s,int wide,int*i){
 int n=0;
 for(;;){
  int c=fmtAt(s,wide,*i);
  if(c<'0'||c>'9')return n;
  if(n>214748364||(n==214748364&&c>'7'))return -1;
  n=n*10+(c-'0');(*i)++;
 }
}
// i points immediately past %. length codes: 1 hh, 2 h, 3 l, 4 ll,
// 5 j, 6 z, 7 t, 8 L, 9 I32, 10 I64, 11 wN/wfN.
static int fmtParse(const void*s,int wide,int i,int scan,FormatSpec*f){
 FormatSpec empty={0};*f=empty;f->prec=-1;f->bits=32;
#define FMT_CH fmtAt(s,wide,i)
 if(FMT_CH=='%'){f->kind='%';f->end=i+1;return 1;}
 if(scan){if(FMT_CH=='*'){f->skip=1;i++;}}
 else{
  while(fmtIn(FMT_CH,"-+ #0")){
   int c=FMT_CH;i++;
   if(c=='-')f->left=1;
   if(c=='+')f->plus=1;
   if(c==' ')f->blank=1;
   if(c=='#')f->alt=1;
   if(c=='0')f->zero=1;
  }
 }
 if(!scan&&FMT_CH=='*'){f->star=1;i++;}
 else{f->width=fmtDigits(s,wide,&i);if(f->width<0)return 0;}
 if(!scan&&FMT_CH=='.'){
  i++;
  if(FMT_CH=='*'){f->precisionStar=1;i++;}
  else{f->prec=fmtDigits(s,wide,&i);if(f->prec<0)return 0;}
 }
 int c=FMT_CH;
 if(c=='h'||c=='l'){
  i++;f->length=c=='h'?2:3;
  if(FMT_CH==c){i++;f->length=c=='h'?1:4;}
 }else if(fmtIn(c,"jztL")){
  f->length=c=='j'?5:(c=='z'?6:(c=='t'?7:8));i++;
 }else if(c=='w'||c=='I'){
  i++;
  if(c=='w'&&FMT_CH=='f')i++;
  int n=fmtDigits(s,wide,&i);
  if(c=='I'&&!n)n=64;
  if(n!=32&&n!=64&&(c=='I'||(n!=8&&n!=16)))return 0;
  f->length=c=='w'?11:(n==64?10:9);f->bits=n;
 }
 int l=f->length;
 if(l==1)f->bits=8;
 if(l==2)f->bits=16;
 if(l>=4&&l<=7)f->bits=64;
 c=FMT_CH;
 if(!fmtIn(c,scan?"bdiouxXaAeEfFgGcCsSpn[":"bBdiouxXaAeEfFgGcCsSpn"))return 0;
 if(fmtIn(c,"bBdiouxXn")){if(l==8)return 0;}
 else if(fmtIn(c,"aAeEfFgG")){if(l&&l!=3&&l!=8)return 0;}
 else if(c=='p'){if(l)return 0;}
 else if(l&&l!=2&&l!=3)return 0;
 f->kind=c;i++;
 if(c=='['){
  if(FMT_CH=='^')i++;
  if(FMT_CH==']')i++;
  while(FMT_CH&&FMT_CH!=']')i++;
  if(!FMT_CH)return 0;
  i++;
 }
 f->end=i;return 1;
#undef FMT_CH
}
