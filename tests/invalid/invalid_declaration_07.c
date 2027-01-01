enum A{a};enum B{b};enum A *p;int f(void){enum B *q=p;return 1;}
int main(void){return 0;}
