struct T { int x:2; const unsigned c:1; };
int main(void){struct T t={}; int n=1;struct S{unsigned a:n;};return 0;}
