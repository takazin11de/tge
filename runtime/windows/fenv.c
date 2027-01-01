#define __TGE_BUILD_CRT 1
#include <fenv.h>
// TGE uses SSE/SSE2 for all standard real types on Windows x64.
// Keep FE_* values independent of the hardware flag numbering.
unsigned __tge_getcsr(void);
void __tge_setcsr(unsigned);
static unsigned hw(int e){
 unsigned v=0;
 if(e&FE_INVALID)v|=1;
 if(e&FE_DIVBYZERO)v|=4;
 if(e&FE_OVERFLOW)v|=8;
 if(e&FE_UNDERFLOW)v|=16;
 if(e&FE_INEXACT)v|=32;
 return v;
}
int fetestexcept(int e){
 unsigned s=__tge_getcsr();
 int v=0;
 if(s&1)v|=FE_INVALID;
 if(s&4)v|=FE_DIVBYZERO;
 if(s&8)v|=FE_OVERFLOW;
 if(s&16)v|=FE_UNDERFLOW;
 if(s&32)v|=FE_INEXACT;
 return v&e;
}
int feclearexcept(int e){__tge_setcsr(__tge_getcsr()&~hw(e));return 0;}
int fesetexcept(int e){__tge_setcsr(__tge_getcsr()|hw(e));return 0;}
int feraiseexcept(int e){return fesetexcept(e);}
int fegetexceptflag(fexcept_t*p,int e){*p=fetestexcept(e);return 0;}
int fetestexceptflag(const fexcept_t*p,int e){return *p&e&FE_ALL_EXCEPT;}
int fesetexceptflag(const fexcept_t*p,int e){
 __tge_setcsr((__tge_getcsr()&~hw(e))|hw(*p&e));return 0;
}
int fegetround(void){return (__tge_getcsr()>>5)&768;}
int fesetround(int r){
 if(r&~768)return 1;
 __tge_setcsr((__tge_getcsr()&~0x6000U)|((unsigned)r<<5));return 0;
}
int fegetmode(femode_t*p){*p=__tge_getcsr()&0xffc0U;return 0;}
int fesetmode(const femode_t*p){
 unsigned ctrl=p==FE_DFL_MODE?0x1f80U:*p;
 __tge_setcsr((__tge_getcsr()&63)|(ctrl&0xffc0U));return 0;
}
int fegetenv(fenv_t*p){
 unsigned v=__tge_getcsr();p->_Fe_ctl=v&0xffc0U;p->_Fe_stat=v&63;return 0;
}
int fesetenv(const fenv_t*p){
 if(p==FE_DFL_ENV)__tge_setcsr(0x1f80U);
 else __tge_setcsr((p->_Fe_ctl&0xffc0U)|(p->_Fe_stat&63));
 return 0;
}
int feholdexcept(fenv_t*p){
 fegetenv(p);__tge_setcsr(p->_Fe_ctl|0x1f80U);return 0;
}
int feupdateenv(const fenv_t*p){
 int e=fetestexcept(FE_ALL_EXCEPT);fesetenv(p);return feraiseexcept(e);
}
