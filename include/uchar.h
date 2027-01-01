#pragma wcc_lib ucrtbase
#pragma once
#define __STDC_VERSION_UCHAR_H__ 202311L

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

#ifndef __WCC_MBSTATE
#define __WCC_MBSTATE 1
typedef struct {unsigned long _Wchar;unsigned short _Byte,_State;} mbstate_t;
#endif

typedef unsigned char char8_t;typedef unsigned short char16_t;typedef unsigned int char32_t;
size_t mbrtoc16(char16_t*,const char*,size_t,mbstate_t*);
size_t c16rtomb(char*,char16_t,mbstate_t*);
size_t mbrtoc32(char32_t*,const char*,size_t,mbstate_t*);
size_t c32rtomb(char*,char32_t,mbstate_t*);

#ifndef __STDC_UTF_32__
#define __STDC_UTF_32__ 1
#endif
#ifndef __STDC_UTF_16__
#define __STDC_UTF_16__ 1
#endif
#define NULL ((void*)0)

#include <errno.h>

#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
size_t mbrtoc8(char8_t*out,const char*s,size_t n,mbstate_t*ps);
size_t c8rtomb(char*out,char8_t unit,mbstate_t*ps);
