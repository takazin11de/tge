#include <setjmp.h>
#include <setjmp.h>
static_assert(__STDC_VERSION_SETJMP_H__==202311L);
static_assert(sizeof(jmp_buf)==256);
typedef void (*jump_fn)(jmp_buf,int);
jump_fn peer_address(void);
void peer_jump(jmp_buf,int,int);
static jmp_buf outer;
static int saved;
static int recurse(int n){
 jmp_buf local;
 if(setjmp(local)==0){
  if(n)return recurse(n-1)+1;
  peer_jump(local,-7,3);
 }
 return n==0?10:100;
}
int main(void){
 jmp_buf inner;
 volatile int count=0;
 if(peer_address()!=longjmp)return 1;
 switch(setjmp(outer)){
 case 0:
  count=1;
  if(!setjmp(inner)){
   saved=17;
   peer_jump(inner,-5,8);
   return 2;
  }
  if(saved!=17||count!=1)return 3;
  count=2;
  longjmp(outer,0);
  return 4;
 case 1:
  if(count!=2)return 5;
  count=3;
  peer_jump(outer,-7,4);
  return 6;
 case -7:
  if(count!=3)return 7;
  break;
 default:return 8;
 }
 if(recurse(4)!=14)return 9;
 if(setjmp(outer)==0)longjmp(outer,42);
 return 42;
}
