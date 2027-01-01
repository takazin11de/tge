
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(8) y=x;return ((unsigned long long)y==(x&255ULL))?42:1;}
