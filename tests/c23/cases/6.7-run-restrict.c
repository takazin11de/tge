
int main(void){int i=42;int *restrict p=&i;return (*p==42)?42:1;}
