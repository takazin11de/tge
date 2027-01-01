#pragma once
#define __STDC_VERSION_STDARG_H__ 202311L
typedef char* va_list;

#define va_copy(a,b) ((void)((a)=(b)))
#define va_end(ap) ((void)0)
#define va_arg __wcc_arg
#define va_start(ap,...) ((void)__wcc_start(ap))
