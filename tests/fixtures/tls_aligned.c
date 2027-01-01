#include <stddef.h>
struct Data{char c;alignas(16) int x;};
thread_local struct Data info={.x=41};
int main(void){
 if(((unsigned long long)&info.x&15)!=0)return 1;
 return ++info.x;
}
