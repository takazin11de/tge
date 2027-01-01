
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(31) y=x;return ((unsigned long long)y==(x&2147483647ULL))?42:1;}
