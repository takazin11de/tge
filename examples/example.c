#include "example.h"
int fact(int n);
int main(void) {
    constexpr int base = 0b1'010;
    constexpr float rate = (1.5f + 0.25f) * 4.0f;
    static_assert(base == 10);
    int x = fact(N);
    x = x + (int)rate;
    return x + base + 1;
}
