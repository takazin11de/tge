#pragma once
#define __STDC_VERSION_SETJMP_H__ 202311L

// Opaque storage. Its layout belongs to the target, not the host compiler.
#ifndef __TGE_JMP_WORDS
#error setjmp is unavailable for this target
#endif
typedef struct { unsigned long long __words[__TGE_JMP_WORDS]; } __tge_jump_state;
typedef __tge_jump_state jmp_buf[1];

// Save in the caller's frame. longjmp has a real external address, including
// when several translation units include this header.
#define setjmp(env) __tge_save_context((env))
__wcc_libfn _Noreturn void longjmp(jmp_buf __env,int __value){
 __tge_restore_context(__env,__value);
}
