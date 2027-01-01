struct S{int n;};struct S f(void){struct S s={1};return s;} int main(void){f().n=2;return 0;}
