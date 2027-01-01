int f(void){return 1;}
int main(void){int (*p)(void)=&f;return (sizeof(&f)==sizeof p&&sizeof(&*p)==sizeof p)?42:1;}
