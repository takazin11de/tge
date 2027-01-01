#include <stdatomic.h>
typedef struct Pair { unsigned long long x,y; } Pair;
extern _Atomic(Pair) shared;
Pair swap_pair(Pair p){return atomic_exchange_explicit(&shared,p,memory_order_acq_rel);}
