#pragma wcc_lib ucrtbase
#pragma once
int iswblank(unsigned short);
int iswctype(unsigned short,unsigned short);
unsigned short wctype(const char*);
typedef unsigned short wint_t;typedef unsigned short wctype_t;
int iswalnum(wint_t);
int iswalpha(wint_t);
int iswcntrl(wint_t);
int iswdigit(wint_t);
int iswgraph(wint_t);
int iswlower(wint_t);
int iswprint(wint_t);
int iswpunct(wint_t);
int iswspace(wint_t);
int iswupper(wint_t);
int iswxdigit(wint_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);

#define WEOF 65535
