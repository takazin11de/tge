#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
#pragma once
typedef struct {unsigned int _Fe_ctl,_Fe_stat;} fenv_t;typedef unsigned int fexcept_t;
int feclearexcept(int);
int fegetexceptflag(fexcept_t*,int);
int feraiseexcept(int);
int fesetexceptflag(const fexcept_t*,int);
int fetestexcept(int);
int fegetround(void);
int fesetround(int);
int fegetenv(fenv_t*);
int feholdexcept(fenv_t*);
int fesetenv(const fenv_t*);
int feupdateenv(const fenv_t*);

#define FE_TOWARDZERO 768
#define FE_UPWARD 512
#define FE_DOWNWARD 256
#define FE_TONEAREST 0
#define FE_ALL_EXCEPT 31
#define FE_INEXACT 1
#define FE_UNDERFLOW 2
#define FE_OVERFLOW 4
#define FE_DIVBYZERO 8
#define FE_INVALID 16

#define __STDC_VERSION_FENV_H__ 202311L
#define FE_DFL_ENV ((const fenv_t*)-1)
typedef unsigned int femode_t;
#define FE_DFL_MODE ((const femode_t*)-1)
int fesetexcept(int);
int fetestexceptflag(const fexcept_t*,int);
int fegetmode(femode_t*);
int fesetmode(const femode_t*);
