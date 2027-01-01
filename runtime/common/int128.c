#include "../../src/core/int128.h"
void __tge_i128(TgePair *out,const TgePair *x,const TgePair *y,int code){
 *out=tgeEval128(*x,*y,code);
}
