// Replacement-list ## and empty operands are represented separately from
// literal tokens. Only the tokens on either side of a join are re-lexed.
static char*ppTokenEnd(char*q){
 if(*q==1)return wordEnd(q+1);
 if(*q=='"'||*q==39)return quoteEnd(q);
 if((*q=='L'||*q=='u'||*q=='U')&&(q[1]=='"'||q[1]==39))return quoteEnd(q+1);
 if(!strncmp(q,"u8",2)&&(q[2]=='"'||q[2]==39))return quoteEnd(q+2);
 if(alpha(*q))return wordEnd(q);
 if(digit(*q)||(*q=='.'&&digit(q[1]))){
  q++;
  while(id(*q)||*q=='.'||*q==39||((*q=='+'||*q=='-')&&strchr("eEpP",q[-1])))q++;
  return q;
 }
 char*ops[]={"%:%:",">>=","<<=","...","++","--","->","&&","||","==","!=","<=",">=","<<",">>","+=","-=","*=","/=","%=","&=","|=","^=","##","<:",":>","<%","%>","%:",0};
 for(int i=0;ops[i];i++)if(!strncmp(q,ops[i],strlen(ops[i])))return q+strlen(ops[i]);
 return q+1;
}
static char*joinTokens(char*input){
 if(!strchr(input,2))return input;
 char*out=mem(strlen(input)+1),*w=out,*last=0;
 int empty=0;
 while(*input){
  if(*input==2){
   input++;
   if(!last||!*input||*input==2)fail("missing paste operand");
   if(*input==3){input++;continue;}
   char*e=ppTokenEnd(input);
   if(empty){empty=0;w=last;}
   else{
    // The newly formed token has a new spelling and is eligible for rescan.
    if(*last==1){char*d=last;while(d+1<w){*d=d[1];d++;}w--;}
    if(*input==1)input++;
   }
   while(input<e)*w++=*input++;
   *w=0;if(ppTokenEnd(last)!=w)fail("invalid token paste");
  }else if(*input==3){last=w;empty=1;input++;}
  else if(*input!=1&&(B)*input<=32)*w++=*input++;
  else{
   last=w;empty=0;char*e=ppTokenEnd(input);
   while(input<e)*w++=*input++;
  }
 }
 *w=0;return out;
}
