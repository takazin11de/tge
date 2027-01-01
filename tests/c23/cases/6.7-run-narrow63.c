
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(63) y=x;return ((unsigned long long)y==(x&9223372036854775807ULL))?42:1;}
