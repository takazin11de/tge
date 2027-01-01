#include <stdarg.h>
#include <stdint.h>
int sum(int n, ...) {
    va_list ap;
    va_start(ap);
    int r = 0;
    for (int i=0;i<n;++i) r+=va_arg(ap,int);
    va_end(ap);
    return r;
}
[[nodiscard]] int select(int n) {
    return n > 0 && n < 10 ? n : 0;
}
int main(void) {
    auto x = sum(5,1,2,3,4,5);
    typeof(x) y = select(7);
    unsigned _BitInt(5) b = 31;
    b++;
    if(b != 0 || x!=15 || y!=7) return 1;
    static_assert(_Generic(0, int:1, default:0));
    int side = 0;
    if(x && ++side && y) side += 1;
    return x+y+side+18;
}
