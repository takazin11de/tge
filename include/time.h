#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_TIME_H__ 202311L
#include <stddef.h>
typedef long clock_t;typedef long long time_t;struct tm{int tm_sec,tm_min,tm_hour,tm_mday,tm_mon,tm_year,tm_wday,tm_yday,tm_isdst;};struct timespec{time_t tv_sec;long tv_nsec;};
int _timespec64_get(struct timespec*,int);
clock_t clock(void);
time_t _time64(time_t*);
time_t _mktime64(struct tm*);
double _difftime64(time_t,time_t);
struct tm*_localtime64(const time_t*);
struct tm*_gmtime64(const time_t*);
char*_ctime64(const time_t*);
char*asctime(const struct tm*);
size_t strftime(char*,size_t,const char*,const struct tm*);

#define ctime _ctime64
#define gmtime _gmtime64
#define localtime _localtime64
#define difftime _difftime64
#define mktime _mktime64
#define time _time64
#define timespec_get _timespec64_get
#define TIME_UTC 1
#define CLOCKS_PER_SEC 1000L

#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
struct tm*gmtime_r(const time_t*t,struct tm*out);
struct tm*localtime_r(const time_t*t,struct tm*out);
int timespec_getres(struct timespec*out,int base);
