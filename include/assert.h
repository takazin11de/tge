// Re-evaluate NDEBUG on every inclusion.
#ifndef __TGE_ASSERT_DECLARED
#define __TGE_ASSERT_DECLARED 1
#define __STDC_VERSION_ASSERT_H__ 202311L
_Noreturn void __tge_assert_fail(const char*,const char*,int,const char*);
#endif
#undef assert
#ifdef NDEBUG
#define assert(...) ((void)0)
#else
#pragma wcc_lib tgecrt
#define assert(...) ((void)((__VA_ARGS__) ? (void)0 : __tge_assert_fail(#__VA_ARGS__,__FILE__,__LINE__,__func__)))
#endif
