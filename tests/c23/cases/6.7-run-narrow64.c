
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(64) y=x;return ((unsigned long long)y==(x&18446744073709551615ULL))?42:1;}
