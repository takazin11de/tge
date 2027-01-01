
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(16) y=x;return ((unsigned long long)y==(x&65535ULL))?42:1;}
