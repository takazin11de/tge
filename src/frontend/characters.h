// A prefixed character constant must fit a single code unit.
static Expr characterConstant(int t,int utf8){
 if(!*p||*p==39)fail("empty character constant");
 U c;int numeric=0;
 if(isUCN(p))c=readUCN(&p);
 else if(*p!='\\')c=utf8read(&p);
 else if(p[1]=='x'||(p[1]>='0'&&p[1]<='7')){
  numeric=1;int base=p[1]=='x'?16:8;p+=base==16?2:1;
  if(hex(*p)>=base)fail("missing escape digits");
  int digits=0;c=0;
  while(hex(*p)<base&&(base==16||digits<3)){
   W n=(W)c*base+hex(*p++);digits++;
   if(n>0xffffffffULL)fail("escape out of range");
   c=n;
  }
 }else c=escape();
 if(*p!=39)fail("expected one character");
 p++;
 if((utf8&&c>(numeric?255u:127u))||(ty[t].size==2&&c>65535))
  fail("character needs more than one code unit");
 return val(cn(t,c));
}
