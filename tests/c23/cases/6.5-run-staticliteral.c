
int main(void){int *p=&(static int){42};return (*p==42)?42:1;}
