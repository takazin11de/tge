#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_WCHAR_H__ 202311L
typedef unsigned short wchar_t;

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

#ifndef __WCC_MBSTATE
#define __WCC_MBSTATE 1
typedef struct {unsigned long _Wchar;unsigned short _Byte,_State;} mbstate_t;
#endif

#include <stdio.h>
// UCRT has no mbsinit export. Both UCRT and our UTF-8 converters
// keep a nonzero _Wchar while a character is pending.
static inline int mbsinit(const mbstate_t*ps){
 return !ps||ps->_Wchar==0;
}
size_t mbrlen(const char*,size_t,mbstate_t*);
size_t mbrtowc(wchar_t*,const char*,size_t,mbstate_t*);
size_t wcrtomb(char*,wchar_t,mbstate_t*);
size_t mbsrtowcs(wchar_t*,const char**,size_t,mbstate_t*);
size_t wcsrtombs(char*,const wchar_t**,size_t,mbstate_t*);
typedef unsigned short wint_t;
wint_t fgetwc(FILE*);
wint_t fputwc(wchar_t,FILE*);
wchar_t*fgetws(wchar_t*,int,FILE*);
int fputws(const wchar_t*,FILE*);
wint_t ungetwc(wint_t,FILE*);
wint_t getwchar(void);
wint_t putwchar(wchar_t);
int __stdio_common_vfwprintf(unsigned long long,FILE*,const wchar_t*,void*,char*);
int __stdio_common_vswprintf(unsigned long long,wchar_t*,size_t,const wchar_t*,void*,char*);
int __stdio_common_vfwscanf(unsigned long long,FILE*,const wchar_t*,void*,char*);
int __stdio_common_vswscanf(unsigned long long,const wchar_t*,size_t,const wchar_t*,void*,char*);
#ifndef __TGE_FORMAT_IMPL
static inline int vwprintf(const wchar_t*f,char*a){return __tge_print(__acrt_iob_func(1),0,0,1,f,a);}
static inline int wprintf(const wchar_t*f,...){char*a;__wcc_start(a);return __tge_print(__acrt_iob_func(1),0,0,1,f,a);}
static inline int vfwprintf(FILE*s,const wchar_t*f,char*a){return __tge_print(s,0,0,1,f,a);}
static inline int fwprintf(FILE*s,const wchar_t*f,...){char*a;__wcc_start(a);return __tge_print(s,0,0,1,f,a);}
static inline int vswprintf(wchar_t*s,size_t n,const wchar_t*f,char*a){return __tge_print(0,s,n,1,f,a);}
static inline int swprintf(wchar_t*s,size_t n,const wchar_t*f,...){char*a;__wcc_start(a);return __tge_print(0,s,n,1,f,a);}
static inline int vwscanf(const wchar_t*f,char*a){return __tge_scan(__acrt_iob_func(0),0,1,f,a);}
static inline int wscanf(const wchar_t*f,...){char*a;__wcc_start(a);return __tge_scan(__acrt_iob_func(0),0,1,f,a);}
static inline int vfwscanf(FILE*s,const wchar_t*f,char*a){return __tge_scan(s,0,1,f,a);}
static inline int fwscanf(FILE*s,const wchar_t*f,...){char*a;__wcc_start(a);return __tge_scan(s,0,1,f,a);}
static inline int vswscanf(const wchar_t*s,const wchar_t*f,char*a){return __tge_scan(0,s,1,f,a);}
static inline int swscanf(const wchar_t*s,const wchar_t*f,...){char*a;__wcc_start(a);return __tge_scan(0,s,1,f,a);}
#endif
wchar_t*wcstok_s(wchar_t*,const wchar_t*,wchar_t**);
int wctob(wint_t);
wint_t btowc(int);
wchar_t*wcsncpy(wchar_t*,const wchar_t*,size_t);
wchar_t*wcsncat(wchar_t*,const wchar_t*,size_t);
wchar_t*wcschr(const wchar_t*,wchar_t);
wchar_t*wcsrchr(const wchar_t*,wchar_t);
wchar_t*wcsstr(const wchar_t*,const wchar_t*);
wchar_t*wcspbrk(const wchar_t*,const wchar_t*);
size_t wcsspn(const wchar_t*,const wchar_t*);
size_t wcscspn(const wchar_t*,const wchar_t*);
int wcscoll(const wchar_t*,const wchar_t*);
size_t wcsxfrm(wchar_t*,const wchar_t*,size_t);
double wcstod(const wchar_t*,wchar_t**);
float wcstof(const wchar_t*,wchar_t**);
long wcstol(const wchar_t*,wchar_t**,int);
unsigned long wcstoul(const wchar_t*,wchar_t**,int);
long long _wcstoi64(const wchar_t*,wchar_t**,int);
unsigned long long _wcstoui64(const wchar_t*,wchar_t**,int);
static inline wchar_t*wmemset(wchar_t*d,wchar_t c,size_t n){for(size_t i=0;i<n;i++)d[i]=c;return d;}
static inline wchar_t*wmemchr(const wchar_t*s,wchar_t c,size_t n){while(n){if(*s==c)return (wchar_t*)s;s++;n--;}return 0;}
static inline int wmemcmp(const wchar_t*a,const wchar_t*b,size_t n){for(size_t i=0;i<n;i++)if(a[i]!=b[i])return (int)a[i]-(int)b[i];return 0;}
static inline wchar_t*wmemcpy(wchar_t*d,const wchar_t*s,size_t n){for(size_t i=0;i<n;i++)d[i]=s[i];return d;}
static inline wchar_t*wmemmove(wchar_t*d,const wchar_t*s,size_t n){if((size_t)d<(size_t)s)return wmemcpy(d,s,n);while(n){n--;d[n]=s[n];}return d;}
size_t wcslen(const wchar_t*);
int wcscmp(const wchar_t*,const wchar_t*);
int wcsncmp(const wchar_t*,const wchar_t*,size_t);
wchar_t*wcscpy(wchar_t*,const wchar_t*);
wchar_t*wcscat(wchar_t*,const wchar_t*);

#define WCHAR_MAX 65535
#define WCHAR_MIN 0
#define WCHAR_WIDTH 16
long double wcstold(const wchar_t*,wchar_t**);
#define wcstok wcstok_s
#define putwc fputwc
#define getwc fgetwc
#define WEOF 65535
#define NULL ((void*)0)

#include <_tge_binary.h>
#define wcstol __tge_wcstol
#define wcstoll __tge_wcstoll
#define wcstoul __tge_wcstoul
#define wcstoull __tge_wcstoull

#define wcschr(s,c) _Generic((1?(s):(void*)1),const void*: (const wchar_t*)(wcschr)(s,c),default: (wcschr)(s,c))
#define wcsrchr(s,c) _Generic((1?(s):(void*)1),const void*: (const wchar_t*)(wcsrchr)(s,c),default: (wcsrchr)(s,c))
#define wcspbrk(s,c) _Generic((1?(s):(void*)1),const void*: (const wchar_t*)(wcspbrk)(s,c),default: (wcspbrk)(s,c))
#define wcsstr(s,c) _Generic((1?(s):(void*)1),const void*: (const wchar_t*)(wcsstr)(s,c),default: (wcsstr)(s,c))
#define wmemchr(s,c,n) _Generic((1?(s):(void*)1),const void*: (const wchar_t*)(wmemchr)(s,c,n),default: (wmemchr)(s,c,n))
