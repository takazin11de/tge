
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(32) y=x;return ((unsigned long long)y==(x&4294967295ULL))?42:1;}
