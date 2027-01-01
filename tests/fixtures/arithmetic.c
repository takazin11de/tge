int scale(int x, int y) {
    float a = (float)x;
    float b = (float)y;
    float result = -(a + b) * 2.5f / 0.5f - 1.0f;
    return (int)result;
}
int main(void) {
    constexpr int folded=(int)((1.25f + 1.75f) * 3.0f);
    static_assert(folded == 9);
    static_assert((int)9.5f == 9);
    return -scale(3,5) + 10 % 3;
}
