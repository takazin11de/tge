#pragma once
#define __STDC_VERSION_STDDEF_H__ 202311L
typedef struct {alignas(16) unsigned char data[16];} max_align_t;
typedef unsigned short wchar_t;

#ifndef __WCC_SIZE
#define __WCC_SIZE 1
typedef unsigned long long size_t;
#endif

typedef long long ptrdiff_t;
typedef __wcc_nulltype nullptr_t;

#define offsetof __wcc_offsetof
#define NULL ((void*)0)
#define unreachable() ((void)0)
