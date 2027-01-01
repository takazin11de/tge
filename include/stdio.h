#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_STDIO_H__ 202311L

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

typedef struct __wcc_file FILE;typedef long long fpos_t;
FILE*fopen(const char*,const char*);
FILE*freopen(const char*,const char*,FILE*);
int fclose(FILE*);
int fflush(FILE*);
int fseek(FILE*,long,int);
long ftell(FILE*);
void rewind(FILE*);
int feof(FILE*);
int ferror(FILE*);
void clearerr(FILE*);
int fgetpos(FILE*,fpos_t*);
int fsetpos(FILE*,const fpos_t*);
int fgetc(FILE*);
int fputc(int,FILE*);
char*fgets(char*,int,FILE*);
int fputs(const char*,FILE*);
int ungetc(int,FILE*);
size_t fread(void*,size_t,size_t,FILE*);
size_t fwrite(const void*,size_t,size_t,FILE*);
int remove(const char*);
int rename(const char*,const char*);
void perror(const char*);
FILE*tmpfile(void);
FILE*__acrt_iob_func(unsigned);
int __stdio_common_vfprintf(unsigned long long,FILE*,const char*,void*,char*);
int __stdio_common_vsprintf(unsigned long long,char*,size_t,const char*,void*,char*);
int __stdio_common_vfscanf(unsigned long long,FILE*,const char*,void*,char*);
int __stdio_common_vsscanf(unsigned long long,const char*,size_t,const char*,void*,char*);
int setvbuf(FILE*,char*,int,size_t);
void setbuf(FILE*,char*);
char*tmpnam(char*);
#ifndef __TGE_FORMAT_IMPL
#pragma wcc_lib tgecrt
int __tge_print(FILE*,void*,size_t,int,const void*,char*);
int __tge_scan(FILE*,const void*,int,const void*,char*);
static inline int vprintf(const char*f,char*a){return __tge_print(__acrt_iob_func(1),0,0,0,f,a);}
static inline int printf(const char*f,...){char*a;__wcc_start(a);return __tge_print(__acrt_iob_func(1),0,0,0,f,a);}
static inline int vfprintf(FILE*s,const char*f,char*a){return __tge_print(s,0,0,0,f,a);}
static inline int fprintf(FILE*s,const char*f,...){char*a;__wcc_start(a);return __tge_print(s,0,0,0,f,a);}
static inline int vsprintf(char*s,const char*f,char*a){return __tge_print(0,s,(size_t)-1,0,f,a);}
static inline int sprintf(char*s,const char*f,...){char*a;__wcc_start(a);return __tge_print(0,s,(size_t)-1,0,f,a);}
static inline int vsnprintf(char*s,size_t n,const char*f,char*a){return __tge_print(0,s,n,0,f,a);}
static inline int snprintf(char*s,size_t n,const char*f,...){char*a;__wcc_start(a);return __tge_print(0,s,n,0,f,a);}
static inline int vscanf(const char*f,char*a){return __tge_scan(__acrt_iob_func(0),0,0,f,a);}
static inline int scanf(const char*f,...){char*a;__wcc_start(a);return __tge_scan(__acrt_iob_func(0),0,0,f,a);}
static inline int vfscanf(FILE*s,const char*f,char*a){return __tge_scan(s,0,0,f,a);}
static inline int fscanf(FILE*s,const char*f,...){char*a;__wcc_start(a);return __tge_scan(s,0,0,f,a);}
static inline int vsscanf(const char*s,const char*f,char*a){return __tge_scan(0,s,0,f,a);}
static inline int sscanf(const char*s,const char*f,...){char*a;__wcc_start(a);return __tge_scan(0,s,0,f,a);}
#endif
int puts(const char*);
int putchar(int);
int getchar(void);

#define EOF (-1)
#define _PRINTF_NAN_LEN_MAX 10
#define TMP_MAX 2147483647
#define L_tmpnam 260
#define _IONBF 4
#define _IOLBF 64
#define _IOFBF 0
#define stderr (__acrt_iob_func(2))
#define stdout (__acrt_iob_func(1))
#define stdin (__acrt_iob_func(0))
#define putc fputc
#define getc fgetc
#define FOPEN_MAX 20
#define FILENAME_MAX 260
#define BUFSIZ 512
#define SEEK_END 2
#define SEEK_CUR 1
#define SEEK_SET 0
#define NULL ((void*)0)
