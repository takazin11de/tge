int f(void){static int i;return ++i;}
int main(void){int x=f();return (x==1&&f()==2)?42:1;}
