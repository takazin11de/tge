#if defined(BOOT) || defined(TGE_SELF)
extern int _configure_narrow_argv(int),*__p___argc(void);
extern char***__p___argv(void);
extern FILE*__acrt_iob_func(unsigned);
extern int __stdio_common_vfprintf(unsigned long long,FILE*,const char*,void*,char*);
int printf(const char*fmt,...){
#ifdef TGE_SELF
 char *ap;__wcc_start(ap);
 return __stdio_common_vfprintf(0,__acrt_iob_func(1),fmt,0,ap);
#elif defined(__clang__) && defined(_WIN64)
 __builtin_va_list ap;
 __builtin_va_start(ap,fmt);
 int result=__stdio_common_vfprintf(0,__acrt_iob_func(1),fmt,0,ap);
 __builtin_va_end(ap);return result;
#else
 __builtin_ms_va_list ap;
 __builtin_ms_va_start(ap,fmt);
 int result=__stdio_common_vfprintf(0,__acrt_iob_func(1),fmt,0,ap);
 __builtin_ms_va_end(ap);return result;
#endif
}
#ifdef BOOT
void entry(void){
 if(_configure_narrow_argv(1))exit(1);
 exit(main(*__p___argc(),*__p___argv()));
}
#endif
#endif
