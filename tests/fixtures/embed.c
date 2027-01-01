#include <stddef.h>
#define T(x,...) (x __VA_OPT__(+ __VA_ARGS__))
static const unsigned char bytes[] = {
#embed "example.h"
};
int main(void){
    static_assert(sizeof(bytes)>=11);
    if(bytes[0]!='#')return 1;
    return T(40,2);
}
