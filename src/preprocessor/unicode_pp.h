// Translate identifier UCNs in place, preserving literal spelling for #.
static void sourceIdentifiers(char*s){
 char*out=s;
 if(!strncmp(s,"\xef\xbb\xbf",3))s+=3;
 int inside=0,last=0;U starter=0;
 while(*s){
  if(!inside&&digit(*s)){
   while(id(*s)||*s==39||*s=='.')*out++=*s++;
   continue;
  }
  if(*s=='"'||*s==39){
   char*e=quoteEnd(s);
   while(s<e)*out++=*s++;
   inside=0;continue;
  }
  if((B)*s<128&&!isUCN(s)){
   if(alpha(*s)||(inside&&digit(*s))){inside=1;starter=(B)*s;last=0;}
   else inside=0;
   *out++=*s++;continue;
  }
  U c=isUCN(s)?readUCN(&s):utf8read(&s);
  int flags=xidFlags(c),cc=(flags>>2)&255;
  if(!flags||(!inside&&!(flags&2)))fail("invalid Unicode identifier");
  if((flags&2048)||(inside&&((cc&&cc<last)||((!last||last<cc)&&canCompose(starter,c)))))
   fail("identifier must be NFC");
  if(!cc)starter=c;
  last=cc;inside=1;out+=utf8write(out,c);
 }
 *out=0;
}
