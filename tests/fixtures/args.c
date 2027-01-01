extern int base;
static int value(void) { return 2; }
int other(void);
int main(int argc, char **argv) {
    if (argc != 2 || argv[1][0] != 'A') return 1;
    return value() + base + other();
}
