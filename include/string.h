#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_STRING_H__ 202311L

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

char*_strdup(const char*);
void*malloc(size_t);static inline char*strndup(const char*s,size_t n){size_t i=0;while(i<n&&s[i])i++;char*r=malloc(i+1);if(r){r[i]=0;while(i){i--;r[i]=s[i];}}return r;}
void*memchr(const void*,int,size_t);
char*strrchr(const char*,int);
char*strpbrk(const char*,const char*);
char*strtok(char*,const char*);
int strcoll(const char*,const char*);
size_t strxfrm(char*,const char*,size_t);
char*strerror(int);
__wcc_libfn void*memset_explicit(void*p,int c,size_t n){volatile unsigned char*d=p;while(n){*d++=(unsigned char)c;n--;}return p;}
size_t strlen(const char*);
size_t strspn(const char*,const char*);
size_t strcspn(const char*,const char*);
char*strncpy(char*,const char*,size_t);
char*strncat(char*,const char*,size_t);
int strcmp(const char*,const char*);
int strncmp(const char*,const char*,size_t);
char*strcpy(char*,const char*);
char*strcat(char*,const char*);
char*strchr(const char*,int);
char*strstr(const char*,const char*);
void*memcpy(void*,const void*,size_t);
void*memmove(void*,const void*,size_t);
void*memset(void*,int,size_t);
int memcmp(const void*,const void*,size_t);

#define strdup _strdup
#define NULL ((void*)0)

// Select the result qualifier without evaluating the first argument twice.
#define memchr(s,c,n) _Generic((1?(s):(void*)1),const void*: (const void*)(memchr)(s,c,n),default: (memchr)(s,c,n))
#define strchr(s,c) _Generic((1?(s):(void*)1),const void*: (const char*)(strchr)(s,c),default: (strchr)(s,c))
#define strrchr(s,c) _Generic((1?(s):(void*)1),const void*: (const char*)(strrchr)(s,c),default: (strrchr)(s,c))
#define strpbrk(s,c) _Generic((1?(s):(void*)1),const void*: (const char*)(strpbrk)(s,c),default: (strpbrk)(s,c))
#define strstr(s,c) _Generic((1?(s):(void*)1),const void*: (const char*)(strstr)(s,c),default: (strstr)(s,c))
