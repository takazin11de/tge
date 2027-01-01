#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_STDLIB_H__ 202311L

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

typedef unsigned short wchar_t;
long long _abs64(long long);
long long _atoi64(const char*);
long long _strtoi64(const char*,char**,int);
unsigned long long _strtoui64(const char*,char**,int);
float strtof(const char*,char**);
void _exit(int);
int atexit(void(*)(void));
void quick_exit(int);
int at_quick_exit(void(*)(void));
void qsort(void*,size_t,size_t,int(*)(const void*,const void*));
void*bsearch(const void*,const void*,size_t,size_t,int(*)(const void*,const void*));
int mblen(const char*,size_t);
int mbtowc(unsigned short*,const char*,size_t);
int wctomb(char*,unsigned short);
size_t mbstowcs(unsigned short*,const char*,size_t);
size_t wcstombs(char*,const unsigned short*,size_t);
int ___mb_cur_max_func(void);
typedef struct {int quot,rem;}div_t;static inline div_t div(int x,int y){div_t d={x/y,x%y};return d;}
typedef struct {long quot,rem;}ldiv_t;static inline ldiv_t ldiv(long x,long y){ldiv_t d={x/y,x%y};return d;}
typedef struct {long long quot,rem;}lldiv_t;static inline lldiv_t lldiv(long long x,long long y){lldiv_t d={x/y,x%y};return d;}
void abort(void);
char*getenv(const char*);
int system(const char*);
__wcc_libfn size_t memalignment(const void*p){size_t a=(size_t)p;return a&-a;}
void*malloc(size_t);
void*calloc(size_t,size_t);
void*realloc(void*,size_t);
void free(void*);
int abs(int);
int atoi(const char*);
void exit(int);
int rand(void);
void srand(unsigned);
long labs(long);
double atof(const char*);
long atol(const char*);
double strtod(const char*,char**);
long strtol(const char*,char**,int);
unsigned long strtoul(const char*,char**,int);
static inline void*aligned_alloc(size_t a,size_t n){if(!a||a>16||(a&(a-1)))return 0;return malloc(n);}
static inline void free_aligned_sized(void*p,size_t a,size_t n){free(p);}
static inline void free_sized(void*p,size_t n){free(p); }

#define EXIT_FAILURE 1
#define EXIT_SUCCESS 0
#define RAND_MAX 32767
#define MB_CUR_MAX (___mb_cur_max_func())
#define _Exit _exit
long double strtold(const char*,char**);
int strfromf(char*,size_t,const char*,float);
int strfromd(char*,size_t,const char*,double);
int strfroml(char*,size_t,const char*,long double);
#define atoll _atoi64
#define llabs _abs64
#define NULL ((void*)0)

#include <_tge_binary.h>
#define strtol __tge_strtol
#define strtoll __tge_strtoll
#define strtoul __tge_strtoul
#define strtoull __tge_strtoull
#define bsearch(k,p,n,z,f) _Generic((1?(p):(void*)1),const void*: (const void*)(bsearch)(k,p,n,z,f),default: (bsearch)(k,p,n,z,f))
