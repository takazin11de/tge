struct S{int n;char bytes[];};
int main(void){struct S s={.n=42};return (s.n==42)?42:1;}
