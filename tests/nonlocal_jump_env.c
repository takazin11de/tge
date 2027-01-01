#include <setjmp.h>
#include <fenv.h>
#pragma STDC FENV_ACCESS ON
int main(void){
 jmp_buf env;
 if(fesetround(FE_TONEAREST)||feclearexcept(FE_ALL_EXCEPT))return 1;
 if(setjmp(env)==0){
  if(fesetround(FE_DOWNWARD)||feraiseexcept(FE_DIVBYZERO))return 2;
  longjmp(env,1);
 }
 if(fegetround()!=FE_DOWNWARD||fetestexcept(FE_ALL_EXCEPT)!=FE_DIVBYZERO)return 3;
 return 42;
}
