#pragma wcc_lib ucrtbase
#pragma once
#ifndef __TGE_BUILD_CRT
#pragma wcc_lib tgecrt
#endif
struct lconv {
 char *decimal_point,*thousands_sep,*grouping;
 char *int_curr_symbol,*currency_symbol,*mon_decimal_point,*mon_thousands_sep;
 char *mon_grouping,*positive_sign,*negative_sign;
 char int_frac_digits,frac_digits,p_cs_precedes,p_sep_by_space;
 char n_cs_precedes,n_sep_by_space,p_sign_posn,n_sign_posn;
 char int_p_cs_precedes,int_p_sep_by_space,int_n_cs_precedes,int_n_sep_by_space;
 char int_p_sign_posn,int_n_sign_posn;
};
struct lconv *__tge_localeconv(void);
#define localeconv __tge_localeconv
char*setlocale(int,const char*);

#define NULL ((void*)0)
#define LC_TIME 5
#define LC_NUMERIC 4
#define LC_MONETARY 3
#define LC_CTYPE 2
#define LC_COLLATE 1
#define LC_ALL 0
