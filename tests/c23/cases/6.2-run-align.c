
int main(void){alignas(16) int x;return (((unsigned long long)&x%16)==0)?42:1;}
