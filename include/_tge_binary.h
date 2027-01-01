#pragma once
#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
long __tge_strtol(const char*p,char**end,int base);
long long __tge_strtoll(const char*p,char**end,int base);
unsigned long __tge_strtoul(const char*p,char**end,int base);
unsigned long long __tge_strtoull(const char*p,char**end,int base);
long __tge_wcstol(const unsigned short*p,unsigned short**end,int base);
long long __tge_wcstoll(const unsigned short*p,unsigned short**end,int base);
unsigned long __tge_wcstoul(const unsigned short*p,unsigned short**end,int base);
unsigned long long __tge_wcstoull(const unsigned short*p,unsigned short**end,int base);
