int fib(int n) {
    int a = 0;
    int b = 1;
    int t = 0;
    while (n > 0) {
        t = b;
        b = a + b;
        a = t;
        n = n - 1;
    }
    return a;
}
int main(void) { return fib(10); }
