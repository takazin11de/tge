#define __TGE_BUILD_CRT 1
#include <locale.h>
#include <limits.h>
#undef localeconv
// UCRT's narrow prefix ends at n_sign_posn. Its wide pointer fields
// must never be interpreted as the six ISO international format bytes.
struct NativeLocale {
 char *decimal_point,*thousands_sep,*grouping;
 char *int_curr_symbol,*currency_symbol,*mon_decimal_point,*mon_thousands_sep;
 char *mon_grouping,*positive_sign,*negative_sign;
 char int_frac_digits,frac_digits,p_cs_precedes,p_sep_by_space;
 char n_cs_precedes,n_sep_by_space,p_sign_posn,n_sign_posn;
};
struct NativeLocale *localeconv(void);
static thread_local struct lconv result;
struct lconv *__tge_localeconv(void){
 struct NativeLocale *p=localeconv();
 if(!p)return 0;
 result.decimal_point=p->decimal_point;
 result.thousands_sep=p->thousands_sep;
 result.grouping=p->grouping;
 result.int_curr_symbol=p->int_curr_symbol;
 result.currency_symbol=p->currency_symbol;
 result.mon_decimal_point=p->mon_decimal_point;
 result.mon_thousands_sep=p->mon_thousands_sep;
 result.mon_grouping=p->mon_grouping;
 result.positive_sign=p->positive_sign;
 result.negative_sign=p->negative_sign;
 result.int_frac_digits=p->int_frac_digits;
 result.frac_digits=p->frac_digits;
 result.p_cs_precedes=p->p_cs_precedes;
 result.p_sep_by_space=p->p_sep_by_space;
 result.n_cs_precedes=p->n_cs_precedes;
 result.n_sep_by_space=p->n_sep_by_space;
 result.p_sign_posn=p->p_sign_posn;
 result.n_sign_posn=p->n_sign_posn;
 // UCRT does not supply separate international placement preferences.
 result.int_p_cs_precedes=CHAR_MAX;
 result.int_p_sep_by_space=CHAR_MAX;
 result.int_n_cs_precedes=CHAR_MAX;
 result.int_n_sep_by_space=CHAR_MAX;
 result.int_p_sign_posn=CHAR_MAX;
 result.int_n_sign_posn=CHAR_MAX;
 return &result;
}
