#define __TGE_BUILD_CRT 1
#pragma wcc_lib ucrtbase
// The UCRT narrow and wide parsers already return the Win64 binary64 value.
double strtod(const char*,char**);
double wcstod(const unsigned short*,unsigned short**);
long double strtold(const char*s,char**end){return strtod(s,end);}
long double wcstold(const unsigned short*s,unsigned short**end){return wcstod(s,end);}
