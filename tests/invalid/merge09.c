int f(void){int (*x)[3]=nullptr;int (*y)[4]=nullptr;return sizeof *(true?x:y);}
int main(void){return 0;}
