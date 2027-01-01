struct S{int n;char a[];};
int main(void){return (sizeof(struct S)>=sizeof(int))?42:1;}
