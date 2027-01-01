#define CAT(a,b) a ## b
int main(void){int x CAT(<,:) 1 :> = {42};return x[0];}
