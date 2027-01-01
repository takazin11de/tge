
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(33) y=x;return ((unsigned long long)y==(x&8589934591ULL))?42:1;}
