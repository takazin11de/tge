static int utfString;
static int openString(void){
 p=space(p);
 if(take("u8\""))utfString=1;
 else if(take("u\""))utfString=2;
 else if(take("U\""))utfString=3;
 else if(take("L\""))utfString=4;
 else if(take("\""))utfString=0;
 else return 0;
 return 1;
}
static int stringType(void){
 return utfString==0?CHAR:utfString==1?UC:utfString==3?UINT:utfString==4?model->wideType:US;
}
static void putUnit(U c,int width){
 ensureData(used+width);
 for(int i=0;i<width;i++)data[used++]=c>>(8*i);
}
static int stringlit(void){
 char*begin=p;int kind=utfString;
 for(;;){
  while(*p!='"'){
   if(*p=='\\')p++;
   if(!*p)fail("unterminated string");
   p++;
  }
  p++;
  if(!openString())break;
  if(utfString&&kind&&kind!=utfString)fail("mixed string prefixes");
  if(utfString)kind=utfString;
 }
 p=begin;utfString=kind;
 int width=ty[stringType()].size;
 used=align(used,width);int at=used;
 do{
  while(*p!='"'){
   ensureData(used+4);
   if(*p=='\\'&&!isUCN(p)){
    U c=0;
    if(p[1]=='x'||(p[1]>='0'&&p[1]<='7')){
     int base=p[1]=='x'?16:8;p+=base==16?2:1;
     if(hex(*p)>=base)fail("escape digits");
     int n=0;
     while(hex(*p)<base&&(base==16||n<3)){
      W v=(W)c*base+hex(*p++);n++;
      if(v>=(1ULL<<(width*8)))fail("escape out of range");
      c=v;
     }
    }else c=escape();
    putUnit(c,width);continue;
   }
   U c=isUCN(p)?readUCN(&p):utf8read(&p);
   if(width==1)used+=utf8write((char*)data+used,c);
   else if(width==2&&c>65535){
    c-=65536;putUnit(0xd800+(c>>10),2);putUnit(0xdc00+(c&1023),2);
   }else putUnit(c,width);
  }
  p++;
 }while(openString());
 utfString=kind;putUnit(0,width);recordBlock(at,used-at);return at;
}
