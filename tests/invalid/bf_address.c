struct T { int x:2; const unsigned c:1; };
int main(void){struct T t={}; int *p=&t.x;return 0;}
