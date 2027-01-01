static char *languageName(void){
 char*s=name();
 static char*words[]={"alignas","alignof","auto","bool","break","case","char","const","constexpr","continue",
 "default","do","double","else","enum","extern","false","float","for","goto","if","inline","int","long",
 "nullptr","register","restrict","return","short","signed","sizeof","static","static_assert","struct","switch",
 "thread_local","true","typedef","typeof","typeof_unqual","union","unsigned","void","volatile","while",
 "__int128","_Alignas","_Alignof","_Atomic","_BitInt","_Bool","_Complex","_Imaginary","_Generic","_Noreturn","_Static_assert","_Thread_local",0};
 for(int i=0;words[i];i++)if(EQ(s,words[i]))fail("keyword used as identifier");
 return s;
}
static char*attributeToken(void){return name();}
#define name languageName
static int syntaxDepth;
static void enterSyntax(void){if(++syntaxDepth>256)fail("syntax nesting limit");}
#include "parse.h"
#undef name
#include "../preprocessor/pp.h"

static void compileUnit(void){
 parsing=1;unit();parsing=0;
}
static void validateProgram(void){
 for(Storage*m=storage;m;m=m->next)if(!m->defined&&m->referenced)fail(m->s);
 // Forward tags may have acquired their definitions after the first comparison.
 for(ExternalUse*u=externalUses;u;u=u->next)if(!u->fn)
  for(ExternalUse*v=u->next;v;v=v->next)
   if(EQ(u->key,v->key)&&!matchingTypes(u->type,v->type,0))
    fail("incompatible completed object types");
 for(AbiUse*u=uses;u;u=u->next)for(AbiUse*v=u->next;v;v=v->next){
  Fn*x=u->fn,*y=v->fn;
  if(!EQ(x->link,y->link))continue;
  if(!matchingTypes(x->t,y->t,0))fail("incompatible completed return types");
  for(int i=0;i<x->n;i++)if(!matchingTypes(x->params[i],y->params[i],0))
   fail("incompatible completed parameter types");
 }
}
