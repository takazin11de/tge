#include <setjmp.h>
typedef void (*jump_fn)(jmp_buf,int);
jump_fn peer_address(void){return longjmp;}
void peer_jump(jmp_buf env,int value,int depth){
 volatile int marker=depth;
 if(marker>0)peer_jump(env,value,depth-1);
 else{
  jump_fn volatile jump=longjmp;
  jump(env,value);
 }
}
