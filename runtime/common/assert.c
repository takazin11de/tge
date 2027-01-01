#define __TGE_BUILD_CRT 1
#include <stdio.h>
_Noreturn void abort(void);
_Noreturn void __tge_assert_fail(const char*expr,const char*file,int line,const char*function){
 fprintf(stderr,"%s(%d): %s: assertion failed: %s\n",file,line,function,expr);
 fflush(stderr);
 abort();
}
