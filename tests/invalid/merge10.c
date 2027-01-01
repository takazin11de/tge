int f(void){const int *p=nullptr;volatile int *q=nullptr;const int *z=true?p:q;return 0;}
int main(void){return 0;}
