#pragma once
#define __STDC_VERSION_FLOAT_H__ 202311L
#define DBL_DIG 15
#define FLT_DIG 6
#define DBL_MANT_DIG 53
#define FLT_MANT_DIG 24
#define FLT_RADIX 2
#define FLT_EVAL_METHOD 0
// MXCSR RC encodes nearest, down, up, toward zero as 0,1,2,3.
unsigned __tge_getcsr(void);
static inline int __tge_flt_rounds(void){
 unsigned rc=(__tge_getcsr()>>13)&3;
 return rc==0?1:rc==1?3:rc==2?2:0;
}
#define FLT_ROUNDS (__tge_flt_rounds())
#define LDBL_DIG 15
#define LDBL_MANT_DIG 53
#define LDBL_EPSILON 0x1p-52L
#define LDBL_MAX 0x1.fffffffffffffp1023L
#define LDBL_TRUE_MIN 0x1p-1074L
#define LDBL_MIN 0x1p-1022L
#define DBL_EPSILON 0x1p-52
#define DBL_MAX 0x1.fffffffffffffp1023
#define DBL_TRUE_MIN 0x1p-1074
#define DBL_MIN 0x1p-1022
#define FLT_EPSILON 0x1p-23f
#define FLT_MAX 0x1.fffffep127f
#define FLT_TRUE_MIN 0x1p-149f
#define FLT_MIN 0x1p-126f
#define LDBL_HAS_SUBNORM 1
#define LDBL_MAX_10_EXP 308
#define LDBL_MIN_10_EXP (-307)
#define LDBL_MAX_EXP 1024
#define LDBL_MIN_EXP (-1021)
#define LDBL_DECIMAL_DIG 17
#define DBL_HAS_SUBNORM 1
#define DBL_MAX_10_EXP 308
#define DBL_MIN_10_EXP (-307)
#define DBL_MAX_EXP 1024
#define DBL_MIN_EXP (-1021)
#define DBL_DECIMAL_DIG 17
#define FLT_HAS_SUBNORM 1
#define FLT_MAX_10_EXP 38
#define FLT_MIN_10_EXP (-37)
#define FLT_MAX_EXP 128
#define FLT_MIN_EXP (-125)
#define FLT_DECIMAL_DIG 9
#define DECIMAL_DIG 17
#define FLT_NORM_MAX FLT_MAX
#define FLT_IS_IEC_60559 1
#define FLT_SNAN __wcc_snan_FLT
#define DBL_NORM_MAX DBL_MAX
#define DBL_IS_IEC_60559 1
#define DBL_SNAN __wcc_snan_DBL
#define LDBL_NORM_MAX LDBL_MAX
#define LDBL_IS_IEC_60559 1
#define LDBL_SNAN __wcc_snan_LDBL
#define NAN __wcc_qnan_f
#define INFINITY __wcc_inf_f
