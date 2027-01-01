// All translation units in one image share this table. Only fixed-width
// scalar atomics are used here, so the fallback never re-enters itself.
#define __TGE_BUILD_CRT 1
#include <stdatomic.h>
typedef unsigned long long Size;
static atomic_flag guards[64];

static atomic_flag *acquire(const volatile unsigned char *p){
 Size key=(Size)p;
 atomic_flag *guard=&guards[((key>>3)^(key>>10))&63];
 while(atomic_flag_test_and_set(guard)){
  while(atomic_load_explicit(guard,memory_order_relaxed)){}
 }
 return guard;
}

// out and in are private snapshots. With both supplied this is exchange.
void __tge_atomic_block(volatile unsigned char *p,unsigned char *out,
                        const unsigned char *in,Size size){
 atomic_flag *guard=acquire(p);
 if(out)for(Size i=0;i<size;i++)out[i]=p[i];
 if(in)for(Size i=0;i<size;i++)p[i]=in[i];
 atomic_flag_clear(guard);
}

// Compare object representations, including padding. A weak CAS may use
// the strong implementation. On success expected must not be written.
int __tge_atomic_compare(volatile unsigned char *p,unsigned char *expected,
                         const unsigned char *desired,Size size){
 atomic_flag *guard=acquire(p);
 int equal=1;
 for(Size i=0;i<size;i++)if(p[i]!=expected[i]){equal=0;break;}
 if(equal){
  for(Size i=0;i<size;i++)p[i]=desired[i];
 }else{
  for(Size i=0;i<size;i++)expected[i]=p[i];
 }
 atomic_flag_clear(guard);
 return equal;
}
