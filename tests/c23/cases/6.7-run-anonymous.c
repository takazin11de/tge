
int main(void){struct S{union{int x;int y;};};struct S s={.y=42};return (s.y==42)?42:1;}
