#pragma once
#define __STDC_VERSION_STDATOMIC_H__ 202311L
typedef int memory_order;typedef _Atomic(bool) atomic_flag;
typedef _Atomic(bool) atomic_bool;
typedef _Atomic(char) atomic_char;
typedef _Atomic(signed char) atomic_schar;
typedef _Atomic(unsigned char) atomic_uchar;
typedef _Atomic(short) atomic_short;
typedef _Atomic(unsigned short) atomic_ushort;
typedef _Atomic(int) atomic_int;
typedef _Atomic(unsigned) atomic_uint;
typedef _Atomic(long) atomic_long;
typedef _Atomic(unsigned long) atomic_ulong;
typedef _Atomic(long long) atomic_llong;
typedef _Atomic(unsigned long long) atomic_ullong;
typedef _Atomic(unsigned long long) atomic_size_t;
typedef _Atomic(long long) atomic_ptrdiff_t;
typedef _Atomic(long long) atomic_intptr_t;
typedef _Atomic(unsigned long long) atomic_uintptr_t;
typedef _Atomic(long long) atomic_intmax_t;
typedef _Atomic(unsigned long long) atomic_uintmax_t;
typedef _Atomic(unsigned short) atomic_wchar_t;
typedef _Atomic(unsigned short) atomic_char16_t;
typedef _Atomic(unsigned) atomic_char32_t;
typedef atomic_schar atomic_int_least8_t;
typedef atomic_schar atomic_int_fast8_t;
typedef atomic_uchar atomic_uint_least8_t;
typedef atomic_uchar atomic_uint_fast8_t;
typedef atomic_short atomic_int_least16_t;
typedef atomic_short atomic_int_fast16_t;
typedef atomic_ushort atomic_uint_least16_t;
typedef atomic_ushort atomic_uint_fast16_t;
typedef atomic_int atomic_int_least32_t;
typedef atomic_int atomic_int_fast32_t;
typedef atomic_uint atomic_uint_least32_t;
typedef atomic_uint atomic_uint_fast32_t;
typedef atomic_llong atomic_int_least64_t;
typedef atomic_llong atomic_int_fast64_t;
typedef atomic_ullong atomic_uint_least64_t;
typedef atomic_ullong atomic_uint_fast64_t;

#define atomic_flag_clear_explicit __wcc_at_flag_clear_explicit
#define atomic_flag_clear __wcc_at_flag_clear
#define atomic_flag_test_and_set_explicit __wcc_at_flag_test_and_set_explicit
#define atomic_flag_test_and_set __wcc_at_flag_test_and_set
#define atomic_fetch_xor_explicit __wcc_at_fetch_xor_explicit
#define atomic_fetch_xor __wcc_at_fetch_xor
#define atomic_fetch_or_explicit __wcc_at_fetch_or_explicit
#define atomic_fetch_or __wcc_at_fetch_or
#define atomic_fetch_and_explicit __wcc_at_fetch_and_explicit
#define atomic_fetch_and __wcc_at_fetch_and
#define atomic_fetch_sub_explicit __wcc_at_fetch_sub_explicit
#define atomic_fetch_sub __wcc_at_fetch_sub
#define atomic_fetch_add_explicit __wcc_at_fetch_add_explicit
#define atomic_fetch_add __wcc_at_fetch_add
#define atomic_compare_exchange_strong_explicit __wcc_at_compare_exchange_strong_explicit
#define atomic_compare_exchange_strong __wcc_at_compare_exchange_strong
#define atomic_compare_exchange_weak_explicit __wcc_at_compare_exchange_weak_explicit
#define atomic_compare_exchange_weak __wcc_at_compare_exchange_weak
#define atomic_exchange_explicit __wcc_at_exchange_explicit
#define atomic_exchange __wcc_at_exchange
#define atomic_store_explicit __wcc_at_store_explicit
#define atomic_store __wcc_at_store
#define atomic_load_explicit __wcc_at_load_explicit
#define atomic_load __wcc_at_load
#define kill_dependency __wcc_at_kill_dependency
#define atomic_signal_fence __wcc_at_signal_fence
#define atomic_thread_fence __wcc_at_thread_fence
#define atomic_is_lock_free __wcc_at_is_lock_free
#define atomic_init __wcc_at_init
#define ATOMIC_POINTER_LOCK_FREE 2
#define ATOMIC_LLONG_LOCK_FREE 2
#define ATOMIC_LONG_LOCK_FREE 2
#define ATOMIC_INT_LOCK_FREE 2
#define ATOMIC_SHORT_LOCK_FREE 2
#define ATOMIC_WCHAR_T_LOCK_FREE 2
#define ATOMIC_CHAR32_T_LOCK_FREE 2
#define ATOMIC_CHAR16_T_LOCK_FREE 2
#define ATOMIC_CHAR_LOCK_FREE 2
#define ATOMIC_BOOL_LOCK_FREE 2
#define ATOMIC_FLAG_INIT false
#define memory_order_seq_cst 5
#define memory_order_acq_rel 4
#define memory_order_release 3
#define memory_order_acquire 2
#define memory_order_consume 1
#define memory_order_relaxed 0
