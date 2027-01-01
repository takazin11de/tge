struct T { int x:2; const unsigned c:1; };
int main(void){struct T t={}; t.c=1;return 0;}
