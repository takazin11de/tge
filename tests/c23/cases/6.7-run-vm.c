
int main(void){int n=3;int (*p)[n]=nullptr;return (sizeof *p==3*sizeof(int))?42:1;}
