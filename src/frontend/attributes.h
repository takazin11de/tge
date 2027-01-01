enum { DEPRECATED=1,NODISCARD=2,NORETURN=4,FALLTHROUGH=8,MAYBE_UNUSED=16,
       UNSEQUENCED=32,REPRODUCIBLE=64 };
#include "warnings.h"
static int pendingAttrs;
static void warning(char*msg,char*id){
 if(skipped)return;
 diagnose(WARN_ATTR,msg,id);
}
static int attributes(void){
 int flags=0;
 while(take("[[")){
  while(!take("]]")){
   if(take(","))continue;
   char*id=attributeToken();int namespaced=take("::");
   if(namespaced)attributeToken();
   int bit=namespaced?0:EQ(id,"deprecated")?DEPRECATED:EQ(id,"nodiscard")?NODISCARD:
    EQ(id,"noreturn")||EQ(id,"_Noreturn")?NORETURN:EQ(id,"fallthrough")?FALLTHROUGH:
    EQ(id,"maybe_unused")?MAYBE_UNUSED:EQ(id,"unsequenced")?UNSEQUENCED:
    EQ(id,"reproducible")?REPRODUCIBLE:0;
   flags|=bit;
   if(take("(")){
    if(bit==DEPRECATED||bit==NODISCARD){
     int mark=used;need("\"");utfString=0;stringlit();rewindData(mark);need(")");
    }else{
     if(bit)fail("attribute takes no arguments");
     int nest=1;
     while(nest){
      if(!*p)fail("attribute argument");
      if(*p=='"'||*p==39){int c=*p++;while(*p!=c)escape();p++;continue;}
      nest+=(*p=='(')-(*p==')');p++;
     }
    }
   }
   if(!take(",")&&strncmp(space(p),"]]",2))fail("expected comma between attributes");
  }
 }
 return flags;
}
