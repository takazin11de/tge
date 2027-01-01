// JSON strings are UTF-8 internally. Decode UTF-16 surrogate pairs.
typedef struct EdJson{char*key,*s;int kind;struct EdJson*child,*next;}EdJson;
static int edHex(int c){
 if(digit(c))return c-'0';
 c|=32;return c>='a'&&c<='f'?c-'a'+10:-1;
}
static int edQuad(char*s){
 int n=0;for(int i=0;i<4;i++){int h=edHex(s[i]);if(h<0)return -1;n=16*n+h;}return n;
}
static char*edString(char**in){
 char*s=*in;if(*s++!='"')return 0;
 EdBuf b={0};
 while(*s&&*s!='"'){
  int c=(B)*s++;if(c<32)return 0;
  if(c!='\\'){edCh(&b,c);continue;}
  if(!*s)return 0;
  c=*s++;
  if(c=='u'){
   int u=edQuad(s);if(u<=0)return 0;s+=4;
   if(u>=0xd800&&u<0xdc00){
    if(strncmp(s,"\\u",2))return 0;
    int v=edQuad(s+2);if(v<0xdc00||v>=0xe000)return 0;
    u=65536+((u-0xd800)<<10)+v-0xdc00;s+=6;
   }else if(u>=0xdc00&&u<0xe000)return 0;
   if(u<128)edCh(&b,u);
   else{
    if(u>=65536){edCh(&b,240|(u>>18));edCh(&b,128|((u>>12)&63));}
    else if(u>=2048)edCh(&b,224|(u>>12));
    if(u>=2048)edCh(&b,128|((u>>6)&63));else edCh(&b,192|(u>>6));
    edCh(&b,128|(u&63));
   }
  }else{
   char*esc="\"\\/bfnrt",*k=strchr(esc,c);if(!k)return 0;
   edCh(&b,"\"\\/\b\f\n\r\t"[k-esc]);
  }
 }
 if(*s!='"')return 0;
 *in=s+1;return b.s?b.s:"";
}
static EdJson*edParse(char**in,int depth){
 char*s=space(*in);if(depth>64||!*s)return 0;
 EdJson*j=edAlloc(sizeof *j);j->kind=*s;
 if(*s=='{'||*s=='['){
  int close=*s=='{'?'}':']';s=space(s+1);
  EdJson**tail=&j->child;
  if(*s!=close)for(;;){
   char*k=0;
   if(close=='}'){k=edString(&s);if(!k)return 0;s=space(s);if(*s++!=':')return 0;}
   EdJson*x=edParse(&s,depth+1);if(!x)return 0;
   x->key=k;*tail=x;tail=&x->next;
   s=space(s);if(*s!=',')break;s=space(s+1);
  }
  if(*s++!=close)return 0;
 }else if(*s=='"'){j->s=edString(&s);if(!j->s)return 0;}
 else{
  char*a=s;while(*s&&strchr("0123456789-+.eEtrufalsn",*s))s++;
  if(a==s)return 0;
  j->s=edSlice(a,s-a);
 }
 *in=s;return j;
}
static EdJson*edField(EdJson*j,char*k){
 if(j&&j->kind=='{')for(EdJson*x=j->child;x;x=x->next)if(EQ(x->key,k))return x;
 return 0;
}
static char*edVal(EdJson*j,char*k){
 EdJson*v=edField(j,k);return v&&v->s?v->s:"";
}
static int edInt(EdJson*j,char*k){return (int)strtoul(edVal(j,k),0,10);}
static void edQuote(EdBuf*b,char*s){
 char*hex="0123456789abcdef";edCh(b,'"');
 for(;*s;s++){
  int c=(B)*s;
  if(c<32){edStr(b,"\\u00");edCh(b,hex[c>>4]);edCh(b,hex[c&15]);}
  else{if(c=='"'||c=='\\')edCh(b,'\\');edCh(b,c);}
 }
 edCh(b,'"');
}
static void edSend(EdBuf*b){
 EdBuf h={0};edStr(&h,"Content-Length: ");edNum(&h,b->n);edStr(&h,"\r\n\r\n");
 edOut(0,h.s);edOut(0,b->s);
}
static EdJson*edMessage(void){
 int n=-1;
 for(;;){
  char*s=edLine();if(!s)return 0;if(!*s)break;
  for(int i=0;i<14&&s[i];i++)if(s[i]>='A'&&s[i]<='Z')s[i]+=32;
  if(!strncmp(s,"content-length:",15))n=strtoul(space(s+15),0,10);
 }
 if(n<0||n>8000000)return 0;
 char*s=edAlloc(n);
 for(int i=0;i<n;i++){int c=edGet();if(c<0)return 0;s[i]=c;}
 EdJson*j=edParse(&s,0);
 if(j&&!*space(s))return j;
 EdBuf error={0};edStr(&error,"{\"jsonrpc\":\"2.0\",\"id\":null,\"error\":{\"code\":-32700,\"message\":\"Parse error\"}}");edSend(&error);
 return edAlloc(sizeof(EdJson));
}
