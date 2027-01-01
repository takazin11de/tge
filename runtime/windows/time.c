#define __TGE_BUILD_CRT 1
#include <time.h>

int _gmtime64_s(struct tm*,const time_t*);
int _localtime64_s(struct tm*,const time_t*);
struct tm*gmtime_r(const time_t*t,struct tm*out){
 if(_gmtime64_s(out,t))return 0;
 return out;
}
struct tm*localtime_r(const time_t*t,struct tm*out){
 if(_localtime64_s(out,t))return 0;
 return out;
}
// UCRT represents UTC using Windows 100 ns FILETIME units.
int timespec_getres(struct timespec*out,int base){
 if(base!=TIME_UTC)return 0;
 if(out){out->tv_sec=0;out->tv_nsec=100;}
 return base;
}
