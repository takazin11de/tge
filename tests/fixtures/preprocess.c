#define HEADER "example.h"
#include HEADER
#include <iso646.h>
#if !__STDC__ || !__has_include(<stdint.h>) || __has_include("absent.h")
#error header probe
#endif
#if __has_embed(HEADER limit(0))!=__STDC_EMBED_EMPTY__
#error embed probe
#endif
#if !__has_c_attribute(nodiscard)
#error attribute
#endif
#if (1 << 40) != 1099511627776
#error 64-bit preprocessing
#endif
#define F(a,b) ((a)+(b))
#define A F
#define TWICE(x) ((x)+(x))
#define PASTE(a,b) a##b
#define STRING_(x) #x
#define STRING(x) STRING_(x)
const unsigned char bytes[]={
#embed HEADER limit(2) prefix(1,) suffix(,2)
};
const int empty[]={
#embed HEADER limit(0) if_empty(77)
};
#line 500 "logical.c"
static_assert(__LINE__==500);
int main(void){
    static_assert(sizeof __DATE__==12 and sizeof __TIME__==9);
    if(bytes[1]!='#'||bytes[2]!='d'||empty[0]!=77)return 1;
    if(STRING(N)[0]!='4')return 2;
    int PASTE(ab,c)=TWICE(TWICE(N));
    return A(
        abc,
        26);
}
