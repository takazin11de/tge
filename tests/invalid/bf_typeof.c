struct T { int x:2; const unsigned c:1; };
int main(void){struct T t={}; typeof(t.x) y;return 0;}
