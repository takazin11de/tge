#include <string.h>
#include <stdlib.h>
static size_t (*length)(const char *)=strlen;
static const char *s="abcdef";
static char b[32];
#define TYPE(e,t) static_assert(_Generic((e),t:1,default:0))
TYPE(memchr(s,'a',6),const void*);
TYPE(memchr(b,0,1),void*);
TYPE(strchr(s,'b'),const char*);
TYPE(strrchr(s,'b'),const char*);
TYPE(strstr(s,"bc"),const char*);
TYPE(strpbrk(s,"bc"),const char*);
TYPE(strchr(b,'b'),char*);
TYPE(strrchr(b,'b'),char*);
TYPE(strstr(b,"bc"),char*);
TYPE(strpbrk(b,"bc"),char*);
int main(void){
 int n=0;
 if(memalignment(NULL)!=0||memalignment(&length)<8)return 1;
 if(length(s)!=6||strchr(s+n++,'c')!=s+2||n!=1)return 2;
 if(strrchr(s,'b')!=s+1||strpbrk(s,"cd")!=s+2||strstr(s,"de")!=s+3)return 3;
 if(strspn(s,"acb")!=3||strcspn(s,"d")!=3||memchr(s,'b',2)!=s+1)return 4;
 memset(b,0,sizeof b);strcpy(b,"a");strcat(b,"b");strncat(b,"cd",1);
 if(strcmp(b,"abc")||strncmp(b,s,3))return 5;
 strncpy(b,s,4);memcpy(b+4,s+4,3);memmove(b+1,b,7);
 if(memcmp(b+1,s,7))return 6;
 if(memset_explicit(b,42,sizeof b)!=b)return 7;
 return b[31];
}
