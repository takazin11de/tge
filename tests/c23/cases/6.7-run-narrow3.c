
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(3) y=x;return ((unsigned long long)y==(x&7ULL))?42:1;}
