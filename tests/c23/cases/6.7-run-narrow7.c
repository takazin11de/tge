
int main(void){volatile unsigned long long x=0xabcdef9876543210ULL;unsigned _BitInt(7) y=x;return ((unsigned long long)y==(x&127ULL))?42:1;}
